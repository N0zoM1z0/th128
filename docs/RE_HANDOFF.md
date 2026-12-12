# TH128 reconstruction handoff

Dialogue's replay-end callee is cold exact (**342 B, 24 fields**); its two
large linked callers retain full candidate parity. The recent ANM child
factory is also exact (**266 B, 14 fields**), while ANM Update remains a
frontier with three positioned windows. Inventory closure and a linked,
runtime-tested native product are still unproved. Use [generated progress](PROGRESS.md)
for ledger counts.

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

## Next useful checkpoint: ANM Update loop and arc cursor

Preserve the three positioned windows. The frame loop still places the
rewind, hold and completion blocks out of order; the arc setup has the
right mode/count registers but not the cursor. See [the arc proof](KNOWLEDGE_BASE.md#the-arc-strip-dispatch-recovers-the-interpolation-result-slots)
and [the loop membership trace](KNOWLEDGE_BASE.md#vc10-loop-compaction-moves-both-the-rewind-and-completion-blocks).
Compile `src/AnmVmScript.cpp` at its canonical path when replaying exact
consumers: alternate input paths change the VC10 anonymous-namespace key
for `transition-step-int`.

```bash
scripts/repo-python scripts/build-match-unit.py --unit anm-vm-update-frame
scripts/repo-python scripts/compare-linked-function.py --unit anm-vm-update-frame
```

The related world/UI head providers are **113/119 B** each. Update's
`SpawnChildVm` callee is exact, but `CreateVm` is not. The earlier joined
factory variant agrees over its first **331/364 B**; next account for the
saved-register pops around unlock/result publication rather than changing
the four known registration calls. [Factory evidence](KNOWLEDGE_BASE.md#the-ui-head-receiver-makes-spawnchildvm-cold-exact).

## Other large owners

These are comparison leads, not exact claims. The UI-head change preserves
ANM Update's preceding cold result in a scoped relink, not a receipt refresh.
Rebuild only the context being resumed.

| Owner / unit | Where to resume |
| --- | --- |
| Enemy dispatcher (`enemy-extension-dispatch`) | The cold `EnemyExtension` receipt is current. Preserve the recovered `0x25A` line-packet suffix; command-copy/depth, fixed-origin schedules and the card/HP joins remain. [Line-packet evidence](KNOWLEDGE_BASE.md#the-line-packets-moving-tail-matches-in-dispatch). |
| ANM update (`anm-vm-update-frame`) | Cold **13,604 B / 255 of 460 positioned fields**. Preserve the 738 B, 3,504 B and new 548 B windows. The arc setup has the right mode and segment-count registers. Its equality branches, vertex cursor and earlier rewind/hold still differ. [Strip evidence](KNOWLEDGE_BASE.md#the-arc-strip-dispatch-recovers-the-interpolation-result-slots). |
| GUI calc and dialogue (`gui-calc`, `gui-dialog-execute-script`) | Scoped parity is still **5,438 B / 63 of 87 positioned fields** and **6,172/6,204 B**, respectively. In calc, preserve the positioned countdown/fill/inner windows and marker loop; the embedded slow-timer add still differs in four bytes. In dialogue, three case-local manager loads are missing and a loop-back reload is extra. The replay-end callee is exact without changing that caller's layout. [Calc proof](KNOWLEDGE_BASE.md#explicit-marker-lookup-positions-the-rotation-and-far-prelude) · [Dialogue lifetime control](KNOWLEDGE_BASE.md#a-loop-boundary-call-isolates-dialogues-anm-receiver-lifetime). |
| ECL (`ecl-run-main`, `ecl-run-call-sub`) | Preserve the proven float-arm and publication windows in `CallSub`. Work on `Run`'s aligned frame before reshaping the nine late math arms. [Call proof](KNOWLEDGE_BASE.md#callsub-separates-the-popped-payload-from-the-decoded-argument). |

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
