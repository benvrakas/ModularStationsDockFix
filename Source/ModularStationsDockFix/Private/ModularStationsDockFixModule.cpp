#include "ModularStationsDockFixModule.h"

#include "MSDFDockFix.h"

DEFINE_LOG_CATEGORY(LogModularStationsDockFix);

void FModularStationsDockFixModule::StartupModule()
{
	FMSDFDockFix::Install();
}

IMPLEMENT_MODULE(FModularStationsDockFixModule, ModularStationsDockFix)
