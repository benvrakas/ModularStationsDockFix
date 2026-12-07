# Modular Stations Dock Fix

When a save loads, Modular Stations' **left-hand** train station forgets the train docked at it. The train drives off,
but the station still counts it as docked, so no train can dock there again. Trains wait in front of the station for
hours, or for good, and it happens again after every load or server restart. The right-hand station and the game's
own station don't have this problem.

This mod checks every train station right after a save loads:

- If the station's train is standing at it, the train is docked again, exactly as the game does for its own stations.
- If the station holds a train that stands somewhere else, the station is freed. The train itself is not touched.

Stations that are already blocked in your save are freed the next time it loads. Every fix is written to the log.

- Works with any Modular Stations version, and with or without other train mods.
- Remove it any time; left-hand stations then behave as before.

## Install

On the **server**, or on the host's game for a hosted session. Players who join don't need it.

## Credits

Modular Stations is made by **narybelieve**. This mod contains none of its assets or code: it runs the base game's own
station load step, which the left-hand station skips. Please report Modular Stations problems to its author, and
problems with this fix here: https://github.com/benvrakas/ModularStationsDockFix/issues
