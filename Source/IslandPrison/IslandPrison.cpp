#include "IslandPrison.h"
#include "Modules/ModuleManager.h"

DEFINE_LOG_CATEGORY(LogIslandPrison);

class FIslandPrisonModule : public IModuleInterface
{
public:
	virtual void StartupModule() override
	{
		UE_LOG(LogIslandPrison, Log, TEXT("囚岛生存 UE5 模块已启动"));
	}
	virtual void ShutdownModule() override {}
};

IMPLEMENT_PRIMARY_GAME_MODULE(FIslandPrisonModule, IslandPrison, "IslandPrison");
