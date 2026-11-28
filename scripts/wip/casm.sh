#!/bin/bash
cd "$(dirname "$0")/../.."
# compact asm view: casm.sh ADDR...
for a in "$@"; do a=$(printf "%08X" $((a))); f=.analysis/decomp/$a.asm; [ -f $f ] || { mkdir -p .analysis/decomp; scripts/repo-python scripts/wip/dumpasm.py $a; }; head -1 $f; tail -n +2 $f | awk '{addr=$1; $1=""; $2=""; sub(/^  /,""); print substr(addr,5,4)": "$0}'; done
