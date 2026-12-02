# Personal fork notes

This is a personal fork of [ksnip/ksnip](https://github.com/ksnip/ksnip), used as a free PicPick replacement on Windows.
All credit for ksnip goes to its original authors; this fork only changes a few defaults and adds a Windows build script.

## Changes from upstream

| Change | Where |
|---|---|
| Selection capture is **Ctrl+Alt+S** | `src/backend/config/Config.cpp` |
| Full screen **Ctrl+PrintScreen**, active window **Alt+PrintScreen**, last region **Shift+PrintScreen** | `src/backend/config/Config.cpp` |
| Editor window opens centered and at most 70% of the screen (adjustable: Options → Settings → Application → **Maximum window size**) | `src/gui/MainWindow.cpp` |
| Starts hidden in the tray | `src/backend/config/Config.cpp` |
| Portable: settings saved to `ksnip\ksnip.ini` next to `ksnip.exe` instead of the registry | `src/main.cpp` |
| Yellow highlight box is the default tool | `kimageannotator` branch |
| New **Rounded Rectangle** tool, shortcut **Q** (next to Rectangle in the toolbar) | `kimageannotator` branch |
| Editor shortcuts: **H** highlight box, **N** number, **A** arrow (Text Arrow moved to J) | `kimageannotator` branch |

The editor changes are made to [ksnip/kImageAnnotator](https://github.com/ksnip/kImageAnnotator) (original history kept) and stored in this same repository on the **`kimageannotator`** branch. That branch is linked here as the `libraries/kImageAnnotator` submodule (relative URL `../ksnip-personal.git`), so everything builds from this one repo. `libraries/kColorPicker` is unchanged upstream.

## Download

Every push to `main` builds the portable app on GitHub and publishes it as the **Portable build (latest main)** release:
**Releases → `ksnip-portable-windows.zip`**. Unzip it anywhere and run `ksnip.exe`.

## Portable version

Fully portable: nothing is installed and nothing is written to the Windows registry.

- **The whole program is the `app` folder** (about 34 MB) that `build-windows.cmd` produces. Copy it to a USB drive, OneDrive or another PC and run `ksnip.exe`.
- **Settings travel with it** in `app\ksnip\ksnip.ini`. The file appears the first time a setting is saved.
- **No prerequisites on the other PC.** The Qt and Visual C++ runtime DLLs are inside the folder.
- **Start with Windows** (optional): Win+R, `shell:startup`, and put a shortcut to `ksnip.exe` there.
- **Imgur upload** would also need the OpenSSL DLLs, which aren't included. Capture, edit, save and copy work without them.

## Build (Windows)

One-time setup: Visual Studio 2022 Build Tools (C++ workload), Python, then:

```powershell
python -m pip install --user aqtinstall cmake ninja
python -m aqt install-qt windows desktop 5.15.2 win64_msvc2019_64 --outputdir C:\Qt
```

Clone with submodules and build:

```powershell
git clone --recurse-submodules <this repo URL>
cd ksnip
.\build-windows.cmd
```

The portable app ends up in `app\`.

## Updating from upstream

```powershell
git fetch upstream
git rebase upstream/master
```

Do the same inside `libraries\kImageAnnotator` (local branch `personal`, pushed here as `kimageannotator`), push it with `git push origin personal:kimageannotator`, then commit the new submodule pointer here.
