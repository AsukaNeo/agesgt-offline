# Changelog

What changed in each download. The [Releases](https://github.com/AsukaNeo/agesgt-offline/releases)
page has the zips.

## 1.2.0 (2026-12-30)

- **New menus.** The title card is a list on a slanted panel with the logo on
  the right: Play, Update (when there is one), Settings, More Ports and Exit
  to Windows. The settings tabs run across the top, so LB and RB move left and
  right along them. The text fits itself to the window, and the settings are
  regrouped.
- Changes made in game are saved when you close the menu.
- Fixed the title card being skipped when Enter or A was still held from
  starting the game, and keys pressed quickly in the menus getting lost.
- The About tab shows every row again; the last ones had been cut off.
- **Smoother races.** The rear-view mirror and the shared depth buffer no
  longer make the graphics card wait twice a frame, so races hold 60 fps.
- **Fewer uneven frames** when sounds stop.
- **F10 and Back+Start open the settings from the title card** too, not only in
  play.
- **Starts on a clean Windows.** The Microsoft runtime files the game needs are
  now in the zip.
- Fixed a rare black screen or freeze at start-up, and sound that could clip
  when many voices played at once.
- A damaged disc image is now refused with a message, instead of leaving files
  out.
- Can be set up and updated by RecompLauncher. Started from there, the game
  leaves updates to it.
- On Intel graphics, a workaround for small light squares flickering on some
  surfaces. Not tested on an Intel card yet.
- Fixed a comparison in the game's translated code that always went one way.

## 1.1.1 (2026-12-25)

- **Update button.** The title card shows when a newer release is out and can
  download and install it for you, keeping your settings. Settings > System >
  Updates: Notify (the default), Auto or Off. This version is the last one you
  need to fetch by hand.
- **Fewer hitches on Vulkan.** New effects are prepared on other CPU cores,
  and the ones you've met are remembered on your PC and prepared at the next
  start.
- **Sound filters follow the game.** The game's own low-pass and equalizer
  settings are applied.
- **Fixed a possible sound freeze** when a sound stopped at just the wrong
  moment, and made 3D sound take less CPU time.
- **Steadier long sessions.** The game's memory could run out of bookkeeping
  after tens of thousands of small allocations.
- Several smaller kernel and audio fixes from upstream toolkit work.

## 1.1.0 (2026-12-23)

- **Widescreen**, under Settings > Display: 16:9, 16:10 or 21:9, with more of
  the track at the sides. It covers races, replays and the mirror. The lap
  times, position, car names, countdown, standings, pause menu and replay
  captions keep their proportions and stay at their edge of the screen; the
  original's own 16:9 mode stretched them. Menus use the game's 16:9 layout,
  with bars at the sides at 21:9. 4:3 is unchanged and still the default.
- **Vulkan is the default renderer now.** Races hold 60 fps on it as on
  Direct3D 11, which stays under Settings > Graphics > Renderer. If you saved
  your settings with 1.0.0, they keep Direct3D 11 until you pick Vulkan there.
- **Steadier frame rate on Vulkan.** The game no longer waits on the GPU's
  visibility tests, which had cost Vulkan races a few frames a second.
- **Logs kept.** The last 20 `xbox_kernel.log` files go to a `logs` folder,
  and the screen no longer goes to sleep while you play.
- The sound thread runs at a higher priority, from an upstream xboxrecomp
  pull request.

## 1.0.0

- **New menus.** The title screen is a row of buttons under the logo, and the
  settings are sorted into categories (Display, Graphics, Controls, System,
  About) with a description of the selected setting. Switches and sliders
  show their state at a glance, and the button prompts follow what you're
  holding: Xbox, PlayStation or the keyboard. All of AsukaNeo's ports now
  share this layout. The About page links the other ports and the Ko-fi
  page.
- **PlayStation controllers.** A DualShock 4 or DualSense works on its own,
  by USB or Bluetooth, with rumble. "PlayStation pads" is Auto by default: it
  ignores them while an Xbox pad is connected.
- **Master volume.**
- **Vulkan renderer**, under Settings > Graphics > Renderer. Direct3D 11
  stays the default for now: in races it holds 60 fps where Vulkan drops to
  45-58.
- **SMAA and FSR 1.** Anti-aliasing offers SMAA beside FXAA, and the window
  filter adds AMD's FSR 1 upscaler.
- **Render scale up to 8x** the Xbox resolution.
- **Sharper HUD and menus at high resolutions.** HUD and menu upscaling
  redraws the game's 2D art 2x or 4x larger with Super-xBR.
- **Brightness**, 50% to 150%.
- **Smoother frame generation**, with sharper edges and a steadier HUD.
- **Toolkit moved to xboxrecomp v0.19.0**, plus four fixes to how the game's
  code is translated (from apexJCL's fork), a guard against a rare sound
  freeze, 16-bit surfaces cleared to the right colour, and a kernel fix for
  timers (`KeInitializeDpc`).

## 0.9.0-beta (2026-11-30)

The first public build: Quick Battle races and the career at a steady 60 fps
on a Direct3D 11 renderer, up to 4x the Xbox resolution, with a title card,
an F10 settings menu, controller with rumble and keyboard.
