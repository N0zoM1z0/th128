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

## Latest exact: `card-start`

`CardInfActions::Start` (`0x0040DD70`) is exact: **1,496 B / 63 fields**,
all four tables and zero differences. The source is unchanged. The scoped
ANM context preserves the factory ABI without exposing the address of the
mutable manager pointer slot, removing spurious scheduler dependencies.
[Canonical replay](../.analysis/card-start-roi/canonical-exact-replay.log) ·
[Compiler finding](KNOWLEDGE_BASE.md#a-non-escaping-anm-manager-slot-makes-card-start-exact).

The preceding [Enemy Frame checkpoint](KNOWLEDGE_BASE.md#a-checked-animation-slot-view-makes-enemy-frame-update-exact)
passed **4,609 B / 135 fields** and its factory plus all nine dependent exact
units. Preserve the checked slot and live mesh row predicate.

## Next ROI focus: `anm-resource-create-vm`

Compare `scripts/repo-python scripts/compare-linked-function.py --unit anm-resource-create-vm`;
if stale, build only that context first. The last full comparison had the
correct **364 B** extent and first **331 B**, with only the three saved
register restores placed before rather than after the release. The shared
factory sits on both GUI and enemy animation paths. Trace the return and
release lifetimes at shrink-wrap entry; do not reschedule the matched body
or move result publication after unlocking.
[Pass trace and controls](KNOWLEDGE_BASE.md#createvms-early-register-restores-are-inserted-by-shrink-wrapping).

## Other units and scoped replay

Use `git show a2b5351:docs/RE_HANDOFF.md` for the earlier frontier table and
[KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) for evidence; the old measurements do
not imply current receipts. The shared `InterpolateVector` still emits
741/783 B as Frame support. The private 782 B variant positions only one
of four fields; do not adopt it or change the ABI based on size. Use
`anm-vm-transition-vector3-linked`, not the older normal-COFF experiment.

[Bullet EX](KNOWLEDGE_BASE.md#disjoint-lanes-and-the-shared-position-view-make-bullet-ex-exact)
remains accepted at **3,680 B / 85 fields** including the 144 B dispatch tail.
Compare other receipts before rebuilding: the older [receipt check](../.analysis/handoff-2026-12-15-relay/receipt-status.log)
reported stale Dispatch and GUI Dialogue contexts. Cold-build
only the selected stale context. For shared-input edits, cover the complete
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
