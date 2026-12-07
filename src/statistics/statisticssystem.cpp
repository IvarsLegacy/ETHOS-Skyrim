#include "statistics/StatisticsSystem.h"

#include <vector>
#include <climits>
#include <string>

#include "logging.h"

namespace
{

using StatisticsDefinitions::FactionTrackDef;
using StatisticsDefinitions::KeywordTrackDef;
using StatisticsDefinitions::RaceTrackDef;
using StatisticsDefinitions::StatId;

struct ResolvedFactionRule
{
    StatId stat;
    RE::TESFaction* faction;
};

struct ResolvedRaceRule
{
    StatId stat;
    RE::TESRace* race;
};

struct ResolvedKeywordRule
{
    StatId stat;
    RE::BGSKeyword* keyword;
};

StatisticsSystem::StatArray g_stats{};
std::vector<ResolvedFactionRule> g_factionRules;
std::vector<ResolvedRaceRule> g_raceRules;
std::vector<ResolvedKeywordRule> g_keywordRules;

bool g_initialized = false;

/* statistics enable global */

RE::TESGlobal* g_statisticsEnabledGlobal = nullptr;
bool g_statisticsGlobalLookupDone = false;
bool g_lastEnabledState = true;

bool StatisticsEnabled()
{
    if (!g_statisticsGlobalLookupDone)
    {
        g_statisticsEnabledGlobal =
            RE::TESForm::LookupByEditorID<RE::TESGlobal>("ETHOS_StatisticsEnabled");

        g_statisticsGlobalLookupDone = true;

        if (!g_statisticsEnabledGlobal)
            LogG("StatisticsSystem: ETHOS_StatisticsEnabled global not found");
    }

    if (!g_statisticsEnabledGlobal)
        return true;

    return g_statisticsEnabledGlobal->value > 0.0f;
}

bool ActorHasKeywordAnyLevel(RE::Actor* victim, RE::BGSKeyword* keyword)
{
    if (!victim || !keyword)
        return false;

    if (victim->HasKeyword(keyword))
        return true;

    auto base = victim->GetActorBase();
    if (base && base->HasKeyword(keyword))
        return true;

    if (base) {
        auto race = base->GetRace();
        if (race && race->HasKeyword(keyword))
            return true;
    }

    return false;
}

bool ActorHasRace(RE::Actor* victim, RE::TESRace* race)
{
    if (!victim || !race)
        return false;

    auto base = victim->GetActorBase();
    if (!base)
        return false;

    return base->GetRace() == race;
}

void IncrementStat(StatId id)
{
    auto index = static_cast<std::size_t>(id);

    if (index >= g_stats.size())
        return;

    if (g_stats[index] < INT_MAX)
        g_stats[index] += 1;
}

bool IsAnimalSpecificStat(StatId id)
{
    switch (id)
    {
        case StatId::ChickensRabbitsKilled:
        case StatId::DogsKilled:
        case StatId::FoxesKilled:
        case StatId::DeerKilled:
        case StatId::GoatsKilled:
        case StatId::CowsKilled:
        case StatId::HorsesKilled:
            return true;

        default:
            return false;
    }
}

bool IsHostileHumanoidStat(StatId id)
{
    switch (id)
    {
        case StatId::BanditsKilled:
        case StatId::ForswornKilled:
        case StatId::VampiresKilled:
        case StatId::WarlocksKilled:
        case StatId::NecromancersKilled:
        case StatId::GuardsKilled:
            return true;

        default:
            return false;
    }
}

void ResolveFactionRules()
{
    g_factionRules.clear();

    int missing = 0;

    for (const auto& def : StatisticsDefinitions::GetFactionTrackDefs())
    {
        auto faction = RE::TESForm::LookupByEditorID<RE::TESFaction>(def.editorID);

        if (!faction) {
            LogG("StatisticsSystem: faction not found: " + std::string(def.editorID));
            missing++;
            continue;
        }

        g_factionRules.push_back({ def.stat, faction });
    }

    if (missing > 0)
        LogG("StatisticsSystem: " + std::to_string(missing) + " faction rules missing");
}

void ResolveRaceRules()
{
    g_raceRules.clear();

    int missing = 0;

    for (const auto& def : StatisticsDefinitions::GetRaceTrackDefs())
    {
        auto race = RE::TESForm::LookupByEditorID<RE::TESRace>(def.editorID);

        if (!race) {
            LogG("StatisticsSystem: race not found: " + std::string(def.editorID));
            missing++;
            continue;
        }

        g_raceRules.push_back({ def.stat, race });
    }

    if (missing > 0)
        LogG("StatisticsSystem: " + std::to_string(missing) + " race rules missing");
}

void ResolveKeywordRules()
{
    g_keywordRules.clear();

    int missing = 0;

    for (const auto& def : StatisticsDefinitions::GetKeywordTrackDefs())
    {
        auto keyword = RE::TESForm::LookupByEditorID<RE::BGSKeyword>(def.editorID);

        if (!keyword) {
            LogG("StatisticsSystem: keyword not found: " + std::string(def.editorID));
            missing++;
            continue;
        }

        g_keywordRules.push_back({ def.stat, keyword });
    }

    if (missing > 0)
        LogG("StatisticsSystem: " + std::to_string(missing) + " keyword rules missing");
}

}

namespace StatisticsSystem
{

void Initialize()
{
    ResolveFactionRules();
    ResolveRaceRules();
    ResolveKeywordRules();

    g_initialized = true;

    LogG("StatisticsSystem initialized");
}

void Reset()
{
    g_stats.fill(0);

    LogG("StatisticsSystem reset");
}

void RegisterKill(RE::Actor* victim)
{
    if (!victim)
        return;

    bool enabled = StatisticsEnabled();

    if (!enabled && g_lastEnabledState)
    {
        LogG("StatisticsSystem disabled → resetting stats");
        Reset();
    }

    g_lastEnabledState = enabled;

    if (!enabled)
        return;

    if (!g_initialized)
        Initialize();

    IncrementStat(StatId::TotalKills);

    bool hostileHumanoidMatched = false;
    bool animalMatched = false;

    if (victim->IsGuard()) {
        IncrementStat(StatId::GuardsKilled);
        hostileHumanoidMatched = true;
    }

    for (const auto& rule : g_factionRules)
    {
        if (rule.faction && victim->IsInFaction(rule.faction)) {
            IncrementStat(rule.stat);

            if (IsHostileHumanoidStat(rule.stat))
                hostileHumanoidMatched = true;
        }
    }

    for (const auto& rule : g_raceRules)
    {
        if (rule.race && ActorHasRace(victim, rule.race)) {
            IncrementStat(rule.stat);

            if (IsAnimalSpecificStat(rule.stat))
                animalMatched = true;
        }
    }

    for (const auto& rule : g_keywordRules)
    {
        if (rule.keyword && ActorHasKeywordAnyLevel(victim, rule.keyword))
            IncrementStat(rule.stat);
    }

    if (animalMatched)
        IncrementStat(StatId::AnimalsKilled);

    static RE::BGSKeyword* npcKeyword = nullptr;

    if (!npcKeyword)
        npcKeyword = RE::TESForm::LookupByEditorID<RE::BGSKeyword>("ActorTypeNPC");

    auto player = RE::PlayerCharacter::GetSingleton();

    if (npcKeyword &&
        ActorHasKeywordAnyLevel(victim, npcKeyword) &&
        player &&
        !victim->IsHostileToActor(player) &&
        !hostileHumanoidMatched)
    {
        IncrementStat(StatId::CiviliansKilled);
    }
}

void RegisterTheft()
{
    bool enabled = StatisticsEnabled();

    if (!enabled && g_lastEnabledState)
    {
        LogG("StatisticsSystem disabled → resetting stats");
        Reset();
    }

    g_lastEnabledState = enabled;

    if (!enabled)
        return;

    if (!g_initialized)
        Initialize();

    IncrementStat(StatId::TheftsCommitted);
}

int GetStat(StatId id)
{
    auto index = static_cast<std::size_t>(id);

    if (index >= g_stats.size())
        return 0;

    return g_stats[index];
}

const StatArray& GetAllStats()
{
    return g_stats;
}

StatArray& AccessStats()
{
    return g_stats;
}

}
