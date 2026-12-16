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
is **not exact**. The cold maintained build reproduces the full **18,784 B**
extent and **838** field bindings, with **796** at target offsets and
**148/155** main switch destinations positioned. Direct adjustment decoding
in `0x112` fixes one SIB byte, but the shared `0x103` tail is still one byte
late. The nested resource lookup reduces `0x10D`'s ordinary residuals
from **11 to seven**, with no byte or linkage changes in other arms.
The `0x104` spawn, `0x1A1` screen-effect and `0x265` boss-restart arms
remain matched. All 14 affected exact units passed in six contexts;
the strict Dispatch comparison still rejects the exhaustive field manifest.
[Cold Dispatch proof](../.analysis/enemy-dispatch-roi/direction-cold-proof-full.log) ·
[Scoped replay](../.analysis/enemy-dispatch-roi/direction-cold-dependents.log) ·
[Source finding](KNOWLEDGE_BASE.md#nested-resource-lookup-improves-the-maintained-direction-arm).

When working on this unit, compare the maintained receipt first:

```bash
scripts/repo-python scripts/compare-linked-function.py --unit enemy-extension-dispatch
```

The private rank change is not a drop-in port: the maintained controls fix
`0x1B4` but regress previously matching bytes.
[Rank controls](../.analysis/enemy-dispatch-roi/rank-maintained-cohort.log).

**Separate private link:** the [direct X getter and nested animation lookup](KNOWLEDGE_BASE.md#the-direct-x-getter-preserves-both-spawn-and-translation)
leave **12 ordinary residual bytes**, split evenly between `0x114` and
`0x10D`. The 18,784 B link positions **837/838 fields and 155/155 main
destinations**; the `0x10D` manager DIR32 at `+0xEFA` belongs at `+0xEF4`.
The link uses the real normal-COFF `AnmManager::UpdateVm` (itself still
15/20 B) and alternate private call forms. Recheck without relinking:

```bash
scripts/repo-python .analysis/enemy-dispatch-roi/screen-after-gauge-proof.py --jump \
  --followup x-native-match-direction-call-config-nested \
  --offset-matched --rank-command --x-native --nested-direction
```

[Private proof](../.analysis/enemy-dispatch-roi/x-native-direction-whole-proof.log) ·
[Private rebuild notes](../.analysis/enemy-dispatch-roi/resume.md). The
[script-first factory migration](KNOWLEDGE_BASE.md#direct-script-first-animation-calls-need-no-compatibility-wrapper)
preserves the private geometry and 13 direct exact-owner/consumer
comparisons in warm trials. The same private Dispatch bytes now replay with
current receipt-bound support objects in maintained order, including the
stock screen probe, and with real GUI action bodies. Its shared-header
replay is broader; no migration or exact status change has been applied to
maintained sources. [Current-support proof](../.analysis/enemy-dispatch-roi/factory-maintained-cohort-stock-screen-proof.log).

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
