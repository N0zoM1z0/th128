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
4. The steering-order checkpoint's only source change is in
   `src/EnemyExtension.cpp`. Its [scoped cold replay](../.analysis/enemy-extension-opcodes/layout-steering/scoped-cold.log)
   covers 25 units in seven affected contexts: four existing exact passes
   and 21 frontier rejections. Do not rebuild this scope unchanged.

## Next technical decisions

- **Dispatcher `0x00417FF0`:** the cold [switch audit](../.analysis/enemy-extension-opcodes/layout-steering/cold-whole-switch.txt)
  keeps the 360 selector bytes and 155 slot identities, removes seven of
  eleven physical-order inversions by moving `0x138/139`, and leaves the
  owner at **18,728/18,784 B** and **835/838** fields. Do not trade away
  the flagged-spawn shared tail to remove the four remaining inversions.
- **Trace allocation and shared exits before changing source.** The
  [VC10 C2 findings](KNOWLEDGE_BASE.md#enemy-dispatch-vc10-c2-layout-and-encoding)
  explain `0x265`'s branch growth and the two major stack colors. The real
  viewport receiver and camera trial recovers the setter's ESI/EBX
  handoff but swaps the dispatch-wide receiver and instruction registers
  and overmerges spawn tails. Keep it private. Next isolate the
  original spawn packet/EX operand lifetimes and the `0x11B` exit cohort.
- The [rank-load inventory](../.analysis/enemy-extension-opcodes/operand-owner-first/rank-absolute-loads.txt)
  still shows the missing post-store reloads in `0x204/207`; grouped operands
  did not recover either. `0x111` still has two result-slot differences,
  two context-load register bytes and its common-exit displacement. Preserve
  the [seven steering reloads](../.analysis/enemy-extension-opcodes/steering-canonical/velocity-setter-pairs.txt)
  and the already exact position composition and dispatcher siblings.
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
