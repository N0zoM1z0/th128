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
| [`mesh-shared-prefix-row-phase.xyz`](../.analysis/enemy-frame-roi/mesh-shared-prefix-row-phase.xyz.cpp) | **4,609 B**, all 135 field identities, `0x54` frame. Complete diagnostic coverage accounts for every byte: only one six-byte slot LEA is displaced. | LEA at `+0x775`, not `+0x86B`; seven direction fields are shifted by six. |
| [`heading-conditional-lvalue-bound-choice.offset-ref.install-ref`](../.analysis/enemy-frame-roi/heading-conditional-lvalue-bound-choice.offset-ref.install-ref.cpp) | Replaces the early LEA with a late definition shared by both paths. | `LEA EAX; MOV ESI,EAX; MOV EAX,[EAX]`, not a separate ID load and direct ESI LEA. Wrong extent/mask. |

**Next:** recover the heading junction on the first control while preserving
its exact in-place **2,448 B / 67-field** tail. Use the late conditional
lvalue to investigate what makes C2 share the ID-load base with the slot
and insert a copy to ESI. The target reads the raw ID and manager before
materializing the slot; it neither tests a nullable slot nor jumps over
the late LEA after rebind. The base already has the correct mask layout;
do not change HP logic, add padding, or reopen the mesh. The
[wide-root trace](KNOWLEDGE_BASE.md#recalculation-still-fires-on-the-width-origin-slot-root)
now observes recalculation of the shared width-origin root in both
controls, not the shorter ESI argument temporary.
[Scope and allocator finding](KNOWLEDGE_BASE.md#the-live-row-predicate-restores-the-color-cycle-and-leaves-one-displaced-lea) ·
[Whole-owner diagnostic](../.analysis/enemy-frame-roi/heading-only-remainder-proof.log).

Only a complete 4,609 B zero-difference canonical replay with all 135
fields can enter the ledger. A private relink or rebased window is not
acceptance.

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
runs. Keep active Enemy Frame builds in `build/wip/enemy-frame-roi/`,
with sources and selected proof logs under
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
