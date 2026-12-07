# Architecture

## What goes wrong

The game saves a station's docked locomotive (`mDockingLocomotive`) and its docked platforms (`mDockedPlatformList`),
but not the train's side of the dock (`AFGTrain::mDockingState`, `mDockedAtStation`). On load,
`AFGBuildableRailroadStation::PostLoadGame_Implementation` restores the train's side: with a locomotive and platforms it
calls `AFGTrain::OnDocked(station)` (docking state 2, docked at the station).

Modular Stations' left-hand station (`Build_BaseStationLeft_C`) overrides the `PostLoadGame` event in its Blueprint (it
prints `PostLoadGame called; FrontPos = ... BackPos = ...`) and does not call the parent, so that step never runs. The
train loads undocked and drives on; the station keeps the locomotive. `AFGBuildableRailroadStation::CanDock` only checks
that `mDockingLocomotive` is null, so no train can dock there until the stale platforms happen to finish their own
docking sequences, which can take hours. The right-hand station (`Build_BaseStationRight_C`) has no override and
re-docks correctly.

Evidence (IB server, 2026-12-06, SmartTrains 0.64.1 `DOCKLOCK` lines): at two loads, 39 and 43 stations held a docked
locomotive. Every left-hand one (20 and 22) came back with the train undocked; every right-hand one (19 and 21) came
back docked. No train came undocked one-sidedly while running: all stale locks came out of loads, and a station that
was docked correctly when the game saved came back stale if it was a left-hand one.

## The fix

`FMSDFDockFix` hooks `IFGSaveInterface::Execute_PostLoadGame` (called by `UFGSaveSession` for every loaded object) and,
after a train station's load event, on the server:

1. If the station holds no locomotive, or its train counts itself docked at this station, nothing happens. That is the
   state the game's own step leaves, so stations whose Blueprint does call the parent are never touched.
2. If the locomotive stands on the station's own track (`AFGRailroadVehicle::mTrackPosition.Track` equals the
   station's `mRailroadTrack`), it runs the game's own step, `AFGBuildableRailroadStation::PostLoadGame_Implementation`,
   which re-docks the train.
3. Otherwise the lock is stale: the train stands somewhere else. The station forgets the locomotive and runs the
   game's own step for a station without a locomotive (`FinishDockingSequence`, which clears its own docking fields and
   empties the platform list without telling any train). Platforms still in a docking sequence for this station get
   `CancelDockingSequence`; when they finish, their notice reaches a station with no locomotive, which ignores it. The
   train is never told to undock, because it may be docked correctly at another station.

4. After a re-dock (rule 2), on the next tick, once every object has run its load step: each platform still in the
   station's list whose docking sequence isn't running (neither `mDockingSequenceTimerHandle` nor
   `mIdleUpdateTimerHandle` active) has its part of the dock finished (`FinishIdlePlatforms`). A platform reporting to
   this station gets `FinishDockingSequence`, which tells the station; any other gets
   `NotifyPlatformDockingComplete` directly. When the last one is done the station finishes the dock and the train goes
   on. Since 1.0.1.

   Why: a platform restarts its sequence in its own load step only if it was saved mid-dock (`mSavedDockingStatus`
   not None, with a docked vehicle and a master station). A station that had held a stale lock through earlier loads
   kept platforms in its list that had long finished. Re-docking the train at such a station made a dock that could
   never end. On the IB server on 2026-12-07, 15 of 22 re-docked trains stood docked for the whole 12 h after the load,
   and other trains queued behind several of them. The train leaves with whatever those platforms didn't move.

Rule 3 frees the stations already blocked in a save. If a train that stands at its station were ever judged to stand
elsewhere, it would stop with its station freed and dock again through the normal path.

## Scope

The hook acts on every `AFGBuildableRailroadStation`, not only Modular Stations' class, and only when the station is
left in a state the game's own load step never leaves (a locomotive whose train isn't docked here). Stations of the
base game, and any station whose Blueprint calls the parent, are never changed. Only the server (or host) loads saves,
so clients don't need the mod (`RequiredOnRemote: false`).
