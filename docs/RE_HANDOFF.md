# TH128 reconstruction handoff

[PROGRESS.md](PROGRESS.md) summarizes the ledgers;
[`config/matches.csv`](../config/matches.csv) is the canonical exact ledger.
The authored denominator is still provisional;
this checkout is neither 100% exact nor a linked, runtime-validated product.
Historical counts and experiments belong in [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md)
and [RE_CHECKPOINT_NOTES.md](RE_CHECKPOINT_NOTES.md), not in the live scope.

## Resume the current work

1. Inspect `git status --short --branch` and `git log -8 --oneline`.
   Preserve the pre-existing dirty `probes/ecl-vm-run-context.cpp` and
   unrelated untracked drafts. Do not infer a push from `origin/main`.
2. `0206a9a` committed the owner-first indexed accessor API. Its
   [completed audit](../.analysis/enemy-extension-opcodes/operand-owner-first/scoped-audit.txt)
   covered **29 units / eight contexts**: seven prior exact passes and 22
   legitimate frontier rejections. The baseline dispatcher was
   **18,744/18,784 B**, **835/838** fields, 525 fewer compared differences
   in 59 equal-size cases. Do not replay that scope unchanged.
3. `a9c9ca8` retains the observed `EndVmMini::SetPos464` call boundary
   and links the real setter and stage-point providers into all nine
   `EnemyExtension` recipes at their existing profiles. The
   [completed audit](../.analysis/enemy-extension-opcodes/stage-point-and-setter/scoped-audit.txt)
   verifies **50 units / seven contexts**: **39** prior exact passes,
   **11** expected frontier rejections. Do not replay unchanged.
   `EnemyExtensionData::Dispatch` is now **18,728/18,784 B**, frame
   `0x450/0x470`, **835/838** fields. The
   [primary case audit](../.analysis/enemy-extension-opcodes/stage-point-and-setter/cold-case-audit.txt)
   finds `0x111` at **191/191 B**, all **12** fields positioned, and five
   ordinary differences. Neither the case diagnostic nor the independently
   exact stage point (**69 B / nine fields**, `bf441fd`) closes dispatch.
4. `6f5212e` fixes seven case-order inversions and records the C2 branch
   and stack-color traces. The [cold switch audit](../.analysis/enemy-extension-opcodes/layout-steering/cold-whole-switch.txt)
   keeps all 360 selector bytes and 155 slot identities. Do not trade away
   the flagged-spawn shared tail to remove the four remaining inversions.
5. `bb8d38c` recovers all four physical rank-ladder spans and 24 fields
   in `0x1AD/1AE/1B0/1B1`. In the [primary cold link](../.analysis/enemy-extension-opcodes/flow-rank-output-ladders/cold-local-replay.txt),
   only ten common-exit displacements differ inside those cases. The
   dispatcher is **18,676/18,784 B**, **835/838** fields, still nonexact.
   The [scoped cold replay](../.analysis/enemy-extension-opcodes/flow-rank-output-ladders/scoped-cold.log)
   finished all seven contexts (four existing exact passes, 21 frontier
   rejections). Do not replay the same inputs unchanged.
6. `d214b45` removes the last four physical flagged-spawn entry
   inversions in the [canonical primary cold link](../.analysis/enemy-extension-opcodes/spawn-finisher-cold/cold-whole-switch.txt).
   `0x105` joins at the HP store in `0x104`, and the `0x265` call plus the
   `0x20E` EH layout survive. The owner is still **18,676/18,784 B**,
   **835/838** fields and frame **`0x450/0x470`**. The [affected cold audit](../.analysis/enemy-extension-opcodes/spawn-finisher-cold/scoped-audit.txt)
   covers seven contexts and 25 units: four existing exact passes, 21
   frontier rejections. Do not replay those inputs unchanged.
7. The matched-frame source cold-links to **18,664/18,784 B**, **836/838**
   fields, frame **`0x470`** and zero physical switch inversions. Its
   [seven-context audit](../.analysis/enemy-extension-opcodes/matched-frame-cold/scoped-audit.txt)
   confirms four existing exact passes and 21 frontier rejections. The
   primary owner agrees byte-for-byte with the private control and still
   rejects on extent. Do not replay these inputs unchanged.
8. In `a0e06ed`, the shared-exit and game-state source cold-links at
   [**18,692/18,784 B**](../.analysis/enemy-extension-opcodes/shared-exit-state-cold/cold-whole-switch.txt),
   **840/838** fields, frame **`0x470`**, zero switch-order inversions.
   `0x204/207` now reload rank, `0x1A8` supplies the setter receiver, and
   both position paths retain their getter calls. The primary comparison
   still rejects on extent. The [affected cold audit](../.analysis/enemy-extension-opcodes/shared-exit-state-cold/scoped-audit.txt)
   finished seven contexts and 25 units: four exact passes and 21 expected
   frontier rejections. Do not replay these inputs unchanged.
9. The typed camera, difficulty value ladders, and indexed shooter/motion
   changes are in `src/EnemyExtension.cpp`. The [cold primary](../.analysis/enemy-extension-opcodes/indexed-shooters-cold/cold-whole-switch.txt)
   is **18,820/18,784 B**, **838/838** fields, frame `0x470`, no inversions,
   and 166 B of absolute case-span residual. It still rejects on extent.
   The [scoped audit](../.analysis/enemy-extension-opcodes/indexed-shooters-cold/scoped-audit.txt)
   verifies seven contexts and 25 affected units: four exact passes and
   21 expected frontier rejections. Do not replay these inputs unchanged.
10. Post-`93596c5` [private layout controls](KNOWLEDGE_BASE.md#a-pan-argument-spill-changes-a-distant-branch-before-final-packing)
   restore four more shooter spans and show why changing the `0x1A0` pan
   spill changes the distant `0x265` jump width. A [combined private link](../.analysis/enemy-extension-opcodes/indexed-shooters-cohort2-direct/whole-switch.txt)
   reduces absolute case-span residual from 166 to 134 B at unchanged
   **18,820/18,784 B** and **838/838** fields. It is not canonical and
   does not close `Dispatch`. The `0x101` final-operand tail and camera
   prefix should be compared together; do not adopt the paired-mask control.
11. The new [interrupt/polar cold primary](../.analysis/enemy-extension-opcodes/interrupt-polar-cold/cold-whole-switch.txt)
    is **18,812/18,784 B**, **838/838** fields, frame `0x470`, zero order
    inversions, and 124 B of absolute case-span residual. The canonical
    comparator still rejects the dispatcher on extent. The
    [affected cold audit](../.analysis/enemy-extension-opcodes/interrupt-polar-cold/scoped-audit.txt)
    verifies seven contexts and 25 affected units: four exact passes and
    21 expected frontier rejections. Do not replay these inputs unchanged.

## Next technical decisions

- **Shared x87 exit.** The new candidate preserves both `0x1C8` getters
  and all four in `0x11B`. The [watchpoint evidence](KNOWLEDGE_BASE.md#typed-y-output-and-one-game-state-owner-remove-two-cross-owner-tradeoffs)
  identifies the earlier loss in `FgTryTailMerge`. Widening the `0x1C8`
  Y temporary avoids that merge without changing the final float value;
  the wider spill still differs from the original. The `0x265` short exit
  and private name-register assignment remain independent comparisons.
- **Matched-frame candidate.** The [paired GS traces](KNOWLEDGE_BASE.md#card-name-buffer-class-explains-the-reversed-large-stack-slots)
  explain the slot reversal. A `0x80` card-name buffer plus the real
  `0x208` call boundary gives frame `0x470`, laser `+0x7C`, card/spawn
  `+0x3F4`; the wrapper still differs. The [best private control](../.analysis/enemy-extension-opcodes/spawn-finisher-frame-hp-context/case-diff.txt)
  is **18,664/18,784 B**, **836/838** fields. It recovers the three rank
  speed spans, all seven positions in `0x104` and the short `0x265` exit.
  The cold primary confirms these layout observations. [C2 inline decision traces](KNOWLEDGE_BASE.md#flagged-spawn-order-and-the-hp-store-join-are-separate-decisions)
  separately explain the `0x265` call disappearing in the duplicated-tail
  control.
- The real viewport receiver and camera control recovers the setter's
  ESI/EBX handoff but swaps the dispatch-wide receiver and instruction
  registers and overmerges spawn tails. The typed spawn register block is
  byte-neutral. Keep those controls private; neither restores the frame.
- [Private difficulty and camera cohort](KNOWLEDGE_BASE.md#final-code-motion-not-source-getter-duplication-overcounts-difficulty-reads):
  **18,708/18,784 B**, **838/838** aggregate fields, frame `0x470`, zero
  switch-order inversions. A byte-verified `FgCodeMotion` trace explains
  the extra canonical getters; the value ladder restores the two spans
  and all ten field positions. The typed supervisor recovers the missing
  receiver field without the prior global register flip. Real providers
  establish ESI/EBX again but leave the projection 12 bytes too long.
  The [indexed successor](KNOWLEDGE_BASE.md#indexed-shooter-fields-and-motion-resets-recover-whole-layout-distances)
  restores six shooter and one reset span. The steering receiver reloads
  are still unresolved; the EDI packet convention now has a working
  private source and compiler explanation.
  The [new provider boundary](KNOWLEDGE_BASE.md#the-final-flow-pass-determines-how-much-of-the-absolute-spawn-is-shared)
  keeps `0x20B`'s ECX receiver and four positioned fields; the separate
  `EnemyShooterPolar.cpp` callee is still nonexact and TU provenance is
  unknown. The real interrupt restores all four `0x19E` registers. The
  real viewport control establishes the `this` spill but not the target
  spill slots; it remains private. For the game-state prefix, the
  [state-field audit](../.analysis/enemy-extension-opcodes/shared-exit-state-cold/state-field-audit.txt)
  puts `0x204/207` within one exit byte each after correct field replay;
  the same audit finds no local differences in `0x1A8`. `0x111` still has
  two result-slot differences and two context-load register bytes. Preserve
  the [seven steering reloads](../.analysis/enemy-extension-opcodes/steering-canonical/velocity-setter-pairs.txt)
  and the already exact position composition and dispatcher siblings.
- **Laser provider:** The [per-arm finish](KNOWLEDGE_BASE.md#per-arm-laser-completion-selects-edi-before-c2-merges-the-factory-tail)
  and normal-COFF ANM constructor recover all **244 B / 14 fields** of
  `Spawn` in a private support context. `Dispatch` is **18,788/18,784 B**
  with 98 B of case-span residual in that link. The next narrow relink is
  `interrupt-polar-packet-branches/relink-ctors.py --normal-anm-ctor --factory-small`
  under `.analysis/enemy-extension-opcodes/`: verify factory-primary
  ownership and compare all 14 fields before a single affected cold run.
  `prepare-origin.py` stages position-scheduling controls. Heavy jobs are
  serial; defer them while host memory PSI full avg10 is elevated.
- **Spawn fold:** [C2 watchpoints](../.analysis/c2-vc10-rtm/interrupt-polar-spawn-tail-watch-audit.txt)
  isolate `FgTryTailMerge` for the desired last-operand sharing and
  `FgDoCommonTailMerge` for the unwanted first-operand fold. The narrow-mask
  and explicit-frame controls do not recover the three original entries.
  The tested `0x10E` and one-coordinate `0x1C8` snapshots regressed;
  the canonical x87 exit remains as before.
- **Field identities:** The [latest inventory](../.analysis/enemy-extension-opcodes/interrupt-polar-cold/aggregate-identities.txt)
  isolates two unresolved transition-timer references and five anonymous
  angles. Their private providers resolve the identities and the
  [52 B timer body](../.analysis/enemy-extension-opcodes/interrupt-polar-transition-provider/reset-callee-audit.txt),
  but not every caller field position. Leave the shared sources unchanged
  while working on packet origin and tail layout.
- **Other large owners:** ANM [interpreter and Effect 10](../.analysis/anm-interpreter-dispatch/effect10/NEXT.md)
  (complete target manifest **458** fields; the old **436** is partial),
  [ECL runner](../.analysis/ecl-run-continuation/NEXT.md),
  [dialogue executor](../.analysis/gui-script-executor/NEXT.md), and
  [bullet EX / prepared binder](../.analysis/bullet-ex-dispatch/prepared-binder/NEXT.md).
  Laser frame and cancellation notes are in
  [line frame](../.analysis/laser-line-frame/NEXT.md),
  [infinite slot 8](../.analysis/laser-infinite-cancel-box/NEXT.md) and
  [line slot 8](../.analysis/laser-line-cancel-box/NEXT.md). These are
  frontiers except where the ledger has a complete exact match.

## Resume safely

Follow [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md),
[Oracles](ORACLES.md) and [shared tools](SHARED_TOOLS.md). Before
new target-dependent work run once:

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Use original Japanese 1.00a `resources/th128.exe`, VC10 RTM `/GL`, and the
attested local `scripts/ghidra.py` against this game's project. Keep heavy
work on CPU 0 at nice 10 through the normal lock. The linked comparator
reads retained receipts without compiling:
`scripts/repo-python scripts/compare-linked-function.py --unit NAME`.
Cold-build a missing or changed producer with `build-match-unit.py --unit NAME`;
then replay the complete affected units. `replay-exact-units.py --source`
selects primary exact owners only, not support or header consumers.
Documentation-only changes need diff review, not a cold replay.

## Storage and recovery

The 2026-12-05 cleanup removed **174** generated linked files in **43** old
private dispatcher trials, reclaiming **33.85 MiB** of allocated space.
The concrete list is `.analysis/handoff-2026-12-05/wip-cleanup-plan.tsv`;
matching trial sources, textual evidence and recent private controls remain.
For pruned WIP binaries, rebuild the selected trial before reuse. The 12-04
cleanup lists remain in `.analysis/handoff-2026-12-04*/`, and older local
archives in `.analysis/archive/` were kept. No canonical `build/match*`
outputs, private target, tools, Wine prefix or Ghidra project were removed.
Never run `git clean -fdx` here.

Git does not carry `.analysis/`, dirty work, untracked drafts or build
outputs to another checkout. Transfer only the wanted local notes and
patches through an authorized handoff; provision the pinned tools and
original target separately. Never commit private artifacts. The retained
replay-save draft is under `.analysis/owner-44e9a0/replay-select/handoff/`,
not `src/TitleFrame.cpp`.
