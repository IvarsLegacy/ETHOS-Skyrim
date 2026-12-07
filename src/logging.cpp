#include "pch.h"
#include "logging.h"

#include <SKSE/SKSE.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/spdlog.h>
#include <Windows.h>

constexpr auto PLUGIN_NAME = "ETHOS";

bool g_dbgGeneral = true;

void SetupLog()
{
    auto logsPath = SKSE::log::log_directory();
    if (!logsPath) {
        SKSE::stl::report_and_fail("Failed to find log directory");
    }

    *logsPath /= "ETHOS.log";

    auto sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(logsPath->string(), true);
    auto logger = std::make_shared<spdlog::logger>(PLUGIN_NAME, sink);

    logger->set_pattern("[%H:%M:%S] [%l] %v");
    logger->set_level(spdlog::level::trace);
    logger->flush_on(spdlog::level::trace);

    spdlog::set_default_logger(logger);

    spdlog::info("=== MoralityFrameworkNG Logger Initialized ===");
}

void LoadPluginINI()
{
    const char* ini = "Data\\SKSE\\Plugins\\MoralityFrameworkNG.ini";

    g_dbgGeneral = GetPrivateProfileIntA("Debug", "General", 1, ini) != 0;

    LogG("INI loaded.");
}

void LogG(const std::string& msg)
{
    if (g_dbgGeneral) {
        spdlog::info(std::string("[GEN] ") + msg);
    }
}