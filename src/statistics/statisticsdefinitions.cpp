#include "statistics/StatisticsDefinitions.h"

namespace StatisticsDefinitions
{

const std::vector<FactionTrackDef>& GetFactionTrackDefs()
{
    static const std::vector<FactionTrackDef> defs = {
        { StatId::BanditsKilled,      "BanditFaction" },
        { StatId::ForswornKilled,     "ForswornFaction" },
        { StatId::VampiresKilled,     "VampireFaction" },
        { StatId::WarlocksKilled,     "WarlockFaction" },
        { StatId::NecromancersKilled, "NecromancerFaction" },
        { StatId::DraugrKilled,       "DraugrFaction" },
        { StatId::SkeletonsKilled,    "SkeletonFaction" }
    };

    return defs;
}

const std::vector<RaceTrackDef>& GetRaceTrackDefs()
{
    static const std::vector<RaceTrackDef> defs = {

        /* =========================
           UNDEAD
        ========================= */

        { StatId::DraugrKilled, "DraugrRace" },
        { StatId::DraugrKilled, "DraugrMagicRace" },
        { StatId::DraugrKilled, "DLC2HulkingDraugrRace" },

        { StatId::SkeletonsKilled, "SkeletonRace" },
        { StatId::SkeletonsKilled, "RigidSkeletonRace" },
        { StatId::SkeletonsKilled, "SkeletonNecroRace" },
        { StatId::SkeletonsKilled, "SkeletonNecroPriestRace" },
        { StatId::SkeletonsKilled, "DLC1BlackSkeletonRace" },

        { StatId::DragonPriestsKilled, "DragonPriestRace" },

        /* =========================
           FALMER
        ========================= */

        { StatId::FalmerKilled, "FalmerRace" },
        { StatId::FalmerKilled, "FalmerFrozenVampRace" },

        /* =========================
           CHAURUS
        ========================= */

        { StatId::ChaurusKilled, "ChaurusRace" },
        { StatId::ChaurusKilled, "ChaurusReaperRace" },
        { StatId::ChaurusKilled, "DLC1ChaurusHunterRace" },

        /* =========================
           SPIDERS
        ========================= */

        { StatId::SpidersKilled, "FrostbiteSpiderRace" },
        { StatId::SpidersKilled, "FrostbiteSpiderRaceGiant" },
        { StatId::SpidersKilled, "FrostbiteSpiderRaceLarge" },
        { StatId::SpidersKilled, "DLC2ExpSpiderBaseRace" },

        /* =========================
           TROLLS
        ========================= */

        { StatId::TrollsKilled, "TrollRace" },
        { StatId::TrollsKilled, "TrollFrostRace" },
        { StatId::TrollsKilled, "DLC1TrollFrostRaceArmored" },

        /* =========================
           GIANTS
        ========================= */

        { StatId::GiantsKilled, "GiantRace" },

        /* =========================
           SABRECATS
        ========================= */

        { StatId::SabreCatsKilled, "SabreCatRace" },
        { StatId::SabreCatsKilled, "SabreCatSnowyRace" },
        { StatId::SabreCatsKilled, "DLC1SabreCatGlowRace" },

        /* =========================
           ICE WRAITH
        ========================= */

        { StatId::IceWraithsKilled, "IceWraithRace" },

        /* =========================
           SPRIGGAN
        ========================= */

        { StatId::SpriggansKilled, "SprigganRace" },
        { StatId::SpriggansKilled, "SprigganMatronRace" },
        { StatId::SpriggansKilled, "SprigganEarthMotherRace" },

        /* =========================
           HAGRAVEN
        ========================= */

        { StatId::HagravensKilled, "HagravenRace" },

        /* =========================
           DREMORA
        ========================= */

        { StatId::DremoraKilled, "DremoraRace" },
        { StatId::DremoraKilled, "DLC2DremoraRace" },

        /* =========================
           ATRONACHS
        ========================= */

        { StatId::AtronachsKilled, "AtronachFlameRace" },
        { StatId::AtronachsKilled, "AtronachFrostRace" },
        { StatId::AtronachsKilled, "AtronachStormRace" },

        /* =========================
           DRAGONS
        ========================= */

        { StatId::DragonsKilled, "DragonRace" },
        { StatId::DragonsKilled, "AlduinRace" },
        { StatId::DragonsKilled, "UndeadDragonRace" },
        { StatId::DragonsKilled, "DLC1UndeadDragonRace" },
        { StatId::DragonsKilled, "DLC2SpectralDragonRace" },

        /* =========================
           WEREWOLVES / WEREBEARS
        ========================= */

        { StatId::WerewolvesKilled, "WerewolfBeastRace" },
        { StatId::WerewolvesKilled, "DLC2WerebearBeastRace" },

        /* =========================
           SOLSTHEIM CREATURES
        ========================= */

        { StatId::ChaurusKilled, "DLC2AshHopperRace" },
        { StatId::ChaurusKilled, "DLC2AshGuardianRace" },

        { StatId::FalmerKilled, "DLC2SeekerRace" },
        { StatId::FalmerKilled, "DLC2LurkerRace" },

        { StatId::GiantsKilled, "DLC2NetchRace" },
        { StatId::GiantsKilled, "DLC2NetchCalfRace" },

        { StatId::AnimalsKilled, "DLC2BoarRace" },

        /* =========================
           ANIMALS
        ========================= */

        { StatId::ChickensRabbitsKilled, "ChickenRace" }, // chicken + rabbit

        { StatId::DogsKilled, "DogRace" },
        { StatId::FoxesKilled, "FoxRace" },

        { StatId::DeerKilled, "DeerRace" },
        { StatId::DeerKilled, "ElkRace" },

        { StatId::GoatsKilled, "GoatRace" },
        { StatId::GoatsKilled, "GoatDomesticsRace" },

        { StatId::CowsKilled, "CowRace" },

        { StatId::HorsesKilled, "HorseRace" }
    };

    return defs;
}

const std::vector<KeywordTrackDef>& GetKeywordTrackDefs()
{
    static const std::vector<KeywordTrackDef> defs = {
        // currently empty on purpose
        // reserved for future expansion
    };

    return defs;
}

const char* GetStatDebugName(StatId id)
{
    switch (id)
    {
        case StatId::TotalKills:          return "TotalKills";

        case StatId::TheftsCommitted:     return "TheftsCommitted";

        case StatId::BanditsKilled:       return "BanditsKilled";
        case StatId::ForswornKilled:      return "ForswornKilled";
        case StatId::VampiresKilled:      return "VampiresKilled";
        case StatId::WarlocksKilled:      return "WarlocksKilled";
        case StatId::NecromancersKilled:  return "NecromancersKilled";
        case StatId::GuardsKilled:        return "GuardsKilled";
        case StatId::CiviliansKilled:     return "CiviliansKilled";

        case StatId::DraugrKilled:        return "DraugrKilled";
        case StatId::SkeletonsKilled:     return "SkeletonsKilled";
        case StatId::DragonPriestsKilled: return "DragonPriestsKilled";

        case StatId::FalmerKilled:        return "FalmerKilled";
        case StatId::ChaurusKilled:       return "ChaurusKilled";
        case StatId::SpidersKilled:       return "SpidersKilled";

        case StatId::TrollsKilled:        return "TrollsKilled";
        case StatId::GiantsKilled:        return "GiantsKilled";
        case StatId::SabreCatsKilled:     return "SabreCatsKilled";
        case StatId::IceWraithsKilled:    return "IceWraithsKilled";

        case StatId::SpriggansKilled:     return "SpriggansKilled";
        case StatId::HagravensKilled:     return "HagravensKilled";

        case StatId::DremoraKilled:       return "DremoraKilled";
        case StatId::AtronachsKilled:     return "AtronachsKilled";

        case StatId::DragonsKilled:       return "DragonsKilled";
        case StatId::WerewolvesKilled:    return "WerewolvesKilled";

        case StatId::AnimalsKilled:       return "AnimalsKilled";
      case StatId::ChickensRabbitsKilled: return "ChickensRabbitsKilled";
        case StatId::DogsKilled:          return "DogsKilled";
        case StatId::FoxesKilled:         return "FoxesKilled";
        case StatId::DeerKilled:          return "DeerKilled";
        case StatId::GoatsKilled:         return "GoatsKilled";
        case StatId::CowsKilled:          return "CowsKilled";
        case StatId::HorsesKilled:        return "HorsesKilled";

        case StatId::Count:
        default:
            return "Unknown";
    }
}

}