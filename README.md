<p align="center">
  <img src="assets/agesgt-offline-logo.png" alt="AgesGT Offline" width="720">
</p>

<p align="center">
  <b>A recompilation of <i>Sega GT Online</i> for the original Xbox, running natively on Windows.</b><br>
  You bring your own copy of the game.
</p>

<p align="center">
  <a href="https://github.com/AsukaNeo/agesgt-offline/releases/latest"><img alt="Latest release" src="https://img.shields.io/github/v/release/AsukaNeo/agesgt-offline?label=download&color=e8340c"></a>
  <img alt="Version: 1.0" src="https://img.shields.io/badge/version-1.0-brightgreen">
  <img alt="Platform: Windows" src="https://img.shields.io/badge/platform-Windows-blue">
  <img alt="Original: Xbox" src="https://img.shields.io/badge/original-Xbox-107C10">
  <a href="LICENSE"><img alt="License: MIT" src="https://img.shields.io/badge/license-MIT-lightgrey"></a>
</p>

<p align="center">
  <a href="https://decompbuddy.com/games/sega-gt-online-agesgt-offline-xbox"><img alt="Listed on Decomp Buddy" src="https://decompbuddy.com/badge.svg"></a>
  <a href="https://decompbuddy.com/games/sega-gt-online-agesgt-offline-xbox?install"><img alt="Install With Decomp Buddy" src="https://decompbuddy.com/install-button.svg"></a>
</p>

<p align="center">
  <a href="https://github.com/AsukaNeo/agesgt-offline/releases/latest"><b>Download</b></a>
  &nbsp;·&nbsp; <a href="#getting-started">Getting started</a>
  &nbsp;·&nbsp; <a href="#settings">Settings</a>
  &nbsp;·&nbsp; <a href="#if-something-goes-wrong">Troubleshooting</a>
  &nbsp;·&nbsp; <a href="https://github.com/AsukaNeo/agesgt-offline/issues">Report a bug</a>
  &nbsp;·&nbsp; <a href="#more-ports">More ports</a>
  &nbsp;·&nbsp; <a href="https://ko-fi.com/asukaneo">Support on Ko-fi</a>
</p>

> [!NOTE]
> **Version 1.0.** Races and the career play at a steady 60 fps. Car shadows don't
> draw properly yet and widescreen is off for now. If you hit something, please
> [open an issue](https://github.com/AsukaNeo/agesgt-offline/issues).

## About

*Sega GT Online* (2004) was the last of Sega's Gran Turismo rivals, a career of
licensed cars and tuning on the original Xbox. Its online side went with Xbox
Live in 2010, which is where the name comes from: **AgesGT Offline** ("Ages" is
Sega backwards) keeps everything that still works without it. It turns the
game's own Xbox code into C and compiles it for a modern PC, so it runs
natively, no emulator, with higher resolutions and frame rates on top. Nothing
from the game is included here.

## What you get

| | Xbox | AgesGT Offline |
|---|---|---|
| Resolution | 640x480 | Up to 5120x3840 |
| Frame rate | 60 | 60, 120 or your display's refresh rate, plus optional frame generation |
| Image options | None | Anisotropic filtering, sharpening, SMAA or FXAA, AMD FSR 1 upscaling, HUD upscaling |
| Display | Your TV | Windowed or fullscreen |
| Controls | Xbox pad | Any Xbox-style controller with rumble, or the keyboard |
| Saves | The console's hard drive | A `saves` folder next to the exe |

## Status

- ✅ Quick Battle races and the career, menus, audio, controller with rumble, keyboard
- ✅ GPU renderer (Direct3D 11, or Vulkan from the settings) with the cars' lighting and reflections, up to 8x the Xbox's resolution
- ✅ A steady 60 fps in races, and higher frame rates if you want them
- ✅ A title screen and a settings menu (also over the game on F10) shared by every AsukaNeo port, with prompts for Xbox and PlayStation pads or the keyboard
- 🚧 Car shadows: only a faint footprint under your car, none under the others
- 🚧 Widescreen: the game refuses to start with the widescreen video setting, so it's hidden for now
- ⛔ No online play: Xbox Live is gone

It has only been tested on an NVIDIA GeForce RTX 5080. Reports from other
graphics cards are very welcome.

## Getting started

**What you need:**

- *Sega GT Online* for the original Xbox, the **North American release**, as a
  disc image (`.iso`) or its files (`default.xbe` and the rest of the disc)
- 64-bit Windows 10 or 11 and a graphics card that does Direct3D 11 (or Vulkan 1.3)
- About 4 GB of free disk space if you start from a disc image, which is
  unpacked next to the exe

Only this release works, because AgesGT Offline is built from its exact
program. You can check your copy before downloading:

| | |
|---|---|
| Region | North America |
| Title ID | 53450021 |
| `default.xbe` SHA-1 | `4e074f964a653c17e105ba578d40b06b0af53f92` |

**Then:**

1. Grab the latest `AgesGTOffline-…-windows-x64.zip` from
   [Releases](https://github.com/AsukaNeo/agesgt-offline/releases/latest) and
   unzip it wherever you like (not Program Files).
2. Run `agesgt_offline.exe` and point it at your disc image or `default.xbe`,
   or drop either onto the exe. It checks that it's the right release first. A
   disc image is unpacked into a `game` folder next to the exe; a folder of
   game files is used where it is.
3. You'll land on the title card: Play, Settings or Exit.

<p align="center">
  <img src="docs/images/title-card.png" alt="The title card: Play, Settings, Exit to Windows" width="520">
</p>

To update, unzip the new version over the old one. Your saves and settings stay
put.

## Controls

Any Xbox-style controller works and plays as player 1, and so do the
DualShock 4 and DualSense. In a race, **Black**
changes the camera. On the keyboard: **Enter** = Start, **Backspace** = Back,
**Z X C V** = A B X Y, **Q E** = White and Black, **1 3** = the triggers,
**WASD** = left stick, **IJKL** = right stick, **arrow keys** = d-pad.

| Key | What it does |
|---|---|
| F10, or Back+Start | Settings menu |
| Alt+Enter or F11 | Windowed or fullscreen |
| F12 | Screenshot |

## Settings

Press **F10**, or **Back+Start** on the pad, at any time, or choose Settings on
the title card:

- **Fullscreen**, **VSync**, **Scale** (fit, integer or stretch) and the
  **Filter** used to scale the picture to your window
- **Renderer**: Direct3D 11 or Vulkan on the GPU, or the console's way on the
  CPU. Direct3D 11 is the default: in races it holds 60 fps where Vulkan
  doesn't yet
- **Render resolution**: up to 8x the Xbox's (5120x3840)
- **Anisotropic filtering** up to 16x, **Sharpening** (AMD FidelityFX CAS),
  **Anti-aliasing** (SMAA or FXAA), **FSR 1** as the window filter, **HUD and
  menu upscaling** (Super-xBR) and **Brightness**
- **Frame generation** and an **FPS counter**
- **Rumble**, an extra **stick dead zone** for worn sticks, and **square
  stick**, which stretches a modern pad's diagonals to the corners the way the
  original Xbox pad reached them
- **PlayStation pads**: DualShock 4 and DualSense work directly, by USB or
  Bluetooth, with rumble. Auto (the default) ignores them while an Xbox pad,
  Steam Input or DS4Windows is connected, so one pad never counts twice. The
  PS button opens the settings menu.
- **Master volume**, for everything the game plays
- **Take screenshot**, **Save settings**, **Exit to Windows**

Settings that only take effect when the game starts offer a restart.
Everything is saved to `agesgtoffline.ini` next to the exe. The frame rate is
set there too:

```ini
[display]
frame_rate=60        ; 60 (the console's), up to 240, or display (your monitor's refresh rate)
```

## If something goes wrong

**Windows or my antivirus warns about the exe.** The exe isn't code signed, so
SmartScreen may say it's from an unknown publisher (More info → Run anyway).
Windows 11's Smart App Control blocks unsigned programs outright, so you'd have
to turn it off. You can always [build it yourself](#building-it-yourself).

**"Not the supported version".** Only the North American release works,
because AgesGT Offline is built from that exact program.

**It won't start, or it crashes.** Open an
[issue](https://github.com/AsukaNeo/agesgt-offline/issues) and attach
`xbox_kernel.log`, which sits next to `agesgt_offline.exe`. Each start replaces
it, so grab it before you run the game again. Please don't attach game files.

**I want to go back to the default settings.** Delete `agesgtoffline.ini`.

**Where are my saves?** In the `saves` folder next to the exe. Copy it along
when you move or update.

## Building it yourself

You need [Build Tools for Visual Studio 2022](https://visualstudio.microsoft.com/downloads/#build-tools-for-visual-studio-2022)
with **Desktop development with C++**, [CMake](https://cmake.org/download/),
[Python 3.8+](https://www.python.org/downloads/) with `capstone`
(`py -3 -m pip install capstone`) and [Git for Windows](https://git-scm.com/download/win).

1. Clone this repository, and next to it the toolkit at its supported version,
   with this project's patch:
   ```bash
   git clone --branch v0.19.0 https://github.com/sp00nznet/xboxrecomp.git
   cd xboxrecomp && git apply ../agesgt-offline/patches/xboxrecomp-local.patch
   ```
2. Put your game in `agesgt-offline/game` (`default.xbe` and the rest of the
   disc's files).
3. In Git Bash, in `agesgt-offline`: `./lift.sh` turns the game's code into C
   in `src/recomp/gen/` (about 10 minutes). It is made from your copy and never
   committed.
4. `cmake -S . -B build -A x64`, then
   `cmake --build build --config Release --target agesgt_offline`.
5. Run `build/Release/agesgt_offline.exe`.

For testing, `./run.sh <name>` runs the build with its log in
`logs/<name>.log`. The scripts in `tools/debug` drive a scripted Quick Battle
race (`race.sh`), show what each thread is doing (`sample.py`) and read a stall
report (`stall.py`). Release zips come from `tools/make_release.py`, which
builds with `AGT_RELEASE=ON` and checks that no piece of the game's program is
inside the exe. [docs/from-other-ports.md](docs/from-other-ports.md) lists
ideas taken from other Xbox recomps.

## More ports

The other Xbox games I've recompiled to run natively on Windows. Each one
needs your own copy of the game.

| Port | Plays |
|---|---|
| [Exonerated](https://github.com/AsukaNeo/Exonerated) | *Deathrow* |
| [Aggro Royale](https://github.com/AsukaNeo/aggro-royale) | *Aggressive Inline* |
| [Famous Biker 2](https://github.com/AsukaNeo/famous-biker-2) | *Dave Mirra Freestyle BMX 2* |
| [BMX After Dark](https://github.com/AsukaNeo/bmx-after-dark) | *BMX XXX* |
| [Titanium Legion](https://github.com/AsukaNeo/titanium-legion) | *Steel Battalion* (alpha in progress: the first mission plays) |
| [IronWing](https://github.com/AsukaNeo/ironwing) | *GunValkyrie* (beta) |
| [Swords to a Gunfight 2](https://github.com/AsukaNeo/swordstoagunfight2) | A 2005 Xbox arena shooter (beta) |

All of them, new ones included, are listed at
[github.com/AsukaNeo](https://github.com/AsukaNeo). In the game,
**Settings > About** has the same links.

## Credits

- **[xboxrecomp](https://github.com/sp00nznet/xboxrecomp)** by sp00nz and
  contributors, the base this project is built on
- **[xemu](https://github.com/xemu-project/xemu)**, the reference for Xbox
  hardware behaviour
- aknavj's [xboxrecomp fork](https://github.com/aknavj/xboxrecomp), for the
  Direct3D 11 back end, and apexJCL's, for the square stick
- AMD's FidelityFX CAS
- **[Exonerated](https://github.com/AsukaNeo/Exonerated)** and
  **[Aggro Royale](https://github.com/AsukaNeo/aggro-royale)**, the ports this
  one follows

Licences and details for all of these are in [NOTICE](NOTICE).

## Support

If you'd like to support this and the other ports, you can buy me a coffee on
[Ko-fi](https://ko-fi.com/asukaneo).

## AI assistance

AI (**Claude Opus 5.5**) was used as a development assistant for the intensely time-consuming recompilation work, to make this project a reality sooner. Human-made decompilation projects are the gold standard. View the use of AI in this project in whatever way feels most appropriate to you.

## Legal

AgesGT Offline is an unofficial, free fan project. It isn't affiliated with,
endorsed by or sponsored by SEGA, Wow Entertainment or Microsoft. *Sega GT
Online* and Xbox belong to their owners and are named only to say what this
works with. No logo, box art or other artwork from the game is used; the AgesGT
Offline logo was made for this project.

**This repo** holds no game code, data or assets: only original source,
scripts and a patch against xboxrecomp.

**The download** holds the program, which contains code translated from the
game's executable, and no textures, models, sound, music, movies or disc files.
It does nothing without your own copy of the game, which it checks at every
start. Please don't ask for game files or disc images, and don't share them.

The MIT licence ([LICENSE](LICENSE), [NOTICE](NOTICE)) covers this project's
own code. The software comes as is, without warranty of any kind.

<p align="center">
  <img src="assets/asukaneo-mark.png" alt="AsukaNeo" width="96">
</p>
