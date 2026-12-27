/**
 * Manual function overrides and ICALL diagnostics
 *
 * This file provides:
 *   - recomp_lookup_manual()  : intercept specific Xbox VAs with hand-written code
 *   - recomp_icall_fail_log() : log when an indirect call target can't be resolved
 *   - ICALL trace ring buffer  : globals used by the RECOMP_ICALL macro
 *
 * The recomp pipeline generates an auto-dispatch table (recomp_lookup) that
 * resolves most function addresses. recomp_lookup_manual() is called FIRST,
 * giving you a chance to override any function with a custom implementation.
 *
 * Common reasons to add manual overrides:
 *   - Trace a function to understand call flow (wrap the generated version)
 *   - Fix a function the lifter translated incorrectly
 *   - Stub out a function that crashes (return early, set eax to a safe value)
 *   - Redirect a function to a native implementation (e.g., skip CRT init)
 *   - Intercept D3D/audio calls for custom rendering or sound
 */

#include <stdio.h>
#include <string.h>
#include <stdint.h>

/* ── ICALL trace ring buffer ───────────────────────────────── */

/*
 * These globals are written by the RECOMP_ICALL macro (defined in
 * recomp_types.h) every time an indirect call is dispatched. When a
 * crash occurs, the VEH handler or recomp_icall_fail_log() can dump
 * the last 16 call targets to help you trace what happened.
 *
 * The runtime owns them: xbox_kernel defines all three in
 * src/kernel/xbox_memory_layout.c, and recomp_types.h declares them extern.
 * Declare, do not define -- a definition here as well is a duplicate symbol,
 * and a project copied from this template failed to link on all three:
 *
 *   xbox_memory_layout.obj : error LNK2005: g_icall_count already defined
 *                            in recomp_manual.obj
 */
extern volatile uint32_t g_icall_trace[16];
extern volatile uint32_t g_icall_trace_idx;
extern volatile uint64_t g_icall_count;

typedef void (*recomp_func_t)(void);

/* ── Register state (defined in xbox_memory_layout.c) ──────── */

#include "gen/recomp_types.h"   /* thread-local register model (replaces a plain extern) */
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern ptrdiff_t g_xbox_mem_offset;


/* ── Manual function overrides ─────────────────────────────── */

static void agt_frame_move(void);      /* below: widescreen */
static void agt_init_objects(void);
static void agt_hud_task(void);
static void agt_draw_text_narrow(void);
static __declspec(thread) uint32_t t_hud_task;

/*
 * Return a function pointer to override the given Xbox VA, or NULL
 * to fall through to the auto-generated dispatch table.
 *
 * This is called on every indirect call (RECOMP_ICALL) and every
 * direct call through the dispatch table, so keep it fast. A chain
 * of if-statements on uint32_t compiles to a simple comparison
 * sequence; for large override tables, consider a sorted array
 * with binary search.
 *
 * Examples of common override patterns:
 *
 *   // Trace wrapper: log entry/exit around the generated function
 *   extern void sub_00012345(void);
 *   static void traced_sub_00012345(void) {
 *       fprintf(stderr, "[TRACE] sub_00012345 entered, eax=0x%08X\n", g_eax);
 *       sub_00012345();
 *       fprintf(stderr, "[TRACE] sub_00012345 returned, eax=0x%08X\n", g_eax);
 *   }
 *
 *   // Stub: skip a function entirely (return 0 in eax)
 *   static void stub_00067890(void) {
 *       g_eax = 0;
 *   }
 *
 *   // Fix: replace a broken lifted function with correct C
 *   static void fixed_sub_000ABCDE(void) {
 *       // Read arguments from stack/registers per calling convention
 *       uint32_t arg1 = g_ecx;
 *       uint32_t arg2 = MEM32(g_esp + 4);
 *       // ... correct implementation ...
 *       g_eax = result;
 *   }
 */
recomp_func_t recomp_lookup_manual(uint32_t xbox_va)
{
    if (xbox_va == 0x001AABF0) return agt_frame_move;
    if (xbox_va == 0x0016A5E0) return agt_init_objects;
    if (xbox_va == 0x001825F0) return agt_draw_text_narrow;
    if (MEM32(g_esp) == 0x00142D5Du) {          /* the loop over the 2D tasks */
        t_hud_task = xbox_va;
        return agt_hud_task;
    }
    return (recomp_func_t)0;
}

/* ── ICALL failure logging ─────────────────────────────────── */

/*
 * Called when RECOMP_ICALL cannot resolve a target address.
 * This usually means one of:
 *   - A vtable dispatch to an address not in the dispatch table
 *   - A function pointer loaded from uninitialized or corrupt memory
 *   - A kernel thunk address that the bridge doesn't handle
 *
 * During early bring-up you will see many of these. Most are harmless
 * (the ICALL macro pops the dummy return address and continues).
 * Focus on the ones that cause crashes or incorrect behavior.
 */
void recomp_icall_fail_log(uint32_t va)
{
    fprintf(stderr, "[ICALL] Failed to resolve VA 0x%08X (total calls: %llu)\n",
            va, (unsigned long long)g_icall_count);

    /* Dump last 16 call targets from the ring buffer */
    fprintf(stderr, "  Recent ICALL targets:\n");
    for (int i = 0; i < 16; i++) {
        int idx = (g_icall_trace_idx - 16 + i) & 15;
        if (g_icall_trace[idx])
            fprintf(stderr, "    [%2d] 0x%08X\n", i, g_icall_trace[idx]);
    }
    fflush(stderr);
}

/* An indirect call whose target is not code: a null or wild function pointer.
 *
 * Skipping these is right -- calling a data address is worse -- but skipping
 * them *silently* is not. They almost always arrive inside a loop, so the
 * symptom is a hang with no output rather than a diagnosable null vtable call.
 *
 * Rate-limited per address: a spin can produce millions of these, and the
 * useful information is which addresses occur, not how often.
 */
void recomp_icall_not_code_log(uint32_t va)
{
    enum { SLOTS = 16 };
    static uint32_t seen[SLOTS];
    static uint64_t hits[SLOTS];
    static int count;
    int i;

    for (i = 0; i < count; i++)
        if (seen[i] == va)
            break;
    if (i == count) {
        if (count == SLOTS)
            return;
        seen[count] = va;
        hits[count] = 0;
        count++;
    }
    hits[i]++;
    /* Report at 1, 10, 100, 1000 ... rather than once. A single line says a
     * wild pointer was skipped; the progression says it is being skipped in a
     * loop, which is the difference between a curiosity and the reason the
     * title is hung. */
    {
        uint64_t n = hits[i];
        while (n >= 10 && n % 10 == 0)
            n /= 10;
        if (n != 1)
            return;
    }
    fprintf(stderr, "[NULLCALL] ret=%08X arg0=%08X eax=%08X ecx=%08X edx=%08X esi=%08X edi=%08X ebx=%08X"
                    " esp=%08X\n", (unsigned)MEM32(g_esp), (unsigned)MEM32(g_esp+4), (unsigned)g_eax,
            (unsigned)g_ecx, (unsigned)g_edx, (unsigned)g_esi, (unsigned)g_edi, (unsigned)g_ebx, (unsigned)g_esp);
    { uint32_t o = g_esi - 16; int q; if (o < 0x08000000u) { fprintf(stderr, "[NULLOBJ] esi-16:");
      for (q = 0; q < 80; q++) fprintf(stderr, "%s%02X", (q%16==0)?"\n  ":" ", (unsigned)MEM8(o+q));
      fprintf(stderr, "\n"); } }
    fprintf(stderr, "[ICALL] target 0x%08X is not code -- skipped %llu time(s) "
                    "(null or wild function pointer, at call #%llu)\n",
            va, (unsigned long long)hits[i],
            (unsigned long long)g_icall_count);
    fflush(stderr);
}

/* ── Untranslated instructions ───────────────────────────────────────────
 *
 * The lifter emits RECOMP_UNIMPL(text, va) at every instruction it has no
 * translation for, in place of the bare comment it used to leave. The
 * instruction is still a no-op; this only stops the omission being silent.
 * RECOMP_UNIMPL_TRAP=1 aborts at the first hit, at the guest address of the
 * cause rather than wherever the damage surfaces. */
#include <stdlib.h>

int xbox_gdlock_insn(const char *text, uint32_t va);   /* gd1 */
void recomp_unimpl(const char *text, uint32_t va)
{
    extern int xbox_gdlock_insn(const char *text, uint32_t va);
    /* cli and sti around a few memory accesses: hold off ISRs and DPCs, as on
     * the console, instead of doing nothing (kernel_hal.c, gd1). */
    if (xbox_gdlock_insn(text, va))
        return;
    if (xbox_gdlock_insn(text, va)) return;   /* gd1: cli/sti */
    static int printed;
    const char *trap = getenv("RECOMP_UNIMPL_TRAP");
    int stop = trap && *trap && *trap != '0';

    if (printed < 50 || stop) {
        printed++;
        fprintf(stderr,
                "[UNIMPL] untranslated instruction REACHED: `%s` at 0x%08X"
                " (a no-op; set RECOMP_UNIMPL_TRAP=1 to stop here)\n",
                text, va);
        fflush(stderr);
    }
    if (stop) abort();
}

/* ── Sega GT Online overrides ───────────────────────────────────────────── */

/* Widescreen. The game has a 16:9 mode of its own: told the TV is wide (XGetVideoFlags), its application
 * constructor (sub_0016A0A0) sets four globals that its cameras, HUD and menus lay themselves out by:
 *
 *   0x59B6B8  horizontal stretch, (16/9) / (4/3)      0x59B6C0  anamorphic flag (a byte)
 *   0x59B6BC  its reciprocal                          0x59B6C4  camera aspect, 640 / 480 * stretch
 *
 * Any other shape is the same layout with other numbers, so the one picked in the settings ([display] aspect)
 * goes in here, before the first objects are made and then every frame, which also makes a change in the menu
 * live. Told 4:3 (flag 0), nothing is touched. The meaning of the four comes from
 * PanosK92/sega_gt_online_recompilation (MIT, analysis/display.md), which has them in the European exe at
 * 0x59CF78-0x59CF84. The two virtuals are the app object's InitDeviceObjects and FrameMove (vtable 0x2BF260,
 * called indirectly, so this needs no change to the lifted code). */
#define AGT_STRETCH     0x0059B6B8u
#define AGT_INV_STRETCH 0x0059B6BCu
#define AGT_ANAMORPHIC  0x0059B6C0u
#define AGT_CAM_ASPECT  0x0059B6C4u

extern void sub_001AABF0(void);
extern void sub_0016A5E0(void);
extern float xbox_FramebufferWindowAspect(void);
extern void xbox_FramebufferLimitAspect(int w, int h);

#define AGT_MODE        0x0051E3A0u     /* 0 title, 1 menus, 3 race, 4 replay */

static int agt_on_track(void)
{
    return MEM32(AGT_MODE) == 3 || MEM32(AGT_MODE) == 4;
}

static void agt_sync_aspect(void)
{
    float aspect, stretch;

    if (!MEM8(AGT_ANAMORPHIC))
        return;
    /* The menus' 2D is one picture laid out for 16:9; wider than that it would only stretch. */
    aspect = xbox_FramebufferWindowAspect();
    if (agt_on_track()) {
        xbox_FramebufferLimitAspect(0, 0);
    } else {
        xbox_FramebufferLimitAspect(16, 9);
        if (aspect > 16.0f / 9.0f)
            aspect = 16.0f / 9.0f;
    }
    if (aspect == MEMF(AGT_CAM_ASPECT))
        return;
    stretch = aspect / (4.0f / 3.0f);
    MEMF(AGT_STRETCH) = stretch;
    MEMF(AGT_INV_STRETCH) = 1.0f / stretch;
    MEMF(AGT_CAM_ASPECT) = aspect;
    fprintf(stderr, "[AGT] widescreen: camera aspect %.4f\n", aspect);
}

static void agt_init_objects(void)
{
    agt_sync_aspect();
    sub_0016A5E0();
}

static void agt_frame_move(void)
{
    agt_sync_aspect();
    sub_001AABF0();
}

/* The 2D layer in a race. The game squeezes its gauge and course map back into proportion itself, around the
 * middle, and marks those sprites 0x1000 (a filter setting); the lap, times, position, car names, countdown,
 * standings and pause menu it leaves stretched with the picture. Every task that draws 2D is called from one
 * loop (return address 0x00142D5D) and only queues, so what each one added is put in proportion on its way out:
 * the race text stays at the edge it belongs to, anything else keeps together around the middle.
 *
 * Queue entries (0x5F4688, 0x74 bytes each): +0x20 kind (1 sprite, 4 callback, 5 text), then at +0x30 the sprite
 * (texture, x, y, z, scale x, scale y ...) or a pointer to the text block. Text carries one scale for both
 * directions, so it becomes a callback to the same drawing function, which only ever runs indirectly for us and
 * narrows the 2D scale while it draws.
 *
 * The queue and the choice of edges follow PanosK92/sega_gt_online_recompilation (MIT, src/xbox/runtime.cpp),
 * which does this on an interpreter. */
#define AGT_2D_QUEUE    0x005F4688u
#define AGT_2D_COUNT    0x0061EE38u
#define AGT_2D_SCALE_X  0x00627068u
#define AGT_2D_PASS     0x00521810u     /* 0xE: the 2D pass */
#define AGT_DRAW_TEXT   0x001825F0u
#define AGT_FULL_WIDTH  600.0f          /* fades and full-screen art cover the picture, whatever its shape */

extern recomp_func_t recomp_lookup(uint32_t xbox_va);
extern void sub_001825F0(void);

static float agt_hud_anchor(uint32_t task, float x, float y)
{
    if (task == 0x000B2300u || task == 0x000B5B30u)     /* race text; times to the car ahead and behind */
        return x < 320.0f ? 0.0f : 640.0f;
    if (task == 0x000B6220u)    /* licence test results, and the car's condition under its name */
        return x > 360.0f ? 640.0f : 320.0f;
    if (task == 0x00139400u)    /* replay: camera and its maker at the top left, REPLAY bottom right, then the buttons */
        return y < 120.0f ? 0.0f : y >= 425.0f ? 320.0f : 640.0f;
    if (task == 0x0005DEE0u)    /* replay: the line about the car, which scrolls across the whole picture */
        return x;
    return 320.0f;
}

static void agt_hud_task(void)
{
    uint32_t task = t_hud_task, first = MEM32(AGT_2D_COUNT), n, i;
    float inv;

    recomp_lookup(task)();
    n = MEM32(AGT_2D_COUNT);
    inv = MEMF(AGT_INV_STRETCH);
    if (!MEM8(AGT_ANAMORPHIC) || inv > 0.999f || n > 1500 || MEM32(AGT_2D_PASS) != 0xE || !agt_on_track())
        return;
    for (i = first; i < n; i++) {
        uint32_t e = AGT_2D_QUEUE + i * 0x74, kind = MEM32(e + 0x20), arg = MEM32(e + 0x30);
        float x, ax;
        if (kind == 1 && arg && !(MEM32(e + 0x60) & 0x1000)) {
            if ((float)MEM32(arg + 0x24) * MEMF(e + 0x40) >= AGT_FULL_WIDTH)
                continue;
            x = MEMF(e + 0x34);
            ax = agt_hud_anchor(task, x, MEMF(e + 0x38));
            MEMF(e + 0x34) = ax + (x - ax) * inv;
            MEMF(e + 0x40) *= inv;
            MEM32(e + 0x60) |= 0x1000;
        } else if (kind == 5) {
            x = MEMF(arg + 0x20);
            ax = agt_hud_anchor(task, x, MEMF(arg + 0x24));
            MEMF(arg + 0x20) = ax / inv + (x - ax);
            MEM32(e + 0x20) = 4;
            MEM32(e + 0x30) = AGT_DRAW_TEXT;
            MEM32(e + 0x34) = arg;
        }
    }
}

static void agt_draw_text_narrow(void)
{
    float scale = MEMF(AGT_2D_SCALE_X);
    MEMF(AGT_2D_SCALE_X) = scale * MEMF(AGT_INV_STRETCH);
    sub_001825F0();
    MEMF(AGT_2D_SCALE_X) = scale;
}

#include <windows.h>

/* Every round of a spin-wait loop (lift.sh --spin-wait). None yet: when a
 * hang names a loop that waits on hardware, add it to SPIN in lift.sh and
 * log or answer it here, as UC2 did for D3D's fence and the AC97 reset. */
static void agt_spin_wait_hook(uint32_t va)
{
    static __declspec(thread) uint64_t n;
    static __declspec(thread) uint32_t last_va;

    if (va != last_va) {
        last_va = va;
        n = 0;
    }
    n++;
    if (n != 1000 && n != 100000 && n % 10000000 != 0)
        return;
    fprintf(stderr, "[spin] %08X round %llu tid %lu: eax %08X ecx %08X edx %08X"
                    " esi %08X edi %08X\n",
            va, (unsigned long long)n, GetCurrentThreadId(), g_eax, g_ecx,
            g_edx, g_esi, g_edi);
    fflush(stderr);
}

/* Called from main.c just before the lifted entry point. */
void agt_manual_init(void)
{
    extern void (*g_xbox_spin_wait_hook)(uint32_t va);
    g_xbox_spin_wait_hook = agt_spin_wait_hook;
}
