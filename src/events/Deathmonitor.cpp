#include "events/DeathMonitor.h"

#include <unordered_set>

#include <RE/Skyrim.h>
#include <SKSE/SKSE.h>

#include "alignment/AlignmentSystem.h"
#include "logging.h"

namespace ETHOS
{

namespace
{
    // Cache to prevent duplicate death events
    std::unordered_set<RE::FormID> g_processedDeaths;
}

DeathMonitor* DeathMonitor::GetSingleton()
{
    static DeathMonitor instance;
    return &instance;
}

void DeathMonitor::Register()
{
    auto source = RE::ScriptEventSourceHolder::GetSingleton();
    if (!source) {
        LogG("DeathMonitor: event source missing");
        return;
    }

    source->AddEventSink<RE::TESDeathEvent>(GetSingleton());
    LogG("DeathMonitor registered");
}

void DeathMonitor::ClearCache()
{
    g_processedDeaths.clear();
    LogG("DeathMonitor cache cleared");
}

RE::BSEventNotifyControl DeathMonitor::ProcessEvent(
    const RE::TESDeathEvent* event,
    RE::BSTEventSource<RE::TESDeathEvent>*)
{
    if (!event)
        return RE::BSEventNotifyControl::kContinue;

    auto dyingRef = event->actorDying.get();
    if (!dyingRef)
        return RE::BSEventNotifyControl::kContinue;

    auto victim = dyingRef->As<RE::Actor>();
    if (!victim)
        return RE::BSEventNotifyControl::kContinue;

    // Primary killer reference
    auto killerRef = event->actorKiller.get();

    // TESDeathEvent only exposes actorKiller
    if (!killerRef)
        return RE::BSEventNotifyControl::kContinue;

    auto killer = killerRef->As<RE::Actor>();
    if (!killer)
        return RE::BSEventNotifyControl::kContinue;

    auto player = RE::PlayerCharacter::GetSingleton();
    if (!player)
        return RE::BSEventNotifyControl::kContinue;

    // Player responsibility check
    bool playerResponsible = false;

    if (killer == player)
        playerResponsible = true;

    // follower kill
    else if (killer->IsPlayerTeammate())
        playerResponsible = true;

    // summon kill
    else if (killer->GetCommandingActor().get() == player)
        playerResponsible = true;

    if (!playerResponsible)
        return RE::BSEventNotifyControl::kContinue;

    auto victimID = victim->GetFormID();

    // Prevent cache growing forever
    if (g_processedDeaths.size() > 2000) {
        g_processedDeaths.clear();
        LogG("DeathMonitor cache auto-cleared");
    }

    // Prevent duplicate events
    if (!g_processedDeaths.insert(victimID).second)
        return RE::BSEventNotifyControl::kContinue;

    auto base = victim->GetActorBase();
    if (!base)
        return RE::BSEventNotifyControl::kContinue;

    // Ignore essential actors
    if (base->IsEssential())
        return RE::BSEventNotifyControl::kContinue;

    // Ignore protected actors
    if (victim->IsProtected())
        return RE::BSEventNotifyControl::kContinue;

    // Ignore ghost actors
    if (victim->IsGhost())
        return RE::BSEventNotifyControl::kContinue;

    // Ignore teammate victims
    if (victim->IsPlayerTeammate())
        return RE::BSEventNotifyControl::kContinue;

    LogG("DeathMonitor: player kill detected");

    // Next step in framework
    AlignmentSystem::ProcessKill(victim);

    return RE::BSEventNotifyControl::kContinue;
}

}