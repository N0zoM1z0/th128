# TH128 reconstruction handoff

Updated 2026-12-01 for transfer to another agent. Reconstruction work is
stopped; no compiler/analyzer job remains running from this handoff.
Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md),
[Oracles](ORACLES.md), [linked Oracle](LINKED_ORACLE.md) and
[shared tools](SHARED_TOOLS.md) before continuing.

## Current accepted state

The target is only original Japanese TH12.8 v1.00a, ignored
`resources/th128.exe`, 752640B, SHA-256
`ba515750ece845b56640fe440592fc39ebb7bdd1ed87c541b67a19b148e767d4`.
Use pinned VC10 RTM and retain `/GL` for game owners. Tool wrappers run on
one CPU at nice 10; use one Wine build at a time and this game's prefix.

[PROGRESS.md](PROGRESS.md) is generated from canonical ledgers. Current
accepted totals are 1526 functions / 120506B, including 1491 authored
functions / 119111B. There are 1646 source mappings and 119 authored source
frontiers. Private drafts and normalized diagnostic diffs add no credit.
The native reconstructed product is not yet linked or runtime-validated.

Recent reconstruction checkpoints, both pushed and remotely verified:

- `cb79354`: exact main scene Draw, 1411B / 93 address fields.
- `34f2592`: complete STD interpreter ownership/command findings and two
  rejected camera-helper experiments; no exact-count change.

The commit containing this cleanup follows these checkpoints. Read
`git log -3 --oneline` for the current local history and compare with the
remote when reporting remote state.

## Resume without discarding work

Run `git status --short --branch` and inspect the existing work first.
These three tracked modifications predate the current scene work and remain
untouched:

- `src/EclVmRun.cpp`
- `src/EclVmRun.hpp`
- `probes/ecl-vm-run-context.cpp`

Many older untracked source/probe files remain, including OpusWave03 and
older wave contexts. They are preserved work, not cleanup candidates.
Before new target-dependent work, run the once-per-session checks from
AGENTS.md:

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Documentation-only work needs diff review, not these checks or cold replay.
No maintained executable source, canonical recipe or ledger changed during
this cleanup. Progress was therefore not regenerated.

## Scene work: accepted owners and remaining frontiers

All extents below include physical gaps/tables where present. The complete
primary-TU comparison and every address field are required for exact credit.

| Scope | Current state | Evidence / next issue |
| --- | --- | --- |
| `SceneMainDraw.cpp`, `scene-main-draw` | Exact 1411B / 93 fields at 0x004041A0 | `.analysis/scene-main-draw-generic-callback-canonical.result.json`; producer `scene-main-draw-generic-callback-canonical-build.log`. Main Draw is implemented and exact. |
| `SceneSecondaryDraw.cpp`, secondary draw + callback | Exact 865B / 69 fields and 10B / one field | `.analysis/scene-layer-scene-secondary-draw{,-callback}-canonical.result.json`. |
| 3D camera, `scene-camera-apply-3d` | 375B candidate/target; four bytes differ | `.analysis/scene-layer-scene-camera-apply-3d-canonical.result.json`; right.y multiplication load order. |
| `SceneLayerDrawing.cpp`, layer draw | 741B candidate / 744B target | Frame 0x1C vs 0x14, depth-write branch/index scheduling; `.analysis/scene-layer-scene-layer-draw-canonical.result.json`. |
| Same source, object cull | 1541B / 1592B | Aligned frame 0x20C vs ordinary 0x1FC; `.analysis/scene-layer-scene-object-cull-canonical.result.json`. |
| `SceneCalc.cpp`, Calc | 1834B / 1831B | Frame 0x4C vs 0x44; `.analysis/scene-calc-refinement-canonical.log`. |
| Same source, rectangle | 303B / 303B; twelve bytes differ | All six fields replay; two x87 addition load sites; `.analysis/scene-rectangle-refinement-canonical.log`. |
| `SceneOwnerInitialization.cpp` | Exact 622B initializer and two 5B entries | `.analysis/scene-owner-initialize-canonical.result.json`, `scene-owner-{calc,draw}-callback-canonical.result.json`. |
| `SceneStdLoading.cpp`, legacy `cbf-load-std` unit | Exact 299B / eleven fields | `.analysis/scene-std-loading-canonical.result.json`; replaces the old CbfLoadStd mapping, no duplicate credit. |
| `SceneOwnerLifecycle.cpp` | Exact 601B / 49 fields | `.analysis/scene-owner-dtor-canonical.result.json`. |

Keep the main Draw's real type-three effect/lazy timer initialization,
signed 34-frame threshold, captured packed color and typed counter/flag
view. Preserve manager lifetimes/reloads in both Draw bodies. The existing
main callback is already mapped and must not be counted again.

Keep Calc's ordered `weight >= 0` test: unordered weights take the alpha-zero
path. Keep the live three-float buffer; it recovers the protected frame and
ECX receiver. Cull must retain all sixteen samples and its unordered-distance
continuation. Target source/TU identity remains provisional.

Rejected camera variants are recorded in
`.analysis/scene-camera-cross-{order,output,pointer}.log`. Reversing source
operands did not help; an output-reference aggregate helper moved the two
instruction differences to right.x; scalar pointer-output gave 369B and a
0x24 frame. None was adopted. See the last knowledge sections before
repeating these source forms.

## Interrupted STD and mesh drafts

These are authored C++ drafts, not maintained source mappings or exact units.
The five files briefly placed in the working source/probe directories were
moved, with identical contents, to:

`.analysis/pending/scene-std-20261201/`

That directory preserves their `src/` and `probes/` relative paths:
`SceneStdInterpreter.{cpp,hpp}`, `SceneMeshConstruction.{cpp,hpp}` and
`scene-std-interpreter-context.cpp`. No canonical unit was added. Restore
those explicit files to their original paths only when continuing this work.
Older private experiment sources and build drivers remain in `.analysis/`.

Latest combined diagnostic: `.analysis/scene-std-interpreter-mesh.log`.
It links real Calc, transition, timer, VM, manager, resource and mesh source:

| Draft owner | Candidate / target | Remaining issue |
| --- | --- | --- |
| STD interpreter 0x004055F0 | 3308B / 3056B | EH frame is now present, but 0xB0 vs 0xA0, copies/lifetimes and call interfaces differ. |
| Mesh constructor 0x00412430 | 234B / 274B | Two stack parameters/RET 8 vs target private column register + one stack parameter/RET 4; loop temporaries differ. |
| Mesh VM creator 0x00435BC0 | 164B / 166B | Source AnmId value return differs from target result storage; frame/loop scheduling differ. |

The 16B mesh callback agrees only diagnostically; 0x00412420 already has an
independent exact EndVmMini::OnMeshUpdate mapping. Do not duplicate it.
Keep natural APIs; result-storage observations do not justify a fabricated
ABI or changing the shared AnmId type to force this context.

Successful attested STD evidence:
`.analysis/scene-std-interpreter-code-span.txt` (2952B including one NOP) and
`.analysis/scene-std-interpreter-owned-bytes.txt` (all 3056B). The two jump
tables are nineteen and seven entries at 0x00406178/0x004061C4. The first
`complete-span` attempt failed because it tried to decode table data; use
the later split queries. Mesh evidence is
`.analysis/scene-mesh-{constructor,vm}-review.txt`, with matching producer logs.

Opcode 0 skips command advance and script-timer increment but still updates
camera interpolation/motion. Modes 5/6/7 use the float-rounded sine input
`2*pi*t/period - pi`, without NormalizeAngle. DC C9 writes ST1, not ST0;
ignore the misleading one-operand/decompiler reading. The first 3316B
private draft had the wrong formula and no EH frame; the later draft fixes
both. The target really allocates `columns * 4 - 1` bytes for each of the
two mesh arrays. Do not silently change this to `(columns - 1) * 4`.

Next useful action is to read the combined log and the final knowledge
section, then choose a concrete source/ABI hypothesis. No build is pending
and no new cold comparison is required merely to inspect this handoff.

## Rebuild only the affected scope

Main-body/probe-only edits need the eleven-TU main context:

```bash
flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit scene-main-draw
scripts/repo-python scripts/compare-linked-function.py --unit scene-main-draw
```

Layer/secondary source or shared layer-header/probe edits affect three
contexts, 23 TUs and six owners. Preserve the three existing exact owners;
layer, cull and camera are currently expected rejections:

```bash
flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit scene-layer-draw --unit scene-object-cull --unit scene-secondary-draw --unit scene-secondary-draw-callback --unit scene-camera-apply-3d --unit scene-main-draw
```

Then run `compare-linked-function.py --unit NAME` for all six selectors.
Calc-body-only edits need `scene-calc` and `scene-mesh-set-rectangle`, sharing
one four-TU context. Lifecycle-body edits also affect the frame consumer;
build `scene-owner-dtor` and `gt-game-thread-draw-hook`, then compare both
and the full `game-thread-frame` frontier.

A shared `SceneFlash.hpp` edit now reaches **eleven contexts / 91 TUs**,
not the earlier eight / 68. Current context roots are GameThreadFrame,
SceneStdLoading, SceneFlash, GameThreadConstruction, GameThreadStartup,
SceneOwnerLifecycle, SceneOwnerInitialization, SceneCalc, SceneSecondaryDraw,
SceneLayerDrawing and SceneMainDraw. Inspect their recipes and compare all
owners, including frontiers, if that header changes. This is not a request
to replay them for this documentation cleanup.

Other current frontiers include GameThreadFrame 1221/1227B, startup
1422/1467B, PlayerOptions 1908/2168B and GuiScoreDisplay 273/278B. Their
canonical recipes and knowledge sections retain the details. The old
1022-line handoff is available in Git at `34f2592:docs/RE_HANDOFF.md`;
its historical next-step text is not current guidance.

## Retained state and storage cleanup

The 2026-12-01 cleanup removed 987 old, noncanonical WIP `.obj`, `.exe`,
`.pdb` and `.map` files: 63.91 MiB logical / 65.52 MiB allocated space.
No canonical unit uses a `build/wip/` output. Eleven obsolete support
objects outside both current recipes and receipts were also removed
(1.42 MiB logical / 1.44 MiB allocated). All current canonical receipt
artifacts, private target, compiler, Wine prefix and Ghidra project were
retained. Source/probe files, experiment logs and `.analysis/` evidence
were retained; the five new unmapped files were organized as described above.

Current private incremental drivers still have their required artifacts in
`build/wip/SceneStdInterpreter`, `SceneStdInterpreterMesh` and
`SceneMeshConstruction`. Other old WIP binaries/maps are absent; rebuild
only the selected experiment if needed. The private removal list is
`.analysis/storage-cleanup-20261201.txt`. Historical result logs were not
rewritten. Never run `git clean -fdx`.
