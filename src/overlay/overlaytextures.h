#pragma once

#include <string>

namespace ETHOS::OverlayTextures
{
    // Reads Data/SKSE/Plugins/ETHOS/Overlays.ini and per-region texture files (call at kDataLoaded).
    void Load();
    // Texture for "Face", "Body", "Hands" or "Feet".
    std::string Get(const std::string& region, bool good);
    // True if the texture is one ETHOS uses (any region or default).
    bool IsOurs(const std::string& tex);
}
