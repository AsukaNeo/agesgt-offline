<p align="center">
  <img src="assets/agesgt-offline-logo.png" alt="AgesGT Offline" width="640">
</p>

<p align="center">
  <b><i>Sega GT Online</i> for the original Xbox, recompiled to run natively on Windows.</b><br>
  You bring your own copy of the game.
</p>

<p align="center">
  <img alt="Platform: Windows" src="https://img.shields.io/badge/platform-Windows-blue">
  <img alt="Original: Xbox" src="https://img.shields.io/badge/original-Xbox-107C10">
  <a href="LICENSE"><img alt="License: MIT" src="https://img.shields.io/badge/license-MIT-lightgrey"></a>
</p>

# AgesGT Offline

A static recompilation of *Sega GT Online* (Xbox, 2004) on xboxrecomp: the
game's own code, translated to C and built for Windows. No emulator.

> **Beta.** Races and the career play at 60 fps. Car shadows don't draw
> properly yet and widescreen is off. Downloads are on the
> [releases page](https://github.com/AsukaNeo/agesgt-offline/releases); if you
> hit something, please [open an issue](https://github.com/AsukaNeo/agesgt-offline/issues).

You need your own copy of the game: `default.xbe` must match SHA-1
`4e074f964a653c17e105ba578d40b06b0af53f92` (USA). Nothing from the game is in
this repository. Xbox Live is gone, so the online parts are not supported:
"Offline" is the point.

## Status

- Boots past the logos into the menus; Quick Battle races run start to
  finish, and the career reaches My Garage.
- Drawn on the GPU through Direct3D 11, with the cars' fixed-function
  lighting, reflection cube maps and shadow targets.
- Races hold 60 fps: D3D's pushbuffer flush is answered the moment the game
  asks (`RECOMP_KICK_TRAP`, on by default).
- Open: car shadows are only a faint footprint under the player's car, and
  the widescreen video flag sends the game to the dashboard at boot, so the
  option is hidden (`RECOMP_NO_WIDESCREEN`). A rare hang after the title
  screen writes a stall report to `agesgt_stall.txt`.

## Playing a release

Unzip it, start `agesgt_offline.exe` and choose your disc image (.iso) or
`default.xbe` when it asks; it checks the release, then unpacks a disc image
into the `game` folder or uses a folder of game files where it is. F10 opens the settings, F11 switches to full screen, F12
takes a screenshot. Saves go in the `saves` folder beside the exe.

Release zips are built on a machine with the game, from clean checkouts:
`py -3 tools/make_release.py --version <v> --xbe game/default.xbe` builds
with `AGT_RELEASE=ON`, zips an allow-list and checks that no piece of the
game's program is inside the exe.

## Building

The toolkit sits next to this folder in `../xboxrecomp`: upstream
[xboxrecomp](https://github.com/sp00nznet/xboxrecomp) v0.18.0 with
`patches/xboxrecomp-local.patch` applied. The patch carries the D3D11 back end
and this game's fixes on top of it: 16-bit colour targets kept on the GPU (the
cube maps and shadows), fixed-function lighting, unbuffered reads that work on
any drive, `fxtract`, and the flush-kick answer.

```bash
git clone -b v0.18.0 https://github.com/sp00nznet/xboxrecomp ../xboxrecomp
```

```bash
git -C ../xboxrecomp apply ../agesgt-offline/patches/xboxrecomp-local.patch
```

The game goes in `game/` (`default.xbe` and its files), from your own disc.
Then, in Git Bash, lift the XBE to C (about 10 minutes):

```bash
./lift.sh
```

and build with Visual Studio 2022 and CMake:

```bash
cmake -S . -B build -A x64
```

```bash
cmake --build build --config Release --target agesgt_offline
```

`./run.sh <name>` runs the build with its output in `logs/<name>.log`.

## Debugging

`tools/debug` holds the scripts used to bring the game up: `race.sh` drives a
Quick Battle race with a scripted pad and makes a contact sheet of the window,
`sample.py` shows what every thread is doing, `stall.py` reads a stall report.
[docs/from-other-ports.md](docs/from-other-ports.md) lists ideas taken from
other Xbox recomps.

## Licence

MIT (see [LICENSE](LICENSE)); credits for the code this builds on are in
[NOTICE](NOTICE).
