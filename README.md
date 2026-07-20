# Cs2-Skin-changer

A clean, simple **CS2 (Counter-Strike 2) skin changer** for Windows. It injects a small DLL
into `cs2.exe` and lets you pick a weapon, a finish (skin / paint kit), wear, pattern seed and
StatTrak from an in-game overlay window, then applies it client-side.

This is a rebuild/continuation of the discontinued "Cs2-Skin-changer" idea: a lightweight tool to
change how weapon skins look, with an easy item/finish picker. It uses the **internal (injected)**
approach because, on current CS2, the old *external* `WriteProcessMemory` fallback-skin trick no
longer reliably changes in-game skins — Valve moved skin application in-process. The tool instead
writes the fallback skin fields and calls the game's own `ApplyEconCustomization` path.

> ⚠️ **Educational use only.** Injecting into CS2 is detectable by VAC (Valve Anti-Cheat). Use a
> **non-primary Steam account**, and do **not** use this in official matchmaking. The authors are
> not responsible for any account penalties.

## Features

- Per-weapon finish picker (Rifles, Snipers, Pistols, SMGs, Heavy) with real paint-kit IDs.
- Wear slider (Factory New → Battle-Scared), pattern seed, StatTrak toggle + kill counter.
- Music kit selection.
- Loadout auto-saved to `%APPDATA%\Cs2SkinChanger\loadout.json`.
- Overlay window toggled with **INSERT**, closed with **END**.
- No third-party UI/hook libraries — only the Windows SDK — so it builds with zero external fetches.

## Not implemented (kept simple on purpose)

- Knives, gloves, agents, stickers, nametags. (These are the most crash-/signature-prone parts and
  are out of scope for this clean rebuild. The architecture leaves room to add them later.)
- Auto-downloading offsets from the network. Offsets live in one file (`skinchanger/game/offsets.h`)
  and are simple to update after a CS2 patch.

## Build (Windows, Visual Studio 2022)

1. Open `Cs2-Skin-changer.sln` in **Visual Studio 2022** (community/Pro/Enterprise all fine).
2. Select configuration **Release** and platform **x64**.
3. Build → Build Solution (`Ctrl+Shift+B`).
   - `skinchanger.dll` is produced in `x64\Release\skinchanger.dll`
   - `loader.exe` is produced in `x64\Release\loader.exe`
4. (Optional) Build the `Debug | x64` config if you want a console for diagnostics.

No vcpkg, NuGet, or git submodules are required — the source is fully self-contained.

## Run

1. Launch **Counter-Strike 2** and get to the **main menu** (so `client.dll` is loaded).
2. Run `x64\Release\loader.exe` **as Administrator**.
   - It waits for `cs2.exe`, then injects `skinchanger.dll` (place the DLL next to the loader, or
     pass its path as an argument).
3. In CS2, press **INSERT** to open the skin-changer window, pick a weapon + finish, set wear/seed/
   StatTrak, and click **Apply skin**.
4. Join a local/community match to see the changes. Press **END** to close the menu (or unload).

## How it works (short version)

- The DLL pattern-scans `client.dll` for `ApplyEconCustomization` (and `RegenerateWeaponSkin`).
- For each weapon it forces the fallback-skin path by setting `m_iItemIDLow/High = 0xFFFFFFFF`,
  writes `m_nFallbackPaintKit` / `m_nFallbackSeed` / `m_flFallbackWear` / `m_nFallbackStatTrak`,
  and calls `ApplyEconCustomization` so the game rebuilds the composite material.
- A throttled worker thread re-applies the loadout to survive round/match resets.

## Updating after a CS2 patch

Offsets drift with game updates. Centralized spots to edit:

- `skinchanger/game/offsets.h` — schema/field offsets (`dwLocalPlayerPawn`, `m_pWeaponServices`,
  `m_AttributeManager`, `m_Item`, music-kit offset). Re-dump with
  [a2x/cs2-dumper](https://github.com/a2x/cs2-dumper) (run it at the CS2 main menu) and paste values.
- `skinchanger/game/signatures.h` — the byte patterns for `ApplyEconCustomization` /
  `RegenerateWeaponSkin`. If a scan fails the tool logs it and disables skin application rather than
  crashing.

The `C_EconItemView` fallback field offsets in `offsets.h` are stable across recent builds.

## Credits / references

- Offset layout verified against the `cs2-universal-offsets` project and a2x/cs2-dumper.
- Paint-kit IDs sourced from `kayzenn/csgopaintkitids` and public CS2 skin databases.
- General approach follows the public lineage of CS2 skin changers (external memory tools and the
  working internal forks).
