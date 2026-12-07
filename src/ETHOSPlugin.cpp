#include "pch.h"
#include "logging.h"

#include <SKSE/SKSE.h>
#include <spdlog/spdlog.h>

#include "events/DeathMonitor.h"
#include "events/TheftMonitor.h"
#include "alignment/AlignmentINI.h"

#include "papyrus/PapyrusStatistics.h"
#include "statistics/StatisticsSystem.h"
#include "reward/RewardSystem.h"
#include "overlay/OverlaySystem.h"
#include "ui/menuframework.h"
#include "overlay/overlaytextures.h"

constexpr auto PLUGIN_NAME = "ETHOS";

/* ---------------------------------------------------------
   Serialization IDs
--------------------------------------------------------- */

constexpr uint32_t SERIALIZATION_ID = 'ETHS';
constexpr uint32_t SERIALIZATION_STATS = 'STAT';

/* ---------------------------------------------------------
   Save Statistics
--------------------------------------------------------- */

void SaveCallback(SKSE::SerializationInterface* intfc)
{
    if (!intfc)
        return;

    const auto& stats = StatisticsSystem::GetAllStats();

    uint32_t size = static_cast<uint32_t>(stats.size());

    if (!intfc->OpenRecord(SERIALIZATION_STATS, 1))
        return;

    intfc->WriteRecordData(&size, sizeof(size));
    intfc->WriteRecordData(stats.data(), sizeof(int) * size);

    spdlog::info("[ETHOS] Statistics saved");
}

/* ---------------------------------------------------------
   Load Statistics
--------------------------------------------------------- */

void LoadCallback(SKSE::SerializationInterface* intfc)
{
    if (!intfc)
        return;

    uint32_t type;
    uint32_t version;
    uint32_t length;

    while (intfc->GetNextRecordInfo(type, version, length))
    {
        if (type == SERIALIZATION_STATS)
        {
            if (length < sizeof(uint32_t))
            {
                spdlog::error("[ETHOS] Statistics record too small");
                return;
            }

            uint32_t size = 0;

            if (!intfc->ReadRecordData(&size, sizeof(size)))
            {
                spdlog::error("[ETHOS] Failed to read statistics size");
                return;
            }

            auto& stats = StatisticsSystem::AccessStats();

            uint32_t currentSize = static_cast<uint32_t>(stats.size());
            uint32_t readSize = (size < currentSize) ? size : currentSize;

            uint32_t requiredBytes = sizeof(uint32_t) + size * sizeof(int);

            if (length < requiredBytes)
            {
                spdlog::error("[ETHOS] Corrupted statistics record detected");
                return;
            }

            if (!intfc->ReadRecordData(stats.data(), sizeof(int) * readSize))
            {
                spdlog::error("[ETHOS] Failed to read statistics data");
                return;
            }

            if (size > readSize)
            {
                uint32_t skip = size - readSize;
                int dummy;

                for (uint32_t i = 0; i < skip; i++)
                {
                    if (!intfc->ReadRecordData(&dummy, sizeof(int)))
                    {
                        spdlog::error("[ETHOS] Failed to skip extra stat data");
                        return;
                    }
                }
            }

            spdlog::info("[ETHOS] Statistics loaded safely");
        }
    }
}

/* ---------------------------------------------------------
   Revert (new game / revert)
--------------------------------------------------------- */

void RevertCallback(SKSE::SerializationInterface*)
{
    StatisticsSystem::Reset();
    spdlog::info("[ETHOS] Statistics reverted");
}

/* ---------------------------------------------------------
   Papyrus Registration
--------------------------------------------------------- */

bool RegisterPapyrus(RE::BSScript::IVirtualMachine* vm)
{
    if (!vm)
        return false;

    PapyrusStatistics::Register(vm);

    spdlog::info("[ETHOS] Papyrus bridge registered");

    return true;
}

/* ---------------------------------------------------------
   SKSE Messaging
--------------------------------------------------------- */

void OnSKSEMessage(SKSE::MessagingInterface::Message* msg)
{
    if (!msg)
        return;

    switch (msg->type)
    {
        case SKSE::MessagingInterface::kDataLoaded:
        {
            spdlog::info("[ETHOS] DataLoaded");

            /* Load alignment rules */
            AlignmentINI::Load();

            /* Per-region overlay textures */
            ETHOS::OverlayTextures::Load();

            /* Initialize systems */
            ETHOS::RewardSystem::GetSingleton()->Initialize();
            ETHOS::OverlaySystem::GetSingleton()->Initialize();

            /* Start Death Monitor */
            auto deathMonitor = ETHOS::DeathMonitor::GetSingleton();
            if (deathMonitor)
                deathMonitor->Register();

            /* Start Theft Monitor */
            auto theftMonitor = ETHOS::TheftMonitor::GetSingleton();
            if (theftMonitor)
                theftMonitor->Register();

            /* Optional SKSE Menu Framework page */
            ETHOS::MenuFramework::Register();
        }
        break;

        case SKSE::MessagingInterface::kPostLoadGame:
        {
            auto theft = ETHOS::TheftMonitor::GetSingleton();
            if (theft)
                theft->Rebuild();
        }
        break;

        case SKSE::MessagingInterface::kNewGame:
        {
            auto theft = ETHOS::TheftMonitor::GetSingleton();
            if (theft)
                theft->Rebuild();

            spdlog::info("[ETHOS] NewGame");

            auto monitor = ETHOS::DeathMonitor::GetSingleton();
            if (monitor)
                monitor->ClearCache();

            StatisticsSystem::Reset();
        }
        break;
    }
}

/* ---------------------------------------------------------
   Plugin Load
--------------------------------------------------------- */

extern "C"
bool SKSEPluginLoad(const SKSE::LoadInterface* skse)
{
    SKSE::Init(skse);

    SetupLog();
    LoadPluginINI();

    spdlog::info("{} loaded", PLUGIN_NAME);

    /* Messaging */

    auto messaging = SKSE::GetMessagingInterface();
    if (!messaging)
    {
        spdlog::critical("[ETHOS] Messaging interface missing");
        return false;
    }

    messaging->RegisterListener(OnSKSEMessage);

    spdlog::info("[ETHOS] SKSE listener registered");

    /* Papyrus */

    auto papyrus = SKSE::GetPapyrusInterface();
    if (papyrus)
    {
        papyrus->Register(RegisterPapyrus);
        spdlog::info("[ETHOS] Papyrus registered");
    }

    /* Serialization */

    auto serialization = SKSE::GetSerializationInterface();
    if (serialization)
    {
        serialization->SetUniqueID(SERIALIZATION_ID);
        serialization->SetSaveCallback(SaveCallback);
        serialization->SetLoadCallback(LoadCallback);
        serialization->SetRevertCallback(RevertCallback);

        spdlog::info("[ETHOS] Serialization registered");
    }

    return true;
}