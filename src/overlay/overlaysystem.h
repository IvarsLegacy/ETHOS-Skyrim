#pragma once

#include <RE/Skyrim.h>

namespace ETHOS
{

class OverlaySystem
{
public:
    static OverlaySystem* GetSingleton();

    void Initialize();

    void UpdateAlignment(int value);
    void ForceRefresh();
    void ForceRemove();

private:

    RE::TESGlobal* ethosGlobal = nullptr;
    RE::TESGlobal* goodColorGlobal = nullptr;
    RE::TESGlobal* evilColorGlobal = nullptr;

    int currentTexture = -1;
    int currentColor   = -1;
    int currentPhase   = -1;

    int CalculateTexture(float ethos);
    int CalculateColor(float ethos);
    int CalculatePhase(float ethos);

    void ApplyTexture(int texture);
    void ApplyColor(int color);
    void ApplyPhase(int phase);

    void CallPapyrusRemove();
    void CallPapyrusTexture(int texture);
    void CallPapyrusColor(int color);
    void CallPapyrusPhase(int phase);
};

}