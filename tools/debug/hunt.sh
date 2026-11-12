#!/bin/bash
# tools/debug/hunt.sh <runs> - race until the game stops flipping, then sample it.
# A run counts as hung once two "[GPU] 0.00 fps" lines arrive in a row.
cd "$(dirname "$0")/../.."
for ((i = 1; i <= ${1:-12}; i++)); do
  ( tools/debug/race.sh hunt$i 140 >/dev/null 2>&1 ) & P=$!
  sleep 60
  hung=0
  for ((t = 60; t < 132; t += 4)); do
    if [ "$(grep -E '\[GPU\] [0-9.]+ fps' logs/hunt$i.log | tail -2 | grep -c ' 0.00 fps')" = 2 ]; then hung=1; break; fi
    sleep 4
  done
  echo "run $i: $(grep -E '\[GPU\] [0-9.]+ fps' logs/hunt$i.log | tail -1 | cut -c1-30) hung=$hung"
  if [ $hung = 1 ]; then
    py -3 tools/debug/sample.py 40 50 > logs/hunt${i}_sample.txt 2>&1
    py -3 tools/debug/icalls.py 3 > logs/hunt${i}_icalls.txt 2>&1
    wait $P
    [ -f agesgt_stall.txt ] && cp agesgt_stall.txt logs/hunt${i}_stall.txt
    echo "HUNG in run $i"; exit 0
  fi
  wait $P
done
echo "no hang in $1 runs"
