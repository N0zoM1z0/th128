#!/bin/bash
# bank.sh TU  -- integrates .analysis/pending/TU.toml + TU.tsv (unit\tmodule\tconv\tsig\tnotes)
set -e
cd "$(dirname "$0")/../.."
TU=$1; T=.analysis/pending/$TU.toml; S=.analysis/pending/$TU.tsv
units=$(grep -o '^\[units\.[^]]*' $T | sed 's/\[units\.//')
for u in $units; do grep -q "^\[units\.$u\]" config/match-units.toml && { echo "dup unit $u"; exit 1; }; done
cat $T >> config/match-units.toml
while IFS=$'\t' read -r u m c sig n; do
  [ -z "$u" ] && continue
  scripts/repo-python scripts/record-source.py "$u" --module "$m" --convention "$c" --signature "$sig" --boundary target-exact --notes "$n" >/dev/null
done < $S
first=$(echo $units | awk '{print $1}')
exec 9>.analysis/wine-build.lock; flock 9
scripts/repo-python scripts/build-match-unit.py --unit $first >/dev/null
flock -u 9
ok=(); bad=()
for u in $units; do
  if scripts/repo-python scripts/compare-linked-function.py --unit $u > .analysis/pending/$u.result.json 2>&1; then ok+=($u); else bad+=($u); fi
done
echo "exact: ${ok[*]}"; echo "FAILED: ${bad[*]}"
[ ${#bad[@]} -eq 0 ] || exit 2
while IFS=$'\t' read -r u m c sig n; do
  [ -z "$u" ] && continue
  sz=$(python3 -c "import tomllib;print(tomllib.load(open('config/match-units.toml','rb'))['units']['$u']['size'])")
  scripts/repo-python scripts/record-source.py "$u" --module "$m" --convention "$c" --signature "$sig" --boundary target-exact --notes "$n" --exact "linked-pe cold replay exact match (${sz}B)" >/dev/null
done < $S
echo banked $TU
