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

## In-flight checkpoints

Check these first. The two replay selections are disjoint; use the actual
logs and current receipts rather than assuming a recorded PID is still live.

```bash
for p in .analysis/exact-near-owners/cache-store .analysis/bullet-ex-dispatch/prepared-binder; do
  printf '\n%s\n' "$p"
  grep -E '^(scope build|PASS|DONE|error:|cold replay passed:)' "$p/scoped-cold.log" | tail -12
done
```

- **External texture cache `0x00465680`:** uncommitted `src/AnmLoading.cpp`
  fixes the two SIB encodings. The cold `AnmLoading` comparison passes all
  **231 B and 13 fields** with zero differences. This is still a frontier
  pending validation of the full affected replay (96 existing exact units,
  31 contexts including frontier-only contexts). Follow
  `.analysis/exact-near-owners/cache-store/NEXT.md` to audit the replay and
  promote it; do not rerun passing contexts unnecessarily. `LoadAnm`
  remains **511/515 B**, 16 of 22 fields at their target positions; its
  optimized backedge still removes the physical loop-top null test.
- **Prepared binder `0x004595F0`:** uncommitted `src/AnmBindPrepared.cpp`
  and the `bullet-bind-prepared-animation` recipe recover the low-word
  file ID transfer, preserving EDI and the EDX zero. The cold candidate is
  **233/246 B**, with four fields but the wrong prologue; the verified
  87-byte subspan is not an exact owner. Four existing exact consumers in
  `EnemyExtension` passed. Check `.analysis/bullet-ex-dispatch/prepared-binder/NEXT.md`
  and the remaining laser contexts before checkpointing. The separately
  cold-built `LaserLaunch` recipe also uses the new binder.

## Next hard owners

Sizes are candidate/target. Reapply focused changes to current source, not
entire old variant TUs. Unreviewed fields and provider ABIs remain unresolved.

| Owner | Evidence and next decision |
| --- | --- |
| Enemy extension `0x00417FF0` | **18,672/18,784 B**, frame `0x450/0x470`, **668** reviewed target fields. `0x1B3` recovers the int writeback shared with `0x1B2`; `0x208` recovers real float pushes privately but not the wrapper frame or shared FSTP. Align opcodes and real providers, not coincident offsets. `.analysis/enemy-extension-opcodes/dispatch-field-review/NEXT.md` |
| ANM interpreter `0x00459D90` | **13,772/13,604 B**, **434/458** linked fields. The private typed/symbolic draft is **13,796 B / 456 fields**; geometry paths still merge three allocation calls into one. The child-spawn draft is **274/266 B**. Maintain the exact Effect 10 draw callback when testing Start, Update, or shared layouts. `.analysis/anm-interpreter-dispatch/effect10/NEXT.md` |
| Bullet shoot-one `0x004091F0` and EX `0x00409A90` | **2,196/2,196 B** and **3,808/3,680 B**. Shoot-one still passes the shooter in the wrong place and has 21 of 73 field positions. Follow the real volley, prepared binder, and reset-cancel graph before changing ABI. `.analysis/bullet-ex-dispatch/NEXT.md` and `.analysis/bullet-ex-followup/NEXT.md` |
| Laser launch and frame | `LaserLaunch.cpp` has both real slot-3 callers: line **766/823 B** and infinite **487/540 B**. Slot-4 owners are `0x0042BB10` (1,330 B) and `0x0042D770` (852 B); neither has source. The latter owns four phase entries at `0x0042DAB4` after its RET and two alignment bytes. Keep those DWORDs out of instruction decoding. Continue real slot-8 collision/cancel ABI and frame integration. `.analysis/bullet-ex-dispatch/prepared-binder/NEXT.md` |
| Curve laser | Init `0x0042F100` **1,559/1,570 B**, frame `0x0042F7F0` **1,513/1,411 B**, draw `0x00430570` **862/863 B** as measured. The raw velocity seed, wider time guard and two-cursor experiments are distinct. Preserve the measured 58-byte draw-tail result, not its frame-shrinking source variant. See `raw-seed-canonical/NEXT.md`, `frame-time-canonical/NEXT.md` and `draw-tail-cursor/NEXT.md` under `.analysis/enemy-extension-opcodes/laser-factory/curve-owner/`. |
| Generic ECL runner `0x0046E100` | **7,109/7,453 B**, all 180 fields but wrong aligned frame. `CallSub` **698/677 B**; protect exact 145-byte `SpawnAsyncContext`. `.analysis/ecl-run-continuation/NEXT.md` |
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
`.analysis/handoff-2026-12-04/`. The follow-up directory also has an
`in-flight-source.patch` with its base commit, for reference if transferring
the two pending changes. Do not apply it on top of the current dirty tree.
Rebuild a pruned private producer before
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
