# TH128 reconstruction handoff

Use [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md),
[Oracles](ORACLES.md) and [shared tools](SHARED_TOOLS.md).
[`config/matches.csv`](../config/matches.csv) is the exact ledger and
[PROGRESS.md](PROGRESS.md) is generated from the ledgers. This is not yet a
linked, runtime-validated product. Historical sizes, traces and failed source
shapes are in [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) and
[RE_CHECKPOINT_NOTES.md](RE_CHECKPOINT_NOTES.md), not current baseline claims.

## Current checkout

- **`GlwLaserMgr::Spawn` (`0x0042A400`) is exact.** The cold canonical
  `enemy-laser-spawn-packet` comparison verifies the complete **244-byte**
  primary PDB contribution, including its four-slot table, all **14**
  linked fields, and zero differences. The recipe keeps the real laser
  constructors and the normal-COFF `AnmVm::AnmVm` boundary. The compiler
  explanation is [here](KNOWLEDGE_BASE.md#per-arm-laser-completion-selects-edi-before-c2-merges-the-factory-tail);
  the [promotion check](../.analysis/enemy-extension-opcodes/laser-factory-abi-cold/factory-promoted-check.json)
  agrees with the pre-promotion comparison.
- **`EnemyExtensionData::Dispatch` (`0x00417FF0`) is still a frontier.**
  The current [canonical cold link](../.analysis/enemy-extension-opcodes/laser-factory-abi-cold/cold-whole-switch.txt)
  has **18,788/18,784 B**, frame `0x470`, **838/838 aggregate fields**,
  all 360 selector bytes, all 155 entries in target order, and 98 B of
  absolute case-span residual. The oracle rejects the complete extent.
  This is not just four differing bytes. The four laser calls now carry
  packet EDI, but the [residual inventory](../.analysis/enemy-extension-opcodes/laser-factory-abi-cold/residual-review.txt)
  still finds position and code differences. Keep the short `0x265` exit
  and the separate positioned `0x20B` and `0x19E` calls.
- **The affected replay is complete.** The [audit](../.analysis/enemy-extension-opcodes/laser-factory-abi-cold/scoped-audit.txt)
  covers only the 11 contexts / 29 units that consume `GuiLaserWave.cpp`:
  eight retained exact matches, one new exact factory match, and 20
  expected frontier rejections. Do not replay these unchanged inputs.

```bash
git status --short --branch
git log -6 --oneline
tail -30 .analysis/enemy-extension-opcodes/laser-factory-abi-cold/replay.log
```

Preserve the pre-existing dirty `probes/ecl-vm-run-context.cpp` and
unrelated untracked source/probe drafts; do not stage them. No push was
performed for these checkpoints.

## Useful next checks

- **Laser origin scheduling:** the [field/branch coordinate audit](../.analysis/enemy-extension-opcodes/interrupt-polar-packet-branches-normal-anm-ctor/laser-field-deltas.txt)
  covers all four packet cases. The branch-scoped reference control gets
  the target branch arms, joins and all call positions; the depth
  comparison still moves nine bytes
  relative to the `REP MOVSD`. The staged, not-yet-run `laser-schedule`
  trace brackets `Schedule` at C2 RVAs `0x5B34B` and `0x5B350`. The
  prepared controls in
  `.analysis/enemy-extension-opcodes/laser-factory-abi-cold/prepare-position-order.py`
  vary the depth snapshot and reuse the actual volley vector sum.
- **Spawn and steering:** `0x101` should share only the last operand
  paths with `0x100/118`. [Watchpoints](../.analysis/c2-vc10-rtm/interrupt-polar-spawn-tail-watch-audit.txt)
  distinguish the useful `FgTryTailMerge` rewiring from the unwanted
  `FgDoCommonTailMerge` of the first two decodes. The viewport ESI/EBX
  control leaves spill/layout differences. The seven steering receiver
  reloads and the `0x1C8` Y spill remain separate open problems.
- **Field identities:** the [baseline inventory](../.analysis/enemy-extension-opcodes/interrupt-polar-cold/aggregate-identities.txt)
  isolated two unresolved transition-timer calls and five anonymous angle
  constants. Private links recover their identities and the 52 B timer
  body, not all positions. Keep the shared providers unchanged unless
  ready to verify their known consumers. Aggregate counts aren't exact
  evidence.
- **Other handoffs:** [ANM interpreter/Effect 10](../.analysis/anm-interpreter-dispatch/effect10/NEXT.md),
  [ECL runner](../.analysis/ecl-run-continuation/NEXT.md),
  [dialogue executor](../.analysis/gui-script-executor/NEXT.md), and
  [bullet EX / prepared binder](../.analysis/bullet-ex-dispatch/prepared-binder/NEXT.md).

The pending narrow scheduler probe is:

```bash
env -u WINEPREFIX -u TH128_WINEPREFIX TH128_TRACE_FLOW=laser-schedule \
  taskset -c 0 nice -n 19 scripts/repo-python \
  .analysis/c2-vc10-rtm/trace-link.py laser-factory-abi-cold 49408
```

Compare its linked dispatcher to the ordinary cold owner before using
any trace as evidence. Before new target-dependent work, run once per
session:

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Use the original JP 1.00a `resources/th128.exe`, VC10 RTM `/GL`, and the
attested local `scripts/ghidra.py`. Keep compiler, Ghidra and debugger
jobs serial, on CPU 0 at nice 19, through the existing heavy-tool lock.
Check memory pressure before starting a heavy job. A retained receipt can
be checked without compiling:

```bash
scripts/repo-python scripts/compare-linked-function.py --unit enemy-laser-spawn-packet
scripts/repo-python scripts/compare-linked-function.py --unit enemy-extension-dispatch
```

`build-match-unit.py --unit NAME` cold-builds a missing or changed selected
context. Include known consumers of changes to shared inputs.
`replay-exact-units.py --source` selects primary exact owners only, not
support/header consumers. Documentation-only changes need diff review.

## Storage and recovery

The handoff cleanup removed **184** generated `.exe`, `.pdb` and primary
`.obj` outputs from **62** retired dispatcher trials, reclaiming **43.20
MiB** allocated. The inventory and result are in
`.analysis/handoff-2026-12-05-transfer/`. Earlier cleanup records are in
`.analysis/handoff-2026-12-0*/`. Trial sources, logs, MAP text, current
controls, support objects, canonical `build/match*` artifacts, original
input, tools, Wine prefix and Ghidra project were kept. Rebuild a selected
pruned trial if its old analysis command needs an executable. Never run
`git clean -fdx` here.

Git doesn't transfer `.analysis/`, dirty files, untracked drafts or build
outputs. Transfer only necessary local notes/evidence and patches by an
approved route; provision the pinned tools and original executable
separately. Never commit private artifacts. The retained replay-save draft
is under `.analysis/owner-44e9a0/replay-select/handoff/`, not
`src/TitleFrame.cpp`.
