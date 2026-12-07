#pragma once

#include <RE/Skyrim.h>

#include <array>

#include "statistics/StatisticsDefinitions.h"

namespace StatisticsSystem
{

using StatArray = std::array<int, static_cast<std::size_t>(StatisticsDefinitions::StatId::Count)>;

void Initialize();
void Reset();
void RegisterKill(RE::Actor* victim);
void RegisterTheft();

int GetStat(StatisticsDefinitions::StatId id);
const StatArray& GetAllStats();
StatArray& AccessStats();

}