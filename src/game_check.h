/*
 * The game check: the program runs only on the player's own copy of the
 * supported Sega GT Online release (USA, title 53450021, version 8).
 * The recompiled code is tied to that exact program, and the download holds
 * no game files, so a release build checks default.xbe before it starts.
 */
#ifndef SGO_GAME_CHECK_H
#define SGO_GAME_CHECK_H

#include <stddef.h>

/* The project's name: windows, messages, the saves folder. The ini and the
 * window title come from RECOMP_APP_NAME in CMakeLists.txt. */
#define SGO_APP "Sega GT Online Recomp"

/* SHA-1 of the supported default.xbe. build.bat checks the same value. */
#define SGO_XBE_SHA1 "4e074f964a653c17e105ba578d40b06b0af53f92"

/* 1 if `xbe` (the whole default.xbe, `size` bytes) is the supported release.
 * `found` receives its SHA-1 as 40 lower-case hex digits (empty if it could
 * not be computed); it must hold 41 characters. */
int sgo_game_check(const void *xbe, size_t size, char found[41]);

#endif /* SGO_GAME_CHECK_H */
