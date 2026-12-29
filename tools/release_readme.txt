AGESGT OFFLINE {version}
A recompilation of Sega GT Online for the original Xbox, running natively on
Windows.
https://github.com/AsukaNeo/agesgt-offline

This is a BETA. Races and the career play, but expect rough edges. Report
problems at https://github.com/AsukaNeo/agesgt-offline/issues (describe what
happened; never attach game files).

WHAT YOU NEED
  - Your own copy of Sega GT Online for the original Xbox, USA release: its
    disc image (.iso) or its files (default.xbe and the rest of the disc).
    Nothing from the game is included in this download.
  - Windows 10 or 11, 64-bit, and a graphics card with Vulkan 1.3 or
    Direct3D 11. Vulkan is the renderer unless you pick Direct3D 11 under
    Settings > Graphics > Renderer.
  - An Xbox-style controller is recommended.

FIRST START
  1. Unzip this folder anywhere you like (not Program Files).
  2. Double-click agesgt_offline.exe and choose your copy when it asks (or
     drop the disc image or game folder onto the exe). It checks that this is
     the supported release. A disc image is unpacked into the "game" folder
     here; a folder of game files is used where it is.
  3. Choose Play on the title card.

KNOWN PROBLEMS
  - Car shadows don't draw properly (only a faint footprint, none under the
    other cars).
  - Widescreen is off for now: the game refuses to start with it.
  - Xbox Live is gone, so the online modes don't work.

SETTINGS AND SAVES
  - F10: settings (render resolution, frame rate, filtering, controls), with
    Exit to Windows. F11 or Alt+Enter: windowed / full screen. F12: screenshot.
  - agesgtoffline.ini, written next to the exe when you close the settings, holds
    them. Deleting it goes back to the defaults.
  - Saves are kept in the "saves" folder here; copy it to keep them when you
    update.
  - In a race, the Black button changes the camera.

LEGAL
  AgesGT Offline is MIT-licensed open source (see the licenses folder). It is
  an independent fan project, not affiliated with SEGA, Wow Entertainment or
  Microsoft. It contains no game data and works only with your own copy. Parts
  of the xboxrecomp toolkit compiled into it are LGPL-2.1 (from xemu); their
  source is available at https://github.com/sp00nznet/xboxrecomp and this
  project's patch at https://github.com/AsukaNeo/agesgt-offline.
  msvcp140.dll, vcruntime140.dll and vcruntime140_1.dll are Microsoft's Visual
  C++ runtime, included unmodified.
