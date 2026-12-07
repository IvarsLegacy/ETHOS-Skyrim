#pragma once

#include <RE/Skyrim.h>

namespace AlignmentSystem
{

void ProcessKill(RE::Actor* victim);

/* theft event entry point */
void ProcessTheft(RE::TESForm* stolenItem, std::int32_t itemCount = 1);

void AddAlignment(int value);

int GetCurrentAlignment();

}