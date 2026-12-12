# TH128 reconstruction handoff

In ANM Update, the shared script latch restores the opcode-75 rewind
registers and rebased bytes, but moves the wait path and regresses the
whole dispatch. Keep the maintained latch. The pool-rooted bullet EX
still lacks 12 B and its equal-size diagnostic is not exact. Inventory
closure and a linked, runtime-tested native product are still unproved.
Use [generated progress](PROGRESS.md) for ledger counts.

## Resume safely

Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md), and
[Oracles](ORACLES.md). Use only the original Japanese v1.00a at
`resources/th128.exe` and the pinned VC10 RTM toolchain:

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Preserve the local modification to `probes/ecl-vm-run-context.cpp` and the
184 untracked `src/`/`probes/` drafts present at handoff. They are not scratch
build products. The maintained ECL caller probe is
`probes/ecl-run-caller-context.cpp`. Stage explicit paths. Keep this game's
[Wine and Ghidra state](SHARED_TOOLS.md) isolated and run heavy work serially.

## Next useful checkpoint: ANM wait and rewind placement

The common advance restores **54 B / two call fields** of the rebased
rewind (opcode `0x4B`), and the backedge still lands at `+0x8A`. It moves
wait/hold to `+0x538`, merges the opcode 86/87 flag stores, and drops
from **255 to 43** positioned fields. Separating the flag stores recovers
the extent, not the layout. Keep the maintained body; see the
[rewind proof](KNOWLEDGE_BASE.md#the-shared-anm-script-advance-restores-the-rewinds-register-schedule).
`InterpolateAngle` now has positioned **184 B / four-field** and
**40 B / two-field** windows; the complete Update body did not change.
A private product-order control restores the target frame and the
Hermite return but moves `3.0`. Stack tracing places the extra eight
bytes in the fourth coefficient's stack slot, not the late alignment
pass. `ZunTimer::Add`'s scaled arm matches without `volatile`; the fast
arm still needs the target load order without merging the tails.

The widened scale-Y rate snapshot extends the main Update window through
`+0x2885`. The next x87 load needs the game rate before the X scroll offset.
Investigate its lifetime; operand reversal and widening alone were neutral.

```bash
scripts/repo-python scripts/build-match-unit.py --unit anm-vm-update-frame
scripts/repo-python scripts/compare-linked-function.py --unit anm-vm-update-frame
```

For bullet EX, preserve `Ow22BulletCalc`, the `0x3E4` frame and physical
record dispatch. The missing bytes are in the `0x2000` volley packet and
second `0x20000` mode load. The [equal-size audit](KNOWLEDGE_BASE.md#an-equal-extent-ex-link-verifies-the-144-byte-tail-not-the-body)
verifies its **144 B / 20-field** table tail but regresses the frame.

## Other large owners

These are comparison leads, not exact claims. A scoped relink preserves a
comparison, not a canonical receipt. Rebuild only the context being resumed.

| Owner / unit | Where to resume |
| --- | --- |
| Enemy dispatcher (`enemy-extension-dispatch`) | Baseline **18,784 B / 838 fields**. A private VM clock setter and paired spawn-pop cursor restore the positioned **126 B / five-field** delay arm (`0x1C0`), but regress neighboring arms. Keep the baseline while resolving those joins. Shoot-one (**2,200/2,196 B**, **49/73** positioned) has the correct angle/speed stack slots and a **219 B** rebased rewind. Its **32 B** polar callee and the **116 B** initial-speed EX step are cold exact. The pool-rooted EX recipe emits **3,668/3,680 B** with all **85** field identities and the target `0x3E4` frame; both turn normalizations and the early polar edge are present. Line EX (`laser-line-commands`) is **1,744/1,734 B**, with **11/23** positioned fields. The rebased 69 B volley cancel tail is three bytes off, and the rebind epilogue agrees. Retaining aim explicitly restores ECX in a private line link; rooting the real card path aligns volley but passes its shooter on the stack and unaligns bullet EX. Keep the pool recipe unchanged. [Line EX](KNOWLEDGE_BASE.md#the-real-line-laser-ex-caller-does-not-change-the-aim-abi) · [Delay arm](KNOWLEDGE_BASE.md#the-inline-vm-clock-setter-recovers-the-full-difficulty-delay-arm) · [EX alignment](KNOWLEDGE_BASE.md#the-actual-pool-callback-restores-exs-local-stack-alignment). |
| ANM update (`anm-vm-update-frame`) | Cold **13,604 B / 256 of 460 positioned fields**. Preserve the 738 B, 3,562 B and 548 B windows. The arc setup has the right mode and segment-count registers. Its equality branches, vertex cursor and earlier rewind/hold still differ. [Strip evidence](KNOWLEDGE_BASE.md#the-arc-strip-dispatch-recovers-the-interpolation-result-slots). |
| GUI calc (`gui-calc`) | The dialogue manager-slot read drops four calc loads (**5,442 B / 83 fields, 14 positioned**). Removing the body restores **5,438 B / 87 / 63** in a scratch link; a local dialogue snapshot does the same but regresses the executor. Preserve the executor's **954 B** window and prove the portrait factory ABI before changing its native return. Replay-end is cold exact (**342 B / 24 fields**). [Isolation controls](../.analysis/gui-calc-g93/isolate-measure.log) · [Portrait ABI](KNOWLEDGE_BASE.md#the-dialogue-factory-abi-explains-most-of-the-positional-loss-not-exactness). |
| ECL (`ecl-run-main`, `ecl-run-call-sub`) | `Run` remains **7,125/7,453 B**. A private checked-word variant restores opcode `56`'s **151 B**, both `IDIV`s, and both entries at the head of `42`'s checked push. It still uses `ESI` for the divisor and regresses other joins, so do not retain it. Work on the local aligned frame before reshaping the late math arms. Preserve `CallSub`'s float-arm and publication windows. [Division evidence](KNOWLEDGE_BASE.md#both-ecl-division-paths-enter-opcode-42s-integer-push) · [Call proof](KNOWLEDGE_BASE.md#callsub-separates-the-popped-payload-from-the-decoded-argument). |

[Source map](ARCHITECTURE.md) · [knowledge base](KNOWLEDGE_BASE.md).
For the longer startup, card, laser, and ECL notes, see
`git show 261b7ff:docs/RE_HANDOFF.md`.

## Comparison scope

Only a complete target-bound Oracle comparison may enter `config/matches.csv`.
A matching size, branch, call window or recipe peer is not exactness.
`replay-exact-units.py --source` selects primary owners, not all recursive
consumers. Find the affected canonical units and pass explicit `--unit`
arguments; an empty selection replays everything. Do not build or analyze
for prose-only changes.

## Storage and recovery

This cleanup archived **4,096** older generated scratch files in
`build/wip/` (547.38 MiB of allocations) into a **41.69 MiB** private
archive. The compressed stream and its contents were checked against disk
before removal. Maps, logs, sources, receipt-bearing families, recent
`g82`–`g85` work and the `g67` donor group remain in place. A text report or
map without its PE/PDB is historical evidence, not a live comparison.

The target, Wine/compiler files under `.tools/`, `ghidra-project/`, and
canonical `build/match*` families were not cleaned. **Never use
`git clean -fdx`.** To recover a specific older experiment, verify and list
its archive first; extract only the needed paths without overwriting:

```bash
sha256sum -c .analysis/handoff-2026-12-12/archive.sha256
tar -I zstd -tf .analysis/archive/retired-wip-2026-12-12.tar.zst
# Set member to one exact path from the listing.
member='build/wip/example/source.pdb'
tar -I zstd -xf .analysis/archive/retired-wip-2026-12-12.tar.zst \
    --keep-old-files -- "$member"
```

The removal list is `.analysis/handoff-2026-12-12/cleanup-plan.tsv`. An older
archive, `retired-wip-final-2026-12-07.tar.zst`, has its own checksum at
`.analysis/handoff-2026-12-07-final/archive.sha256`. Git does not transfer
private evidence, the target, tools, or local drafts; provision them
separately via an approved private route.
