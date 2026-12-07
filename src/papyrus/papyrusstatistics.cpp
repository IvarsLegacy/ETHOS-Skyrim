#include "papyrus/PapyrusStatistics.h"

#include "statistics/StatisticsSystem.h"
#include "statistics/StatisticsDefinitions.h"
#include "overlay/overlaytextures.h"

using namespace StatisticsDefinitions;

namespace PapyrusStatistics
{

int GetStat(RE::StaticFunctionTag*, int statID)
{
    return StatisticsSystem::GetStat(static_cast<StatId>(statID));
}

int GetTotalKills(RE::StaticFunctionTag*)
{
    return StatisticsSystem::GetStat(StatId::TotalKills);
}

void ResetStats(RE::StaticFunctionTag*)
{
    StatisticsSystem::Reset();
}

RE::BSFixedString GetOverlayTexture(RE::StaticFunctionTag*, RE::BSFixedString region, bool good)
{
    return RE::BSFixedString(ETHOS::OverlayTextures::Get(region.c_str() ? region.c_str() : "", good));
}

bool IsOverlayTexture(RE::StaticFunctionTag*, RE::BSFixedString tex)
{
    return ETHOS::OverlayTextures::IsOurs(tex.c_str() ? tex.c_str() : "");
}

bool Register(RE::BSScript::IVirtualMachine* vm)
{
    vm->RegisterFunction("GetOverlayTexture", "ETHOS_Statistics", GetOverlayTexture);
    vm->RegisterFunction("IsOverlayTexture", "ETHOS_Statistics", IsOverlayTexture);

    vm->RegisterFunction(
        "GetStat",
        "ETHOS_Statistics",
        GetStat);

    vm->RegisterFunction(
        "GetTotalKills",
        "ETHOS_Statistics",
        GetTotalKills);

    vm->RegisterFunction(
        "ResetStats",
        "ETHOS_Statistics",
        ResetStats);

    return true;
}

}