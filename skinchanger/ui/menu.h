#pragma once
#include <Windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include "skindb.h"
#include "skin_apply.h"
#include "entities.h"

// Win32 overlay menu for the skin changer.
// A transparent, always-on-top window that lets the user pick a weapon category, weapon,
// skin (paint kit), wear, seed and StatTrak, then apply. Toggled with INSERT, closed with END.
//
// Self-contained: uses only the Windows common controls (no ImGui / third-party UI libs),
// so the project builds with just the Windows SDK.

namespace ui {

// ---- Shared state ----------------------------------------------------------
extern bool g_menuVisible;
extern HWND g_hwnd;

// Control IDs.
enum {
    ID_LST_CATEGORY = 100,
    ID_LST_WEAPON,
    ID_LST_SKIN,
    ID_SLD_WEAR,
    ID_SLD_SEED,
    ID_CHK_STATTRAK,
    ID_EDT_STCOUNT,
    ID_BTN_APPLY,
    ID_BTN_RESET,
    ID_CMB_MUSIC,
    ID_LBL_WEAR,
    ID_LBL_SEED,
    ID_LBL_STATUS,
};

// Currently selected indices per category/weapon/skin.
inline int g_catSel = 0;
inline int g_weapSel = 0;
inline int g_skinSel = 0;

inline const std::vector<skindb::Weapon*>* CurrentCategory() {
    switch (g_catSel) {
        case 0: return &skindb::Rifles();
        case 1: return &skindb::Snipers();
        case 2: return &skindb::Pistols();
        case 3: return &skindb::SMGs();
        case 4: return &skindb::Heavy();
        default: return &skindb::Rifles();
    }
}

inline skindb::Weapon* CurrentWeapon() {
    const auto* cat = CurrentCategory();
    if (g_weapSel < 0 || g_weapSel >= (int)cat->size()) return nullptr;
    return (*cat)[g_weapSel];
}

// ---- Window proc -----------------------------------------------------------
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

// Create the overlay window. Returns the HWND (or NULL on failure).
HWND CreateMenuWindow(HINSTANCE hInstance);

// Show / hide the menu window.
void ShowMenu(bool show);

// Push current UI selections into the loadout and apply.
void CommitSelection();

// Reset all skins (clear loadout) and apply.
void ResetAll();

// Persist / restore the loadout to %APPDATA%/Cs2SkinChanger/loadout.json.
void SaveLoadout();
void LoadLoadout();

} // namespace ui
