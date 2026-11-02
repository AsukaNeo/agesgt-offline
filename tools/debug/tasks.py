#!/usr/bin/env python3
"""tasks.py <times> <gap s> - walk the task list of the object at 0xA11FF8 (sub_00098B80): node = {func, this, flags16, ?, next@0x10}."""
import ctypes, ctypes.wintypes as w, re, struct, subprocess, sys, time
MAP = "build/Release/agesgt_offline.map"
k = ctypes.WinDLL("kernel32")
k.OpenProcess.restype = w.HANDLE
k.ReadProcessMemory.argtypes = [w.HANDLE, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_size_t, ctypes.POINTER(ctypes.c_size_t)]
k.CreateToolhelp32Snapshot.restype = w.HANDLE
class ME32(ctypes.Structure):
    _fields_ = [("dwSize", w.DWORD), ("id", w.DWORD), ("pid", w.DWORD), ("g", w.DWORD), ("pg", w.DWORD),
                ("base", ctypes.c_void_p), ("size", w.DWORD), ("hm", ctypes.c_void_p), ("name", ctypes.c_char * 256), ("path", ctypes.c_char * 260)]
pref = rva = None
for ln in open(MAP, errors="replace"):
    if pref is None and "Preferred load address is" in ln:
        pref = int(ln.split()[-1], 16)
    m = re.match(r'^\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8,16})\b', ln)
    if m and m.group(1) == "g_memory_offset":
        rva = int(m.group(2), 16) - pref
pid = int(subprocess.run(["tasklist", "/FI", "IMAGENAME eq agesgt_offline.exe", "/FO", "CSV", "/NH"], capture_output=True, text=True).stdout.split('","')[1])
proc = k.OpenProcess(0x0410, False, pid)
snap = k.CreateToolhelp32Snapshot(8 | 0x10, pid)
me = ME32(); me.dwSize = ctypes.sizeof(me)
k.Module32First(snap, ctypes.byref(me))
def rd(a, n):
    b = ctypes.create_string_buffer(n); g = ctypes.c_size_t(0)
    return b.raw[:g.value] if k.ReadProcessMemory(proc, ctypes.c_void_p(a), b, n, ctypes.byref(g)) else b""
off = struct.unpack("<q", rd(me.base + rva, 8))[0]
def d(va, n=1):
    r = rd(off + va, 4 * n)
    return struct.unpack(f"<{len(r)//4}I", r) if r else ()
for _ in range(int(sys.argv[1])):
    o = 0xA11FF8
    head = d(o + 0x34)
    print("obj", " ".join("%08X" % v for v in d(o, 20)))
    nd = head[0] if head else 0
    for i in range(14):
        if not nd:
            break
        v = d(nd, 6)
        print("  node %08X: %s" % (nd, " ".join("%08X" % x for x in v)))
        nd = v[4] if len(v) > 4 else 0
    sys.stdout.flush()
    time.sleep(float(sys.argv[2]))
