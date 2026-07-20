#pragma once
#include <Windows.h>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

// Process / module memory helpers. Runs INSIDE the injected cs2.exe process, so module
// bases are resolved with GetModuleHandle (no cross-process handle needed).

namespace mem {

// Returns base address of a loaded module (e.g. "client.dll"). nullptr if not loaded.
inline uintptr_t GetModuleBase(const char* moduleName) {
    HMODULE hMod = GetModuleHandleA(moduleName);
    return reinterpret_cast<uintptr_t>(hMod);
}

// Returns size of a loaded module in bytes (0 on failure).
inline size_t GetModuleSize(const char* moduleName) {
    HMODULE hMod = GetModuleHandleA(moduleName);
    if (!hMod) return 0;
    MODULEINFO info{};
    if (!GetModuleInformation(GetCurrentProcess(), hMod, &info, sizeof(info)))
        return 0;
    return static_cast<size_t>(info.SizeOfImage);
}

// Scan a module's image for a byte pattern.
// pattern: e.g. "48 89 5C 24 ? 57 48 83 EC 20"
// mask:    e.g. "xxxx?xxxxxxxx"  ('x' = match, '?' = wildcard)
// Returns absolute address of the first match, or 0.
inline uintptr_t PatternScan(const char* moduleName, const char* pattern, const char* mask) {
    uintptr_t base = GetModuleBase(moduleName);
    size_t size = GetModuleSize(moduleName);
    if (!base || !size) return 0;

    std::vector<uint8_t> bytes(pattern ? strlen(pattern) / 2 + 1 : 0);
    std::vector<uint8_t> pmask;
    pmask.reserve(strlen(mask));
    bytes.clear();

    // Parse "AA BB ? CC" into bytes + mask, where '?' -> 0x00 placeholder.
    size_t i = 0, p = 0;
    while (pattern[i]) {
        if (pattern[i] == ' ') { ++i; continue; }
        if (pattern[i] == '?') {
            bytes.push_back(0x00);
            pmask.push_back('?');
            // skip possible second '?'
            if (pattern[i + 1] == '?') ++i;
            ++i;
            continue;
        }
        unsigned int val = 0;
        char tmp[3] = { pattern[i], pattern[i + 1], 0 };
        if (sscanf_s(tmp, "%02X", &val) == 1) {
            bytes.push_back(static_cast<uint8_t>(val));
            pmask.push_back('x');
        }
        i += 2;
    }

    size_t patLen = bytes.size();
    if (patLen == 0) return 0;

    const uint8_t* start = reinterpret_cast<const uint8_t*>(base);
    for (size_t pos = 0; pos + patLen <= size; ++pos) {
        bool match = true;
        for (size_t k = 0; k < patLen; ++k) {
            if (pmask[k] == 'x' && start[pos + k] != bytes[k]) {
                match = false;
                break;
            }
        }
        if (match) return base + pos;
    }
    return 0;
}

// Resolve a RIP-relative address embedded in an instruction.
// At the matched pattern offset, the instruction is typically:
//   48 8B 0D [disp32]   (mov rcx, [rip+disp32])  -> 7-byte instruction, disp at operand offset.
// instructionOffset: offset from the pattern MATCH START to the first byte of the instruction.
// operandOffset:     offset from the instruction start to the 4-byte disp32.
// instructionLen:    total length of the instruction (default 7 for "48 8B 0D .. .. .. ..").
// Returns the resolved absolute pointer.
inline uintptr_t ResolveRipRelative(uintptr_t matchAddr, size_t instructionOffset,
                                    size_t operandOffset, size_t instructionLen = 7) {
    uintptr_t instrAddr = matchAddr + instructionOffset;
    int32_t disp = *reinterpret_cast<int32_t*>(instrAddr + operandOffset);
    // RIP at end of instruction = instrAddr + instructionLen
    return instrAddr + instructionLen + static_cast<uintptr_t>(disp);
}

// Read / write helpers (used inside own process; kept for symmetry with external tools).
template <typename T>
inline T Read(uintptr_t addr) {
    T val{};
    if (addr) memcpy(&val, reinterpret_cast<void*>(addr), sizeof(T));
    return val;
}

template <typename T>
inline void Write(uintptr_t addr, const T& val) {
    if (addr) memcpy(reinterpret_cast<void*>(addr), &val, sizeof(T));
}

} // namespace mem
