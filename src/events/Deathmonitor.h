#pragma once

#include <RE/Skyrim.h>
#include <SKSE/SKSE.h>

namespace ETHOS
{

class DeathMonitor :
    public RE::BSTEventSink<RE::TESDeathEvent>
{
public:
    static DeathMonitor* GetSingleton();

    void Register();
    void ClearCache();

    RE::BSEventNotifyControl ProcessEvent(
        const RE::TESDeathEvent* event,
        RE::BSTEventSource<RE::TESDeathEvent>* source) override;

private:
    DeathMonitor() = default;
};

}