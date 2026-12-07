#include "overlay/OverlaySystem.h"

#include <SKSE/SKSE.h>
#include <spdlog/spdlog.h>

namespace ETHOS
{

OverlaySystem* OverlaySystem::GetSingleton()
{
    static OverlaySystem instance;
    return &instance;
}

void OverlaySystem::Initialize()
{
    ethosGlobal = RE::TESForm::LookupByEditorID<RE::TESGlobal>("ETHOS_Value");

    goodColorGlobal = RE::TESForm::LookupByEditorID<RE::TESGlobal>("ETHOS_GoodColor");
    evilColorGlobal = RE::TESForm::LookupByEditorID<RE::TESGlobal>("ETHOS_EvilColor");

    spdlog::info("OverlaySystem initialized");
}

void OverlaySystem::UpdateAlignment(int value)
{
    if (!ethosGlobal)
        return;

    // REMOVE wenn im neutral Bereich
    if (value > -100 && value < 100)
    {
        ForceRemove();
        return;
    }

    int texture = CalculateTexture(static_cast<float>(value));
    int color   = CalculateColor(static_cast<float>(value));
    int phase   = CalculatePhase(static_cast<float>(value));

    // ⚠️ IMMER ALLES SETZEN (KEIN CACHE!)
    ApplyTexture(texture);
    ApplyColor(color);
    ApplyPhase(phase);

    currentTexture = texture;
    currentColor   = color;
    currentPhase   = phase;
}

void OverlaySystem::ForceRefresh()
{
    currentTexture = -1;
    currentColor   = -1;
    currentPhase   = -1;

    if (!ethosGlobal)
        return;

    UpdateAlignment(static_cast<int>(ethosGlobal->value));
}

void OverlaySystem::ForceRemove()
{
    CallPapyrusRemove();

    currentTexture = -1;
    currentColor   = -1;
    currentPhase   = -1;
}

int OverlaySystem::CalculateTexture(float ethos)
{
    if (ethos >= 100)
        return 1;

    if (ethos <= -100)
        return 2;

    return 0;
}

int OverlaySystem::CalculateColor(float ethos)
{
    if (ethos >= 0)
        return static_cast<int>(goodColorGlobal ? goodColorGlobal->value : 1);

    return static_cast<int>(evilColorGlobal ? evilColorGlobal->value : 1);
}

int OverlaySystem::CalculatePhase(float ethos)
{
    float value = std::abs(ethos);

    if (value < 100) return 0;
    if (value < 150) return 1;
    if (value < 200) return 2;
    if (value < 250) return 3;
    if (value < 300) return 4;
    if (value < 350) return 5;
    if (value < 400) return 6;
    if (value < 450) return 7;

    return 8;
}

void OverlaySystem::ApplyTexture(int texture)
{
    CallPapyrusTexture(texture);
}

void OverlaySystem::ApplyColor(int color)
{
    CallPapyrusColor(color);
}

void OverlaySystem::ApplyPhase(int phase)
{
    CallPapyrusPhase(phase);
}

void OverlaySystem::CallPapyrusRemove()
{
    auto skyrimVM = RE::SkyrimVM::GetSingleton();
    if (!skyrimVM || !skyrimVM->impl)
        return;

    RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> callback;
    auto args = RE::MakeFunctionArguments();

    skyrimVM->impl->DispatchStaticCall(
        RE::BSFixedString("ETHOS_Overlays"),
        RE::BSFixedString("Remove"),
        args,
        callback
    );
}

void OverlaySystem::CallPapyrusTexture(int texture)
{
    auto skyrimVM = RE::SkyrimVM::GetSingleton();
    if (!skyrimVM || !skyrimVM->impl)
        return;

    RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> callback;
    auto args = RE::MakeFunctionArguments(static_cast<std::int32_t>(texture));

    skyrimVM->impl->DispatchStaticCall(
        RE::BSFixedString("ETHOS_Overlays"),
        RE::BSFixedString("SetTexture"),
        args,
        callback
    );
}

void OverlaySystem::CallPapyrusColor(int color)
{
    auto skyrimVM = RE::SkyrimVM::GetSingleton();
    if (!skyrimVM || !skyrimVM->impl)
        return;

    RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> callback;
    auto args = RE::MakeFunctionArguments(static_cast<std::int32_t>(color));

    skyrimVM->impl->DispatchStaticCall(
        RE::BSFixedString("ETHOS_Overlays"),
        RE::BSFixedString("SetColor"),
        args,
        callback
    );
}

void OverlaySystem::CallPapyrusPhase(int phase)
{
    auto skyrimVM = RE::SkyrimVM::GetSingleton();
    if (!skyrimVM || !skyrimVM->impl)
        return;

    RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> callback;
    auto args = RE::MakeFunctionArguments(static_cast<std::int32_t>(phase));

    skyrimVM->impl->DispatchStaticCall(
        RE::BSFixedString("ETHOS_Overlays"),
        RE::BSFixedString("SetPhase"),
        args,
        callback
    );
}

}