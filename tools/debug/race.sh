#!/bin/bash
# tools/debug/race.sh <name> [seconds] - Quick Battle race on a fresh save, full throttle.
# RECOMP_FRAME_TRACE=<flag file> plus RACE_TRACE_AT=<seconds> traces a frame at that moment.
cd "$(dirname "$0")/../.."
NAME=$1; SECS=${2:-180}
S="28000:start,33000:start,38000:start,48000:down,50000:a"
for t in 56 62 68 74 80 86 92; do S="$S,${t}000:a"; done
S="$S,100000:start"
for ((t = 106; t < SECS - 4; t += 4)); do S="$S,${t}000:rt:3900"; done
export RECOMP_SAVE_DIR="${RECOMP_SAVE_DIR:-$(cygpath -w "$(mktemp -d)")}"
if [ -n "$RACE_TRACE_AT" ] && [ -n "$RECOMP_FRAME_TRACE" ]; then
  rm -f "$RECOMP_FRAME_TRACE"; ( sleep "$RACE_TRACE_AT"; touch "$RECOMP_FRAME_TRACE" ) &
fi
bash tools/debug/drive.sh "$NAME" "$SECS" "$S" 6 100
