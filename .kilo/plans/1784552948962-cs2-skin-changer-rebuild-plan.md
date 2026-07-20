# Plan: Rebuild "Cs2-Skin-changer" as a working internal skin-changer for CS2 (Windows)

## Context

The repository currently contains only a `README.md` (title "Cs2-Skin-changer") and an empty git
history. There is no original code to preserve, so "what this repo was trying to be" is reconstructed
from the public lineage of CS2 skin changers (wompwomp6 / ValorantTracker / Henrih56 external tools,
and the working internal forks such as pedziito/Skin-Changer and the verified-offset notes in
`scros22/cs2-universal-offsets`).

The user wants a **clean, working, simple** tool that lets someone **pick items and finishes** and
change how weapon skins look in CS2, rebuilt to work on **current (2026) CS2**. The user explicitly
chose the **internal (injected DLL)** approach, because the old *external* `WriteProcessMemory`
fallback-skin trick no longer reliably changes in-game skins on modern CS2 (Valve moved skin
application in-process). Injecting a DLL and calling the in-process `ApplyEconCustomization` path is
what actually applies skins today.

### Key technical facts (verified against current sources)
- Offsets for `C_EconItemView` (confirmed working set, `scros22/cs2-universal-offsets`):
  - `m_iItemDefinitionIndex` 0x1BA, `m_iEntityQuality` 0x1C0
  - `m_iItemIDLow` 0x1C4, `m_iItemIDHigh` 0x1C8
  - `m_nFallbackPaintKit` 0x1D0, `m_nFallbackSeed` 0x1D4
  - `m_flFallbackWear` 0x1D8, `m_nFallbackStatTrak` 0x1DC
- Apply flow (modern CS2): set `m_iItemIDLow/High = 0xFFFFFFFF` (forces EconItemView lookup miss →
  fallback path), write the fallback fields, then call in-process
  `ApplyEconCustomization(weapon, 1)` (signature-scanned in `client.dll`). Calling only
  `RegenerateWeaponSkin` is insufficient now.
- Entity traversal: `dwLocalPlayerPawn` → `m_pWeaponServices` → weapon list; the econ item view lives
  at `weapon + m_AttributeManager + m_Item` (offsets from `a2x/cs2-dumper`, which is kept current).
- Paint kit IDs: a static, curated database is sufficient and keeps the build self-contained/offline.
  Use `kayzenn/csgopaintkitids` (large paint-kit list) plus the verified-features offset set as the
  authoritative references; embed a hand-curated subset (popular skins per weapon) so the menu is
  usable immediately.
- Rendering/UI: hook `IDXGISwapChain::Present` (DX11) and draw an ImGui overlay. Grab the vtable slot
  via a dummy D3D11 device/swapchain. Use MinHook for hooking.

### Scope decisions (keep it close to the original, simple idea)
- IN: weapon skins (per-slot), wear (float), pattern seed, StatTrak toggle/count, music kit, an
  easy weapon→skin picker UI, save/load loadout to disk, reset.
- OUT (explicitly, to keep it simple and avoid the most crash-prone code): knives, gloves, agents,
  stickers. These are noted as not-implemented. This matches the "simplified educational" lineage.
- Build must open and build in **Visual Studio 2022, Release, x64** with no external package fetches
  (vendor ImGui + MinHook source under `vendor/`).

## Deliverables / file layout

```
Cs2-Skin-changer/
├── Cs2-Skin-changer.sln                 # VS2022 solution (two projects below)
├── README.md                            # updated: what it is, build, run, caveats
├── CHANGES.md                           # the "short note" the user asked for
├── vendor/
│   ├── imgui/                           # ImGui source (imgui.h/.cpp + backends dx11+win32)
│   └── minhook/                         # MinHook source (or single-header minhook)
├── loader/                              # Cs2SkinChangerLoader.exe (console injector)
│   ├── loader.vcxproj
│   └── main.cpp                         # find cs2.exe, inject skinchanger.dll via LoadLibrary
└── skinchanger/                         # skinchanger.dll (injected into cs2.exe)
    ├── skinchanger.vcxproj
    ├── dllmain.cpp                      # entry, thread, hooks setup/teardown
    ├── hooks/
    │   ├── dx11_hook.cpp/.h             # Present hook + ImGui DX11 init
    │   └── minhook_helpers.h            # MH init/trampoline helpers
    ├── game/
    │   ├── memory.cpp/.h                # module base, pattern scan, RPM/WPM helpers
    │   ├── offsets.h                    # embedded offsets + signature definitions
    │   ├── signatures.cpp/.h            # pattern scans -> resolved function pointers
    │   ├── entities.cpp/.h              # local pawn, weapon services, weapon enumeration
    │   └── skin_apply.cpp/.h            # fallback fields + ApplyEconCustomization call
    ├── ui/
    │   └── menu.cpp/.h                  # ImGui menu: weapon tabs, skin picker, wear/seed/ST
    └── data/
        └── skindb.h                     # embedded weapon -> paint kit database (curated)
```

## Implementation steps

1. **Scaffold solution & projects.** Create `Cs2-Skin-changer.sln` with two x64 Release projects:
   `loader` (exe) and `skinchanger` (dll). Set C++17, Windows SDK 10/11, treat warnings as needed
   but do not block build. Vendor ImGui (core + `imgui_impl_dx11.cpp/.h` + `imgui_impl_win32.cpp/.h`)
   and MinHook into `vendor/` and add to the dll project's include/sources.

2. **Memory + offsets + signatures (`game/`).**
   - `memory.*`: get `client.dll` base/size via `GetModuleHandle`/`GetModuleInformation` inside the
     injected process; `PatternScan(module, pattern, mask)` over the module image.
   - `offsets.h`: embed the verified `C_EconItemView` offsets above; embed a2x-dumper offsets for
     `dwLocalPlayerPawn`, `m_pWeaponServices`, `m_AttributeManager`, `m_Item` (with a comment that
     these must be re-dumped after CS2 updates via a2x/cs2-dumper).
   - `signatures.*`: pattern-scan `ApplyEconCustomization` (and `RegenerateWeaponSkin` for
     completeness) in `client.dll`; store resolved function pointers. Log success/failure to the
     DLL's console (alloc a console in debug/loader) so a broken signature is visible, not silent.

3. **Entities (`game/entities.*`).** Resolve local player pawn from `dwLocalPlayerPawn`; read
   `m_pWeaponServices`; enumerate the weapon list (handle array / services). For each weapon compute
   the `C_EconItemView` base = `weapon + m_AttributeManager + m_Item`.

4. **Skin apply (`game/skin_apply.*`).** For each configured weapon: write
   `m_iItemIDLow/High = 0xFFFFFFFF`, write `m_nFallbackPaintKit/Seed/Wear/StatTrak`, set
   `m_iEntityQuality` (0 normal, 9 StatTrak when enabled), then call
   `ApplyEconCustomization(weaponBase, 1)`. Re-apply on a throttled loop (~10–20 Hz) and after
   match/round changes (re-detect when `GetCustomPaintKitIndex` mismatches the desired kit, to avoid
   hammering). Guard every read/write with null checks to avoid the `0xC0000005` crashes the original
   lineage warned about.

5. **UI (`ui/menu.*`).** ImGui window toggled with `INSERT`, unload with `END`. Tabs by weapon
   category (Rifles, Pistols, SMGs, Snipers, Heavy). Per weapon: a dropdown of skins (name + paint ID)
   from `skindb.h`, a wear slider (0.0–1.0 with FN/MW/FT/WW/BS marks), a seed slider (0–1000), a
   StatTrak checkbox + kill-count input, and an "Apply"/"Reset" button. Apply writes to an in-memory
   loadout struct consumed by the apply loop. Save/load loadout to
   `%APPDATA%/Cs2SkinChanger/loadout.json`.

6. **Skin database (`data/skindb.h`).** Curated, self-contained: per weapon (by item definition
   index), a vector of `{ paintId, name }` covering popular finishes (Asiimov, Dragon Lore, Howl,
   Vulcan, Case Hardened, Fade, etc.). Sourced from `kayzenn/csgopaintkitids` + verified paint IDs.
   Include a comment that more skins can be added trivially and that IDs are stable per Valve's schema.

7. **Loader (`loader/main.cpp`).** Console app: wait for `cs2.exe`, open it with
   `PROCESS_ALL_ACCESS`, `VirtualAllocEx` + `WriteProcessMemory` the DLL path,
   `CreateRemoteThread(LoadLibraryA)`. Print status. (Keep it minimal; any standard injector also
   works.)

8. **README + CHANGES.** Document build (open `.sln`, Release x64, Build), run (launch CS2 → run
   loader as admin → INSERT menu), the injection/VAC caveat (educational, use a non-primary account,
   do not use in official matchmaking), and what is/ isn't implemented. `CHANGES.md` is the short
   note the user requested (what changed, what still doesn't work, simplest build/run).

## Risks / open issues
- **Offsets drift:** CS2 updates change `dwLocalPlayerPawn`, `m_pWeaponServices`, `m_AttributeManager`,
  `m_Item`, and the `ApplyEconCustomization` signature. Mitigation: pattern-scan the function; for
  schema offsets, provide a `tools/refresh_offsets.md` note pointing to `a2x/cs2-dumper` and keep the
  offsets centralized in `offsets.h` for easy edits. The tool must not crash if a scan fails — it
  should disable skin application and log.
- **VAC:** injecting into CS2 is detectable. The tool is educational; must ship with a clear warning
  and must NOT be presented as "safe." This is why knives/gloves/agents are out of scope (less surface,
  simpler, lower crash risk) — not because they're required.
- **Cannot validate in-session here:** this environment is Linux with no CS2/Windows, so the agent
  cannot actually launch CS2 and confirm skins render. Validation is limited to: the solution opens in
  VS2022, both projects compile in Release x64, and offsets/signatures are pinned to current verified
  values. The plan calls out that live in-game verification must be done by the user on Windows.

## Validation (what the implementing agent can actually do here)
- Confirm `Cs2-Skin-changer.sln` opens and both projects compile `Release | x64` with VS2022 toolset
  (or `MSBuild` if available — note: cross-compile from Linux is NOT possible; this must be built on
  Windows; the agent should at minimum sanity-check file structure, includes, and that vendored libs
  are complete, and document the Windows build steps).
- Static checks: no obvious null-deref in apply path; signature scan failures are handled; console
  logging for diagnostics.
- Manual user validation on Windows (documented in README): build, run CS2, inject, open menu, apply a
  skin, confirm it renders in a local/community match.

## Out of scope (explicit)
- Knives, gloves, agents, stickers, nametags, case opening, web/cloud sync, Linux build.
- Auto-updating offsets from the network (kept manual via centralized `offsets.h` + dumper note).
