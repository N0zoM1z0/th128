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

## Current ROI focus: `anm-resource-create-vm`

The canonical comparison still rejects three fields. The **364 B** owner
agrees through the first **331 B**; the only remaining difference is where
EDI/ESI/EBX are restored relative to release. Keep the result store before
unlock and the target's stack reload after it.

The 367 B return-cleanup and scalar-ID controls solve both the publication
and restore order but return via ESI and split the two world arms' outgoing
slot setup. The exact World/UI updater peers do not shrink-wrap because
of stack alignment, a route unavailable to the unaligned factory. Typed
Supervisor storage with real `ThreadInf` is neutral. Continue with the
result/restore lifetimes at shrink-wrap entry, not further lock spelling
permutations. Compare via
`scripts/repo-python scripts/compare-linked-function.py --unit anm-resource-create-vm`;
cold-build only this context if stale.
[Current proof](../.analysis/anm-factory-roi/canonical-pair-proof.log) ·
[Cleanup and peer evidence](KNOWLEDGE_BASE.md#a-full-expression-release-keeps-the-factorys-early-result-and-late-restores-but-changes-its-return-carrier).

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
