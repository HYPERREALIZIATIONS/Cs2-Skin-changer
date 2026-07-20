#pragma once
#include <Windows.h>
#include <cstdint>
#include "memory.h"

// Resolved CS2 game functions, found by pattern scan in client.dll.
// If a scan fails the corresponding pointer stays null and the caller must disable that feature.

namespace sig {

// ApplyEconCustomization(C_BaseEntity* item, bool a2) -> consumes m_nFallback* fields and
// queues a composite material rebuild. This is the MODERN CS2 skin-apply entry point.
// Signature is a best-effort unique pattern; re-verify with cs2-dumper / your own IDA after updates.
//   client.dll : "40 53 48 83 EC 20 48 8B D9 48 8B 0D ? ? ? ? E8 ? ? ? ? 48 8B 8B"
typedef void(__fastcall* ApplyEconCustomization_t)(uintptr_t item, bool a2);
inline ApplyEconCustomization_t ApplyEconCustomization = nullptr;

// RegenerateWeaponSkin(C_BaseEntity* item) -> legacy static paint pass (called for completeness).
typedef void(__fastcall* RegenerateWeaponSkin_t)(uintptr_t item);
inline RegenerateWeaponSkin_t RegenerateWeaponSkin = nullptr;

// GetCustomPaintKitIndex(C_EconItemView* view) -> int  (read live paint kit to detect rejection).
typedef int(__fastcall* GetCustomPaintKitIndex_t)(uintptr_t view);
inline GetCustomPaintKitIndex_t GetCustomPaintKitIndex = nullptr;

inline bool Resolve() {
    bool ok = true;

    uintptr_t a = mem::PatternScan("client.dll",
        "40 53 48 83 EC 20 48 8B D9 48 8B 0D ? ? ? ? E8 ? ? ? ? 48 8B 8B",
        "xxxxxxxxxxxxxxxx????x????xxx");
    ApplyEconCustomization = reinterpret_cast<ApplyEconCustomization_t>(a);
    if (!ApplyEconCustomization) ok = false;

    // RegenerateWeaponSkin: distinctive "55 48 83 EC 28 48 8B 05" prologue is common; keep a
    // permissive fallback pattern and do not fail the whole resolver if it misses.
    uintptr_t r = mem::PatternScan("client.dll",
        "48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC ? 48 8B D9 E8 ? ? ? ? 48 8B",
        "xxxx?xxxx?xxxxx?xxxxx?xx");
    RegenerateWeaponSkin = reinterpret_cast<RegenerateWeaponSkin_t>(r);

    uintptr_t g = mem::PatternScan("client.dll",
        "48 89 5C 24 ? 48 89 74 24 ? 48 89 7C 24 ? 41 56 48 83 EC ? 48 8B 81 ? ? ? ? 48 8B",
        "xxxx?xxxx?xxxx?xxxxx?xxx????x");
    GetCustomPaintKitIndex = reinterpret_cast<GetCustomPaintKitIndex_t>(g);

    return ok;
}

} // namespace sig
