#pragma once
#include <string>

extern bool g_dbgGeneral;

void SetupLog();
void LoadPluginINI();

void LogG(const std::string& msg);