# TH128 reconstruction handoff

Resume exact reconstruction of the original Japanese 1.00a with VC10 RTM.
Use [generated progress](PROGRESS.md) and `config/matches.csv` for accepted
state. The inventory is provisional; the reconstructed Windows product has
not been linked or runtime-validated. Sizes and field counts below are last
measured candidates, not exact credit or claims about current local receipts.

## Resume safely

Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md), and
[Oracles](ORACLES.md). Use the ignored `resources/th128.exe` only:

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

The modified `probes/ecl-vm-run-context.cpp` and 184 untracked `src/` and
`probes/` drafts were preserved byte-for-byte. That modified probe is not
selected by the maintained recipes; the maintained ECL caller is
`probes/ecl-run-caller-context.cpp`. Stage explicit paths. Keep TH128's
[Wine and Ghidra state](SHARED_TOOLS.md) isolated and run heavy jobs serially.

## First restart: bullet EX (`0x00409A90`)

A fresh selected cold build of `bullet-ex-process-commands` reproduced
**3,680/3,680 B**, **85/85** positioned fields, `0x3E4` frame, and **23
ordinary differences**. Compare first; if the private family or receipt is
absent or stale, allow several minutes for the 32-support-source cold build.

```bash
scripts/repo-python scripts/compare-linked-function.py --unit bullet-ex-process-commands
# Only if missing or stale, then compare again:
scripts/repo-python scripts/build-match-unit.py --unit bullet-ex-process-commands
```

Keep the pool root, 332 B volley window and 436 B move transition. The
remaining groups are rebind scale-store scheduling (14 B), five aim receiver
operands, and the swapped saved Y/Z loads (4 B). Retaining the ECX aim symbol
also removes the nested stack pad at opcode `0x40000`; it is not a usable
fix on its own. The three turn peers (`bullet-ex-turn-relative`,
`bullet-ex-turn-absolute`, `bullet-ex-turn-aimed`) have all 29 fields
positioned, matching timer tails and **39/25/36** ordinary differences.
[Current EX cold baseline](../.analysis/bullet-ex-g140/baseline.log) ·
[EX residual controls](KNOWLEDGE_BASE.md#ex-scale-preparation-and-position-capture-do-not-fix-register-allocation) ·
[EX scheduler and ABI findings](KNOWLEDGE_BASE.md#vc10s-ex-scheduler-sees-a-scale-store-dependency-and-a-position-load-tie) ·
[Turn findings](KNOWLEDGE_BASE.md#the-three-ex-turn-owners-recover-their-complete-timer-tails).

## Other large owners

- **`anm-vm-update-frame` (`0x00459D90`): 13,604 B / 256 of 460 positioned
  fields.** Preserve the 738 B, 3,562 B, and 548 B windows. At `+0x2885`, the
  X scroll update loads offset before rate, unlike the target; the last
  124 B of the 136 B two-axis block already agree. Rewind sharing recovers
  54 B after rebasing but folds opcode 86/87 stores and moves the wait latch.
  The `anm-vm-transition-angle` peer is **597 B / 8 of 19**; retain the expiry
  spill at `+0x27`. Its private packed-basis control recovers four qword
  homes but shifts the tail. `ZunTimer::Add`'s volatile diagnostic is not
  canonical. [Update baseline](../.analysis/anm-update-g120/cold-proof.log) ·
  [Scroll](KNOWLEDGE_BASE.md#the-texture-scroll-residual-is-only-the-first-x-multiply) ·
  [Rewind](KNOWLEDGE_BASE.md#the-shared-anm-script-advance-restores-the-rewinds-register-schedule) ·
  [Angle peer](../.analysis/anm-update-g133/cold-proof.log).
- **`ecl-run-main`: 7,125/7,453 B.** Run still gets incoming alignment instead
  of its target `0x130` local frame. The maintained scheduler is **163 B**
  but differs from the target's frame; the private Dispatch-rooted scheduler
  shrinks to **155 B**. Joining the six-slot actor and real Frame path does
  not change Run. C2's
  weight five is CFG loop depth, not five call sites; the loop spellings
  tested do not remove it. Keep the scheduler/async graph and 79/80/88 math
  shapes; work on independent opcode residuals. `ecl-run-call-sub` keeps its
  208 B rebased suffix; restoring the local-pointer helper worsens prefix
  field placement. [Alignment trace](KNOWLEDGE_BASE.md#the-schedulers-weight-five-comes-from-cfg-loop-depth) ·
  [Actor join](KNOWLEDGE_BASE.md#constructing-the-six-slot-actor-still-leaves-ecl-run-incoming-aligned) ·
  [CallSub controls](../.analysis/ecl-run-g139/callsub-suffix-proof.log).
- **`enemy-extension-dispatch`: 18,784 B / 407 of 838 positioned fields.**
  Fresh cold baseline and all six exact siblings in this context verified.
  Preserve the 729 B and 362 B spawn windows and the 500/422/394 B laser
  windows. A checked last-operand pair puts the full 126 B `0x1C0` delay
  at its target offset with the baseline field map, but regresses the
  relative spawn pop. The real `0x265` jump ABI remains open: changing
  source calling convention or making it static leaves the EAX name.
  [Current proof and controls](KNOWLEDGE_BASE.md#the-dispatch-delay-can-be-positioned-without-moving-any-fields) ·
  [Laser packets](KNOWLEDGE_BASE.md#the-line-packets-moving-tail-matches-in-dispatch).
- **`bullet-shoot-single`: 2,200/2,196 B, 49/73 positioned.** Preserve the
  speed slots and 219 B rebased rewind. **`laser-line-commands`: 1,752/1,734 B,
  11/23 positioned.** Continue with the packet schedule and duplicate rebind
  cursor check without disturbing the recovered cancel mask. The canonical
  XY polar and EX initial-speed leaves are separate exact owners.
  [Line and aim findings](KNOWLEDGE_BASE.md#the-real-line-laser-ex-caller-does-not-change-the-aim-abi).
- **`gui-dialog-execute-script`: 6,208/6,204 B**, including a 954 B positioned
  slice. **`gui-calc`: 5,442/5,438 B, 14 positioned.** Preserve the separate
  exact 342 B replay-end owner while recovering world-to-UI reads and marker
  lookup. [Portrait ABI findings](KNOWLEDGE_BASE.md#the-dialogue-factory-abi-explains-most-of-the-positional-loss-not-exactness).

Use the [source map](ARCHITECTURE.md) and [knowledge base](KNOWLEDGE_BASE.md)
for full evidence and rejected alternatives. Both candidate and target extents
must agree before a linked frontier can be accepted.

## Comparison scope

Compare first if a receipt exists; rebuild only the selected context if it is
missing or stale. A stale receipt is not a byte-difference verdict.
`compare-linked-function.py --unit NAME` emits JSON on a completed comparison
without `--json`. For source changes, include affected exact consumers of
recursive headers and support sources. `replay-exact-units.py --source`
selects by primary source only; pass explicit `--unit` selectors for consumers.
Omitting both selectors requests every configured exact unit. A supplied
selector with no exact matches does no replay. Prose and storage cleanup
require no rebuild.

## Storage and recovery

On 2026-12-13, **1,479** old `g112`–`g118` experiment binaries and objects
were archived from `build/wip/`, saving about **155 MiB** net. The archive was
compared byte-for-byte with its originals before the loose files were removed.
Source snapshots, logs, MAPs, receipt directories, symlink targets and the
live `g117-angle-consumers` donor were excluded. Canonical `build/match*`, the
target, compiler, prefix, Ghidra project and drafts were untouched by cleanup.
**Never use `git clean -fdx`.**

Verify the relevant archive and locate exact member paths before restoring.
Recover the matching PE/MAP/PDB family and any receipt-bound inputs together;
a retained MAP or log alone cannot be replayed.

```bash
bundle=.analysis/handoff-2026-12-13
archive=.analysis/archive/retired-wip-2026-12-13.tar.zst
sha256sum -c "$bundle/archive.sha256"
rg 'g116-angle-consumers/AnmCore/' "$bundle/archive-members.txt"
# Then extract only the chosen members, from the repository root:
# tar -I zstd -xf "$archive" --keep-old-files -- PATH...
```

Older archives have separate manifests under `.analysis/handoff-2026-12-12-agent/`,
`.analysis/handoff-2026-12-12/`, and `.analysis/handoff-2026-12-07-final/`.
Git does not transfer private archives, original binaries, tools or uncommitted
drafts; provision those separately through the approved private route.
