#pragma once
#include <Windows.h>
#include <cstdint>
#include <map>
#include <vector>
#include "memory.h"
#include "offsets.h"
#include "signatures.h"
#include "entities.h"

// Core skin-application logic.
//
// For each weapon we force the "fallback" skin path by setting m_iItemIDLow/High = 0xFFFFFFFF
// (the EconItemView lookup then misses and the game uses m_nFallback* fields), write the desired
// paint kit / seed / wear / stattrak, then call the in-process ApplyEconCustomization(item, 1)
// which consumes those fields and queues a composite material rebuild. This is what actually
// applies skins on modern CS2 (writing the fields alone is not enough).

namespace skinapply {

struct SkinConfig {
    bool    enabled = false;
    uint32_t paintKit = 0;     // skin id
    int32_t  seed = 0;         // pattern seed
    float    wear = 0.0f;      // 0 = FN .. 1 = BS
    bool    stattrak = false;
    int32_t  stCount = 0;      // stattrak kill counter
};

// Set of configs keyed by weapon defindex.
inline std::map<uint32_t, SkinConfig> g_loadout;

// Music kit id (0 = default).
inline uint32_t g_musicKit = 0;

// Apply one weapon's config to its econ view and trigger the rebuild.
inline void ApplyToWeapon(uintptr_t econView) {
    if (!econView) return;

    uint32_t defindex = entities::GetDefindex(econView);
    if (defindex == 0) return;

    auto it = g_loadout.find(defindex);
    if (it == g_loadout.end() || !it->second.enabled) {
        // Not configured: make sure fallback is cleared so the real item shows.
        mem::Write<uint32_t>(econView + Offsets::m_iItemIDHigh, 0);
        return;
    }

    const SkinConfig& cfg = it->second;

    // Force fallback path.
    mem::Write<uint32_t>(econView + Offsets::m_iItemIDLow, 0xFFFFFFFF);
    mem::Write<uint32_t>(econView + Offsets::m_iItemIDHigh, 0xFFFFFFFF);

    // Write skin fields.
    mem::Write<uint32_t>(econView + Offsets::m_nFallbackPaintKit, cfg.paintKit);
    mem::Write<int32_t>(econView + Offsets::m_nFallbackSeed, cfg.seed);
    mem::Write<float>(econView + Offsets::m_flFallbackWear, cfg.wear);

    int32_t st = cfg.stattrak ? (cfg.stCount > 0 ? cfg.stCount : 1) : -1;
    mem::Write<int32_t>(econView + Offsets::m_nFallbackStatTrak, st);
    mem::Write<int32_t>(econView + Offsets::m_iEntityQuality, cfg.stattrak ? 9 : 0);

    // Trigger the modern apply path.
    if (sig::ApplyEconCustomization)
        sig::ApplyEconCustomization(econView, true);
    else if (sig::RegenerateWeaponSkin)
        sig::RegenerateWeaponSkin(econView);
}

// Re-apply all configured weapons. Call on a throttled loop and after round changes.
inline void ApplyAll() {
    if (!sig::ApplyEconCustomization && !sig::RegenerateWeaponSkin)
        return; // cannot apply without the function; stay safe.

    auto weapons = entities::GetWeaponEconViews();
    for (uintptr_t w : weapons)
        ApplyToWeapon(w);

    // Music kit (local controller inventory services).
    if (g_musicKit != 0) {
        uintptr_t ctrl = entities::GetLocalPlayerController();
        if (ctrl) {
            uintptr_t inv = mem::Read<uintptr_t>(ctrl + Offsets::m_pInventoryServices);
            if (inv)
                mem::Write<uint16_t>(inv + Offsets::m_unMusicID, static_cast<uint16_t>(g_musicKit));
        }
    }
}

// True if the required apply function was found.
inline bool CanApply() {
    return sig::ApplyEconCustomization != nullptr || sig::RegenerateWeaponSkin != nullptr;
}

} // namespace skinapply
