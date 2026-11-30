# TH128 reconstruction handoff

Updated 2026-11-30. Goal remains 100% exact original Japanese v1.00a.
Read [workflow](RE_WORKFLOW.md), [Oracles](ORACLES.md),
[LINKED_ORACLE.md](LINKED_ORACLE.md) and [shared tools](SHARED_TOOLS.md).
Use the existing single-CPU/nice wrappers and one Wine build at a time.
Verify target, tracking and toolchain once per new session as in AGENTS.md.

Current totals come from [PROGRESS.md](PROGRESS.md), generated from canonical
ledgers. Source presence, analyzer hypotheses and diagnostic normalized diffs
carry no exact credit.

## Latest work

- `7457276`: four StageFog operators/constructor, +240 authored exact bytes.
  New primary `src/StageFogOperators.cpp`, existing StageInterp probe unchanged.
  Keeping `PackRgba` opaque produces the target ESI result pointer naturally;
  compiling its real body alongside these operators instead gives ECX and
  owners two bytes short. Original TU partition remains unknown. Do not link
  this isolated diagnostic TU together with `StageInterp.cpp` in a product.
- Four ECL argument decoders, +200 authored exact bytes, in
  `src/EclArgDecode.{cpp,hpp}` and `probes/ecl-arg-decode-context.cpp`.
  All four canonical cold complete-owner and relocation comparisons passed.
  Real `EclVmHelpers.cpp` support keeps its existing `/O2 /Oy- /GL` profile.
  Float decoders require a conditional return expression: an if/assignment
  version wrongly skipped the common float round-trip on its false path,
  despite a zero normalized diagnostic diff.
- The constructor and two VM-view decoder owners have no incoming references
  in Ghidra; their reviewed boundaries retain medium confidence.

Details, failed approaches and private evidence paths:
[knowledge base](KNOWLEDGE_BASE.md#stagefog-operations-require-an-opaque-packrgba-boundary-2026-11-30)
and its following ECL section. No shared executable inputs changed in these
batches, so only the new canonical contexts needed cold comparisons.

Rebuild only when these contexts change:

```bash
scripts/repo-python scripts/replay-exact-units.py --source src/StageFogOperators.cpp
scripts/repo-python scripts/replay-exact-units.py --source src/EclArgDecode.cpp
```

## Next useful work

```bash
scripts/repo-python scripts/wip/ctx.py
scripts/wip/casm.sh 0x004065D0 0x0045DB20 0x0041EB00 0x0045D6C0 0x0040CCF0
```

Those five timer/ANM targets total 2,664B and use `AnmVmScript.cpp` plus
`ZunTimer.cpp`; extend a real exact callee context and preserve its whole
probe. The 735B StageFog interpolator at `0x004068F0` is another candidate
for the opaque-packer finding, but its timer/private-call conventions and
source shape still need verification. ANM rectangle targets `0x004620E0`
and `0x004626B0` contain `fsincos`; do not force them with inline assembly.

Use [scripts/wip/README.md](../scripts/wip/README.md) for the short
analyze/edit/build/compare/bank loop. Only strict canonical comparisons may
enter `matches.csv`. The knowledge-base frontier table preserves previous
near matches, including the 18,784B enemy dispatcher, 13,604B ANM dispatcher
and 7,453B ECL dispatcher work that remains non-exact.

## Preserved work

The pre-existing modified `src/EclVmRun.cpp`, `src/EclVmRun.hpp` and
`probes/ecl-vm-run-context.cpp` remain untouched. Many older untracked TUs
and probes also remain in place, including `OpusWave03` and `OpusWave23`.
Inspect `git status --short --branch` before continuing; never discard them.
Private target, Wine prefix, analyzer project, `.analysis/` evidence and
`build/` outputs remain local. Do not run `git clean -fdx`.
