#include "alignment/AlignmentSystem.h"

#include <algorithm>

#include "alignment/AlignmentINI.h"
#include "thresholds/ThresholdSystem.h"
#include "logging.h"

#include "statistics/StatisticsSystem.h"
#include "reward/RewardSystem.h"
#include "overlay/OverlaySystem.h"

namespace
{
    RE::TESGlobal* g_alignmentGlobal = nullptr;
    RE::TESGlobal* g_overlayEnabled = nullptr;

    bool IsOverlayEnabled()
    {
        if (!g_overlayEnabled)
        {
            g_overlayEnabled =
                RE::TESForm::LookupByEditorID<RE::TESGlobal>("ETHOS_OverlayEnabled");
        }

        if (!g_overlayEnabled)
            return true;

        return g_overlayEnabled->value > 0.0f;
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

    int GetPointsFromRace(RE::Actor* victim)
    {
        int points = 0;

        for (auto& rule : AlignmentINI::GetRaceRules())
        {
            if (ActorHasRace(victim, rule.race))
                points += rule.points;
        }

        return points;
    }

    int GetPointsFromKeywords(RE::Actor* victim)
    {
        int points = 0;

        for (auto& rule : AlignmentINI::GetKeywordRules())
        {
            if (ActorHasKeywordAnyLevel(victim, rule.keyword))
                points += rule.points;
        }

        return points;
    }

    int GetPointsFromFactions(RE::Actor* victim)
    {
        if (!victim)
            return 0;

        int points = 0;

        for (auto& rule : AlignmentINI::GetFactionRules())
        {
            if (rule.faction && victim->IsInFaction(rule.faction))
                points += rule.points;
        }

        return points;
    }

    int GetDefaultPoints(RE::Actor* victim)
    {
        if (!victim)
            return 0;

        auto base = victim->GetActorBase();
        if (!base)
            return 0;

        if (victim->IsGuard())
            return -75;

        static auto banditFaction = RE::TESForm::LookupByEditorID<RE::TESFaction>("BanditFaction");
        static auto forswornFaction = RE::TESForm::LookupByEditorID<RE::TESFaction>("ForswornFaction");
        static auto draugrFaction = RE::TESForm::LookupByEditorID<RE::TESFaction>("DraugrFaction");
        static auto vampireFaction = RE::TESForm::LookupByEditorID<RE::TESFaction>("VampireFaction");
        static auto warlockFaction = RE::TESForm::LookupByEditorID<RE::TESFaction>("WarlockFaction");
        static auto necromancerFaction = RE::TESForm::LookupByEditorID<RE::TESFaction>("NecromancerFaction");

        if (banditFaction && victim->IsInFaction(banditFaction)) return +1;
        if (forswornFaction && victim->IsInFaction(forswornFaction)) return +1;
        if (draugrFaction && victim->IsInFaction(draugrFaction)) return +1;
        if (vampireFaction && victim->IsInFaction(vampireFaction)) return +1;
        if (warlockFaction && victim->IsInFaction(warlockFaction)) return +1;
        if (necromancerFaction && victim->IsInFaction(necromancerFaction)) return +1;

        static auto wolfRace = RE::TESForm::LookupByEditorID<RE::TESRace>("WolfRace");
        static auto sabreCatRace = RE::TESForm::LookupByEditorID<RE::TESRace>("SabreCatRace");
        static auto sabreCatSnowRace = RE::TESForm::LookupByEditorID<RE::TESRace>("SabreCatSnowyRace");

        static auto foxRace = RE::TESForm::LookupByEditorID<RE::TESRace>("FoxRace");
        static auto chickenRace = RE::TESForm::LookupByEditorID<RE::TESRace>("ChickenRace");

        if (wolfRace && ActorHasRace(victim, wolfRace)) return +1;
        if (sabreCatRace && ActorHasRace(victim, sabreCatRace)) return +1;
        if (sabreCatSnowRace && ActorHasRace(victim, sabreCatSnowRace)) return +1;

        if (foxRace && ActorHasRace(victim, foxRace)) return -10;
        if (chickenRace && ActorHasRace(victim, chickenRace)) return -10;

        static auto skeletonRace = RE::TESForm::LookupByEditorID<RE::TESRace>("SkeletonRace");
        static auto rigidSkeletonRace = RE::TESForm::LookupByEditorID<RE::TESRace>("RigidSkeletonRace");
        static auto skeletonNecroRace = RE::TESForm::LookupByEditorID<RE::TESRace>("SkeletonNecroRace");
        static auto skeletonNecroPriestRace = RE::TESForm::LookupByEditorID<RE::TESRace>("SkeletonNecroPriestRace");
        static auto skeletonDLC = RE::TESForm::LookupByEditorID<RE::TESRace>("DLC1BlackSkeletonRace");

        if (skeletonRace && ActorHasRace(victim, skeletonRace)) return +1;
        if (rigidSkeletonRace && ActorHasRace(victim, rigidSkeletonRace)) return +1;
        if (skeletonNecroRace && ActorHasRace(victim, skeletonNecroRace)) return +1;
        if (skeletonNecroPriestRace && ActorHasRace(victim, skeletonNecroPriestRace)) return +1;
        if (skeletonDLC && ActorHasRace(victim, skeletonDLC)) return +1;

        static auto falmerRace = RE::TESForm::LookupByEditorID<RE::TESRace>("FalmerRace");
        if (falmerRace && ActorHasRace(victim, falmerRace)) return +1;

        static auto chaurusRace = RE::TESForm::LookupByEditorID<RE::TESRace>("ChaurusRace");
        static auto chaurusReaperRace = RE::TESForm::LookupByEditorID<RE::TESRace>("ChaurusReaperRace");
        static auto chaurusHunterRace = RE::TESForm::LookupByEditorID<RE::TESRace>("DLC1ChaurusHunterRace");

        if (chaurusRace && ActorHasRace(victim, chaurusRace)) return +1;
        if (chaurusReaperRace && ActorHasRace(victim, chaurusReaperRace)) return +1;
        if (chaurusHunterRace && ActorHasRace(victim, chaurusHunterRace)) return +1;

        static auto spiderRace = RE::TESForm::LookupByEditorID<RE::TESRace>("FrostbiteSpiderRace");
        static auto spiderLargeRace = RE::TESForm::LookupByEditorID<RE::TESRace>("FrostbiteSpiderRaceLarge");
        static auto spiderGiantRace = RE::TESForm::LookupByEditorID<RE::TESRace>("FrostbiteSpiderRaceGiant");
        static auto spiderSolstheim = RE::TESForm::LookupByEditorID<RE::TESRace>("DLC2ExpSpiderBaseRace");

        if (spiderRace && ActorHasRace(victim, spiderRace)) return +1;
        if (spiderLargeRace && ActorHasRace(victim, spiderLargeRace)) return +1;
        if (spiderGiantRace && ActorHasRace(victim, spiderGiantRace)) return +1;
        if (spiderSolstheim && ActorHasRace(victim, spiderSolstheim)) return +1;

        static auto trollRace = RE::TESForm::LookupByEditorID<RE::TESRace>("TrollRace");
        static auto trollFrostRace = RE::TESForm::LookupByEditorID<RE::TESRace>("TrollFrostRace");
        static auto trollDG = RE::TESForm::LookupByEditorID<RE::TESRace>("DLC1TrollFrostRaceArmored");

        if (trollRace && ActorHasRace(victim, trollRace)) return +1;
        if (trollFrostRace && ActorHasRace(victim, trollFrostRace)) return +1;
        if (trollDG && ActorHasRace(victim, trollDG)) return +1;

        static auto sprigganRace = RE::TESForm::LookupByEditorID<RE::TESRace>("SprigganRace");
        static auto sprigganMatronRace = RE::TESForm::LookupByEditorID<RE::TESRace>("SprigganMatronRace");
        static auto sprigganEarthMotherRace = RE::TESForm::LookupByEditorID<RE::TESRace>("SprigganEarthMotherRace");

        if (sprigganRace && ActorHasRace(victim, sprigganRace)) return +2;
        if (sprigganMatronRace && ActorHasRace(victim, sprigganMatronRace)) return +2;
        if (sprigganEarthMotherRace && ActorHasRace(victim, sprigganEarthMotherRace)) return +2;

        static auto hagravenRace = RE::TESForm::LookupByEditorID<RE::TESRace>("HagravenRace");
        if (hagravenRace && ActorHasRace(victim, hagravenRace)) return +10;

        static auto dragonPriestRace = RE::TESForm::LookupByEditorID<RE::TESRace>("DragonPriestRace");
        if (dragonPriestRace && ActorHasRace(victim, dragonPriestRace)) return +10;

        static auto dragonRace = RE::TESForm::LookupByEditorID<RE::TESRace>("DragonRace");
        static auto alduinRace = RE::TESForm::LookupByEditorID<RE::TESRace>("AlduinRace");
        static auto undeadDragonRace = RE::TESForm::LookupByEditorID<RE::TESRace>("UndeadDragonRace");
        static auto dgUndeadDragonRace = RE::TESForm::LookupByEditorID<RE::TESRace>("DLC1UndeadDragonRace");
        static auto spectralDragonRace = RE::TESForm::LookupByEditorID<RE::TESRace>("DLC2SpectralDragonRace");

        if (dragonRace && ActorHasRace(victim, dragonRace)) return +15;
        if (alduinRace && ActorHasRace(victim, alduinRace)) return +15;
        if (undeadDragonRace && ActorHasRace(victim, undeadDragonRace)) return +15;
        if (dgUndeadDragonRace && ActorHasRace(victim, dgUndeadDragonRace)) return +15;
        if (spectralDragonRace && ActorHasRace(victim, spectralDragonRace)) return +15;

        static auto dremoraRace = RE::TESForm::LookupByEditorID<RE::TESRace>("DremoraRace");
        static auto dremoraDLC = RE::TESForm::LookupByEditorID<RE::TESRace>("DLC2DremoraRace");

        if (dremoraRace && ActorHasRace(victim, dremoraRace)) return +1;
        if (dremoraDLC && ActorHasRace(victim, dremoraDLC)) return +1;

        static auto atronachFlame = RE::TESForm::LookupByEditorID<RE::TESRace>("AtronachFlameRace");
        static auto atronachFrost = RE::TESForm::LookupByEditorID<RE::TESRace>("AtronachFrostRace");
        static auto atronachStorm = RE::TESForm::LookupByEditorID<RE::TESRace>("AtronachStormRace");

        if (atronachFlame && ActorHasRace(victim, atronachFlame)) return +1;
        if (atronachFrost && ActorHasRace(victim, atronachFrost)) return +1;
        if (atronachStorm && ActorHasRace(victim, atronachStorm)) return +1;

        static auto ashHopper = RE::TESForm::LookupByEditorID<RE::TESRace>("DLC2AshHopperRace");
        static auto ashGuardian = RE::TESForm::LookupByEditorID<RE::TESRace>("DLC2AshGuardianRace");
        static auto seeker = RE::TESForm::LookupByEditorID<RE::TESRace>("DLC2SeekerRace");
        static auto lurker = RE::TESForm::LookupByEditorID<RE::TESRace>("DLC2LurkerRace");

        if (ashHopper && ActorHasRace(victim, ashHopper)) return +1;
        if (ashGuardian && ActorHasRace(victim, ashGuardian)) return +1;
        if (seeker && ActorHasRace(victim, seeker)) return +1;
        if (lurker && ActorHasRace(victim, lurker)) return +1;

        static auto werewolf = RE::TESForm::LookupByEditorID<RE::TESRace>("WerewolfBeastRace");
        static auto werebear = RE::TESForm::LookupByEditorID<RE::TESRace>("DLC2WerebearBeastRace");

        if (werewolf && ActorHasRace(victim, werewolf)) return +1;
        if (werebear && ActorHasRace(victim, werebear)) return +1;

        static auto npcKeyword = RE::TESForm::LookupByEditorID<RE::BGSKeyword>("ActorTypeNPC");

        auto player = RE::PlayerCharacter::GetSingleton();

        if (npcKeyword &&
            ActorHasKeywordAnyLevel(victim, npcKeyword) &&
            player &&
            !victim->IsHostileToActor(player))
        {
            return -20;
        }

        return 0;
    }

    int GetTheftPenalty(RE::TESForm*, std::int32_t)
    {
        return -3;
    }
}

namespace AlignmentSystem
{

void ProcessKill(RE::Actor* victim)
{
    if (!victim)
        return;

    StatisticsSystem::RegisterKill(victim);

    int points = 0;

    points += GetDefaultPoints(victim);
    points += GetPointsFromRace(victim);
    points += GetPointsFromKeywords(victim);
    points += GetPointsFromFactions(victim);

    if (points == 0)
        return;

    if (victim->IsGuard())
    {
        ETHOS::RewardSystem::GetSingleton()->OnKill(ETHOS::RewardType::Guard);
    }
    else if (points > 0)
    {
        ETHOS::RewardSystem::GetSingleton()->OnKill(ETHOS::RewardType::Good);
    }
    else
    {
        ETHOS::RewardSystem::GetSingleton()->OnKill(ETHOS::RewardType::Bad);
    }

    AddAlignment(points);
}

void ProcessTheft(RE::TESForm* stolenItem, std::int32_t itemCount)
{
    int penalty = GetTheftPenalty(stolenItem, itemCount);

    if (penalty == 0)
        return;

    AddAlignment(penalty);
}

void AddAlignment(int value)
{
    if (!g_alignmentGlobal)
    {
        g_alignmentGlobal =
            RE::TESForm::LookupByEditorID<RE::TESGlobal>("ETHOS_Value");

        if (!g_alignmentGlobal) {
            LogG("AlignmentSystem: ETHOS_Value global missing");
            return;
        }
    }

    float oldValue = g_alignmentGlobal->value;

    float newValue =
        std::clamp(oldValue + static_cast<float>(value), -500.0f, 500.0f);

    g_alignmentGlobal->value = newValue;

    //////////////////////////////////////////////////////
    // OVERLAY SYSTEM
    //////////////////////////////////////////////////////

   if (IsOverlayEnabled())
{
    ETHOS::OverlaySystem::GetSingleton()->UpdateAlignment(
        static_cast<int>(newValue)
    );
}
else
{
    ETHOS::OverlaySystem::GetSingleton()->ForceRemove();
}
    //////////////////////////////////////////////////////
    // Threshold (bleibt)
    //////////////////////////////////////////////////////

    ETHOS::ThresholdSystem::Evaluate(
        static_cast<int>(oldValue),
        static_cast<int>(newValue)
    );

    //////////////////////////////////////////////////////
    // Debug
    //////////////////////////////////////////////////////

    std::string msg = "ETHOS: ";

    if (value > 0)
        msg += "+" + std::to_string(value);
    else
        msg += std::to_string(value);

    RE::DebugNotification(msg.c_str());
}

int GetCurrentAlignment()
{
    if (!g_alignmentGlobal)
    {
        g_alignmentGlobal =
            RE::TESForm::LookupByEditorID<RE::TESGlobal>("ETHOS_Value");

        if (!g_alignmentGlobal)
            return 0;
    }

    return static_cast<int>(g_alignmentGlobal->value);
}

void ForceUpdateOverlay()
{
    if (!g_alignmentGlobal)
    {
        g_alignmentGlobal =
            RE::TESForm::LookupByEditorID<RE::TESGlobal>("ETHOS_Value");

        if (!g_alignmentGlobal)
            return;
    }

    int value = static_cast<int>(g_alignmentGlobal->value);

    if (IsOverlayEnabled())
    {
        ETHOS::OverlaySystem::GetSingleton()->UpdateAlignment(value);
    }
    else
    {
        ETHOS::OverlaySystem::GetSingleton()->ForceRemove();
    }

    LogG("Overlay FORCE UPDATE");
}

}