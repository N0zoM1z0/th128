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
  The cold owner reaches **18,784 B**, frame `0x470`, 838 aggregate
  fields, and the target selector bytes and entry order. The `0x19C`
  boss-registration bit-field read restores the **92 B** arm and
  increases correctly positioned fields from 305 to **316/838**;
  the [table audit](../.analysis/enemy-extension-opcodes/steering-lifetimes-next/boss-bitfield-cold-positioned.txt)
  still has **62/155** positioned destinations. The case-span residual
  remains 70 B, and the full comparison still rejects exhaustive linked
  fields. The whole **500 B** `0x25B` case now agrees after six fields,
  including unchanged raw branches. The **445 B** `0x25A`, **422 B**
  `0x263`, **394 B** `0x266` and common return at `+0x453C` keep their
  previous boundaries. The
  [relative spawn audit](../.analysis/enemy-extension-opcodes/curve-origin-cold/line-exit-cold/relative-audit.txt)
  verifies 18 positioned fields in 729 B and now a matching exit, with
  five stack bytes and one SIB byte remaining. All
  [362 B of `0x101`](../.analysis/enemy-extension-opcodes/curve-origin-cold/line-exit-cold/local-101.txt)
  and its three backward entry displacements still agree. Keep the
  short `0x265` exit and separate `0x20B`/`0x19E` calls.
- **Scoped replay:** [seven directly affected contexts / 25 units](../.analysis/enemy-extension-opcodes/infinite-moving-x-next/scoped-cold.log)
  for the `src/EnemyExtension.cpp` change: [all five accepted owners stay
  exact](../.analysis/enemy-extension-opcodes/infinite-moving-x-next/final-gate.txt),
  and the 20 frontiers still reject. Full dispatcher cold/private parity
  covers 18,784 raw bytes, the physical tables and 838 field records. The
  curve initializer also retains its 1,566 B/28-field comparison and 18 B
  callback. No exact ledger changes.
- **Item pickup `0x00429120`:** `src/ItemWave1.cpp` now calls the real
  rank, option, popup and sound providers. The
  [item cohort](../.analysis/enemy-extension-opcodes/popup-provider-cut/maintained-item-231-audit.txt)
  reaches **231 B**, 18/19 positioned fields; two clamp paths still
  differ. Only [the shutdown consumer](../.analysis/enemy-extension-opcodes/popup-provider-cut/shutdown-item-field-parity.txt)
  was cold-replayed and its frontier body is unchanged after field
  replay. The item is a source mapping, not an exact unit.
- **Infinite initializer `0x0042D550`:** the [493/540 B cold owner](../.analysis/enemy-extension-opcodes/infinite-moving-x-next/launch-tail-parity.txt)
  retains two secondary-VM flag updates and two distance reads. The
  line initializer's 766 B body is unchanged. Recover the aligned frame
  and containing-object reload before the second flags update next.
- **Curve initializer `0x0042F100`:** sharing the packet angle between
  the motion store and velocity setup positions the second polar call at
  `+0x238`. The first 12 calls are now positioned. Within the first 259 B,
  only two resource stack references differ after replaying eight fields;
  the [61 B second-polar region](../.analysis/enemy-extension-opcodes/curve-tail-cold/polar-and-sampler-cold/second-polar-target-gate.txt)
  still has 11 register and stack differences. The whole **1,566/1,570 B**
  contribution remains a frontier. The [four-context replay](../.analysis/enemy-extension-opcodes/curve-tail-cold/polar-and-sampler-cold/scoped-replay.log)
  kept the 244 B factory exact. Preserve the guarded first sample when
  investigating the shifted clone and sampler tail.

```bash
git status --short --branch
git log -6 --oneline
tail -30 .analysis/enemy-extension-opcodes/infinite-moving-x-next/scoped-cold.log
```

Preserve the pre-existing dirty `probes/ecl-vm-run-context.cpp` and
unrelated untracked source/probe drafts; do not stage them. No push was
performed for these checkpoints.

## Useful next checks

- **Line packet:** preserve the 445 B boundary. Writing `sound` before
  `field374` fixes the last four bytes in the 180 B
  [packet tail](../.analysis/enemy-extension-opcodes/curve-origin-cold/line-exit-cold/line-tail-exchange-private-gate.txt)
  without moving any fields or tables. The depth compare still precedes
  the command copy. Binding the origin early fixes the ordering but
  merges both branches' stores. The [moving-path audit](../.analysis/enemy-extension-opcodes/infinite-moving-x-next/cold-line-regions.txt)
  also shows all 71 B after the initial offset LEA agree; the candidate
  computes that LEA before JNZ instead of in the moving branch. Recover
  the depth and branch-local address lifetimes without moving the tail.
- **Popup and options:** the genuine `UpdateAnmVmArray` call to the
  ANM interpreter recovers the indicator's ECX/EAX inputs with the real
  rebuild and item owners linked. The
  [private cohort](KNOWLEDGE_BASE.md#anm-interpolation-restores-the-indicator-call-abi-with-the-real-option-rebuild)
  matches the 33 B `0x217` and the first 117 B of `CreateIndicatorVm`;
  the indicator still calls world-head registration with the wrong ABI.
  The target's 20 B `AnmManager::UpdateVm` wrapper, not the trial's 5 B
  tail jump, is the next useful boundary to compare. Keep the real
  providers; none of these trials changed the canonical recipe.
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
  from their destination sets. The [full arm audit](../.analysis/enemy-extension-opcodes/curve-origin-cold/line-tail-cold/steering-141-owner-audit.txt)
  isolates five missing reloads in this case and 13 swapped stack bytes;
  the getter, threshold and endpoint instructions otherwise agree.
- **Health marker (`0x1AB`):** a typed GUI base with the original
  callee-clean boundary recovers the [44 B setter](KNOWLEDGE_BASE.md#the-health-marker-setter-needs-a-typed-gui-base)
  in the actual dispatcher link. The private caller is 80/78 B and still
  stages two outgoing arguments after the column getter. The pan arm
  `0x1A0` has the same outgoing-slot ordering problem. No canonical
  integration; table-position counts are unchanged.
- **Field identities:** the [baseline inventory](../.analysis/enemy-extension-opcodes/interrupt-polar-cold/aggregate-identities.txt)
  isolated two unresolved transition-timer calls and five anonymous angle
  constants. Private links recover their identities and the 52 B timer
  body, not all positions. Keep the shared providers unchanged unless
  ready to verify their known consumers. Aggregate counts aren't exact
  evidence.
- **GUI calc `0x004210B0`:** `src/GuiCalc.cpp` is the genuine dialogue
  executor caller, now a **5,046/5,438 B** frontier with 89 fields. The
  [ring audit](../.analysis/gui-calc-owner/arguments-and-ring/distance-arms-audit.txt)
  verifies both distance comparisons. The
  [opacity audit](../.analysis/gui-calc-owner/dialogue-release/opacity-cold-shape.txt)
  restores the separate alpha stores and early binary32 rounding;
  stack operands still differ. A real layer-30 caller recovers a
  `CreateVm` argument but regresses the executor. A genuine [menu UI-tail
  control](KNOWLEDGE_BASE.md#the-menu-ui-tail-path-keeps-all-four-createvm-stack-words-live)
  also restores the full stack ABI, but regresses both menu and executor.
  Keep these controls out of the
  canonical cohort. The [real registration cohort](../.analysis/gui-calc-owner/dialogue-release/peer-comparison-final.txt)
  reproduces the 121 B initializer, 92 B chain helper, and 7 B callback;
  it recovers ESP alignment in calc but moves the executor to 6,232 B.
  Keep that cohort private while comparing the seven ring result slots. Use
  `scripts/repo-python scripts/compare-linked-function.py --unit gui-calc`.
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
