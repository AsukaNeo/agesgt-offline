#!/usr/bin/env python3
"""state_trace.py - add a log of the top-level state machine (sub_0005AC70, [this+0x74])
to the generated code. Debug builds only; the next lift removes it."""
import glob, io
BS = chr(92)
for p in glob.glob('src/recomp/gen/recomp_*.c'):
    s = io.open(p, encoding='utf-8', newline='').read()
    i = s.find('void sub_0005AC70(void)' + chr(10))
    if i < 0:
        i = s.find('void sub_0005AC70(void)' + chr(13))
    if i < 0 or 'TEMPAGT' in s:
        continue
    j = s.index('eax = MEM32(esi + 0x74);', i)
    t = ('{ static uint32_t _ls = 0xFFFFFFFF; if (MEM32(esi + 0x74) != _ls) { _ls = MEM32(esi + 0x74); '
         'fprintf(stderr, "[STATE] state %u' + BS + 'n", _ls); fflush(stderr); } } /* TEMPAGT */ ')
    s = s[:j] + t + s[j:]
    if '#include <stdio.h>' not in s[:3000]:
        s = '#include <stdio.h>' + chr(10) + s
    io.open(p, 'w', encoding='utf-8', newline='').write(s)
    print('traced', p)
