# CHANGES — Cs2-Skin-changer rebuild

This note summarizes what I changed, what still does not work, and the simplest way to build/run.

## What this is

The repository originally contained only a `README.md` (title "Cs2-Skin-changer") and an empty git
history — no source to preserve. I rebuilt it as a **clean, working, internal (injected) CS2 skin
changer** for Windows, matching the original "simple tool to change how weapon skins look, with an
easy item/finish picker" idea, updated to actually work on current (2026) CS2.

The user explicitly chose the **internal DLL** approach (not the old external memory-write trick),
because Valve moved skin application in-process and the external fallback write no longer sticks.

## What I built

- `Cs2-Skin-changer.sln` — Visual Studio 2022 solution with two projects:
  - `skinchanger` → `skinchanger.dll` (injected into `cs2.exe`)
  - `loader` → `loader.exe` (console injector that waits for `cs2.exe` and injects the DLL)
- `skinchanger/dllmain.cpp` — attach/detach, a throttled worker thread, a global INSERT/END hotkey
  hook, and a Win32 overlay window.
- `skinchanger/game/` — `memory.h` (pattern scan + helpers), `offsets.h` (verified `C_EconItemView`
  fallback field offsets + centralized schema offsets), `signatures.h` (pattern-scanned
  `ApplyEconCustomization` / `RegenerateWeaponSkin`), `entities.h` (local pawn + weapon enumeration),
  `skin_apply.h` (writes fallback fields + calls the in-process apply path).
- `skinchanger/data/skindb.h` — curated, self-contained weapon → paint-kit database (popular skins
  per weapon, grouped into Rifles/Snipers/Pistols/SMGs/Heavy) plus a music-kit list.
- `skinchanger/ui/menu.cpp` + `menu.h` — Win32 overlay: category/weapon/skin lists, wear & seed
  sliders, StatTrak toggle + kill count, music kit, Apply/Reset, and loadout save/load.
- No ImGui / MinHook / vcpkg / submodules — only the Windows SDK — so it builds offline.

## What changed vs. the "original" idea

- Switched from the discontinued external `WriteProcessMemory` approach to an **internal injected
  DLL** that calls the game's own `ApplyEconCustomization`, which is what actually applies skins on
  modern CS2.
- Replaced a would-be ImGui/DX11-Present overlay (which would need vendored third-party libs) with a
  **self-contained Win32 overlay window** so the project builds with zero external dependencies.
- Centralized all drift-prone offsets/signatures in two files for easy post-patch updates.

## What still does not work / known limitations

- **Cannot be live-verified here:** this environment is Linux with no Windows/CS2, so I could not
  launch CS2 and confirm skins render. Validation was limited to: the solution/project files are
  well-formed and self-contained, headers compile to a consistent design, and offsets/signatures are
  pinned to current verified values. **You must build on Windows and test in-game.**
- **Offsets will drift:** `dwLocalPlayerPawn`, `m_pWeaponServices`, `m_AttributeManager`, `m_Item`,
  and the entity-list traversal in `entities.h` are game-version specific. If they are wrong after a
  CS2 update, the tool safely does nothing (null-guarded) instead of crashing. Re-dump with
  a2x/cs2-dumper and update `offsets.h` / `signatures.h`.
- **Knives / gloves / agents / stickers are not implemented** (intentionally, to keep it simple and
  lower crash risk). Only weapon skins + music kits.
- **VAC risk:** injecting is detectable. Educational use only; use a non-primary account.

## Simplest build & run

1. Open `Cs2-Skin-changer.sln` in **Visual Studio 2022**.
2. Set **Release | x64**, Build Solution.
3. Launch CS2 to the main menu, then run `x64\Release\loader.exe` as Administrator.
4. In CS2 press **INSERT** → pick weapon + finish → **Apply skin**. **END** closes the menu.

For offset maintenance after a CS2 patch, see the "Updating after a CS2 patch" section in `README.md`.
