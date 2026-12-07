#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

DECLARE_LOG_CATEGORY_EXTERN(LogModularStationsDockFix, Log, All);

class FModularStationsDockFixModule final : public IModuleInterface
{
public:
	virtual void StartupModule() override;
};
