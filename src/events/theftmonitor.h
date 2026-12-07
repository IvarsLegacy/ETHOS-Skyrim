#pragma once

#include <RE/Skyrim.h>

namespace ETHOS
{

class TheftMonitor :
    public RE::BSTEventSink<RE::TESContainerChangedEvent>
{
public:
    static TheftMonitor* GetSingleton();

    void Register();

    // Takes stock of all stolen items the player already carries (after loading / new game) without counting a theft.
    void Rebuild();

    RE::BSEventNotifyControl ProcessEvent(
        const RE::TESContainerChangedEvent* event,
        RE::BSTEventSource<RE::TESContainerChangedEvent>* source) override;
};

}
