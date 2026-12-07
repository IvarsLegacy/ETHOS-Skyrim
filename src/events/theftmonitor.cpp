#include "events/TheftMonitor.h"

#include <RE/Skyrim.h>
#include <SKSE/SKSE.h>

#include <mutex>
#include <unordered_map>

#include "alignment/AlignmentSystem.h"
#include "statistics/StatisticsSystem.h"
#include "logging.h"

// Theft detection (fixed 2026-12-07): remembers how many stolen items of each kind the player carries and only counts
// a theft when that number goes up. The old version re-counted every stolen item already in the inventory on any
// later pickup and after every load.

namespace ETHOS
{

namespace
{
    std::mutex g_lock;
    std::unordered_map<RE::FormID, std::int32_t> g_stolen;  // base object -> stolen items carried

    bool IsStolenExtraDataList(RE::ExtraDataList* a_list, RE::PlayerCharacter* a_player)
    {
        if (!a_list || !a_list->HasType(RE::ExtraDataType::kOwnership))
            return false;
        auto* owner = a_list->GetOwner();
        if (!owner)
            return false;
        if (owner == a_player || owner == a_player->GetActorBase())
            return false;
        if (owner->GetFormType() == RE::FormType::Faction) {
            auto* faction = owner->As<RE::TESFaction>();
            if (faction && a_player->IsInFaction(faction))
                return false;
        }
        return true;
    }

    std::int32_t CountStolenOf(RE::PlayerCharacter* a_player, RE::FormID a_base)
    {
        auto* changes = a_player->GetInventoryChanges();
        if (!changes || !changes->entryList)
            return 0;
        std::int32_t total = 0;
        for (auto& entry : *changes->entryList) {
            if (!entry || !entry->object || !entry->extraLists)
                continue;
            if (a_base != 0 && entry->object->GetFormID() != a_base)
                continue;
            for (auto& xList : *entry->extraLists) {
                if (!IsStolenExtraDataList(xList, a_player))
                    continue;
                auto n = xList->GetCount();
                total += n > 0 ? n : 1;
            }
        }
        return total;
    }
}

TheftMonitor* TheftMonitor::GetSingleton()
{
    static TheftMonitor instance;
    return &instance;
}

void TheftMonitor::Register()
{
    auto source = RE::ScriptEventSourceHolder::GetSingleton();
    if (!source) {
        LogG("TheftMonitor: event source missing");
        return;
    }
    source->AddEventSink<RE::TESContainerChangedEvent>(GetSingleton());
    LogG("TheftMonitor registered");
}

void TheftMonitor::Rebuild()
{
    auto* player = RE::PlayerCharacter::GetSingleton();
    std::lock_guard lock(g_lock);
    g_stolen.clear();
    if (!player)
        return;
    auto* changes = player->GetInventoryChanges();
    if (!changes || !changes->entryList)
        return;
    int kinds = 0;
    for (auto& entry : *changes->entryList) {
        if (!entry || !entry->object)
            continue;
        auto id = entry->object->GetFormID();
        auto n = CountStolenOf(player, id);
        if (n > 0) {
            g_stolen[id] = n;
            ++kinds;
        }
    }
    LogG("TheftMonitor: stock taken, stolen item kinds carried: " + std::to_string(kinds));
}

RE::BSEventNotifyControl TheftMonitor::ProcessEvent(
    const RE::TESContainerChangedEvent* event,
    RE::BSTEventSource<RE::TESContainerChangedEvent>*)
{
    if (!event || event->baseObj == 0)
        return RE::BSEventNotifyControl::kContinue;

    auto* player = RE::PlayerCharacter::GetSingleton();
    if (!player)
        return RE::BSEventNotifyControl::kContinue;

    const auto pid = player->GetFormID();
    const bool gained = event->newContainer == pid;
    const bool lost = event->oldContainer == pid;
    if (!gained && !lost)
        return RE::BSEventNotifyControl::kContinue;

    std::int32_t stolenNow = CountStolenOf(player, event->baseObj);
    std::int32_t added = 0;
    {
        std::lock_guard lock(g_lock);
        auto& known = g_stolen[event->baseObj];
        if (gained && stolenNow > known)
            added = stolenNow - known;
        known = stolenNow;
    }

    if (added > 0) {
        auto* item = RE::TESForm::LookupByID(event->baseObj);
        if (item) {
            AlignmentSystem::ProcessTheft(item, added);
            StatisticsSystem::RegisterTheft();
            LogG("TheftMonitor: theft registered (" + std::to_string(added) + ")");
        }
    }

    return RE::BSEventNotifyControl::kContinue;
}

}
