#!/usr/bin/env python3
"""vtable_seeds.py [--write] - find code reached only through data, before a run trips on it.

A C++ title's virtual methods and task callbacks are reached only through
vtables and immediates. The sweep misses
some, and a missing one shows up as game logic going wrong (or a task list
spinning at 0 fps). Scans the XBE's data for dwords pointing into code that no
lifted function covers, and that sit where a function would start. With --write,
adds them to seeds/seed_functions.json."""
import bisect, capstone, json, struct, sys
XBE = "game/default.xbe"
FUNCS = "../xboxrecomp/tools/disasm/output/functions.json"
CODE = {b".text", b"D3D", b"D3DX", b"XGRPH", b"DSOUND", b"WMADEC", b"PSFD00", b"PSFD_I", b"PSFD_B", b"PSFD_P", b"XONLINE", b"XNET", b"XPP"}
x = open(XBE, "rb").read()
base = struct.unpack_from("<I", x, 0x104)[0]
n, sh = struct.unpack_from("<II", x, 0x11C)
secs = []
for i in range(n):
    o = sh - base + i * 56
    fl, va, vs, raw, rs, name = struct.unpack_from("<6I", x, o)
    nm = x[name - base:name - base + 16].split(b"\0")[0]
    secs.append((nm, va, vs, raw, rs))
code = [(va, va + rs, raw, nm) for nm, va, vs, raw, rs in secs if nm in CODE]
def code_off(a):
    for lo, hi, raw, nm in code:
        if lo <= a < hi:
            return a - lo + raw
    return None
d = json.load(open(FUNCS))
items = d if isinstance(d, list) else d.get("functions", d)
spans = []
for f in (items.values() if isinstance(items, dict) else items):
    s = f.get("start") or f.get("address") or f.get("va")
    e = f.get("end")
    s = int(s, 16) if isinstance(s, str) else s
    e = int(e, 16) if isinstance(e, str) else e
    spans.append((s, e if e else s + f.get("size", 1)))
spans.sort()
starts = [s for s, _ in spans]
def covered(a):
    i = bisect.bisect_right(starts, a) - 1
    return i >= 0 and a < spans[i][1]
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
BAD = ("in", "out", "insb", "insd", "outsb", "outsd", "hlt", "arpl", "bound", "les", "lds", "into",
       "iretd", "cli", "sti", "aaa", "aas", "daa", "das", "aam", "aad", "salc", "xlatb", "lahf", "sahf", "int3")
def plausible(off):
    # Decodes as ordinary code for a while, with nothing data decodes into.
    count = 0
    for ins in md.disasm(x[off:off + 96], 0):
        count += 1
        if ins.mnemonic in BAD or ins.mnemonic.startswith("fcmov") or (ins.mnemonic == "add" and ins.op_str == "byte ptr [eax], al"):
            return False
        if ins.mnemonic.startswith("ret") or ins.mnemonic == "jmp" or count >= 14:
            return True
    return False
known = set(starts)
found = {}
for nm, va, vs, raw, rs in secs:
    if rs < 4:
        continue
    is_code = nm in CODE
    # A pointer in data is word aligned; an immediate in code is anywhere.
    for o in range(0, rs - 3, 1 if is_code else 4):
        t = struct.unpack_from("<I", x, raw + o)[0]
        # Only gaps no function covers: a seed inside a covered body cuts a real
        # function in two (0x001EF360, in the CRT's exception code, ended the
        # title at boot).
        if t & 15 or covered(t):
            continue
        off = code_off(t)
        if off is None:
            continue
        prev = x[off - 1]
        # Function starts here are 16-aligned, after a ret or padding.
        if prev not in (0xCC, 0xC3, 0x90) and x[off - 3] != 0xC2:
            continue
        if plausible(off):
            found.setdefault(t, []).append(va + o)
print(len(found), "candidates")
print(" ".join("%08X" % t for t in sorted(found))[:1500])
for t in (0x001500F0, 0x0006DD80):
    print(hex(t), "covered" if covered(t) else "uncovered", "in candidates" if t in found else "not a candidate")
if "--write" in sys.argv:
    p = "seeds/seed_functions.json"
    seeds = json.load(open(p))
    have = {int(s["start"], 16) for s in seeds}
    for t in sorted(found):
        if t not in have:
            seeds.append({"start": "0x%08X" % t, "observed": False, "note": "Data pointer at 0x%08X into uncovered code (vtable_seeds.py)." % found[t][0]})
    json.dump(seeds, open(p, "w"), indent=1)
    print("seeds now", len(seeds))
