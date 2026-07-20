#include <Windows.h>
#include <TlHelp32.h>
#include <cstdio>
#include <string>
#include <thread>

// Console injector for the CS2 skin changer DLL.
// Waits for cs2.exe, then injects skinchanger.dll via CreateRemoteThread(LoadLibraryA).
//
// Usage: Cs2SkinChangerLoader.exe [path\\to\\skinchanger.dll]
// If no path is given it looks for skinchanger.dll next to the loader.

static DWORD FindCs2Pid() {
    DWORD pid = 0;
    while (pid == 0) {
        HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snap != INVALID_HANDLE_VALUE) {
            PROCESSENTRY32 pe{};
            pe.dwSize = sizeof(pe);
            if (Process32First(snap, &pe)) {
                do {
                    if (_stricmp(pe.szExeFile, "cs2.exe") == 0) {
                        pid = pe.th32ProcessID;
                        break;
                    }
                } while (Process32Next(snap, &pe));
            }
            CloseHandle(snap);
        }
        if (pid == 0) {
            printf("[*] Waiting for cs2.exe ...\n");
            Sleep(1500);
        }
    }
    return pid;
}

static std::string DllPath(int argc, char** argv) {
    if (argc > 1) return argv[1];
    char buf[MAX_PATH];
    GetModuleFileNameA(NULL, buf, MAX_PATH);
    char* slash = strrchr(buf, '\\');
    if (slash) *(slash + 1) = 0;
    return std::string(buf) + "skinchanger.dll";
}

int main(int argc, char** argv) {
    printf("=== CS2 Skin Changer Loader ===\n");
    printf("[!] Educational use only. Injecting into CS2 is detectable by VAC.\n");
    printf("[!] Use a non-primary account and do NOT use in official matchmaking.\n\n");

    std::string dll = DllPath(argc, argv);
    printf("[*] DLL: %s\n", dll.c_str());
    if (GetFileAttributesA(dll.c_str()) == INVALID_FILE_ATTRIBUTES) {
        printf("[!] ERROR: DLL not found. Build skinchanger.dll (Release|x64) first.\n");
        system("pause");
        return 1;
    }

    DWORD pid = FindCs2Pid();
    printf("[+] Found cs2.exe (PID %u)\n", pid);

    HANDLE hProc = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid);
    if (!hProc) {
        printf("[!] ERROR: cannot open cs2.exe. Run the loader as Administrator.\n");
        system("pause");
        return 1;
    }

    SIZE_T dllLen = (dll.size() + 1) * sizeof(char);
    LPVOID remote = VirtualAllocEx(hProc, NULL, dllLen, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!remote) {
        printf("[!] ERROR: VirtualAllocEx failed.\n");
        CloseHandle(hProc);
        system("pause");
        return 1;
    }

    if (!WriteProcessMemory(hProc, remote, dll.c_str(), dllLen, NULL)) {
        printf("[!] ERROR: WriteProcessMemory failed.\n");
        VirtualFreeEx(hProc, remote, 0, MEM_RELEASE);
        CloseHandle(hProc);
        system("pause");
        return 1;
    }

    HANDLE hThread = CreateRemoteThread(hProc, NULL, 0,
        (LPTHREAD_START_ROUTINE)LoadLibraryA, remote, 0, NULL);
    if (!hThread) {
        printf("[!] ERROR: CreateRemoteThread (LoadLibrary) failed.\n");
        VirtualFreeEx(hProc, remote, 0, MEM_RELEASE);
        CloseHandle(hProc);
        system("pause");
        return 1;
    }

    WaitForSingleObject(hThread, INFINITE);
    DWORD exit = 0;
    GetExitCodeThread(hThread, &exit);
    CloseHandle(hThread);
    VirtualFreeEx(hProc, remote, 0, MEM_RELEASE);
    CloseHandle(hProc);

    if (exit == 0) {
        printf("[!] WARNING: LoadLibrary returned NULL (DLL may have failed to initialize).\n");
        printf("    Run CS2 to the MAIN MENU before injecting, and use Release|x64.\n");
    } else {
        printf("[+] Injected successfully. Press INSERT in CS2 to open the menu, END to close.\n");
    }

    system("pause");
    return 0;
}
