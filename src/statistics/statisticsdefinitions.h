#pragma once

#include <cstdint>
#include <vector>

namespace StatisticsDefinitions
{

enum class StatId : std::uint32_t
{
    TotalKills = 0,

    TheftsCommitted,

    BanditsKilled,
    ForswornKilled,
    VampiresKilled,
    WarlocksKilled,
    NecromancersKilled,
    GuardsKilled,
    CiviliansKilled,

    DraugrKilled,
    SkeletonsKilled,
    DragonPriestsKilled,

    FalmerKilled,
    ChaurusKilled,
    SpidersKilled,

    TrollsKilled,
    GiantsKilled,
    SabreCatsKilled,
    IceWraithsKilled,

    SpriggansKilled,
    HagravensKilled,

    DremoraKilled,
    AtronachsKilled,

    DragonsKilled,
    WerewolvesKilled,

AnimalsKilled,
ChickensRabbitsKilled,
DogsKilled,
FoxesKilled,
DeerKilled,
GoatsKilled,
CowsKilled,
HorsesKilled,

    Count
};

struct FactionTrackDef
{
    StatId stat;
    const char* editorID;
};

struct RaceTrackDef
{
    StatId stat;
    const char* editorID;
};

struct KeywordTrackDef
{
    StatId stat;
    const char* editorID;
};

const std::vector<FactionTrackDef>& GetFactionTrackDefs();
const std::vector<RaceTrackDef>& GetRaceTrackDefs();
const std::vector<KeywordTrackDef>& GetKeywordTrackDefs();

const char* GetStatDebugName(StatId id);

}