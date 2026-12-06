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
  The [joint cold link](../.analysis/enemy-extension-opcodes/curve-origin-cold/joint-context-cold/dispatcher/whole-switch.txt)
  reaches **18,784 B**, frame `0x470`, 838 aggregate fields, and the
  target selector bytes and entry order. Case-span residual is 72 B.
  The full comparison still rejects exhaustive linked fields; equal
  size and field count are not exactness. The genuine renderer and
  cancel callers recover all **422 B** of `0x263` and **394 B** of
  `0x266` after positioned fields, including their raw jumps. The four
  circle-cancel arms agree in full. The [relative spawn audit](../.analysis/enemy-extension-opcodes/curve-origin-cold/joint-context-cold/dispatcher/relative-audit.txt)
  verifies 18 positioned fields in 729 B, with five ordinary stack-slot
  differences and one exit displacement one byte too far. All
  [362 B of `0x101`](../.analysis/enemy-extension-opcodes/curve-origin-cold/joint-context-cold/dispatcher/local-101.txt)
  and the three backward entry displacements still agree. Keep the
  short `0x265` exit and separate `0x20B`/`0x19E` calls.
- **The affected replay is complete.** The [dispatcher replay](../.analysis/enemy-extension-opcodes/curve-origin-cold/joint-context-cold/dispatcher/scoped-replay.log)
  and [remaining consumers](../.analysis/enemy-extension-opcodes/curve-origin-cold/joint-context-cold/other/scoped-replay.log)
  covered only the 16 direct contexts / 66 units consuming the changed
  sources and recipe. All 41 exact owners pass; 25 units remain frontiers.
  [Artifact parity](../.analysis/enemy-extension-opcodes/curve-origin-cold/joint-context-cold/dispatcher/private-parity.txt)
  verifies all 18,784 bytes and 838 fields against the private trial by
  replaying only 127 moved diagnostic anchors. No ledger changes.
- **Curve initializer `0x0042F100`:** the endpoint byte pair and resource
  lookup order position the first 11 calls. Within the first 259 B, only
  two resource stack references differ after replaying eight fields.
  The clone loop still agrees for 118/123 B; the whole **1,561/1,570 B**
  owner is a frontier. See the [prefix comparison](../.analysis/enemy-extension-opcodes/curve-tail-cold/initializer-endpoint-bytes-audit.txt)
  and the [affected replay](../.analysis/enemy-extension-opcodes/curve-tail-cold/endpoint-cold/scoped-replay.log).

```bash
git status --short --branch
git log -6 --oneline
tail -30 .analysis/enemy-extension-opcodes/curve-origin-cold/joint-context-cold/other/scoped-replay.log
```

Preserve the pre-existing dirty `probes/ecl-vm-run-context.cpp` and
unrelated untracked source/probe drafts; do not stage them. No push was
performed for these checkpoints.

## Useful next checks

- **Line packet and exit:** the [cold coordinate audit](../.analysis/enemy-extension-opcodes/curve-origin-cold/joint-context-cold/dispatcher/line-to-exit-drift.txt)
  isolates the one-byte shared-return drift to `0x25A` (446/445 B).
  Thirty-seven following mapped cases have the target length but start
  one byte late. Recover line origin lifetimes rather than changing the
  return or table padding. Avoid sharing its helper with all four arms.
  `0x25B` has 24 ordinary differences and no exit difference in the joint
  link. The cancel-only context widens `0x265`; the maintained joint
  source keeps it short without deleting `0x11B` work.
- **Spawn and output slots:** the [slot cohort](../.analysis/enemy-extension-opcodes/curve-origin-cold/joint-context-cold/dispatcher/stack-slot-use-cohorts.txt)
  ties the relative projection's remaining ordinary differences to the
  saved instruction and scratch slots at `+0x14/+0x18`, not to operand
  arithmetic. `0x11B` fallback uses a separate wrong slot; `0x1C8`'s Y
  still spills as a qword. Preserve the four getter calls in `0x11B`,
  the two in `0x1C8`, and the shared continuations into `0x101`.
- **Steering:** `0x141/143` remains 650/668 B. In the
  [steering trace](KNOWLEDGE_BASE.md#steering-velocity-setters-publish-an-eax-preserving-register-summary),
  a memory reload survives register allocation but `MscClean` forwards it
  to a self-copy and removes it. All 14 lowered setter calls exclude EAX
  from their destination sets. The target keeps all seven reloads.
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

Before new target-dependent work, run once per session:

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
