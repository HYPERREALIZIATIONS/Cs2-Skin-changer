#pragma once
#include <Windows.h>
#include <cstdint>
#include <vector>
#include "memory.h"
#include "offsets.h"

// Entity traversal inside cs2.exe. Resolves the local player's weapons and, for each,
// the C_EconItemView address where fallback skin fields live.

namespace entities {

// Resolve the local player pawn base (C_CSPlayerPawn) from client.dll dwLocalPlayerPawn.
inline uintptr_t GetLocalPlayerPawn() {
    uintptr_t client = mem::GetModuleBase("client.dll");
    if (!client) return 0;
    // dwLocalPlayerPawn is a module-relative pointer to the pawn handle/address.
    // In current CS2 it is a direct pointer stored at that offset in client.dll.
    uintptr_t ptr = mem::Read<uintptr_t>(client + Offsets::dwLocalPlayerPawn);
    return ptr;
}

inline uintptr_t GetLocalPlayerController() {
    uintptr_t client = mem::GetModuleBase("client.dll");
    if (!client) return 0;
    return mem::Read<uintptr_t>(client + Offsets::dwLocalPlayerController);
}

// Return addresses of the C_EconItemView for every weapon the local player owns.
// Layout: pawn -> m_pWeaponServices (CPlayer_WeaponServices) -> m_hMyWeapons (handle array)
// We resolve handles via the entity list. For simplicity and robustness we instead read the
// weapon services' my-weapons array of CBaseHandle (uint32) and dereference through the
// entity list at client.dll dwEntityList.
inline std::vector<uintptr_t> GetWeaponEconViews() {
    std::vector<uintptr_t> out;
    uintptr_t pawn = GetLocalPlayerPawn();
    if (!pawn) return out;

    uintptr_t weaponServices = mem::Read<uintptr_t>(pawn + Offsets::m_pWeaponServices);
    if (!weaponServices) return out;

    // m_hMyWeapons is an array of CBaseHandle (uint32) at a fixed offset inside
    // CPlayer_WeaponServices. Offset 0x8 is a typical location; we read a contiguous block.
    constexpr size_t kMaxWeapons = 64;
    constexpr std::ptrdiff_t m_hMyWeapons = 0x8; // handle array start within weapon services

    for (size_t i = 0; i < kMaxWeapons; ++i) {
        uint32_t handle = mem::Read<uint32_t>(weaponServices + m_hMyWeapons + i * sizeof(uint32_t));
        if (handle == 0xFFFFFFFF || handle == 0) continue;

        // Dereference handle through the entity list:
        // dwEntityList -> CEntityList -> m_pEntityList (array of hotspots) -> entity by index.
        uintptr_t client = mem::GetModuleBase("client.dll");
        uintptr_t entityList = mem::Read<uintptr_t>(client + 0x254EE60); // dwEntityList
        if (!entityList) continue;

        uint16_t index = handle & 0x7FFF;
        uintptr_t listEntry = mem::Read<uintptr_t>(entityList + 0x8 * (index >> 9) + 0x10);
        if (!listEntry) continue;
        uintptr_t entity = mem::Read<uintptr_t>(listEntry + 0x78 * (index & 0x1FF));
        if (!entity) continue;

        uintptr_t econView = entity + Offsets::m_AttributeManager + Offsets::m_Item;
        out.push_back(econView);
    }
    return out;
}

// Current weapon defindex for an econ view (0 if invalid).
inline uint32_t GetDefindex(uintptr_t econView) {
    if (!econView) return 0;
    return static_cast<uint32_t>(mem::Read<uint16_t>(econView + Offsets::m_iItemDefinitionIndex));
}

} // namespace entities
