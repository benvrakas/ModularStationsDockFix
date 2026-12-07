# Modular Stations Dock Fix

A Satisfactory mod for **Modular Stations**. Its left-hand train station skips the game's load step that re-docks the
saved train, so after every load the station keeps counting a train as docked that has driven off, and no train can
dock there again. This mod re-docks the train standing at the station, or frees a station whose train stands
elsewhere, right after the save loads.

Install it on the server (or the hosting game). Clients don't need it.

- Player-facing text: [Docs/Release/FullDescription.md](Docs/Release/FullDescription.md)
- How it works: [Docs/Architecture.md](Docs/Architecture.md)
- Changes: [Docs/Release/Changelog.md](Docs/Release/Changelog.md)

Modular Stations is made by narybelieve. This mod contains none of its assets or code.

Package: `Tools\BuildScripts\sfmod package ModularStationsDockFix [local]` in the modding workspace.
