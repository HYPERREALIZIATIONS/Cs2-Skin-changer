#pragma once
#include <cstddef>
#include <cstdint>
// CS2 memory offsets and field layout.
//
// IMPORTANT (read after every CS2 update):
//  - The C_EconItemView fallback field offsets below are stable across recent CS2 builds
//    (verified against the cs2-universal-offsets project, 2026).
//  - dwLocalPlayerPawn, m_pWeaponServices, m_AttributeManager and m_Item are GAME/schema
//    offsets that DO change with CS2 updates. Re-dump them with https://github.com/a2x/cs2-dumper
//    (run it while CS2 is at the main menu) and paste the new values here. If a value is wrong
//    the tool disables skin application and logs a note instead of crashing.
//
// All values are byte offsets unless noted.

namespace Offsets {

// --- Module-relative offsets (client.dll) -------------------------------------
// These come from a2x/cs2-dumper output. Update after CS2 patches.
constexpr std::ptrdiff_t dwLocalPlayerPawn = 0x23A4238; // client.dll
constexpr std::ptrdiff_t dwLocalPlayerController = 0x237EBA0;

// --- Schema field offsets (C_BasePlayerWeapon / C_EconItemView) --------------
// m_pWeaponServices lives on C_CSPlayerPawn.
constexpr std::ptrdiff_t m_pWeaponServices = 0x1608; // C_CSPlayerPawn -> weapon services
constexpr std::ptrdiff_t m_pInventoryServices = 0x1648;

// C_BasePlayerWeapon -> C_AttributeContainer (m_AttributeManager) -> C_EconItemView (m_Item)
constexpr std::ptrdiff_t m_AttributeManager = 0x1148; // C_BasePlayerWeapon -> C_AttributeContainer
constexpr std::ptrdiff_t m_Item = 0x50;               // C_AttributeContainer -> C_EconItemView

// C_EconItemView fallback skin fields (verified, stable).
constexpr std::ptrdiff_t m_iItemDefinitionIndex = 0x1BA; // uint16  weapon def
constexpr std::ptrdiff_t m_iEntityQuality = 0x1C0;       // int32   quality (0 normal, 9 stattrak, 3 star)
constexpr std::ptrdiff_t m_iItemIDLow = 0x1C4;           // uint32  set 0xFFFFFFFF to force fallback
constexpr std::ptrdiff_t m_iItemIDHigh = 0x1C8;          // uint32  set 0xFFFFFFFF to force fallback
constexpr std::ptrdiff_t m_nFallbackPaintKit = 0x1D0;    // uint32  the skin (paint kit id)
constexpr std::ptrdiff_t m_nFallbackSeed = 0x1D4;        // int32   pattern seed
constexpr std::ptrdiff_t m_flFallbackWear = 0x1D8;       // float   wear 0..1
constexpr std::ptrdiff_t m_nFallbackStatTrak = 0x1DC;    // int32   stattrak count (-1 disabled)

// Music kit (CInventoryServices) - applied to the local controller.
constexpr std::ptrdiff_t m_unMusicID = 0x1870;

} // namespace Offsets
