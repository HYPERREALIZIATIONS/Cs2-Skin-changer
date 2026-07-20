#include <Windows.h>
#include <thread>
#include <atomic>
#include <cstdio>
#include "memory.h"
#include "signatures.h"
#include "skin_apply.h"
#include "menu.h"

// CS2 Skin Changer - injected DLL.
//
// On attach:
//   1. Resolves the in-process ApplyEconCustomization (and friends) by pattern scan.
//   2. Spawns a worker thread that re-applies the configured loadout on a throttled loop.
//   3. Creates a Win32 overlay window (toggled with INSERT, closed with END).
//
// This is an EDUCATIONAL tool. Injecting into CS2 is detectable by VAC. Use on a
// non-primary account and not in official matchmaking.

namespace {

std::atomic<bool> g_running{ true };
std::thread g_worker;
HHOOK g_kbHook = NULL;

// Low-level keyboard hook to capture INSERT / END globally while the menu is open.
LRESULT CALLBACK LowLevelKb(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && wParam == WM_KEYDOWN) {
        KBDLLHOOKSTRUCT* p = (KBDLLHOOKSTRUCT*)lParam;
        if (p->vkCode == VK_INSERT) {
            ui::ShowMenu(!ui::g_menuVisible);
            return 1;
        }
        if (p->vkCode == VK_END) {
            g_running = false;
            if (ui::g_hwnd) PostMessageA(ui::g_hwnd, WM_CLOSE, 0, 0);
            return 1;
        }
    }
    return CallNextHookEx(g_kbHook, nCode, wParam, lParam);
}

void WorkerLoop() {
    // Let the game settle before first apply.
    Sleep(1500);

    if (!sig::Resolve()) {
        // Best effort: try once more after a short delay (module may still be loading).
        Sleep(2000);
        sig::Resolve();
    }

    ui::LoadLoadout();

    while (g_running) {
        if (ui::g_menuVisible && skinapply::CanApply()) {
            skinapply::ApplyAll();
        }
        Sleep(150); // ~6.6 Hz re-apply; enough to survive round resets.
    }
}

DWORD WINAPI MsgThread(LPVOID) {
    g_hwnd = ui::CreateMenuWindow(GetModuleHandleA(NULL));
    if (!g_hwnd) return 1;
    ui::ShowMenu(false); // hidden until INSERT

    MSG msg{};
    while (g_running && GetMessageA(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}

} // namespace

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID) {
    if (ul_reason_for_call == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hModule);

        // Allow a console for diagnostics when run under a debugger.
        if (IsDebuggerPresent()) {
            AllocConsole();
            freopen("CONOUT$", "w", stdout);
        }

        g_kbHook = SetWindowsHookExA(WH_KEYBOARD_LL, LowLevelKb, hModule, 0);
        std::thread(MsgThread).detach();
        g_worker = std::thread(WorkerLoop);
    } else if (ul_reason_for_call == DLL_PROCESS_DETACH) {
        g_running = false;
        if (g_kbHook) UnhookWindowsHookEx(g_kbHook);
        if (g_worker.joinable()) g_worker.join();
        if (IsDebuggerPresent()) FreeConsole();
    }
    return TRUE;
}
