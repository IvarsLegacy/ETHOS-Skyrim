# ETHOS - Visual Fable Morality System (Skyrim SE / AE)

Source code of **ETHOS**, a morality mod for Skyrim Special Edition (1.5.97) and Anniversary Edition (1.6.x).
Kills and thefts move a hidden moral value from -500 to +500. A paladin-gold mark or blood-red veins
slowly spread over the player (RaceMenu overlays), saints get a halo, demons grow horns, and at -400 the
player becomes an outcast hunted by the holds. Inspired by the morality system of
*Fable: The Lost Chapters* and *Fable Anniversary*.

Download the ready-to-use mod on Nexus Mods. This repository is for people who want to read,
learn from, patch or build the code.

## Contents

| Folder | What |
| --- | --- |
| `src/` | SKSE plugin (C++23, CommonLibSSE-NG): kill and theft tracking, statistics, rewards, overlay dispatch, per-region overlay textures, SKSE Menu Framework page |
| `papyrus/` | Papyrus sources: `ETHOS_Overlays` (fluid overlays, halo/horns, outcast factions), `ETHOS_MCM` (SkyUI MCM), `ETHOS_OutcastWatch`, `ETHOS_Statistics` (native bindings) |
| `data/` | `ETHOS.esp` (ESL), overlay textures, example INIs (`Overlays.ini`, alignment rules) |

## How it works (short)

- `DeathMonitor` / `TheftMonitor` (C++) change the global `ETHOS_Value`.
- `OverlaySystem` calls `ETHOS_Overlays` in Papyrus, which applies one idempotent state:
  alpha 100-250, colour shift 250-400 (good) / 250-350 (evil), glow 300-480, halo/horns at +-480.
- Every body part (Face, Body, Hands, Feet) can use its own texture: `Overlays.ini` entry ->
  `textures\ethos overlays\<good|evil>_<region>.dds` -> `symbol.dds` / `vains.dds`.
- Outcast at -400 (leave above -350): an own faction made enemy of the hold crime factions, plus
  membership in bandit / Forsworn / necromancer / warlock / vampire factions. Hostility is engine-native.

## Building the SKSE plugin

Requirements: [xmake](https://xmake.io) 3.x, Visual Studio 2022 (MSVC, C++23).

1. Put CommonLibSSE-NG with xmake support into `lib/commonlibsse-ng`, e.g.
   `git clone -b ng https://github.com/alandtse/CommonLibVR.git lib/commonlibsse-ng`
   (ETHOS 1.0.0 was built with an older 2026 snapshot of this library; newer versions may need small changes).
2. Configure one runtime per build (a combined SE+AE build is not possible with this setup):
   - SE 1.5.97: `xmake f -p windows -a x64 -m release --skyrim_se=y --skyrim_ae=n --skyrim_vr=n`
   - AE 1.6.x:  `xmake f -p windows -a x64 -m release --skyrim_se=n --skyrim_ae=y --skyrim_vr=n`
3. `xmake -r` - the DLL is in `build/windows/x64/release/ETHOS.dll`.

## Compiling the Papyrus scripts

Use the Creation Kit Papyrus compiler with the vanilla script sources, SkyUI SDK (`SKI_ConfigBase`),
RaceMenu/NiOverride and powerofthree's Papyrus Extender sources on the import path.

## Requirements of the mod

SKSE64, Address Library for SKSE Plugins, RaceMenu, SkyUI, powerofthree's Papyrus Extender,
Angelic Halos and Demonic Horns by volvaga0 (meshes/textures for halo and horns, used with permission;
not included here). Optional: SKSE Menu Framework.

## Credits

- volvaga0 - halo and horn models (*Angelic Halos and Demonic Horns*), used with permission
- Overlay textures made for ETHOS with AI assistance (OpenAI Codex)
- CommonLibSSE-NG contributors, SKSE team, meh321 (Address Library), expired6978 (RaceMenu),
  powerofthree (Papyrus Extender), SkyUI team, Thiago099 (SKSE Menu Framework - public header in `src/ui/`)

## License

GPL-3.0 (see `LICENSE`). Third-party headers keep their own licenses. volvaga0's assets are not part of
this repository and are not covered by this license.
