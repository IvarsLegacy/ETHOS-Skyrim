#pragma once

#include <RE/Skyrim.h>
#include <vector>

namespace AlignmentINI
{

struct RaceRule
{
    RE::TESRace* race;
    int points;
};

struct KeywordRule
{
    RE::BGSKeyword* keyword;
    int points;
};

struct FactionRule
{
    RE::TESFaction* faction;
    int points;
};

void Load();

const std::vector<RaceRule>& GetRaceRules();
const std::vector<KeywordRule>& GetKeywordRules();
const std::vector<FactionRule>& GetFactionRules();

}