// Per-region overlay textures (face, body, hands, feet; good and evil).
// Order: Overlays.ini entry -> textures\ethos overlays\<good|evil>_<region>.dds -> symbol.dds / vains.dds
#include "pch.h"
#include "overlay/overlaytextures.h"

#include <windows.h>
#include <algorithm>
#include <array>
#include <filesystem>

namespace ETHOS::OverlayTextures
{
    namespace
    {
        constexpr std::array<const char*, 4> kRegions{ "Face", "Body", "Hands", "Feet" };
        constexpr const char* kDefaultGood = "textures\\ethos overlays\\symbol.dds";
        constexpr const char* kDefaultEvil = "textures\\ethos overlays\\vains.dds";

        std::array<std::string, 4> g_good;
        std::array<std::string, 4> g_evil;
        bool g_loaded = false;

        std::string Lower(std::string s)
        {
            std::ranges::transform(s, s.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            return s;
        }

        std::string Normalize(std::string p)
        {
            std::ranges::replace(p, '/', '\\');
            while (!p.empty() && (p.front() == ' ' || p.front() == '\\')) p.erase(p.begin());
            while (!p.empty() && (p.back() == ' ' || p.back() == '\r')) p.pop_back();
            if (Lower(p).rfind("data\\", 0) == 0) p.erase(0, 5);
            return p;
        }

        bool Exists(const std::string& relToData)
        {
            RE::BSResourceNiBinaryStream stream(relToData);
            return stream.good();
        }

        // returns the path as NiOverride should get it, or "" if the file is missing
        std::string Resolve(const std::string& entry)
        {
            if (entry.empty()) return {};
            std::string p = Normalize(entry);
            if (Lower(p).rfind("textures\\", 0) == 0) {
                return Exists(p) ? p : std::string{};
            }
            if (Exists("textures\\" + p)) return "textures\\" + p;
            return {};
        }

        int RegionIndex(const std::string& region)
        {
            auto r = Lower(region);
            for (int i = 0; i < 4; ++i)
                if (r == Lower(kRegions[i])) return i;
            return -1;
        }
    }

    void Load()
    {
        const auto ini = std::filesystem::current_path() / "Data" / "SKSE" / "Plugins" / "ETHOS" / "Overlays.ini";
        const std::string iniPath = ini.string();
        for (int side = 0; side < 2; ++side) {
            const bool good = side == 0;
            auto& out = good ? g_good : g_evil;
            const char* section = good ? "Good" : "Evil";
            for (int i = 0; i < 4; ++i) {
                char buf[512]{};
                GetPrivateProfileStringA(section, kRegions[i], "", buf, sizeof(buf), iniPath.c_str());
                std::string chosen = Resolve(buf);
                if (buf[0] && chosen.empty()) {
                    logger::warn("[ETHOS] Overlays.ini [{}] {} = '{}' not found, using default", section, kRegions[i], buf);
                }
                if (chosen.empty()) {
                    std::string auto_ = std::string("textures\\ethos overlays\\") + (good ? "good_" : "evil_") + Lower(kRegions[i]) + ".dds";
                    if (Exists(auto_)) chosen = auto_;
                }
                if (chosen.empty()) chosen = good ? kDefaultGood : kDefaultEvil;
                out[i] = chosen;
                logger::info("[ETHOS] overlay {} {}: {}", section, kRegions[i], chosen);
            }
        }
        g_loaded = true;
    }

    std::string Get(const std::string& region, bool good)
    {
        int i = RegionIndex(region);
        if (!g_loaded || i < 0) return good ? kDefaultGood : kDefaultEvil;
        return good ? g_good[i] : g_evil[i];
    }

    bool IsOurs(const std::string& tex)
    {
        if (tex.empty()) return false;
        auto t = Lower(Normalize(tex));
        if (t == Lower(kDefaultGood) || t == Lower(kDefaultEvil)) return true;
        for (int i = 0; i < 4; ++i)
            if (t == Lower(g_good[i]) || t == Lower(g_evil[i])) return true;
        return false;
    }
}
