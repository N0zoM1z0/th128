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
  The [world-first cold link](../.analysis/enemy-extension-opcodes/animation-world-first-cold/cold-whole-switch.txt)
  has **18,788/18,784 B**, frame `0x470`, **838/838 aggregate fields**,
  all 360 selector bytes, all 155 entries in target order, and 104 B of
  absolute case-span residual. The full comparison still rejects. Reading
  the opcode directly recovers the EAX/ECX split and leaves two stack-slot
  differences in the first 114 B of `0x141/143`, down from 18.
  `0x110` now has the target's world path first: its first 73 B agree
  locally, with four fields and the exit verified. Only 67 bytes inside
  that case changed. The raw factory path still leaves `0x110` at 129/130 B.
  The [resource-order change](KNOWLEDGE_BASE.md#resolving-the-animation-resource-first-improves-two-dispatcher-arms)
  leaves two ordinary differences in `0x112` with all five fields in
  position. The [316 B `0x101` prefix](../.analysis/enemy-extension-opcodes/opcode-read-field-cold/spawn-head-audit.txt)
  still has two SIB differences and all five positioned fields; its final
  operand joins at the wrong entry. `0x10E`, `0x104` and `0x20E` are
  unchanged. Keep the short `0x265` exit and the separate `0x20B`/`0x19E` calls.
- **The affected replay is complete.** The [world-first replay](../.analysis/enemy-extension-opcodes/animation-world-first-cold/replay.log)
  covered all 7 contexts / 25 units consuming `EnemyExtension.cpp`: five
  exact owners pass and 20 frontiers remain rejected.
  [Artifact parity](../.analysis/enemy-extension-opcodes/animation-world-first-cold/dispatcher-private-parity.txt)
  verifies the maintained dispatcher against its private trial, including
  the full contribution and linked field inventory. No exact ledger changes.

```bash
git status --short --branch
git log -6 --oneline
tail -30 .analysis/enemy-extension-opcodes/animation-world-first-cold/replay.log
```

Preserve the pre-existing dirty `probes/ecl-vm-run-context.cpp` and
unrelated untracked source/probe drafts; do not stage them. No push was
performed for these checkpoints.

## Useful next checks

- **Spawn operands:** the [local tagged pop](KNOWLEDGE_BASE.md#local-tagged-payload-keeps-the-spawn-gains-without-the-mesh-eh-stores)
  avoids the remote EH regression. Its remaining spawn differences are
  three commuted base/index encodings in `0x10E`, one in `0x104`, and three
  reloads from the `+0x14` instead of `+0x18` instruction slot. The two
  regular spawn arms still share the last operand's whole mask branch
  rather than its three destinations. In the result-form control,
  [both pop loads already have opposite SIB roles after register allocation](../.analysis/enemy-extension-opcodes/animation-world-first-cold/spawn-last-sib-phase-summary.txt).
  Inspect address formation before allocation; changing evaluation order
  of the mask or the spelling of the pointer sum did not help.
- **Laser origin scheduling:** the [completed trace and controls](KNOWLEDGE_BASE.md#the-scheduler-reverses-one-laser-copycompare-pair)
  locate the copy/compare reversal in C2 `Schedule`. The target issues
  `FCOMP` before `REP MOVSD` only in `0x263`; the maintained link does it
  only in `0x25A`. Moving a source boolean around the copy did not fix
  it. Keep branch and call coordinates while recovering the scaled depth
  address and x87 operand order.
- **Spawn and steering:** `0x101` should share only the last operand
  paths with `0x100/118`. [Watchpoints](../.analysis/c2-vc10-rtm/interrupt-polar-spawn-tail-watch-audit.txt)
  distinguish the useful `FgTryTailMerge` rewiring from the unwanted
  `FgDoCommonTailMerge` of the first two decodes. The [viewport controls](KNOWLEDGE_BASE.md#the-viewports-dynamic-caller-and-camera-provider-fix-different-parts-of-its-abi)
  recover the setter's ESI/EBX ABI through real rendering callers. The
  projected world-coordinate control aligns all seven early call fields
  but still has a 24 B case-span excess. Neither variant is maintained.
  The `_instruction` slot and `0x1C8` Y spill remain open. In the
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
