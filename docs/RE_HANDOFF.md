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

## Latest exact: `EnemyFrameData::Update`

`enemy-frame-update` (`0x00416160`) is exact in `src/EnemyFrame.cpp`:
**4,609 B / 135 fields**, zero differences. The shared `EnemyFrame`
context still matches `enemy-frame-create-animation` (**162 B / 11 fields**).
The non-owning checked slot restores the independent ID sample and final
LEA. Keep it, the live mesh row predicate, and X/Y/Z measurement publication.
[Canonical replay](../.analysis/enemy-frame-roi/canonical-frame-replay.log) ·
[Scoped replay of all nine dependent exact units](../.analysis/enemy-frame-roi/canonical-frame-consumers.log) ·
[Compiler finding](KNOWLEDGE_BASE.md#a-checked-animation-slot-view-makes-enemy-frame-update-exact).

## Current ROI focus: `card-start`

The cold receipt is current and the strict comparison rejects one displaced
ANM manager field. Diagnostic score: **1,496 B**, all four tables,
**62/63** positioned fields and nine ordinary differences. The closest
private 1,496 B body differs only by a 15 B load permutation.

`track-input-val` reaches PreEncode in the target's logical order, but
reads the ID through EAX and also assigns the actor root to EAX; the pass
then swaps the two globals. A live actor expression recovers EDX without
recovering the order. Preserve the stack ID and the already-matching
publication/lookup suffix. Do not repeat argument-order or accessor-only
controls. Compare the maintained body using
`scripts/repo-python scripts/compare-linked-function.py --unit card-start`;
rebuild only its context if stale.
[Trace and controls](KNOWLEDGE_BASE.md#card-starts-constructor-candidate-loses-its-input-order-in-preencode) ·
[Canonical diagnostic](../.analysis/card-start-roi/canonical-score.log).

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
reported stale Dispatch, Card Start and GUI Dialogue contexts. Cold-build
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
