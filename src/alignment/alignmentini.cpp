#include "alignment/AlignmentINI.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>

#include "logging.h"

namespace AlignmentINI
{

namespace
{
    std::vector<RaceRule> g_raceRules;
    std::vector<KeywordRule> g_keywordRules;
    std::vector<FactionRule> g_factionRules;

    constexpr const char* ALIGNMENT_DIR =
        "Data/SKSE/Plugins/ETHOS/Alignment/";
}

static std::string Trim(std::string str)
{
    str.erase(
        str.begin(),
        std::find_if(
            str.begin(),
            str.end(),
            [](char c)
            {
                return !std::isspace(static_cast<unsigned char>(c));
            }));

    str.erase(
        std::find_if(
            str.rbegin(),
            str.rend(),
            [](char c)
            {
                return !std::isspace(static_cast<unsigned char>(c));
            }).base(),
        str.end());

    return str;
}

static void ParseRaceRule(const std::string& id, int points)
{
    auto form = RE::TESForm::LookupByEditorID(id);

    if (!form) {
        LogG("AlignmentINI: Race not found: " + id);
        return;
    }

    auto race = form->As<RE::TESRace>();
    if (!race) {
        LogG("AlignmentINI: Form is not a Race: " + id);
        return;
    }

    g_raceRules.push_back({ race, points });
}

static void ParseKeywordRule(const std::string& id, int points)
{
    auto form = RE::TESForm::LookupByEditorID(id);

    if (!form) {
        LogG("AlignmentINI: Keyword not found: " + id);
        return;
    }

    auto keyword = form->As<RE::BGSKeyword>();
    if (!keyword) {
        LogG("AlignmentINI: Form is not a Keyword: " + id);
        return;
    }

    g_keywordRules.push_back({ keyword, points });
}

static void ParseFactionRule(const std::string& id, int points)
{
    auto form = RE::TESForm::LookupByEditorID(id);

    if (!form) {
        LogG("AlignmentINI: Faction not found: " + id);
        return;
    }

    auto faction = form->As<RE::TESFaction>();
    if (!faction) {
        LogG("AlignmentINI: Form is not a Faction: " + id);
        return;
    }

    g_factionRules.push_back({ faction, points });
}

static void ParseLine(const std::string& line, int section)
{
    auto pos = line.find('=');
    if (pos == std::string::npos)
        return;

    std::string id = Trim(line.substr(0, pos));
    std::string val = Trim(line.substr(pos + 1));

    if (id.empty() || val.empty())
        return;

    int points = 0;

    try
    {
        points = std::stoi(val);
    }
    catch (...)
    {
        LogG("AlignmentINI: invalid value: " + val);
        return;
    }

    switch (section)
    {
        case 1:
            ParseRaceRule(id, points);
            break;
        case 2:
            ParseKeywordRule(id, points);
            break;
        case 3:
            ParseFactionRule(id, points);
            break;
        default:
            break;
    }
}

static void ParseFile(const std::filesystem::path& path)
{
    std::ifstream file(path);
    if (!file.is_open())
        return;

    LogG("AlignmentINI loading: " + path.string());

    std::string line;
    int section = 0;

    while (std::getline(file, line))
    {
        line = Trim(line);

        if (line.empty())
            continue;

        if (line[0] == '#' || line[0] == ';')
            continue;

        if (line == "[RaceRules]") {
            section = 1;
            continue;
        }

        if (line == "[KeywordRules]") {
            section = 2;
            continue;
        }

        if (line == "[FactionRules]") {
            section = 3;
            continue;
        }

        ParseLine(line, section);
    }
}

void Load()
{
    g_raceRules.clear();
    g_keywordRules.clear();
    g_factionRules.clear();

    std::error_code ec;

    if (!std::filesystem::exists(ALIGNMENT_DIR, ec) || ec) {
        LogG("AlignmentINI directory missing");
        return;
    }

    std::vector<std::filesystem::path> iniFiles;

    for (const auto& entry :
         std::filesystem::directory_iterator(ALIGNMENT_DIR, ec))
    {
        if (ec) {
            LogG("AlignmentINI directory iteration failed");
            break;
        }

        if (!entry.is_regular_file())
            continue;

        auto path = entry.path();

        auto ext = path.extension().string();
        std::transform(
            ext.begin(),
            ext.end(),
            ext.begin(),
            [](char c)
            {
                return static_cast<char>(
                    std::tolower(static_cast<unsigned char>(c)));
            });

        if (ext == ".ini")
            iniFiles.push_back(path);
    }

    std::sort(iniFiles.begin(), iniFiles.end());

    for (const auto& path : iniFiles)
    {
        ParseFile(path);
    }

    LogG("AlignmentINI loaded");
}

const std::vector<RaceRule>& GetRaceRules()
{
    return g_raceRules;
}

const std::vector<KeywordRule>& GetKeywordRules()
{
    return g_keywordRules;
}

const std::vector<FactionRule>& GetFactionRules()
{
    return g_factionRules;
}

}