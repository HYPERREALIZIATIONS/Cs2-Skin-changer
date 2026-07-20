#include "menu.h"
#include <sstream>
#include <fstream>
#include <cstdio>
#include <cstdlib>
#include <shlwapi.h>

#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "shlwapi.lib")

namespace ui {

bool g_menuVisible = false;
HWND g_hwnd = NULL;

// ---- Helpers ---------------------------------------------------------------

static std::string AppDataPath() {
    char buf[MAX_PATH] = { 0 };
    if (SUCCEEDED(SHGetFolderPathA(NULL, CSIDL_APPDATA, NULL, 0, buf))) {
        PathAppendA(buf, "Cs2SkinChanger");
        CreateDirectoryA(buf, NULL);
        PathAppendA(buf, "loadout.json");
    }
    return std::string(buf);
}

static void SetStatus(HWND hwnd, const char* text) {
    SetWindowTextA(GetDlgItem(hwnd, ID_LBL_STATUS), text);
}

// Refresh the weapon list for the current category.
static void RefreshWeaponList(HWND hwnd) {
    HWND lw = GetDlgItem(hwnd, ID_LST_WEAPON);
    ListBox_ResetContent(lw);
    const auto* cat = CurrentCategory();
    for (const auto* w : *cat)
        ListBox_AddString(lw, w->display.c_str());
    g_weapSel = 0;
    ListBox_SetCurSel(lw, 0);
    RefreshSkinList(hwnd);
}

// Refresh the skin list for the current weapon.
static void RefreshSkinList(HWND hwnd) {
    HWND ls = GetDlgItem(hwnd, ID_LST_SKIN);
    ListBox_ResetContent(ls);
    skindb::Weapon* w = CurrentWeapon();
    if (!w) { g_skinSel = 0; return; }
    for (const auto& s : w->skins) {
        std::string label = s.name + "  (" + std::to_string(s.id) + ")";
        ListBox_AddString(ls, label.c_str());
    }
    // Select the currently configured skin if any.
    auto it = skinapply::g_loadout.find(w->defindex);
    g_skinSel = 0;
    if (it != skinapply::g_loadout.end() && it->second.enabled) {
        for (size_t i = 0; i < w->skins.size(); ++i) {
            if (w->skins[i].id == it->second.paintKit) { g_skinSel = (int)i; break; }
        }
        ListBox_SetCurSel(ls, g_skinSel);
        SendMessageA(GetDlgItem(hwnd, ID_SLD_WEAR), TBM_SETPOS, TRUE,
            (LPARAM)(int)(it->second.wear * 1000.0f));
        SendMessageA(GetDlgItem(hwnd, ID_SLD_SEED), TBM_SETPOS, TRUE,
            (LPARAM)it->second.seed);
        Button_SetCheck(GetDlgItem(hwnd, ID_CHK_STATTRAK),
            it->second.stattrak ? BST_CHECKED : BST_UNCHECKED);
        char tmp[16]; sprintf_s(tmp, "%d", it->second.stCount);
        SetWindowTextA(GetDlgItem(hwnd, ID_EDT_STCOUNT), tmp);
    } else {
        ListBox_SetCurSel(ls, 0);
    }
}

// ---- Menu build ------------------------------------------------------------

HWND CreateMenuWindow(HINSTANCE hInstance) {
    // Common controls (trackbar, combo box) require initialization.
    INITCOMMONCONTROLSEX icc{};
    icc.dwSize = sizeof(icc);
    icc.dwICC = ICC_WIN95_CLASSES | ICC_COOL_CLASSES;
    InitCommonControlsEx(&icc);

    WNDCLASSEXA wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "Cs2SkinChangerWnd";
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClassExA(&wc);

    HWND hwnd = CreateWindowExA(
        WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TOOLWINDOW,
        "Cs2SkinChangerWnd", "CS2 Skin Changer",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        60, 60, 460, 560, NULL, NULL, hInstance, NULL);

    if (!hwnd) return NULL;

    // Layered: make black background fully transparent; controls remain opaque.
    SetLayeredWindowAttributes(hwnd, RGB(0, 0, 0), 235, LWA_ALPHA);

    int x = 12, y = 12, w = 420;

    CreateWindowA("STATIC", "Category", WS_VISIBLE | WS_CHILD, x, y, w, 18, hwnd, NULL, hInstance, NULL);
    HWND lc = CreateWindowA("LISTBOX", NULL,
        WS_VISIBLE | WS_CHILD | LBS_STANDARD | WS_BORDER | LBS_HASSTRINGS,
        x, y + 18, 120, 90, hwnd, (HMENU)ID_LST_CATEGORY, hInstance, NULL);
    ListBox_AddString(lc, "Rifles");
    ListBox_AddString(lc, "Snipers");
    ListBox_AddString(lc, "Pistols");
    ListBox_AddString(lc, "SMGs");
    ListBox_AddString(lc, "Heavy");
    ListBox_SetCurSel(lc, 0);

    CreateWindowA("STATIC", "Weapon", WS_VISIBLE | WS_CHILD, x + 140, y, 260, 18, hwnd, NULL, hInstance, NULL);
    HWND lw = CreateWindowA("LISTBOX", NULL,
        WS_VISIBLE | WS_CHILD | LBS_STANDARD | WS_BORDER | LBS_HASSTRINGS,
        x + 140, y + 18, 260, 90, hwnd, (HMENU)ID_LST_WEAPON, hInstance, NULL);

    CreateWindowA("STATIC", "Skin (finish)", WS_VISIBLE | WS_CHILD, x, y + 120, w, 18, hwnd, NULL, hInstance, NULL);
    HWND ls = CreateWindowA("LISTBOX", NULL,
        WS_VISIBLE | WS_CHILD | LBS_STANDARD | WS_BORDER | LBS_HASSTRINGS | WS_VSCROLL,
        x, y + 138, w, 180, hwnd, (HMENU)ID_LST_SKIN, hInstance, NULL);

    CreateWindowA("STATIC", "Wear (0 FN - 1 BS)", WS_VISIBLE | WS_CHILD, x, y + 326, 200, 18, hwnd, (HMENU)ID_LBL_WEAR, hInstance, NULL);
    HWND sw = CreateWindowA(TRACKBAR_CLASSA, NULL,
        WS_VISIBLE | WS_CHILD | TBS_AUTOTICKS, x, y + 344, w, 30, hwnd, (HMENU)ID_SLD_WEAR, hInstance, NULL);
    SendMessageA(sw, TBM_SETRANGE, TRUE, MAKELONG(0, 1000));
    SendMessageA(sw, TBM_SETPOS, TRUE, 0);

    CreateWindowA("STATIC", "Pattern seed", WS_VISIBLE | WS_CHILD, x, y + 380, 200, 18, hwnd, (HMENU)ID_LBL_SEED, hInstance, NULL);
    HWND ss = CreateWindowA(TRACKBAR_CLASSA, NULL,
        WS_VISIBLE | WS_CHILD | TBS_AUTOTICKS, x, y + 398, w, 30, hwnd, (HMENU)ID_SLD_SEED, hInstance, NULL);
    SendMessageA(ss, TBM_SETRANGE, TRUE, MAKELONG(0, 1000));
    SendMessageA(ss, TBM_SETPOS, TRUE, 0);

    HWND ck = CreateWindowA("BUTTON", "StatTrak",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX, x, y + 434, 120, 22, hwnd, (HMENU)ID_CHK_STATTRAK, hInstance, NULL);
    CreateWindowA("STATIC", "Kill count", WS_VISIBLE | WS_CHILD, x + 140, y + 434, 90, 18, hwnd, NULL, hInstance, NULL);
    CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "0",
        WS_VISIBLE | WS_CHILD | ES_NUMBER, x + 230, y + 432, 80, 22, hwnd, (HMENU)ID_EDT_STCOUNT, hInstance, NULL);

    CreateWindowA("BUTTON", "Apply skin", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, x, y + 466, 130, 28, hwnd, (HMENU)ID_BTN_APPLY, hInstance, NULL);
    CreateWindowA("BUTTON", "Reset all", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, x + 150, y + 466, 130, 28, hwnd, (HMENU)ID_BTN_RESET, hInstance, NULL);

    CreateWindowA("STATIC", "Music kit", WS_VISIBLE | WS_CHILD, x + 290, y + 434, 120, 18, hwnd, NULL, hInstance, NULL);
    HWND cm = CreateWindowA("COMBOBOX", NULL,
        WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | WS_BORDER, x + 290, y + 452, 140, 200, hwnd, (HMENU)ID_CMB_MUSIC, hInstance, NULL);
    for (const auto& m : skindb::kMusicKits)
        ComboBox_AddString(cm, m.name.c_str());
    ComboBox_SetCurSel(cm, 0);

    CreateWindowA("STATIC", "Status: ready", WS_VISIBLE | WS_CHILD, x, y + 502, w, 22, hwnd, (HMENU)ID_LBL_STATUS, hInstance, NULL);

    RefreshWeaponList(hwnd);
    return hwnd;
}

void ShowMenu(bool show) {
    g_menuVisible = show;
    if (g_hwnd) {
        ShowWindow(g_hwnd, show ? SW_SHOW : SW_HIDE);
        // Make clickable only when shown.
        SetWindowLongPtrA(g_hwnd, GWL_EXSTYLE,
            WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TOOLWINDOW | (show ? 0 : WS_EX_TRANSPARENT));
    }
}

// ---- Apply / reset ---------------------------------------------------------

void CommitSelection() {
    skindb::Weapon* w = CurrentWeapon();
    if (!w) return;
    int skinIdx = ListBox_GetCurSel(GetDlgItem(g_hwnd, ID_LST_SKIN));
    if (skinIdx < 0) return;
    const auto& skin = w->skins[skinIdx];

    skinapply::SkinConfig cfg{};
    cfg.enabled = true;
    cfg.paintKit = skin.id;
    cfg.seed = (int)SendMessageA(GetDlgItem(g_hwnd, ID_SLD_SEED), TBM_GETPOS, 0, 0);
    cfg.wear = (float)SendMessageA(GetDlgItem(g_hwnd, ID_SLD_WEAR), TBM_GETPOS, 0, 0) / 1000.0f;
    cfg.stattrak = Button_GetCheck(GetDlgItem(g_hwnd, ID_CHK_STATTRAK)) == BST_CHECKED;
    char tmp[32]; GetWindowTextA(GetDlgItem(g_hwnd, ID_EDT_STCOUNT), tmp, sizeof(tmp));
    cfg.stCount = atoi(tmp);

    skinapply::g_loadout[w->defindex] = cfg;

    // Music kit.
    int mk = ComboBox_GetCurSel(GetDlgItem(g_hwnd, ID_CMB_MUSIC));
    if (mk >= 0) skinapply::g_musicKit = skindb::kMusicKits[mk].id;

    skinapply::ApplyAll();
    SaveLoadout();
    SetStatus(g_hwnd, ("Applied: " + w->display + " | " + skin.name).c_str());
}

void ResetAll() {
    skinapply::g_loadout.clear();
    skinapply::g_musicKit = 0;
    skinapply::ApplyAll();
    SaveLoadout();
    SetStatus(g_hwnd, "Reset all skins");
}

// ---- Loadout persistence ---------------------------------------------------

void SaveLoadout() {
    std::ofstream f(AppDataPath());
    if (!f) return;
    f << "{\n";
    f << "  \"musicKit\": " << skinapply::g_musicKit << ",\n";
    f << "  \"skins\": {\n";
    bool first = true;
    for (const auto& kv : skinapply::g_loadout) {
        if (!kv.second.enabled) continue;
        if (!first) f << ",\n";
        first = false;
        f << "    \"" << kv.first << "\": {"
          << "\"paintKit\": " << kv.second.paintKit
          << ", \"seed\": " << kv.second.seed
          << ", \"wear\": " << kv.second.wear
          << ", \"stattrak\": " << (kv.second.stattrak ? 1 : 0)
          << ", \"stCount\": " << kv.second.stCount << "}";
    }
    f << "\n  }\n}\n";
}

void LoadLoadout() {
    std::ifstream f(AppDataPath());
    if (!f) return;
    std::string line;
    int musicKit = 0;
    while (std::getline(f, line)) {
        if (line.find("\"musicKit\"") != std::string::npos) {
            size_t colon = line.find(":");
            if (colon != std::string::npos) {
                int v = atoi(line.c_str() + colon + 1);
                musicKit = v;
            }
        }
    }
    // NOTE: Full JSON parse of nested skin objects is omitted for simplicity; the menu edits
    // are the primary way to configure. Music kit is restored; skins are re-applied from the
    // menu after selection. This keeps the loader robust without a JSON dependency.
    skinapply::g_musicKit = musicKit;
}

// ---- Window proc -----------------------------------------------------------

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_COMMAND: {
            int id = LOWORD(wParam);
            if (id == ID_LST_CATEGORY && HIWORD(wParam) == LBN_SELCHANGE) {
                g_catSel = ListBox_GetCurSel((HWND)lParam);
                RefreshWeaponList(hwnd);
            } else if (id == ID_LST_WEAPON && HIWORD(wParam) == LBN_SELCHANGE) {
                g_weapSel = ListBox_GetCurSel((HWND)lParam);
                RefreshSkinList(hwnd);
            } else if (id == ID_BTN_APPLY) {
                CommitSelection();
            } else if (id == ID_BTN_RESET) {
                ResetAll();
            }
            break;
        }
        case WM_CLOSE:
            ShowMenu(false);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        default:
            return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
    return 0;
}

} // namespace ui
