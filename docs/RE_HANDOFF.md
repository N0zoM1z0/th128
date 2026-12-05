# TH128 reconstruction handoff

Start with [PROGRESS.md](PROGRESS.md) and [matches.csv](../config/matches.csv).
They report exact coverage, not a verified native game. A source mapping,
passing caller, private partial match, or receipt by itself grants no exact
credit. This checkout is not 100% exact.

## Resume safely

1. Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md), [Oracles](ORACLES.md),
   and [shared tools](SHARED_TOOLS.md). Inspect `git status --short --branch`
   and `git log -8 --oneline`. `origin/main` is a local tracking ref, not
   evidence that a commit was pushed.
2. Preserve the dirty `probes/ecl-vm-run-context.cpp` and unrelated untracked
   drafts. The replay-save draft and caller patch are still under
   `.analysis/owner-44e9a0/replay-select/handoff/`, not `src/TitleFrame.cpp`.
3. Before target-dependent work, run once:

   ```bash
   scripts/repo-python scripts/verify-target.py
   scripts/repo-python scripts/validate-tracking.py --require-target
   scripts/repo-python scripts/verify-toolchain.py --check
   ```

Use original JP TH12.8 v1.00a `resources/th128.exe` (752,640 bytes, SHA-256
`ba515750ece845b56640fe440592fc39ebb7bdd1ed87c541b67a19b148e767d4`), VC10
RTM (`cl 16.00.30319.01`, `link 10.00.30319.01`), and direct target-attested
`./scripts/ghidra.py`. Keep `/GL` in LTCG owners. Run heavy work on CPU 0
with `taskset -c 0 nice -n 10`; the Ghidra heap is 768 MiB. Do not start
a second producer for a context already being replayed.

## Checkpoint status

Use the actual logs and current receipts rather than assuming a recorded PID
is still live. To inspect the completed line-frame scope:

```bash
grep -E '^(scope build|PASS exact|DONE|BUILD-FAIL)' .analysis/laser-line-frame/scoped-cold.log | tail -18
```

- **Line laser frame `0x0042BB10`:** source frontier **1,309/1,330 B**,
  **40/41** fields, aligned frame `0x14/0x24`. The direct virtual form
  recovers 155 raw bytes of the EX dispatch, not the full owner. All 12
  previously exact consumers of `OpusWave20.hpp` passed cold. The replay
  also compared 21 existing frontiers, all still rejected. Use the
  [line evidence and resume notes](../.analysis/laser-line-frame/NEXT.md).
- **External texture cache `0x00465680`:** promoted **231 B / 13 fields**,
  zero differences. The affected replay passed all 96 existing exact units
  and checked 50 frontiers across 31 contexts. See the
  [audit](../.analysis/exact-near-owners/cache-store/handoff-replay-audit.txt).
  Do not rerun these passing contexts unless their inputs change. The
  caller `LoadAnm` remains **511/515 B**, with 16 of 22 fields positioned;
  its optimized backedge removes the physical loop-top null test.
- **Prepared binder `0x004595F0`:** the low-word file ID transfer and
  the `bullet-bind-prepared-animation` frontier are checkpointed. Four
  existing exact units passed and 23 frontiers were compared across nine
  affected contexts, including `LaserLaunch`. The candidate is **233/246 B**,
  with four fields but the wrong prologue; its 87-byte matching subspan
  is not an exact owner. See the
  [audit](../.analysis/bullet-ex-dispatch/prepared-binder/handoff-replay-audit.txt).

- **Enemy position composition `0x00416030`:** strict cold match of **300 B**
  and both fields. The shared definition now lives in `EnemyFrameMotion.cpp`.
  The [split replay](../.analysis/enemy-extension-opcodes/motion-publish-real-compose/split-audit.txt)
  passed all 12 affected exact units and checked 38 still-rejected frontiers
  across 20 contexts. The dispatcher now calls the real 300B owner at all
  six sites. StepPosition and ApplyPosition remain separate frontiers.

- **Stage screen point `0x00426F40`:** full **69 B / nine fields** exact,
  including the named cache and lazy guard. The [two-unit cold audit](../.analysis/enemy-extension-opcodes/stage-point-inline-cache/cold-audit.txt)
  also protects the existing stage timer. The dispatcher still needs to
  link this real provider at `0x00418D75`.

## Next hard owners

Sizes are candidate/target. Reapply focused changes to current source, not
entire old variant TUs. Unreviewed fields and provider ABIs remain unresolved.

| Owner | Evidence and next decision |
| --- | --- |
| Enemy extension `0x00417FF0` | Cold **18,744/18,784 B**, frame `0x450/0x470`, **835/838** fields. The owner-first accessor edits are in the worktree. The [primary cold body](../.analysis/enemy-extension-opcodes/operand-owner-first/cold-owner-reproduction.txt) reproduces the private candidate with 525 fewer differences across 59 equal-size cases, and all seven existing exact comparisons have passed so far. Finish the [active scoped replay](../.analysis/enemy-extension-opcodes/operand-owner-first/scoped-cold.log) before committing; do not duplicate it. The [real point/setter trial](../.analysis/enemy-extension-opcodes/stage-point-live/cases-verify.txt) has `0x111` **191/191 B**, all 12 fields and five ordinary differences. `0x202/203` rank stores and the [seven steering reloads](../.analysis/enemy-extension-opcodes/steering-canonical/velocity-setter-pairs.txt) remain separate. |
| ANM interpreter `0x00459D90` | **13,772/13,604 B**, **434/458** linked fields. The private typed/symbolic draft is **13,796 B / 456 fields**; geometry paths still merge three allocation calls into one. The child-spawn draft is **274/266 B**. Maintain the exact Effect 10 draw callback when testing Start, Update, or shared layouts. `.analysis/anm-interpreter-dispatch/effect10/NEXT.md` |
| Bullet shoot-one `0x004091F0` and EX `0x00409A90` | **2,196/2,196 B** and **3,808/3,680 B**. Shoot-one still passes the shooter in the wrong place and has 21 of 73 field positions. Follow the real volley, prepared binder, and reset-cancel graph before changing ABI. `.analysis/bullet-ex-dispatch/NEXT.md` and `.analysis/bullet-ex-followup/NEXT.md` |
| Laser launch and frame | `LaserLaunch.cpp` has both real slot-3 callers: line **766/823 B** and infinite **487/540 B**. The line frame is a frontier; keep its EX prefix while fixing the countdown, polar receiver and scratch frame. Infinite slot 4 (`0x0042D770`) now emits **852/852 B**, all 28 fields positioned and **51** ordinary differences in the [real slot-8 private link](../.analysis/laser-infinite-cancel-box/NEXT.md). The infinite slot-8 owner is **1,535/1,632 B** and still nonexact; the [line slot-8 draft](../.analysis/laser-line-cancel-box/NEXT.md) is **1,713/1,773 B** with a distinct split policy. Keep both drafts private until an affected header-consumer comparison is justified. |
| Curve laser | Init `0x0042F100` **1,559/1,570 B**, frame `0x0042F7F0` **1,513/1,411 B**, draw `0x00430570` **862/863 B**. Preserve the measured 58-byte draw tail, not its frame-shrinking source variant. The [private curve box cancel](../.analysis/enemy-extension-opcodes/curve-box-virtual/slot-and-fields.txt) has the real slot-8 declaration and **980/1,065 B**, all 18 fields by identity but the wrong frame and positions. Adding it to the factory link does not recover EDI packet passing; leave that graph private. |
| Generic ECL runner `0x0046E100` | **7,109/7,453 B**, all 180 fields but wrong aligned frame. `CallSub` **698/677 B**; protect exact 145-byte `SpawnAsyncContext`. `.analysis/ecl-run-continuation/NEXT.md` |
| Dialogue executor `0x004231F0` | Cold **6,204/6,204 B**, **320/322** fields. Stage 16 precedes the rank table and the real `SetMode558` caller uses EAX/ECX. Three missing manager loads are offset by an extra backedge load; strict field-set reject. `.analysis/gui-script-executor/NEXT.md` |
| Replay end, dialogue result and capture | Cold replay end `0x00437050`: **344/342 B**, **24/24 fields by count**. Result still **338/338 B** with displaced fields; capture **101/103 B**. An explicit out slot reaches 342 B with 22 positions but breaks the existing exact menu provider; do not substitute it. `.analysis/gui-dialog-result/NEXT.md` |
| Ending, texture repair and title | Ending **1,696/1,696 B**, first shifted timer-set field at candidate +610 / target +609; constructor 714 B with four ordinary differences. Transparent repair **1,774 B**, 68 ordinary differences; preserve the 41-byte 8332 helper. Music Room **2,356/2,480 B** and replay-save draft **1,400/1,480 B**. See `.analysis/exact-near-owners/{ending-ctor,anm-repair,anm-finalize-peer}-NEXT.md` and `.analysis/owner-44e9a0/NEXT.md`. |

## Verify only what changed

`compare-linked-function.py --unit NAME` reads a retained receipt and compares
without compiling. If a canonical exact artifact is missing, run
`scripts/repo-python scripts/replay-exact-units.py --unit NAME`; a frontier
instead builds with `scripts/repo-python scripts/build-match-unit.py --unit NAME`.
`replay-exact-units.py --source` selects primary exact owners, **not** all
consumers; check receipt inputs when editing shared headers or support TUs.
Use the [knowledge base](KNOWLEDGE_BASE.md) for historical investigations,
not as a replacement for a current cold receipt.

## Storage and transfer

The latest cleanup removed **1,727** generated `.obj`, `.exe`, `.map`, and
`.pdb` files from **413** old private `build/wip/near-owners-*` trials,
reclaiming **155.69 MiB**. Each trial still has its source variant; recent
and explicitly retained diagnostics were not selected. The actual removal
list and verified owner observations are under
`.analysis/handoff-2026-12-04-followup/`. Older cleanup lists remain under
`.analysis/handoff-2026-12-04/`. The follow-up directory also retains a
pre-checkpoint patch for historical reference; the binder and cache
changes are now committed. Rebuild a pruned private producer before
using its binary; a diagnostic log is not an artifact.

No canonical `build/match*` outputs, experiment sources, textual evidence,
archives, private target, `.tools/`, Wine prefix, or Ghidra project were
removed. Never run `git clean -fdx` here.

For a different checkout, Git carries maintained sources and ledgers, not
`.analysis/`, dirty work, untracked drafts or build outputs. Transfer the
needed notes, patches and evidence through an authorized local handoff and
provision the pinned tools and original target separately. Do not commit
private artifacts. Documentation-only changes need diff review, not cold
replays or receipt refreshes.
