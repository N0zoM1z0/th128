# TH128 reconstruction handoff

The only target is original Japanese TH12.8 v1.00a, compared with pinned
**VC10 RTM**. Start with [AGENTS.md](../AGENTS.md), the
[workflow](RE_WORKFLOW.md), [Oracle policy](ORACLES.md) and
[linked acceptance rules](LINKED_ORACLE.md). Use [generated progress](PROGRESS.md)
and [`matches.csv`](../config/matches.csv) for accepted status. The inventory
is provisional; the native Windows product has not been linked or runtime-validated.

## Resume safely

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Use the ignored `resources/th128.exe`, not a patched or Steam build. Keep the
[TH128-local Wine prefix and Ghidra project](SHARED_TOOLS.md) isolated and run
heavy jobs serially. Preserve the existing edit to `probes/ecl-vm-run-context.cpp`
and the untracked `src/` and `probes/` drafts. The maintained ECL caller is
`probes/ecl-run-caller-context.cpp`; do not apply an old transfer patch over
this worktree. Stage explicit paths. Local checkpoints and remote publication
are separate.

## Open frontier: `enemy-extension-dispatch`

`th128::EnemyExtensionData::Dispatch` (`0x00417FF0`, `src/EnemyExtension.cpp`)
is **not exact**. The last cold maintained build reproduced the full
**18,784 B** extent and **838** field bindings, with **793** at target offsets
and **148/155** main switch destinations positioned. The strict comparison
rejected the exhaustive field manifest. The maintained `0x1C8` change at
`93433ee` gained 16 ordinary bytes, four in `0x1C8` and twelve in `0x13C/13D`,
with no losses. All 14 affected exact units in six contexts passed.
[Whole-owner delta](../.analysis/enemy-dispatch-roi/coordinates-cold-proof.log) ·
[Affected replay](../.analysis/enemy-dispatch-roi/coordinates-cold-dependents.log) ·
[Source finding](KNOWLEDGE_BASE.md#paired-binary32-snapshots-close-the-nonnullable-coordinates).

When working on this unit, compare the maintained receipt first:

```bash
scripts/repo-python scripts/compare-linked-function.py --unit enemy-extension-dispatch
```

**Next scoped candidate, not applied:** reuse `return BindSub(resource, subName);`
in `EclVm::JumpToSub` (`src/EclVmHelpers.cpp`). A private relink of the
maintained graph restores the entire `0x265` arm and gains four ordinary bytes
with no losses. Adoption needs a cold Dispatch comparison plus the 41 affected
exact units in seven contexts. The private rank change is not a drop-in port:
the maintained controls fix `0x1B4` but regress previously matching bytes.
[Restart delta](../.analysis/enemy-dispatch-roi/jump-canonical-full-delta.log) ·
[Rank controls](../.analysis/enemy-dispatch-roi/rank-maintained-cohort.log).

**Separate private link:** `jump-partition-bind-rank` positions **837/838 fields
and 155/155 main destinations**, leaving **31 ordinary residual bytes** across
`0x104`, `0x107`, `0x114`, `0x117` and `0x10D`. Its sole displaced field is
the `0x10D` manager load. This link depends on a diagnostic ANM cycle cut and
alternate call forms; it is not a maintained recipe or an acceptance result.
See the [private resume notes](../.analysis/enemy-dispatch-roi/resume.md) for
inputs and rebuild order. To recheck the retained private artifacts without a
relink:

```bash
scripts/repo-python .analysis/enemy-dispatch-roi/screen-after-gauge-proof.py --jump
```

[Private proof](../.analysis/enemy-dispatch-roi/jump-rank-balanced-proof.log) ·
[Rank and restart findings](KNOWLEDGE_BASE.md#the-private-dispatch-link-closes-the-rank-spill-and-boss-restart).

## Recent exact checkpoints

| Unit | Complete scope | What to preserve |
| --- | --- | --- |
| `anm-resource-create-vm` (`6d47c34`) | 364 B / 18 fields | [Separate UI and world release exits](KNOWLEDGE_BASE.md#separate-ui-and-world-release-exits-make-createvm-exact). All 18 affected units passed. |
| `card-start` (`e2c18dd`) | 1,496 B / 63 fields / four tables | [Real Dispatch caller and non-escaping ANM manager slot](KNOWLEDGE_BASE.md#a-non-escaping-anm-manager-slot-makes-card-start-exact); no Card Start source change. |
| `enemy-frame-update` (`6889573`) | 4,609 B / 135 fields | [Checked animation-slot view](KNOWLEDGE_BASE.md#a-checked-animation-slot-view-makes-enemy-frame-update-exact), conditional rebind and live mesh predicate. Its factory and nine dependent exact units passed. |
| `bullet-ex-process-commands` (`029ffb3`) | 3,680 B / 85 fields | [Disjoint lanes and shared position view](KNOWLEDGE_BASE.md#disjoint-lanes-and-the-shared-position-view-make-bullet-ex-exact); includes the 144 B dispatch tail. |

The [architecture map](ARCHITECTURE.md) locates other owners. Older frontier
measurements (`git show a2b5351:docs/RE_HANDOFF.md`) do not establish current
receipts. The ANM-shared `InterpolateVector` is still a frontier; use
`anm-vm-transition-vector3-linked`, not the old normal-COFF trial.

## Storage and recovery

**Never use `git clean -fdx`.** `build/match-linked/` is a cache of canonical
contexts, not the ledger. Retain the private target, prefix, analyzer project,
drafts, and the active Dispatch build and donor inputs. Superseded private
build outputs and raw traces can be pruned after recording the results;
older `.analysis/` paths in the docs are provenance, not required live files.

If a selected receipt is missing or stale, cold-build only that context:

```bash
scripts/repo-python scripts/build-match-unit.py --unit UNIT
scripts/repo-python scripts/compare-linked-function.py --unit UNIT
```

For shared-source or header edits, name affected exact consumers explicitly
with `replay-exact-units.py --unit …`; `--source` selects primary owners only.
Do not cold-replay unaffected units for routine changes. Git carries the
recipes and findings, not private inputs, experiment outputs or drafts.
