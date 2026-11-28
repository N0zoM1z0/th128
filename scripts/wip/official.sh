#!/bin/bash
# Serialized official build+compare: official.sh UNIT [UNIT...]  (first unit's context is built)
cd "$(dirname "$0")/../.."
exec 9>.analysis/wine-build.lock; flock 9
scripts/repo-python scripts/build-match-unit.py --unit "$1" >/dev/null || exit 1
flock -u 9
for u in "$@"; do scripts/repo-python scripts/compare-linked-function.py --unit "$u" 2>&1 | tail -3; done
