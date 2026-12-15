# TH128 reconstruction handoff

Reconstruct the original Japanese TH12.8 v1.00a with pinned **VC10 RTM**.
[AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md), [Oracle policy](ORACLES.md)
and [linked acceptance](LINKED_ORACLE.md) define the scope. Use the
[generated progress](PROGRESS.md) and [`matches.csv`](../config/matches.csv)
for acceptance status. The inventory remains provisional and the native
Windows product has not been linked or runtime-validated.

## Resume safely

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Use the ignored `resources/th128.exe`, not a patched or Steam build. Keep the
[TH128-local Wine prefix and Ghidra project](SHARED_TOOLS.md) isolated and run
heavy jobs serially. Preserve the existing modification to
`probes/ecl-vm-run-context.cpp` and untracked `src/` and `probes/` drafts. The
maintained ECL caller is `probes/ecl-run-caller-context.cpp`; do not apply old
transfer patches over this worktree. Stage explicit paths. Check publication
separately with `git ls-remote --heads origin main`; local checkpoints are not
proof of remote state.

## Current frontier: `EnemyFrameData::Update`

```bash
scripts/repo-python scripts/compare-linked-function.py --unit enemy-frame-create-animation
scripts/repo-python scripts/compare-linked-function.py --unit enemy-frame-update
```

Both use `build/match-linked/EnemyFrame`. At this handoff the receipt verified,
the factory at `0x0041F520` passed **162 B / 11 fields**, and Update at
`0x00416160` failed the full contribution-size gate (**4,596 B vs 4,609 B**).
Update remains unclassified; no private candidate has been applied to
`src/EnemyFrame.cpp`. The latest accepted owner is [Bullet EX](KNOWLEDGE_BASE.md#disjoint-lanes-and-the-shared-position-view-make-bullet-ex-exact),
`029ffb3`: **3,680 B / 85 fields** including the 144 B dispatch tail. Its
current on-disk comparison still passes; preserve the player-X aim snapshot
and the paired Y/Z source and destination views.
[Local comparison outputs](../.analysis/handoff-2026-12-15-relay/).

Private controls under `.analysis/enemy-frame-roi/` and `build/wip/enemy-frame-roi/`:

| Control | Use it for | Still wrong |
| --- | --- | --- |
| [`attachment-raw-id-word.green-borrow`](../.analysis/enemy-frame-roi/attachment-raw-id-word.green-borrow.cpp) and [red-gap variant](../.analysis/enemy-frame-roi/mesh-color-output-borrows-r.signed.ref-gap-r.cpp) | Right total extent (4,609 B), 135 address-field identities, 126 positioned, frame `0x54`, in-place raw/flash/rectangle and final suffix. The red-gap variant has 317 ordinary in-place differences. | First heading lookup and null clear, parented cursor, color and row/measurement allocation. |
| [`heading-manager-lookup-reuse-shared-room.repeated`](../.analysis/enemy-frame-roi/heading-manager-lookup-reuse-shared-room.repeated.cpp) | Both attachment loops' register roles. The 322 B / nine-field parented span matches when rebased except for the flash-exit displacement. | 4,621 B. The early slot LEA is missing, a later LEA is repeated, and the mask JE is short. |
| [`heading-live-slot-result-checked.repeated`](../.analysis/enemy-frame-roi/heading-live-slot-result-checked.repeated.cpp) | First ESI LEA and `[ESI]` null clear, and the long mask JE. | Extra nullable-slot test and two LEAs; wrong raw manager/cursor roles. |
| [`mesh-local-phase-join-post.guard-colors`](../.analysis/enemy-frame-roi/mesh-local-phase-join-post.guard-colors.cpp) | Rebased 236 B / two-field color span has the correct 64 instruction forms and physical registers through normalization; only stack displacements differ. | Frame `0x5C` and spilled next-vertex cursor. The separate [guard-mesh join](../.analysis/enemy-frame-roi/mesh-local-phase-join-guard-mesh.guard-rectangle.guard-entry.cpp) keeps `0x54`, but still spills the cursor and misses the target latches. |

**Next:** start from the shared checked-VM control, keeping both attachment
loops. Join the early slot LEA and null clear without the second slot test or
rematerialization. The branch-width cause is known: `EncSetOffsets` counts
six bytes of provisional raw-loop alignment in the long-branch controls
before emitting any padding. With the short branch the provisional raw-loop
offset is `+0x9C4`; recovering ten bytes upstream would reach the aggregate's
`+0x9BA` if the rest holds. Changing no-hit HP logic or adding padding is not
the fix. See the [joined windows and alignment proof](KNOWLEDGE_BASE.md#a-shared-checked-lookup-joins-both-attachment-loops-but-leaves-the-short-mask-branch).

For the mesh, preserve the [live row reload](../.analysis/enemy-frame-roi/row-header-reload-proof.log)
and the stack homes `ESP+0x38` for rectangle/center and `ESP+0x50` for
rotation/attachment scratch. The single-cursor direct-color form gets a red
byte bias in `LoptStrengthReduce`; changing physical allocation alone cannot
fix it. See the [color and cursor controls](KNOWLEDGE_BASE.md#the-guard-mesh-join-separates-cursor-bias-frame-size-and-color-order).
Only a complete 4,609 B zero-difference canonical replay with all 135 fields
can enter the ledger. A private relink, rebased window, or support-owned
copy is not accepted evidence.

## Other units and scoped replay

Use `git show a2b5351:docs/RE_HANDOFF.md` for the earlier frontier table and
[KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) for evidence; the old measurements do
not imply current receipts. The shared `InterpolateVector` still emits
741/783 B as Frame support. The private 782 B variant positions only one
of four fields; do not adopt it or change the ABI based on size. Use
`anm-vm-transition-vector3-linked`, not the older normal-COFF experiment.

The [local receipt check](../.analysis/handoff-2026-12-15-relay/receipt-status.log)
verified Enemy Frame, Bullet EX, ANM Update, ECL Run, and Player Update.
Dispatch is stale after changes to `AnmVmScript.cpp`, `BulletCommands.cpp`,
and `OpusWave07.cpp`; Card Start and GUI Dialogue are stale after changes to
`AnmVmScript.cpp`. Compare before rebuilding. Cold-build only the selected
stale context. For shared-input edits, cover the complete affected owner and
use `replay-exact-units.py --unit ...` for each affected support/header
consumer; `--source` only selects primary owners. No whole-suite replay is
needed for documentation or for routine owner work.

## Storage and recovery

**Never use `git clean -fdx`.** The 2026-12-15 relay archived **10,032**
compiler/linker payloads from selected `build/wip/` cohorts `g250`–`g274`,
reclaiming **1.04 GiB net**. Enemy Frame and Bullet EX work, newer cohorts,
canonical `build/match*`, draft sources, receipts, MAPs, and text evidence
were retained, as were the private target, tools, Wine prefix, and project.
A MAP left beside archived binaries is not replayable on its own.

From the repository root, verify and restore only the missing artifact(s)
needed by your comparison. Restore a complete artifact family for replay,
not just its PE. Do not overwrite a newer artifact with an old one:

```bash
bundle=.analysis/handoff-2026-12-15-relay
archive=.analysis/archive/retired-wip-g250-g274-2026-12-15.tar.zst
sha256sum -c "$bundle/wip.sha256"
rg 'anm-update-g266/' "$bundle/wip-members.txt"
# tar -I zstd -xf "$archive" --keep-old-files -- build/wip/PATH/TO/ARTIFACT
```

Older archive indexes are in `.analysis/handoff-2026-12-15/` (`g220`–`g249`),
`.analysis/handoff-2026-12-14/` (`g140`–`g219`), and
`.analysis/handoff-2026-12-13-transfer/` (selected `g141`–`g154` outputs and
tuples). Git does not transfer the private archives, target, tools, analyzer
state, or uncommitted drafts. A handoff to a different checkout needs access
to the appropriate private files separately; do not add them to Git.
