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

**Next:** join the shared checked-VM attachment loops with the
[new directional-assignment control](KNOWLEDGE_BASE.md#the-directional-assignments-lvalue-keeps-both-heading-calls-on-one-slot).
That control (**4,606 B**) has the correct 73 B / four-field heading body
through the second resolver without another test or LEA. It still hoists
the first LEA above the ID load, jumps over it after rebind instead of
sharing the same entry, and swaps the parented loop's two registers.
Restore the common heading entry, then remeasure mask relaxation.
`EncSetOffsets` counts six bytes of provisional raw-loop alignment in the
long-branch controls before emitting any padding. In the original shared-loop
control the short branch's provisional raw-loop offset is `+0x9C4`;
recovering ten bytes upstream would reach the aggregate's
`+0x9BA` if the rest holds. Changing no-hit HP logic or adding padding is not
the fix. See the [joined windows and alignment proof](KNOWLEDGE_BASE.md#a-shared-checked-lookup-joins-both-attachment-loops-but-leaves-the-short-mask-branch).
Changing the local handle's spelling or borrowing the owner again was
neutral; widening `atan2` loses a required round. Continue from the shared
lookup's receiver/slot lifetime, not from those variants. The [shared-prefix
mesh controls](KNOWLEDGE_BASE.md#the-shared-heading-prefix-does-not-inherit-the-exact-measured-vector-window)
also rule out carrying over the measured-vector byte match by copy order alone.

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

**Never use `git clean -fdx`.** Keep the scratch inputs and comparisons
needed for the current frontier, not an archive of obsolete verification
runs. The old `build/wip/` links, bulk compiler traces and retired archives
were removed. The **14 current Enemy Frame control families** are still in
`build/wip/enemy-frame-roi/`, with sources and selected proof logs under
`.analysis/enemy-frame-roi/`. `build/match-linked/` remains a local cache of
canonical contexts, not the ledger. Drafts, the private target, toolchain,
Wine prefix and Ghidra project were preserved.

Old paths in the knowledge base identify where observations came from; their
absence is not a failed check. To obtain current canonical evidence when an
artifact family or receipt is missing or stale, rebuild and compare just
that unit:

```bash
scripts/repo-python scripts/build-match-unit.py --unit UNIT
scripts/repo-python scripts/compare-linked-function.py --unit UNIT
```

Git carries the recipes and findings, not private artifacts or drafts. Share
only the active private inputs needed for a handoff to another checkout; do
not add them to Git.
