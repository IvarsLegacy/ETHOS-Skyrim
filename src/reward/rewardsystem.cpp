#include "reward/RewardSystem.h"

#include <spdlog/spdlog.h>
#include <cmath>

namespace ETHOS
{

RewardSystem* RewardSystem::GetSingleton()
{
    static RewardSystem instance;
    return &instance;
}

// ==========================
// INIT
// ==========================

void RewardSystem::Initialize()
{
    ethosGlobal = RE::TESForm::LookupByEditorID<RE::TESGlobal>("ETHOS_Value");
    rewardEnabledGlobal = RE::TESForm::LookupByEditorID<RE::TESGlobal>("ETHOS_RewardEnabled");

    spdlog::info("[ETHOS] RewardSystem initialized");
}

// ==========================
// MAIN
// ==========================

void RewardSystem::OnKill(RewardType type)
{
    if (!ethosGlobal)
        return;

    if (rewardEnabledGlobal && rewardEnabledGlobal->value == 0.0f)
        return;

    float ethos = ethosGlobal->value;

    int gold = 0;

    switch (type)
    {
        case RewardType::Good:
            gold = GetGoodReward(ethos);
            break;

        case RewardType::Bad:
            gold = GetBadReward(ethos);
            break;

        case RewardType::Guard:
            gold = GetGuardReward(ethos);
            break;
    }

    if (gold <= 0)
        return;

    GiveGold(gold);

    spdlog::info("[ETHOS] Reward given: {}", gold);
}

// ==========================
// REWARD LOGIC
// ==========================

int RewardSystem::GetGoodReward(float ethos)
{
    int tier = static_cast<int>(ethos / 100.0f);
    if (tier < 1) tier = 1;
    if (tier > 5) tier = 5;

    return tier; // klein
}

int RewardSystem::GetBadReward(float ethos)
{
    int tier = static_cast<int>(std::abs(ethos) / 100.0f);
    if (tier < 1) tier = 1;
    if (tier > 5) tier = 5;

    return tier * 50; // groß
}

int RewardSystem::GetGuardReward(float ethos)
{
    int base = GetBadReward(ethos);
    return base * 2; // extra hart
}

// ==========================
// GIVE GOLD
// ==========================

void RewardSystem::GiveGold(int amount)
{
    auto player = RE::PlayerCharacter::GetSingleton();
    if (!player)
        return;

    auto gold = RE::TESForm::LookupByID<RE::TESObjectMISC>(0x0000000F);
    if (!gold)
        return;

    player->AddObjectToContainer(gold, nullptr, amount, nullptr);
}

}