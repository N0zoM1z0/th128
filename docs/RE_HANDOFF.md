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

## Previous exact: `card-start`

`CardInfActions::Start` (`0x0040DD70`) is exact: **1,496 B / 63 fields**,
all four tables and zero differences. The source is unchanged. The scoped
ANM context preserves the factory ABI without exposing the address of the
mutable manager pointer slot, removing spurious scheduler dependencies.
[Canonical replay](../.analysis/card-start-roi/canonical-exact-replay.log) ·
[Compiler finding](KNOWLEDGE_BASE.md#a-non-escaping-anm-manager-slot-makes-card-start-exact).

The preceding [Enemy Frame checkpoint](KNOWLEDGE_BASE.md#a-checked-animation-slot-view-makes-enemy-frame-update-exact)
passed **4,609 B / 135 fields** and its factory plus all nine dependent exact
units. Preserve the checked slot and live mesh row predicate.

## Current checkpoint: `anm-resource-create-vm`

`AnmResource::CreateVm` at `0x004670B0` is canonically exact:
**364 B / 18 fields** (7 REL32, 11 DIR32), zero differences. Keep the separate
UI and world source exits in `src/AnmResource.cpp`; VC10 merges the release
and retains the three register restores after the shared result-slot reload.
[Canonical replay](../.analysis/anm-factory-roi/canonical-exact-replay.log) ·
[Why the exits matter](KNOWLEDGE_BASE.md#separate-ui-and-world-release-exits-make-createvm-exact).

All 18 scoped units passed: other owners in this TU, exact callers with
reviewed fields to `0x004670B0`, and their exact context siblings. Unrelated
ANM support graphs were not cold-built.
[Consumer replay](../.analysis/anm-factory-roi/canonical-direct-dependents.log).

## Current ROI focus: `enemy-extension-dispatch`

The cold pinned build of `th128::EnemyExtensionData::Dispatch` (`0x00417FF0`)
has the full **18,784 B / 838 fields**, now with **793 positioned fields and
148/155 main destinations**. The strict Oracle still rejects the field
manifest. Calling the real getters directly makes the gauge (`0x1AB`,
**78 B / four fields**) and panned sound (`0x1A0`, **26 B / two fields**)
match in place. The visibility block at `0x193` now matches, and the
downstream line and curve windows and the `0x11B` fallback still match. The Y/Z
arithmetic order in `0x13C/13D` gains 12 ordinary differences; no
positioned field was lost. All 14 exact consumers passed in six scoped
cold contexts.
[Cold whole-owner proof](../.analysis/enemy-dispatch-roi/gauge-cold-proof.log) ·
[Affected replay](../.analysis/enemy-dispatch-roi/gauge-cold-dependents.log) ·
[Getter finding](KNOWLEDGE_BASE.md#direct-nested-getters-recover-the-dispatch-gauge-and-panned-sound).

Combining the direct getters with the private script-first animation
link gives **834/838 fields and 155/155 main destinations**, with
`0x103` and `0x110` matching. The four remaining field offsets are the
`0x10D` manager load and three `0x1A1` getter calls. Try direct nested
getters with the real 79 B screen factory; the five-real-caller link
positions the three getter calls but still specializes the factory
incorrectly. The private ANM cycle cut and reordered API are not
maintained changes. Ordinary residuals, including the `0x1C8` Y spill
and higher-rank `0x1B4` home, also still need closure.
[Private layout proof](../.analysis/enemy-dispatch-roi/gauge-direct-formal-full.log) ·
[Animation evidence](KNOWLEDGE_BASE.md#a-script-first-source-declaration-closes-both-dispatch-animation-arms).

## Other units and scoped replay

Use `git show a2b5351:docs/RE_HANDOFF.md` for the earlier frontier table and
[KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) for evidence; the old measurements do
not imply current receipts. The shared `InterpolateVector` still emits
741/783 B as Frame support. The private 782 B variant positions only one
of four fields; do not adopt it or change the ABI based on size. Use
`anm-vm-transition-vector3-linked`, not the older normal-COFF experiment.

[Bullet EX](KNOWLEDGE_BASE.md#disjoint-lanes-and-the-shared-position-view-make-bullet-ex-exact)
remains accepted at **3,680 B / 85 fields** including the 144 B dispatch tail.
Compare receipts before rebuilding. GUI Dialogue was stale at the previous
[receipt check](../.analysis/handoff-2026-12-15-relay/receipt-status.log).
Cold-build only the selected stale context. For shared-input edits, cover the complete
owner and use `replay-exact-units.py --unit ...` for each affected
support/header consumer; `--source` only selects primary owners. No whole-suite replay is
needed for documentation or for routine owner work.

## Storage and recovery

**Never use `git clean -fdx`.** Keep the scratch inputs and comparisons
needed for the current frontier, not an archive of obsolete verification
runs. The Enemy Frame proof logs are under `.analysis/enemy-frame-roi/`.
`build/match-linked/` is a local cache of canonical contexts, not the ledger.
Drafts, the private target, toolchain, Wine prefix and Ghidra project were
preserved.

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
