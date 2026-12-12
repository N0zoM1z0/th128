# TH128 reconstruction handoff

Last factory exact checkpoint: `261b7ff`. The screen-effect, spatial-effect,
and player-indicator factories are cold exact (**601 B, 36 fields in total**).
The newer ANM Update checkpoint is frontier-only: branch-local view
receivers recover 19 field positions without moving the two known matching
windows. Inventory closure and a linked, runtime-tested native product are
still unproved. Use [generated progress](PROGRESS.md) for ledger counts.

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

## Next useful checkpoint: ANM registration and factory callers

- `AnmVm::RegisterWorldVmAtHead` now passes its actual embedded
  `&managerNode` to insertion. This recovers the original EBX receiver and
  stack result/`RET 4` for its callers. The owner itself is **113/119 B**;
  its insertion scratch registers and counter update still differ.
- The analogous **UI-head** change is a private trial, not in tracked source.
  It gives `anm-vm-spawn-child` **266 B / 14 fields** with zero differences
  across the complete candidate in the joined link. `anm-resource-create-vm`
  becomes **364/364 B**, all **18** identities and **15** positioned fields.
  Its first **331 B** agree; the remaining difference is the placement of
  the three saved-register pops around the unlock and result publication.
  The tail-node expression changes alone are neutral. The ordinary return
  scope and explicit unlock controls did not restore the epilogue.
- Resume from `.analysis/anm-reg-g85/RegisterUiVmAtHead.cpp` and
  [the ABI notes](KNOWLEDGE_BASE.md#the-embedded-node-receiver-restores-the-world-head-call-abi).
  If retaining the UI-head change, check the affected exact consumers,
  including the three new factory owners, then cold-build the **spawn-child
  primary** and run the strict comparison. Its scratch pass is not credit.
  Compile `src/AnmVmScript.cpp` at its canonical path: alternate input paths
  change the VC10 anonymous-namespace key for `transition-step-int`.

```bash
scripts/repo-python scripts/build-match-unit.py --unit anm-vm-spawn-child
scripts/repo-python scripts/compare-linked-function.py --unit anm-vm-spawn-child
```

## Other large owners

These are comparison leads, not exact claims. ANM Update has a current
cold comparison; scoped relinks of other contexts do not refresh their
canonical receipts. Rebuild only the context being resumed.

| Owner / unit | Where to resume |
| --- | --- |
| Enemy dispatcher (`enemy-extension-dispatch`) | The cold `EnemyExtension` receipt is current. Preserve the recovered `0x25A` line-packet suffix; command-copy/depth, fixed-origin schedules and the card/HP joins remain. [Line-packet evidence](KNOWLEDGE_BASE.md#the-line-packets-moving-tail-matches-in-dispatch). |
| ANM update (`anm-vm-update-frame`) | Cold **13,604 B / 255 of 460 positioned fields**. Preserve the 738 B and 3,504 B windows and the branch-local view receivers. The interpolation window now differs only in its result slots. The scoped-buffer control fixes those slots but still misses the strip's EBX cursor and full extent; rewind/hold remains displaced. [View and strip evidence](KNOWLEDGE_BASE.md#branch-local-view-receivers-recover-the-late-interpolation-layout). |
| GUI calc and dialogue (`gui-calc`, `gui-dialog-execute-script`) | Scoped parity is still **5,438 B / 63 of 87 positioned fields** and **6,172/6,204 B**, respectively. In calc, preserve the positioned countdown/fill/inner windows and marker loop; the embedded slow-timer add still differs in four bytes. In dialogue, three case-local manager loads are missing and a loop-back reload is extra. [Calc proof](KNOWLEDGE_BASE.md#explicit-marker-lookup-positions-the-rotation-and-far-prelude) · [Dialogue lifetime control](KNOWLEDGE_BASE.md#a-loop-boundary-call-isolates-dialogues-anm-receiver-lifetime). |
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
