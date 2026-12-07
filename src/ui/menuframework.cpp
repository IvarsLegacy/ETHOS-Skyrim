// ETHOS page for SKSE Menu Framework: overview, statistics, settings and debug.
// Optional: does nothing when SKSEMenuFramework.dll is not installed.
#include "pch.h"
#include "ui/menuframework.h"
#include "ui/SKSEMenuFramework.h"

#include "statistics/StatisticsSystem.h"
#include "overlay/overlaytextures.h"

#include <cmath>

namespace ETHOS::MenuFramework
{
    namespace
    {
        using StatId = StatisticsDefinitions::StatId;

        RE::TESGlobal* Glob(const char* id)
        {
            return RE::TESForm::LookupByEditorID<RE::TESGlobal>(id);
        }

        float GetG(const char* id, float def = 0.0f)
        {
            auto* g = Glob(id);
            return g ? g->value : def;
        }

        // Globals are only written on the game thread, followed by ETHOS_Overlays.Apply()
        void SetGlobalAndApply(const char* id, float value)
        {
            std::string name = id;
            SKSE::GetTaskInterface()->AddTask([name, value]() {
                if (auto* g = Glob(name.c_str())) {
                    g->value = value;
                }
                auto* vm = RE::SkyrimVM::GetSingleton();
                if (!vm || !vm->impl) {
                    return;
                }
                RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> callback;
                auto* args = RE::MakeFunctionArguments();
                vm->impl->DispatchStaticCall("ETHOS_Overlays"sv, "Apply"sv, args, callback);
            });
        }

        void SetGlobal(const char* id, float value)
        {
            std::string name = id;
            SKSE::GetTaskInterface()->AddTask([name, value]() {
                if (auto* g = Glob(name.c_str())) {
                    g->value = value;
                }
            });
        }

        const char* StageName(int v)
        {
            int a = std::abs(v);
            if (a < 100) return "Neutral";
            if (v > 0) {
                if (a < 250) return "Awakening - the golden mark appears";
                if (a < 400) return "Virtuous - the mark turns white";
                if (a < 480) return "Radiant - the mark glows";
                return "Saint - crowned with a halo";
            }
            if (a < 250) return "Tainted - dark veins appear";
            if (a < 350) return "Wicked - the veins turn red";
            if (a < 480) return "Corrupted - the veins glow";
            return "Demon - horns have grown";
        }

        bool IsOutcast()
        {
            auto* player = RE::PlayerCharacter::GetSingleton();
            auto* faction = RE::TESForm::LookupByEditorID<RE::TESFaction>("ETHOS_OutcastFaction");
            return player && faction && player->IsInFaction(faction);
        }

        struct StatLine
        {
            StatId id;
            const char* label;
        };

        constexpr StatLine kHumans[] = {
            { StatId::BanditsKilled, "Bandits" }, { StatId::ForswornKilled, "Forsworn" },
            { StatId::VampiresKilled, "Vampires" }, { StatId::WarlocksKilled, "Warlocks" },
            { StatId::NecromancersKilled, "Necromancers" }, { StatId::GuardsKilled, "Guards" },
            { StatId::CiviliansKilled, "Civilians" },
        };
        constexpr StatLine kUndead[] = {
            { StatId::DraugrKilled, "Draugr" }, { StatId::SkeletonsKilled, "Skeletons" },
            { StatId::DragonPriestsKilled, "Dragon priests" },
        };
        constexpr StatLine kCreatures[] = {
            { StatId::FalmerKilled, "Falmer" }, { StatId::ChaurusKilled, "Chaurus" },
            { StatId::SpidersKilled, "Frostbite spiders" }, { StatId::TrollsKilled, "Trolls" },
            { StatId::GiantsKilled, "Giants" }, { StatId::SabreCatsKilled, "Sabre cats" },
            { StatId::IceWraithsKilled, "Ice wraiths" }, { StatId::SpriggansKilled, "Spriggans" },
            { StatId::HagravensKilled, "Hagravens" }, { StatId::DremoraKilled, "Dremora" },
            { StatId::AtronachsKilled, "Atronachs" }, { StatId::DragonsKilled, "Dragons" },
            { StatId::WerewolvesKilled, "Werewolves" },
        };
        constexpr StatLine kAnimals[] = {
            { StatId::AnimalsKilled, "Animals (total)" }, { StatId::ChickensRabbitsKilled, "Chickens and rabbits" },
            { StatId::DogsKilled, "Dogs" }, { StatId::FoxesKilled, "Foxes" }, { StatId::DeerKilled, "Deer" },
            { StatId::GoatsKilled, "Goats" }, { StatId::CowsKilled, "Cows" }, { StatId::HorsesKilled, "Horses" },
        };

        template <std::size_t N>
        void StatTable(const char* id, const StatLine (&lines)[N])
        {
            if (ImGuiMCP::BeginTable(id, 2)) {
                for (const auto& l : lines) {
                    ImGuiMCP::TableNextColumn();
                    ImGuiMCP::TextUnformatted(l.label);
                    ImGuiMCP::TableNextColumn();
                    ImGuiMCP::Text("%d", StatisticsSystem::GetStat(l.id));
                }
                ImGuiMCP::EndTable();
            }
        }

        void __stdcall RenderOverview()
        {
            int v = static_cast<int>(GetG("ETHOS_Value"));
            ImGuiMCP::Text("Moral value: %+d", v);
            float frac = (static_cast<float>(v) + 500.0f) / 1000.0f;
            ImGuiMCP::ProgressBar(frac < 0.f ? 0.f : (frac > 1.f ? 1.f : frac), ImGuiMCP::ImVec2{ 460.0f, 0.0f }, "");
            ImGuiMCP::TextDisabled("-500 evil                                                          good +500");
            ImGuiMCP::Text("Stage: %s", StageName(v));
            if (IsOutcast()) {
                ImGuiMCP::TextColored(ImGuiMCP::ImVec4{ 1.0f, 0.35f, 0.3f, 1.0f }, "Outcast: the holds are hostile, the evil factions accept you.");
                ImGuiMCP::TextDisabled("Climb above -350 to be forgiven.");
            } else if (v <= -300) {
                ImGuiMCP::TextDisabled("At -400 you become an outcast.");
            }
            ImGuiMCP::Separator();
            ImGuiMCP::Text("Total kills: %d", StatisticsSystem::GetStat(StatId::TotalKills));
            ImGuiMCP::Text("Thefts: %d", StatisticsSystem::GetStat(StatId::TheftsCommitted));
        }

        void __stdcall RenderStatistics()
        {
            if (GetG("ETHOS_StatisticsEnabled", 1.0f) == 0.0f) {
                ImGuiMCP::TextDisabled("Statistics are switched off in the settings.");
            }
            ImGuiMCP::Text("Total kills: %d", StatisticsSystem::GetStat(StatId::TotalKills));
            ImGuiMCP::Text("Thefts: %d", StatisticsSystem::GetStat(StatId::TheftsCommitted));
            if (ImGuiMCP::CollapsingHeader("People", ImGuiMCP::ImGuiTreeNodeFlags_DefaultOpen)) StatTable("ethos_h", kHumans);
            if (ImGuiMCP::CollapsingHeader("Undead", ImGuiMCP::ImGuiTreeNodeFlags_DefaultOpen)) StatTable("ethos_u", kUndead);
            if (ImGuiMCP::CollapsingHeader("Creatures")) StatTable("ethos_c", kCreatures);
            if (ImGuiMCP::CollapsingHeader("Animals")) StatTable("ethos_a", kAnimals);
        }

        void __stdcall RenderSettings()
        {
            bool overlays = GetG("ETHOS_OverlayEnabled", 1.0f) != 0.0f;
            if (ImGuiMCP::Checkbox("Show overlays, halo and horns", &overlays)) {
                SetGlobalAndApply("ETHOS_OverlayEnabled", overlays ? 1.0f : 0.0f);
            }
            bool face = GetG("ETHOS_FaceOverlay", 1.0f) != 0.0f;
            if (ImGuiMCP::Checkbox("Overlay on the face", &face)) {
                SetGlobalAndApply("ETHOS_FaceOverlay", face ? 1.0f : 0.0f);
            }
            ImGuiMCP::SameLine();
            ImGuiMCP::TextDisabled("(off = body, hands and feet only)");
            bool rewards = GetG("ETHOS_RewardEnabled", 1.0f) != 0.0f;
            if (ImGuiMCP::Checkbox("Gold rewards for kills", &rewards)) {
                SetGlobal("ETHOS_RewardEnabled", rewards ? 1.0f : 0.0f);
            }
            bool stats = GetG("ETHOS_StatisticsEnabled", 1.0f) != 0.0f;
            if (ImGuiMCP::Checkbox("Record statistics", &stats)) {
                SetGlobal("ETHOS_StatisticsEnabled", stats ? 1.0f : 0.0f);
            }

            ImGuiMCP::SeparatorText("Colours");
            int v = static_cast<int>(GetG("ETHOS_Value"));
            static const char* good[] = { "White", "Gold", "Blue", "Green" };
            static const char* evil[] = { "Red", "Purple", "Black", "Orange" };
            if (v >= 300) {
                int gi = static_cast<int>(GetG("ETHOS_GoodColor", 1.0f)) - 1;
                if (gi < 0 || gi > 3) gi = 0;
                ImGuiMCP::SetNextItemWidth(220.0f);
                if (ImGuiMCP::Combo("Final colour of the good", &gi, good, 4)) {
                    SetGlobalAndApply("ETHOS_GoodColor", static_cast<float>(gi + 1));
                }
            } else if (v <= -300) {
                int ei = static_cast<int>(GetG("ETHOS_EvilColor", 5.0f)) - 5;
                if (ei < 0 || ei > 3) ei = 0;
                ImGuiMCP::SetNextItemWidth(220.0f);
                if (ImGuiMCP::Combo("Final colour of the evil", &ei, evil, 4)) {
                    SetGlobalAndApply("ETHOS_EvilColor", static_cast<float>(ei + 5));
                }
            } else {
                ImGuiMCP::TextDisabled("Reach +300 or -300 to choose your colour.");
            }

            ImGuiMCP::SeparatorText("Overlay textures");
            ImGuiMCP::TextDisabled("Set your own per body part in Data/SKSE/Plugins/ETHOS/Overlays.ini (restart needed).");
            if (ImGuiMCP::BeginTable("ethos_tex", 3)) {
                ImGuiMCP::TableNextColumn(); ImGuiMCP::TextUnformatted("");
                ImGuiMCP::TableNextColumn(); ImGuiMCP::TextUnformatted("Good");
                ImGuiMCP::TableNextColumn(); ImGuiMCP::TextUnformatted("Evil");
                for (const char* r : { "Face", "Body", "Hands", "Feet" }) {
                    ImGuiMCP::TableNextColumn(); ImGuiMCP::TextUnformatted(r);
                    ImGuiMCP::TableNextColumn(); ImGuiMCP::TextUnformatted(ETHOS::OverlayTextures::Get(r, true).c_str());
                    ImGuiMCP::TableNextColumn(); ImGuiMCP::TextUnformatted(ETHOS::OverlayTextures::Get(r, false).c_str());
                }
                ImGuiMCP::EndTable();
            }

            ImGuiMCP::SeparatorText("Statistics");
            static bool confirm = false;
            if (!confirm) {
                if (ImGuiMCP::Button("Reset statistics")) confirm = true;
            } else {
                ImGuiMCP::Text("Really reset all statistics?");
                if (ImGuiMCP::Button("Yes, reset")) {
                    SKSE::GetTaskInterface()->AddTask([]() { StatisticsSystem::Reset(); });
                    confirm = false;
                }
                ImGuiMCP::SameLine();
                if (ImGuiMCP::Button("Cancel")) confirm = false;
            }
        }

        void __stdcall RenderDebug()
        {
            ImGuiMCP::TextWrapped("Set the moral value directly, for example to preview a stage or to reset everything to 0 before uninstalling.");
            static int target = 0;
            static bool init = false;
            if (!init) {
                target = static_cast<int>(GetG("ETHOS_Value"));
                init = true;
            }
            ImGuiMCP::SetNextItemWidth(460.0f);
            ImGuiMCP::SliderInt("Value", &target, -500, 500);
            if (ImGuiMCP::Button("Apply value")) {
                SetGlobalAndApply("ETHOS_Value", static_cast<float>(target));
            }
            ImGuiMCP::SameLine();
            if (ImGuiMCP::Button("Reset to 0")) {
                target = 0;
                SetGlobalAndApply("ETHOS_Value", 0.0f);
            }
            ImGuiMCP::SameLine();
            if (ImGuiMCP::Button("Reapply overlays")) {
                SetGlobalAndApply("ETHOS_Value", GetG("ETHOS_Value"));
            }
            ImGuiMCP::Separator();
            static const int steps[] = { -495, -460, -400, -320, -200, -120, 120, 200, 320, 400, 460, 495 };
            ImGuiMCP::TextUnformatted("Quick preview:");
            for (int i = 0; i < 12; ++i) {
                char label[16];
                std::snprintf(label, sizeof(label), "%+d", steps[i]);
                if (i % 6) ImGuiMCP::SameLine();
                if (ImGuiMCP::Button(label)) {
                    target = steps[i];
                    SetGlobalAndApply("ETHOS_Value", static_cast<float>(target));
                }
            }
        }
    }

    void Register()
    {
        if (!SKSEMenuFramework::IsInstalled() || !GetMenuFrameworkFunction<FARPROC>("AddSectionItem")) {
            logger::info("[ETHOS] SKSE Menu Framework not installed, skipping menu page");
            return;
        }
        SKSEMenuFramework::SetSection("ETHOS");
        SKSEMenuFramework::AddSectionItem("Overview", RenderOverview);
        SKSEMenuFramework::AddSectionItem("Statistics", RenderStatistics);
        SKSEMenuFramework::AddSectionItem("Settings", RenderSettings);
        SKSEMenuFramework::AddSectionItem("Debug", RenderDebug);
        logger::info("[ETHOS] SKSE Menu Framework page registered");
    }
}
