# Ideas from other ports

What other Xbox recomps have done that AgesGT Offline can use, picked from the knowledge base's surveys (xbox-recomp-kb: `guides/survey-2026-11.md`). Last updated 2026-11-01.

AgesGT Offline is MIT like our other projects, so code may come only from MIT (or compatible) projects, with a line in `NOTICE`.

## For the stall after the boot logos

The game draws black after the logos and reads nothing after the `LocalCache08.bin` set-up. Two things to rule out first:

1. **Lifter: jump tables indexed downward.** MSVC's `memcpy`/`memmove` jump through a table indexed *below* its address. Our disassembler counts upward and decodes the rest of that table as instructions. On the PAL Burnout 3 one of those "instructions" decoded as a branch and cut `memcpy` short.
   - A silently short copy during cache set-up would look like a stall.
   - Source: xenophobentx/xboxrecomp (Takedawn's toolkit) commit `0a7d117`, about 40 lines in `tools/disasm/engine.py` plus a test. MIT. Our toolkit copy (`segagt` branch) doesn't have it.
   - Look for an unresolved indirect jump inside `memcpy`/`memmove` in a run log, or just apply it and re-lift.
2. **Is it waiting on the GPU or on the game?** antbox's frame capture (`src/nvr/nvr_capture.[ch]`, `tools/nvr_replay`, MIT) records pushbuffer kicks and the guest pages changed before each. Replaying the black frames through another back end separates "drawn wrong" from "nothing drawn".

## Worth doing

- **F1 debug overlay** (BearddOddity/recomp-gui-template, MIT): FPS, CPU, GPU and memory over the game, hooked on the D3D11 `Present` with no toolkit edits.
- **XDK signatures:** TGP482's XboxXBE-Recomp keeps per-XDK signature sets (it just gained 4831). AgesGT is XDK 5659, so they're worth reading when naming library functions. MIT.
- **Network link down vs local multiplayer:** our toolkit copy reports the network link down by default. In THPS 2X that also greyed out local split-screen: the menu counted mapped players, found fewer than two, and asked the link check. Their fix answers "link" at that one call site only when two or more controllers are connected, so System Link stays off (THPS 2X toolkit `docs/lessons_learned.md`). Check the multiplayer menus with two pads when the game gets that far.
