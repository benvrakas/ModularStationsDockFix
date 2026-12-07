#pragma once

#include "CoreMinimal.h"

class AFGBuildableRailroadStation;

/** Restores a train station's dock after a world load when the station's Blueprint replaced the game's load step. */
class FMSDFDockFix
{
public:
	/** Hooks the game's PostLoadGame call so every train station is checked right after it loads. */
	static void Install();

private:
	/** Re-docks the train standing at the station, or releases a station that holds a train standing elsewhere. */
	static void AfterStationLoad(AFGBuildableRailroadStation* Station, int32 SaveVersion, int32 GameVersion);

	/** Ends the part of a re-docked station's dock that belongs to platforms whose docking sequence no longer runs. */
	static void FinishIdlePlatforms(AFGBuildableRailroadStation* Station);
};
