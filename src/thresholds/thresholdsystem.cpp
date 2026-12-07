#include "thresholds/ThresholdSystem.h"

#include "logging.h"

#include <RE/Skyrim.h>

namespace ETHOS::ThresholdSystem
{

RE::TESGlobal* g_overlayEnabled = nullptr;


//------------------------------------------------
// Initialize
//------------------------------------------------

void Initialize()
{
    g_overlayEnabled =
        RE::TESForm::LookupByEditorID<RE::TESGlobal>("ETHOS_OverlayEnabled");

    if (!g_overlayEnabled) {
        LogG("OverlayEnabled global NOT found");
    } else {
        LogG("OverlayEnabled global loaded");
    }
}


//------------------------------------------------
// Evaluate
//------------------------------------------------

void Evaluate(int oldValue, int newValue)
{
    if (oldValue == newValue)
        return;

    LogG("ThresholdSystem evaluate: " +
         std::to_string(oldValue) +
         " -> " +
         std::to_string(newValue));

    //------------------------------------------------
    // HIER KOMMT SPÄTER OPTIONAL:
    // echte Threshold Events rein
    //------------------------------------------------
}

}