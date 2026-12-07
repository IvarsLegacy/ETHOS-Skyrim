#pragma once

#include <RE/Skyrim.h>

namespace ETHOS
{
    enum class RewardType
    {
        Good,
        Bad,
        Guard
    };

    class RewardSystem
    {
    public:
        static RewardSystem* GetSingleton();

        void Initialize();
        void OnKill(RewardType type);

    private:
        RE::TESGlobal* ethosGlobal = nullptr;
        RE::TESGlobal* rewardEnabledGlobal = nullptr;

        int GetGoodReward(float ethos);
        int GetBadReward(float ethos);
        int GetGuardReward(float ethos);

        void GiveGold(int amount);
    };
}