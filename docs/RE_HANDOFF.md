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

## Open frontier: `anm-vm-update-frame`

Focus on `AnmVm::Update` (`0x00459D90`, `src/AnmVmScript.cpp`), the largest
remaining mapped frontier and the shared per-VM script and geometry update.
The current receipt decodes **13,604 B / 460 fields**, with **354** positioned,
**87/116** opcode destinations and **4/4** view destinations. The strict Oracle
still rejects the exhaustive fields. Rewind opcode 75's displaced 159 B
group shifts 28 earlier destinations by 159 B. Separately, the positioned
249 B strip-arc loop differs only by its EBX/ESI roles (21 ordinary bytes).
[Current cold proof and scoped replay](../.analysis/anm-update-roi/wait-save-verify.log) ·
[Switch geometry](../.analysis/anm-update-roi/switch-geometry.log) ·
[Arc loop comparison](../.analysis/anm-update-roi/current-arc-loop-roles.log).

The wait snapshot and complete mode-9 ring window now match in place.
The wait call uses a separate VM view, leaving both scratch registers
available for the outgoing copy. That choice also commutes the X-rate
multiply in the displaced hold path, moving one field by six bytes.
[Compiler trace](../.analysis/anm-update-roi/wait-save-copy-base-trace.log) ·
[Hold tradeoff](../.analysis/anm-update-roi/wait-save-rewind-projection.log).

The [allocator trace](../.analysis/anm-update-roi/arc-pick-driver.log) shows
why the roles exchange: stock ties ESI and EBX for the cursor and tries ESI first.
An early flags snapshot makes EBX win but changes the target's flags test
and repacks interpreter stack slots. It is diagnostic only. Lexical
movement of opcode 75 is byte-neutral; keep the current baseline and
investigate the live ranges and fetch backedges separately.

Recheck without compiling:

```bash
scripts/repo-python scripts/compare-linked-function.py --unit anm-vm-update-frame
```

## Exact checkpoint: `enemy-extension-dispatch` (`7c4bb7c`)

`th128::EnemyExtensionData::Dispatch` (`0x00417FF0`, `src/EnemyExtension.cpp`)
matches **18,784 B**, all **838** linked fields and its complete switch tables.
The [direction replacement](KNOWLEDGE_BASE.md#the-direction-replacement-closes-the-private-dispatch-comparison)
and `AnmResource::CreateVmByScript` are in the maintained VC10 RTM recipe.
All **508 affected exact units in 154 contexts** passed serial cold replay;
current receipts were audited before promoting Dispatch. The independent
`MotherPauseWave` context was separately restored and verified after a failed
compile; it is not part of the migration's affected scope.

[Strict result](../.analysis/enemy-dispatch-roi/dispatcher-script-first-strict-after-resume.json) ·
[Actual scope](../.analysis/enemy-dispatch-roi/dispatcher-factory-final-scope.log) ·
[Replay audit](../.analysis/enemy-dispatch-roi/dispatcher-script-first-resumed-audit.log).
Recheck the maintained result without compiling:

```bash
scripts/repo-python scripts/compare-linked-function.py --unit enemy-extension-dispatch
```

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
