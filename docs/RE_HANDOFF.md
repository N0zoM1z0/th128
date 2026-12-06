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
  The [special-packet cold link](../.analysis/enemy-extension-opcodes/curve-origin-cold/special-cold/canonical-whole-switch.txt)
  has **18,788/18,784 B**, frame `0x470`, **838/838 aggregate fields**,
  all 360 selector bytes, all 155 entries in target order, and 94 B of
  absolute case-span residual. The full comparison still rejects. The
  `0x266` special-laser arm retains its 394 B span and has only two
  ordinary differences before the final jump after replaying six fields.
  Its unmodified exit displacement is four bytes long. Reading
  the opcode directly recovers the EAX/ECX split and leaves two stack-slot
  differences in the first 114 B of `0x141/143`, down from 18.
  `0x110` now has the target's world path first: its first 73 B agree
  locally, with four fields and the exit verified. Only 67 bytes inside
  that case changed. The raw factory path still leaves `0x110` at 129/130 B.
  The [resource-order change](KNOWLEDGE_BASE.md#resolving-the-animation-resource-first-improves-two-dispatcher-arms)
  leaves two ordinary differences in `0x112` with all five fields in
  position. All [362 bytes in `0x101`](../.analysis/enemy-extension-opcodes/curve-origin-cold/special-cold/private-local-101.txt)
  still agree after replaying its five call fields. Its three backward jumps
  retain the exact displacements to the literal, frame and negative
  entries in `0x100/118`, whose body still differs at 725/729 B. This is
  not a whole-function match. `0x10E`, `0x104` and `0x20E` keep their
  spans. Keep the short `0x265` exit and separate `0x20B`/`0x19E` calls.
- **The affected replay is complete.** The [special-packet replay](../.analysis/enemy-extension-opcodes/curve-origin-cold/special-cold/scoped-replay.log)
  covered all 7 contexts / 25 units consuming `EnemyExtension.cpp`: five
  exact owners pass and 20 frontiers remain rejected.
  [Artifact parity](../.analysis/enemy-extension-opcodes/curve-origin-cold/special-cold/private-parity.txt)
  verifies all 18,788 dispatcher bytes, 838 fields, and the physical tables
  against the private trial. No exact ledger changes.
- **Curve initializer `0x0042F100`:** the endpoint byte pair and resource
  lookup order position the first 11 calls. Within the first 259 B, only
  two resource stack references differ after replaying eight fields.
  The clone loop still agrees for 118/123 B; the whole **1,561/1,570 B**
  owner is a frontier. See the [prefix comparison](../.analysis/enemy-extension-opcodes/curve-tail-cold/initializer-endpoint-bytes-audit.txt)
  and the [affected replay](../.analysis/enemy-extension-opcodes/curve-tail-cold/endpoint-cold/scoped-replay.log).

```bash
git status --short --branch
git log -6 --oneline
tail -30 .analysis/enemy-extension-opcodes/curve-origin-cold/special-cold/scoped-replay.log
```

Preserve the pre-existing dirty `probes/ecl-vm-run-context.cpp` and
unrelated untracked source/probe drafts; do not stage them. No push was
performed for these checkpoints.

## Useful next checks

- **Spawn operands:** the [local tagged pop](KNOWLEDGE_BASE.md#local-tagged-payload-keeps-the-spawn-gains-without-the-mesh-eh-stores)
  avoids the remote EH regression. Its remaining spawn differences are
  three commuted base/index encodings in `0x10E`, one in `0x104`, and three
  reloads from the `+0x14` instead of `+0x18` instruction slot. The
  [separate payload and tag offsets](KNOWLEDGE_BASE.md#separate-payload-and-tag-offsets-recover-the-three-shared-spawn-entries)
  recover all three shared destinations. Preserve the complete `0x101`
  bytes while fixing the `0x100/118` projection and shared decode.
- **Laser origin and exit:** the maintained special-packet change aligns
  the first **88 B** of `0x263`, through the copy, but leaves that arm
  at 423/422 B with an extra depth-address `LEA`. The private branch-local
  reference control matches 113/114 B, then differs at the fixed-path Z
  load. The [operand trace](../.analysis/enemy-extension-opcodes/curve-tail-cold/endpoint-cold/curve-depth-dependency-audit.txt)
  ties compare/copy order to whether the depth index shares the copy
  count register. Recover each origin path without regressing `0x266`.
  The [exit span audit](../.analysis/enemy-extension-opcodes/curve-origin-cold/special-exit-span-audit.txt)
  accounts for the four bytes in `0x263` and the three circle-cancel arms;
  compare the real `CancelInCircle` provider's ABI before changing source.
- **Viewport and steering:** a [private genuine-caller link](KNOWLEDGE_BASE.md#genuine-viewport-callers-align-all-relative-spawn-fields)
  aligns all 18 fields in the **729 B** relative spawn arm, leaving six
  ordinary byte differences plus one mapped exit displacement. The shared
  frame/negative/literal paths agree for 114 B, and `0x101` remains locally
  equal. Do not substitute that link for the maintained context. The saved
  instruction slot and `0x1C8` Y spill remain open. In the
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
