#include "MSDFDockFix.h"

#include "Buildables/FGBuildableRailroadStation.h"
#include "Buildables/FGBuildableRailroadTrack.h"
#include "Buildables/FGBuildableTrainPlatform.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "FGLocomotive.h"
#include "FGSaveInterface.h"
#include "FGTrain.h"
#include "FGTrainStationIdentifier.h"
#include "ModularStationsDockFixModule.h"
#include "Patching/NativeHookManager.h"

namespace
{
	FString StationName(const AFGBuildableRailroadStation* Station)
	{
		const AFGTrainStationIdentifier* Id = Station->GetStationIdentifier();
		return Id ? FString::Printf(TEXT("%s (%s)"), *Id->GetStationName().ToString(), *Station->GetName()) : Station->GetName();
	}

	FString TrainName(const AFGTrain* Train, const AFGLocomotive* Locomotive)
	{
		return Train ? FString::Printf(TEXT("%s (%s)"), *Train->GetTrainName().ToString(), *Locomotive->GetName()) : Locomotive->GetName();
	}
}

void FMSDFDockFix::Install()
{
#if WITH_EDITOR
	UE_LOG(LogModularStationsDockFix, Log, TEXT("Editor build: station load fix not installed"));
#else
	static bool bInstalled = false;
	if (bInstalled)
	{
		return;
	}
	bInstalled = true;

	SUBSCRIBE_METHOD_AFTER(IFGSaveInterface::Execute_PostLoadGame, [](UObject* Object, int32 SaveVersion, int32 GameVersion)
	{
		if (AFGBuildableRailroadStation* Station = Cast<AFGBuildableRailroadStation>(Object))
		{
			AfterStationLoad(Station, SaveVersion, GameVersion);
		}
	});
	UE_LOG(LogModularStationsDockFix, Log, TEXT("Station load fix installed"));
#endif
}

void FMSDFDockFix::AfterStationLoad(AFGBuildableRailroadStation* Station, int32 SaveVersion, int32 GameVersion)
{
	if (!IsValid(Station) || !Station->HasAuthority())
	{
		return;
	}
	AFGLocomotive* Locomotive = Station->mDockingLocomotive;
	if (!IsValid(Locomotive))
	{
		return;
	}
	AFGTrain* Train = Locomotive->GetTrain();
	if (IsValid(Train) && Train->IsDocked() && Train->mDockedAtStation == Station)
	{
		return;
	}
	const AFGBuildableRailroadTrack* StationTrack = Station->GetTrackPosition().Track.Get();
	const bool bStandsHere = StationTrack && Locomotive->GetTrackPosition().Track.Get() == StationTrack;
	if (bStandsHere && IsValid(Train))
	{
		Station->AFGBuildableRailroadStation::PostLoadGame_Implementation(SaveVersion, GameVersion);
		UE_LOG(LogModularStationsDockFix, Log, TEXT("Station %s: re-docked %s, which stands at it (%d platforms waiting)"),
			*StationName(Station), *TrainName(Train, Locomotive), Station->mDockedPlatformList.Num());
		// Platforms restart their own docking sequence in their load step; checked once every object has loaded.
		if (UWorld* World = Station->GetWorld())
		{
			TWeakObjectPtr<AFGBuildableRailroadStation> Weak(Station);
			World->GetTimerManager().SetTimerForNextTick([Weak]()
			{
				if (AFGBuildableRailroadStation* Loaded = Weak.Get())
				{
					FinishIdlePlatforms(Loaded);
				}
			});
		}
		return;
	}
	const TArray<TObjectPtr<AFGBuildableTrainPlatform>> Platforms = Station->mDockedPlatformList;
	Station->mDockingLocomotive = nullptr;
	Station->AFGBuildableRailroadStation::PostLoadGame_Implementation(SaveVersion, GameVersion);
	int32 Cancelled = 0;
	for (AFGBuildableTrainPlatform* Platform : Platforms)
	{
		if (IsValid(Platform) && Platform != Station && Platform->mStationDockingMaster == Station)
		{
			Platform->CancelDockingSequence();
			++Cancelled;
		}
	}
	UE_LOG(LogModularStationsDockFix, Warning, TEXT("Station %s: released its dock of %s, which stands elsewhere (%d platforms cancelled)"),
		*StationName(Station), *TrainName(IsValid(Train) ? Train : nullptr, Locomotive), Cancelled);
}

void FMSDFDockFix::FinishIdlePlatforms(AFGBuildableRailroadStation* Station)
{
	UWorld* World = Station->GetWorld();
	if (!World || !IsValid(Station->mDockingLocomotive))
	{
		return;
	}
	FTimerManager& Timers = World->GetTimerManager();
	const TArray<TObjectPtr<AFGBuildableTrainPlatform>> Platforms = Station->mDockedPlatformList;
	int32 Finished = 0;
	for (AFGBuildableTrainPlatform* Platform : Platforms)
	{
		if (!IsValid(Platform) || Platform == Station)
		{
			continue;
		}
		if (Timers.IsTimerActive(Platform->mDockingSequenceTimerHandle) || Timers.IsTimerActive(Platform->mIdleUpdateTimerHandle))
		{
			continue;
		}
		if (Platform->mStationDockingMaster == Station)
		{
			Platform->FinishDockingSequence();
		}
		else
		{
			Station->NotifyPlatformDockingComplete(Platform);
		}
		++Finished;
	}
	if (Finished > 0)
	{
		UE_LOG(LogModularStationsDockFix, Warning, TEXT("Station %s: %d of %d waiting platforms had no docking sequence running; their part of the dock is finished (%d still waiting)"),
			*StationName(Station), Finished, Platforms.Num(), Station->mDockedPlatformList.Num());
	}
}
