#!/bin/bash
# Serialized quick non-LTCG COFF compile for experiments: cl.sh SRC OUT.obj [flags...]
cd "$(dirname "$0")/../.."
exec 9>.analysis/wine-build.lock; flock 9
scripts/compile-probe.sh "$@"
