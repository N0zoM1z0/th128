# TH128 reconstruction handoff

Resume exact reconstruction of the original Japanese 1.00a with VC10 RTM.
The angular transition helper now restores its expiry spill without moving
Update. See [generated progress](PROGRESS.md) for the ledger totals. The inventory
is still provisional, and the reconstructed Windows product has not been
linked or runtime-validated. No frontier below grants exact credit.

## Resume safely

Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md), and
[Oracles](ORACLES.md). Use the ignored `resources/th128.exe` only:

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

At handoff the modified `probes/ecl-vm-run-context.cpp` and 184 untracked
`src/`/`probes/` drafts were left byte-for-byte intact. They are not scratch
files. The maintained ECL caller is `probes/ecl-run-caller-context.cpp`.
Stage explicit paths. Keep TH128's [Wine and Ghidra state](SHARED_TOOLS.md)
isolated and serialize heavy jobs.

## Start here: `AnmVm::Update` (`0x00459D90`)

Cold **13,604 B / 256 of 460 positioned fields**. Preserve the **738 B**,
**3,562 B**, and **548 B** positioned windows. The longest now ends just
before `+0x2885`: scale Y keeps the widened game-rate snapshot in x87
across the dirty-bit write. All 177 affected exact units passed.
[Cold proof](../.analysis/anm-update-g120/cold-proof.log) ·
[Dependent owners](../.analysis/anm-update-g120/peers.log).

- **Next residual:** the two-axis scroll block is 136 B; its last 124 B
  and the Y-axis rate field agree. At `+0x2885`, X loads the offset before
  the rate, unlike the target. Both axes already use offset-first before
  C2's `Opeq` pass. Inlining a shared axis helper leaves X unchanged, and
  sharing a rate snapshot removes a required load. [Scroll proof and trace](KNOWLEDGE_BASE.md#the-texture-scroll-residual-is-only-the-first-x-multiply).
- **Larger layout issue:** sharing rewind's advance restores **54 B / two
  call fields** after rebasing, but moves wait/hold to `+0x538` and folds
  the opcode 86/87 stores. Keep the maintained latch until rewind and
  completion (`+0x538` in the target) can land correctly without that merge.
  [Rewind proof](KNOWLEDGE_BASE.md#the-shared-anm-script-advance-restores-the-rewinds-register-schedule).
- **Direct dependencies:** `InterpolateAngle` is **597 B / 8 of 19
  positioned fields**. It recovers the expiry spill at `+0x27` and keeps
  the **184 B** and **40 B** positioned windows. The pre-expiry duration
  and ratio still use `EBP-8` instead of `EBP-4`. A private packed basis
  restores all four target qword homes and the `0x2C` frame, but grows the
  helper to **602 B** and shifts the ordinary tail. `ZunTimer::Add`'s
  zero-difference diagnostic uses the inherited volatile fast arm and is
  not canonical credit.
  [Cold helper proof](../.analysis/anm-update-g133/cold-proof.log) ·
  [Packed basis](../.analysis/anm-update-g133/angle-reversed-use.log).

```bash
scripts/repo-python scripts/build-match-unit.py --unit anm-vm-update-frame
scripts/repo-python scripts/compare-linked-function.py --unit anm-vm-update-frame
```

## Other large owners

| Unit | Maintained baseline and next lead |
| --- | --- |
| `bullet-ex-process-commands` | `0x00409A90`, **3,680/3,680 B**, **85/85** positioned, `0x3E4` frame, **23 ordinary byte differences**. Preserve the pool root, 332 B volley window, and 436 B move transition. The rebind scale store (14 B), aim handoffs (5 B), and exchanged saved Y/Z loads (4 B) remain. The aim provider's convention changes before allocation. Retaining the ECX symbol also changes its alignment from incoming to local, removing a nested pad and breaking the `SUB ESP,8` at `0x40000`. Preserve the pool recipe until both decisions agree. [Cold proof](../.analysis/bullet-ex-g124/proof.log) · [Scheduler and ABI traces](KNOWLEDGE_BASE.md#vc10s-ex-scheduler-sees-a-scale-store-dependency-and-a-position-load-tie). |
| `bullet-ex-turn-relative`, `-absolute`, `-aimed` | Real pool-to-frame context, **433/427/453 B**, all **29** linkage positions; **39/25/36** ordinary differences. The timer tails agree. Continue from aim setup and the early count load in mode 2; do not keep the aim symbol live at the expense of its two-word reservation. [Cold proof](../.analysis/bullet-ex-g126/cold-proof.log) · [Turn findings](KNOWLEDGE_BASE.md#the-three-ex-turn-owners-recover-their-complete-timer-tails). |
| `enemy-extension-dispatch` | Cold **18,784 B / 407 of 838 positioned fields**. The private split-Z record view gains the `0x25A` compare field (**408/838**) and keeps the **244 B** suffix. The checked spawn-tail variant restores all three laser peers at their positions, but regresses earlier spawn and motion arms. Preserve the maintained source; the compact control reverses the infinite arm's X operands before x87 mapping. The private `0x1C0` clock setter recovers **126 B / five fields** but still changes neighboring arms. Keep the real `EclVm::JumpToSub` link at `0x265`; its register ABI remains frontier. [Packet controls](KNOWLEDGE_BASE.md#the-line-packets-moving-tail-matches-in-dispatch) · [Delay results](KNOWLEDGE_BASE.md#the-inline-vm-clock-setter-recovers-the-full-difficulty-delay-arm). |
| `bullet-shoot-single`, `laser-line-commands` | Shoot-one is **2,200/2,196 B**, **49/73** positioned; preserve the speed slots and **219 B** rebased rewind. The XY polar leaf and EX initial-speed step are canonical exact. Line EX is **1,752/1,734 B**, **11/23** positioned; the masked cancel is restored, but the packet schedule and duplicate rebind cursor check remain. Private aim retention or another volley root changes other ABI/frame choices; keep it out of the pool recipe. [Line/aim findings](KNOWLEDGE_BASE.md#the-real-line-laser-ex-caller-does-not-change-the-aim-abi). |
| `ecl-run-main`, `ecl-run-call-sub` | `Run` is **7,125/7,453 B**. Its aligned target `0x130` frame remains unresolved. The scalar/easing edge contributes 1,635 of Run's 1,787 alignment score. The Dispatch-rooted graph propagates alignment through the 155 B scheduler into Run but does not count the target's virtual reentry path. [Reentry path and constructor lead](KNOWLEDGE_BASE.md#the-six-scheduler-call-sites-do-not-move-alignment-into-run). The private opcode-56 checked-word path recovers both `IDIV` and both opcode-42 push edges, but the divisor is in ESI and opcode 72 regresses. Opcode 86's binary32 Y spill is recoverable, but changes other arms while leaving EBP homes. Preserve the scheduler/async context and `CallSub`'s 208 B rebased suffix. [Division proof](KNOWLEDGE_BASE.md#both-ecl-division-paths-enter-opcode-42s-integer-push) · [Spill and async controls](KNOWLEDGE_BASE.md#ecl-opcode-86-recovers-the-float-spill-without-fixing-alignment). |
| `gui-dialog-execute-script`, `gui-calc` | Executor **6,208/6,204 B**, including a positioned **954 B** slice; replay-end is a separate exact **342 B** owner. Calc **5,442/5,438 B**, **14 positioned**. Restore the world-to-UI manager reads and marker lookup without regressing the executor or inventing a factory result ABI. [Portrait ABI](KNOWLEDGE_BASE.md#the-dialogue-factory-abi-explains-most-of-the-positional-loss-not-exactness). |

**ECL construction result:** a private join builds the six-slot actor
through `SpawnEnemy` and connects the Frame update to the scheduler. Run
still receives incoming alignment and is byte-identical to the prior
candidate. C2 assigns weight five from depth one in its loop graph;
`for`, post-test, and explicit back-edge forms don't remove it. Keep the
scheduler and recover independent opcode residuals; 79/80/88 already have
matching shapes after naming stack slots. Spawn retains **636 B / 14 fields**;
the typed derived destructor restores **344 B / nine fields**. The constructor
still has **32 ordinary differences**, and Dispatch regresses in this scope,
so the join stays private.
[Graph and lifetime proof](KNOWLEDGE_BASE.md#constructing-the-six-slot-actor-still-leaves-ecl-run-incoming-aligned) ·
[Loop weight proof](KNOWLEDGE_BASE.md#the-schedulers-weight-five-comes-from-cfg-loop-depth).

Use the [source map](ARCHITECTURE.md) to find owners and the
[knowledge base](KNOWLEDGE_BASE.md) for older experiments. Historical
sizes and receipts there are not current acceptance claims.

## Comparison scope

Only a complete target-bound Oracle comparison may enter `config/matches.csv`.
A missing/stale receipt calls for a selected rebuild, not a mismatch verdict.
On a fresh receipt, compare before rebuilding. For source changes, include
all directly affected exact consumers and recursive source inputs.
`replay-exact-units.py --source` selects by primary source only. Pass explicit
`--unit` selectors; **omitting both selector options** requests every
configured exact unit. A supplied selector with no exact matches does no
replay. Prose and storage cleanup require no rebuild.

## Storage and recovery

The latest cleanup moved **4,792** older generated PE/PDB/object files
out of `build/wip/` into a verified private zstd archive. About **591 MiB**
was saved after compression. Source snapshots, logs, maps, directories with
`linked.receipt.json`, and the active ANM/EX donors stay live. A retained log
or map is historical evidence if its binaries have been archived.
Canonical `build/match*`, the target, compiler, prefixes, project, and drafts
were outside the cleanup. **Never use `git clean -fdx`.**

Verify the archive, look up a member in its inventory, then restore only
what a comparison needs. Recover the matching PE/MAP/PDB family and any
receipt-bound inputs together; do not overwrite a newer local build.

```bash
bundle=.analysis/handoff-2026-12-12-agent
archive=.analysis/archive/retired-wip-2026-12-12-agent.tar.zst
sha256sum -c "$bundle/archive.sha256"
rg 'g87-strip-consumers/AnmCore/' "$bundle/archive-members.txt"
# Select exact member paths from the inventory before extracting.
```

For selected members run
`tar -I zstd -xf "$archive" --keep-old-files -- PATH...` from the repository
root. Older archives have their own manifests
under `.analysis/handoff-2026-12-12/` and
`.analysis/handoff-2026-12-07-final/`. Git does not transfer the private
archives, original executable, local tools or uncommitted drafts; provision
them separately through the approved private route when changing machines.
