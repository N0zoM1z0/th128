# TH128 reconstruction handoff

Updated 2026-12-01 after joining the real enemy-frame pair interpolator.
Three affected cold contexts and eight complete comparisons are finished; no job remains.
The 150B ECL getter remains exact. The 105-owner ANM replay has unchanged inputs.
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
accepted totals are 1533 functions / 121203B, including 1499 authored
functions / 119829B. There are 1670 source mappings and 135 authored source
frontiers. Four historical claims / 399B were withdrawn for wrong constant
or CRT call identities; historical results are preserved. Private drafts and normalized diagnostic diffs add no credit.
The native reconstructed product is not yet linked or runtime-validated.

Recent reconstruction checkpoints, pushed and remotely verified:

- `cb79354`: exact main scene Draw, 1411B / 93 address fields.
- `34f2592`: complete STD interpreter ownership/command findings and two
  rejected camera-helper experiments; no exact-count change.
- `1f3ec18`: rectangle step-storage/lifetime exclusions; no exact-count change.
- `4cfe208`: exact 166B mesh VM creator and constructor frontier.
- `fef44d2`: constructor lookup/zeroing refinement to 269/274B and complete
  constructor call-shape review; exact creator retained.
- `f0206cb`: exact 348B effect factory / seventeen fields, including its EH address.
- `79b1535`: exact 73B emission draw and 87/88B update frontier.
- `60bf240`: exact 44B shared ring draw and update/polar/line frontiers.

- `6c82285`: exact 50B Ending calc callback and initializer/Calc frontiers.

`4ad22a1` added the complete 714B Ending state constructor frontier and inlined
EH provenance. `ad34855` added the script interpreter frontier and two exact
image-loading owners. `a1e5c5b` recovered exact Calc, its tick wrapper and the
global image-loading copy. `e695b2c` kept the 178B state destructor exact with
real providers, added a 27B destroy entry and withdrew unsupported historical
417B credit. Checkpoint `9a51efb` proves
that 417B owner under its reviewed separate Chain cut ABI and consolidates four
exact runtime dispatch/cut owners in ChainWave. Read
`git log -3 --oneline` for the current local history and compare with the
remote when reporting remote state.

## Resume without discarding work

Run `git status --short --branch` and inspect the existing work first.
These three files had tracked modifications before the large-function work.
Their original contents are preserved under `.analysis/pending/ecl-large-20261201/`:

- `src/EclVmRun.cpp`
- `src/EclVmRun.hpp`
- `probes/ecl-vm-run-context.cpp`

The maintained runner/header have since been continued and committed. Only
the old synthetic probe remains dirty and inactive; preserve it.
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
The earlier storage cleanup changed no maintained executable inputs. Current
large-function work uses the affected-scope commands below.

## Current large-function focus

The operator explicitly requested large/key functions. Current work is the
4,609B enemy frame owner and its real providers; ANM/ECL interpreter frontiers
remain open. Small helpers are dependencies only.

`EnemyFrameData::Update` (`enemy-frame-update`, 0x00416160, 4609B) now has
complete natural source in `src/EnemyFrame.cpp/.hpp`. The physical receiver
is whole-enemy+0x11C8; this owner connects motion, real ECL, damage/death,
collision, fourteen ANM attachments and mesh deformation. Its complete target
contract has 71 REL32 calls and 64 DIR32 fields, no owned tables. The final
candidate is **4455/4609B**. Joining the real pair provider naturally restored
**incoming ECX, data held in ESI and the target 0x54 frame**. All 135 field
identity/addend counts agree; the first pair call and two normalization calls
now occupy target field offsets 161, 183 and 192. Snapshot scheduling, result
storage and later instructions still differ; the complete owner remains rejected.

The position composer (`enemy-frame-compose-position`, 0x00416030) remains
**276/300B**, both fields present, frame 0x1C, incoming EDI versus target ESI.
The new pair provider (`enemy-frame-step-pair`, 0x0041EB00) is **577/607B**,
with all four field identities, private EDI input / EBX output, frame 0x2C
versus target 0x28. It is real natural code in `src/EclRunMath.cpp`, sharing
its existing easing body. Seven logical provider interfaces remain unresolved.
All three owners are source frontiers; no new exact credit or native closure.

Read the last two knowledge sections for FP rounding boundaries, hidden damage
division, motion copying and the rejected POD/non-POD value-return experiments.
Current evidence: `.analysis/enemy-frame-pair-{math,frame}-snapshot.{json,asm}`,
corresponding `-build.log` and strict result files. Field identity/addend counts
are in `.analysis/enemy-frame-pair-snapshot-field-counts.json`. The initial
math-primary diagnostic accidentally dropped inherited /Ob1 settings for four
support files; only the corrected snapshot family is current evidence.

Next investigate the target's use of the known pair output buffer. The current
caller consumes the returned pointer and emits an extra MOV EDI,EAX; the target
loads the stack pair directly. Using the real output buffer after the call is a
natural source hypothesis, not a register annotation. Also review the existing
real ZunTimer::SetCurrent boundary for the provider's expiration stores.
The 783B vector provider at 0x004065D0 already has a maintained anonymous-namespace
view (`InterpolateVector`, `src/AnmVmScript.cpp`); reconcile that implementation
before exposing it to the frame owner. Do not add another unreconciled copy.
ANM source edits would affect its known accepted consumers; pair-only work does not.

`EclRunMath.cpp` edits affect three contexts / eight selectors. The current
pair-only pass rebuilt each context once at the final source state and compared
all eight: GetIntArg retains a complete 150B / one-relocation zero-difference
pass; seven frontiers reject. The source mapping total rises by one, with zero
new exact credit. Full affected-scope commands are:

```bash
scripts/repo-python scripts/build-match-unit.py --unit enemy-frame-update
scripts/repo-python scripts/build-match-unit.py --unit enemy-frame-step-pair
scripts/repo-python scripts/build-match-unit.py --unit ecl-run-main
scripts/repo-python scripts/compare-linked-function.py --unit enemy-frame-update
scripts/repo-python scripts/compare-linked-function.py --unit enemy-frame-compose-position
scripts/repo-python scripts/compare-linked-function.py --unit enemy-frame-step-pair
scripts/repo-python scripts/compare-linked-function.py --unit ecl-run-main
scripts/repo-python scripts/compare-linked-function.py --unit ecl-run-all-contexts
scripts/repo-python scripts/compare-linked-function.py --unit ecl-run-get-int-arg
scripts/repo-python scripts/compare-linked-function.py --unit ecl-run-get-int-arg0-ptr
scripts/repo-python scripts/compare-linked-function.py --unit ecl-run-stack-push
```

`AnmVm::Update` (`anm-vm-update-frame`, 0x00459D90, 13604B) now has a full
436-field target contract, including both owned DWORD tables. The natural
source repairs opcode-40/47 operand ordering, view/interpolation result
storage and widened-binary32 two-pi/0.99 constants, and removes this owner's
volatile scheduling hints. Fresh cold candidate: **13628B / frame 0xCC**;
target frame 0xEC. The Oracle correctly rejects the complete owner size.
Four resolver counts now agree; cursor allocation, return layout and folded
child/RNG/binder/allocation calls remain. Read the final knowledge sections
before further experiments; shared return labels were tried and rejected.

Current evidence:

- `.analysis/anm-update-large-target-{review,code}.txt`
- `.analysis/anm-update-large-complete-observations.json`
- `.analysis/anm-update-large-final-cold-build.log`
- `.analysis/anm-update-large-canonical.err`
- `.analysis/anm-update-large-affected-replay.log` (105 retained exact owners,
  29 contexts; serialized Wine, one CPU, nice 10)

The shared timer implementations and historical `SaSinF` body were not
changed. Their four wrong symbolic exact claims are now frontiers, with
source repairs still needed. The corrected main owner earns no exact credit.

Next large ECL owners, already separated by target evidence:

- `0x0046E100`, 7453B: generic `EclRunContext::Run`, receiver EBX, 64-entry
  DWORD table + 93-byte selector table; caller `0x0046FE20`.
- `0x00417FF0`, 18784B: enemy extension opcodes 0x100..0x267, receiver ECX,
  VM at owner+0x3F7C, real EH frame; wrapper `0x00417FE0`.

The generic source mapping is now `ecl-run-main`. Its clean context enters
real `RunAllContexts`, supplies `EclRunMath.cpp` and the existing real timer
provider, and retains `/GL`. The 2D view, opcode 86/87/89 ordering and real
scalar/Hermite bodies follow the full target review. Source corrections reverse
the interrupted erroneous opcode-80/88 swap. The old probe remains a preserved
draft and is not part of the new canonical ECL contexts.

Read `.analysis/ecl-main-large-target-code.txt` and
`.analysis/ecl-main-large-provider-review.txt` before further changes. The current
canonical cold build is `.analysis/ecl-large-real-alias-canonical-build.log`;
full observations/results use `.analysis/ecl-large-real-alias-*`. The runner is 7141/7453B,
179/180 fields; its full PDB-extent gate rejects. All calls except one merged
async-spawn site have the expected counts. Existing 150B getter credit is
freshly re-proved in the real context; the 47/48B pointer getter and 72/74B
push remain frontiers. All 105 ANM comparisons passed.

Continue with the ECL alignment/call-shape frontier or ANM aggregate lifetimes.
For ECL, target runner alignment belongs to frame 0x130; the candidate hoists
it into RunAllContexts and uses frame 0x134. The separate scheduling TU and
noinline runner trials did not fix this and were rejected. Do not add fake
address escapes. Preserve the original raw-word stack-copy semantics; the
by-value typed-push variant was also rejected. Read the last knowledge section
and `.analysis/ecl-main-large-final-observations.json` before editing.

Next useful command after ECL source changes:

```bash
scripts/repo-python scripts/build-match-unit.py --unit ecl-run-main
scripts/repo-python scripts/compare-linked-function.py --unit ecl-run-main
scripts/repo-python scripts/compare-linked-function.py --unit ecl-run-get-int-arg
```

The ECL recipes now share one four-TU context: real caller probe, runner,
math/interpolation providers and timer. `EclRunMath.cpp` contains the faithful
provider algorithms; its FSINCOS counterpart remains a C++ codegen frontier.
Both large owners still earn no exact credit. The current source/input receipt
is the real-alias canonical build, not the earlier trial artifacts.

The target rotation has two callers; Enemy Calc passes identical input/output
pointers at 0x00416866. The clean caller probe now preserves this real in-place
use, and the provider writes Y before saved X. It is 85/94B, not exact.
`ecl-run-all-contexts` is now a separate 163B/three-field source frontier in the
same context. Its equal-sized candidate still fails exhaustive field replay.
An extra float-reader wrapper changed neither runner nor frame and was not
retained; `pow` square spellings also added nonexistent calls and were rejected.

For the 18,784B enemy hook, read `.analysis/enemy-ecl-hook-large-code.txt` and
`enemy-ecl-hook-large-tables.txt`. The 11B wrapper adds 0x11C8 to the enemy
receiver before entering the data view. Decompiler case labels are selector
indices, not opcodes. Opcodes 0x1A3/0x1A4 are the two -1 wait returns; opcode
0x20E constructs SceneMesh(17,17) and explains the real EH state. The hook
remains unmapped. Read the final knowledge section before beginning its source.

## Ending interpreter refinement

The key 1,696B Ending interpreter now shares a small inline timer-reset
helper for opcode 12. This restores the target ordering of the last timer
stores before flags/color initialization. It still has 88 fields and all
18 owned DWORD entries, and still fails at field offset 610 versus 609.
Wait-count lifetime, sound/cleanup layout, cursor/opcode allocation and the
slow tick's operand order remain. Read the final knowledge section before
repeating the rejected wait/helper/float/label experiments.

Only `src/EndingScript.cpp` changed. Its four recipes share the 24-TU
`build/match-linked/EndingScript` context; other Ending initialization and
ANM contexts do not consume this source. The current producer is
`.analysis/ending-large-reset-canonical-build.log`; current results use
`.analysis/ending-large-reset-canonical-UNIT.*`. The three existing image
loaders pass their complete 82B/76B/82B owners again; the interpreter still
rejects. No exact-count or ledger change. Source changes require a
cold build of this context and all four complete comparisons. Documentation
changes do not require compilation or replay.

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
| `SceneMeshConstruction.cpp`, VM creator | Exact 166B / five fields at 0x00435BC0 | `.analysis/scene-mesh-create-vm-field-order-canonical.result.json`; natural member result, increasing vertex index and z/rhw/color initialization order. |
| Same source, constructor | 269B / 274B frontier | `.analysis/scene-mesh-constructor-resolve-helper-canonical.result.json`; shared ID resolver and memset recover loop/zeroing shapes. Frame, allocation cleanup, EBX save and loop entry still differ. |
| `SceneEffectFactory.cpp`, effect factory | Exact 348B / seventeen fields at 0x00412100 | `.analysis/scene-effect-factory-canonical.result.json`; fixed-definition member, named resource result and owner-qualified EH address. |
| Same source, emission drawing | Exact 73B / four fields at 0x00412DA0 | `.analysis/scene-effect-emission-draw-canonical.result.json`; real ApplyState and DrawFilledCircle implementations. |
| Same source, emission update | 87B / 88B frontier at 0x00412D40 | `.analysis/scene-effect-emission-update-canonical.result.json`; cached current load versus target memory threshold compare followed by reload. |
| `EndingInitialization.cpp`, calc callback | Exact 50B / four fields at 0x004136E0 | `.analysis/ending-initialize-callback-canonical.result.json`; real Calc provider recovers receiver EDI. |
| Same source, initializer | 521B / 521B frontier at 0x004131D0 | Real constructor recovers private stack call; GUI/completion-byte scheduling remains. |
| Same source, Calc | Exact 116B / five fields at 0x00413650 | Observed inline script/timer wrapper restores update-first block layout. |
| Same source, state tick | Exact 32B / two fields at 0x00413A00 | Normalize completion to one, otherwise increment first timer; no observed callers. |
| Same source, script state constructor | 714B / 714B; four ordinary bytes differ | Complete eighteen-field replay; first ID capture/store sequence at offsets 278..281. |
| `EndingScript.cpp`, script interpreter | 1696B / 1696B frontier | Complete code/alignment + 18-entry table, 88 fields declared; reset helper recovers the final timer/flags store order. Field placement still differs at 610 versus 609. |
| Same source, global image-loading copy | Exact 82B / four fields at 0x00413110 | Unreferenced full copy; independent primary-TU owner. |
| Same source, global image loader | Exact 82B / four fields at 0x004140C0 | Actual zero-argument worker reads global state; explicit ThreadInf callback interface cast. |
| Same source, state image loader | Exact 76B / three fields at 0x00414120 | Private state input EAX; no observed incoming references. |
| `EndingLifetime.cpp`, state destructor | Exact 178B / four fields at 0x00412FC0 | Replaces synthetic CbkThreadBase context with real ThreadInf/ANM. |
| Same source, owner destructor | Exact 417B / 37 fields under reviewed separate Chain cut ABI | New caller-owner proof; full-provider family still differs at45/47/125/127. Original linked closure unknown. |
| Same source, global destroy | Exact 27B / three fields at 0x00413630 | Capture owner, call real destructor and deallocate captured pointer. |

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

The original five-file draft snapshot is preserved at:

`.analysis/pending/scene-std-20261201/`

It preserves `src/` and `probes/` relative paths. The interpreter source,
header and probe remain private drafts. Mesh construction source/header have
now been restored and refined in maintained `src/`, with a dedicated probe and
two canonical units. Do not overwrite the newer member-return implementation
with the old free-function snapshot. Older private experiments remain in
`.analysis/`.

Historical combined diagnostic: `.analysis/scene-std-interpreter-mesh.log`.
It links real Calc, transition, timer, VM, manager, resource and mesh source:

| Draft owner | Candidate / target | Remaining issue |
| --- | --- | --- |
| STD interpreter 0x004055F0 | 3308B / 3056B | EH frame is now present, but 0xB0 vs 0xA0, copies/lifetimes and call interfaces differ. |
| Mesh constructor 0x00412430 | 234B / 274B | Two stack parameters/RET 8 vs target private column register + one stack parameter/RET 4; loop temporaries differ. |
| Mesh VM creator 0x00435BC0 | 164B / 166B | Source AnmId value return differs from target result storage; frame/loop scheduling differ. |

The newer member-helper family is
`.analysis/scene-mesh-member-generic-api.log`: interpreter 3284/3056B,
constructor 264/274B and creator initially 165/166B. The creator's final
z/rhw/color source order is now strictly exact in the maintained context.
The shared AnmId type and all shared headers remain unchanged. The existing
generic ANM probe preserves full resource/manager APIs against constant-call
specialization. The successful attested caller query
`.analysis/scene-mesh-caller-412100-20261201.txt` confirms columns16/rows16;
STD supplies columns17/rows7 and columns17/rows17. The successful attested
`.analysis/scene-mesh-fourth-call-setup.txt` now confirms the fourth constructor
call at 0x0041C32A also uses columns17/rows17. The complete known shapes are
16/16, 17/7 and 17/17; the latter occurs twice.

The maintained shared reference resolver plus full 24B memset advances the
constructor to 269/274B while preserving the strict 166B/five-field creator
pass in `.analysis/scene-mesh-create-vm-resolve-helper-canonical.result.json`.
Producer: `.analysis/scene-mesh-resolve-helper-canonical-build.log`.
Private split-zero, pointer resolver, named ID, count local, guarded loop and
observed-call-shape variants are recorded in the latest knowledge section.
A single neighboring-EH-motivated /EHsc measurement changed neither function;
the canonical compiler profiles remain unchanged.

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

Next investigate the Ending interpreter dispatch/wait layout. The state
constructor still has its four-byte ID forwarding issue; ring/mesh work remains independent. Attested
`.analysis/scene-effect-{factory,dispatch}-review.txt` covers the 348B factory
and its only caller, that callback. The factory is now maintained and exact:
its definition receiver is the known record at 0x004B1E98, folded by LTCG;
the owner at 0x004B8940 supplies its resource and embedded mesh list.
Named resource-result storage recovers the target stack copy/alignment.
The private drafts in `.analysis/scene-effect-factory/` are older observations.
Both emission callbacks are now maintained. The update follows AnmVm +0x4AC,
emits twice on timer changes below 50, subtracts verified double1.5 from scale,
updates color2 alpha and increments its real embedded timer. It remains 87/88B.
Drawing is strictly exact over 73B/four fields, using the same 0x2C-byte layout
as the independently exact initializer at 0x00412C80. Factory replay still passes
in `.analysis/scene-effect-emission-factory-canonical.result.json`.
Producer: `.analysis/scene-effect-emission-canonical-build.log`.
The new explicit span review is `.analysis/scene-effect-emission-draw-span.txt`;
Ghidra still has no function defined at that entry. The table read in
`.analysis/scene-effect-definition-records.txt` confirms the first red-ring and
second emission records. Constant read: `.analysis/scene-effect-emission-constant.txt`.
Positive guards, predicate helpers, color byte views, split TU, result local
and directed operator-inlining measurements did not recover the duplicate load;
read the final knowledge section before repeating them. Canonical flags remain
unchanged; the context now includes real timer/rendering support, without old
wave stub bodies. The existing initializer/no-op exact rows are not duplicated.
Inspection alone needs no cold comparison.

The shared red/green ring module is now maintained in SceneRingEffect.cpp/.hpp.
Drawing at 0x00412B00 is strictly exact over 44B / three fields. Natural primitive
count decrement recovers the private points-ECX/colors-EDX/count-EAX call without
register annotations. The renderer remains 464/464B with a field-offset rejection;
its frame is eight rather than twelve bytes and its final cursor advance is
recomputed. Update is 394/396B; natural polar helper is 34/32B versus FSINCOS.
Do not reuse the old member/indexed renderer draft as the complete target owner.

Producer: `.analysis/scene-ring-corrected-canonical-build.log`.
Results: `.analysis/scene-ring-{draw,update,polar,line}-canonical.result.json`.
Owners and renderer fields: `scene-ring-canonical-owners.json` and
`scene-ring-line-canonical-fields.json` under `.analysis/`. Attested code reviews
are `scene-effect-ring-{update,draw,polar}-review.txt` and
`scene-ring-polyline-review.txt`; constant evidence is `scene-ring-constants.txt`.
The corrected radius is 8*r+8; pi and the low speed threshold use float precision
widened to double. Read the final knowledge section before repeating the rejected
member/fastcall/read-only-count and explicit-byte-count variants. The old private
drivers predate the merged module; use the canonical recipe below.

## Chain dispatch and Ending lifetime: current evidence

EndingLifetime's state destructor 178B/four fields, owner destructor 417B/37 fields
and global destroy 27B/three fields are exact in the new eleven-TU context at
`build/match-linked/EndingLifetimeBoundary`. The caller retains CbcChainCut's
independently reviewed ECX-chain/EDX-element interface, also used by the exact
Scene owner. Target runtime caller review independently confirms that interface.
No source/ABI shim, new address escape, clobber or compiler switch was introduced;
real ThreadInf/ANM providers remain. The Oracle's symbolic cut binding does not
implement the callee or make this diagnostic image runnable.

The old twelve-TU full-provider output at `build/match-linked/EndingLifetime`
is preserved. It still differs at45/47/125/127, where LTCG privately swaps cut
arguments. Its contract and primary-object identity are archived in
`.analysis/ending-lifetime-full-provider-context.json`; the same primary object
was used in the separate-interface diagnostic. That receipt remains valid.
Original TU/COFF/LTCG ownership and shared linked-product closure are unresolved.
The old synthetic-context 417B result is still retired; current credit comes
from the new complete comparison, not that historical result.

ChainWave.cpp now owns exact Calc332B/27 fields, Draw284B/25 fields, CutList105B/
nine fields and Cut79B/nine fields, 800B total. The Calc copy previously retried
callback result2 after the pause check; target branches to the check again.
The retry label now precedes pauseFlag handling. The `lcw_run_calc_chain` unit
migrates its existing332B credit to CwChain; old LowCallWaveA source/probe remain.
Keep Calc's nine local DWORD entries at468438..46845B and all332B, including three
alignment bytes. Apparent Ghidra interior references originate in the owned table.

Target: `.analysis/chain-runtime-callers-review.txt`, `chain-calc-dispatch-table.txt`
and earlier `ending-lifetime-full-review.txt`, with producer logs. Cold producers:
`ending-lifetime-boundary-canonical-build.log` and `chain-dispatch-repair-canonical-build.log`.
All seven final results are `.analysis/chain-boundary-canonical-UNIT.json`;
complete metadata is `chain-boundary-canonical-owners.json`. Other source/body
frontiers are unchanged. Read the latest knowledge section before changing the
cut ownership model. Do not force the full-provider family with register hints,
volatile escapes or fake callees. Product/type unification and runtime validation
remain later work.

## Ending script: current work and next difference

EndingScript.cpp/.hpp maintain the full 1696B interpreter plus three image loaders.
The 82B global-state worker, its independent unreferenced 82B copy at 0x00413110
and 76B state-argument companion are exact. The interpreter remains a frontier
despite equal size. Its first field placement mismatch is candidate 610 versus target 609. Dispatch cursor/opcode registers,
wait-count register, case 6 SFX block placement and reset/x87 scheduling differ.
Keep the full 72B/18-DWORD local jump table and all 88 address fields.

The named text-VM lifetime, four scoped AnmId results, expanded one-use timer reset
and complete BGM/ScreenEffect/Chain API consumers recover important code shapes.
A large inline-marked reset wrapper stayed outlined. Constant-only BGM calls
removed required arguments; factory-only screen-effect use chose EDI for type.
The maintained context preserves the full interfaces and EDI priority. An explicit
instruction local and reversing slow-add source operands did not improve code;
do not repeat these as spelling searches. ANM, timer, thread and sound bodies
are unchanged.

Target evidence: `.analysis/ending-script-run-{review,disassembly,code-span,table-and-constants}.txt`,
`ending-script-timer-and-pause-constants.txt`, `ending-image-thread-{span,review}.txt`.
The 18 apparent Ghidra external interior references originate in the owned table.
The zero-argument worker reads global state, even though ThreadInf Start supplies
an argument. Preserve the explicit callback interface cast and ordinary RET.
Target CRT startup pushes the argument then hands the return value to endthreadex,
which calls ExitThread; see `ending-thread-{start-review,crt-startup-review,crt-exit-review}.txt`.
Native product/runtime validation is still outstanding.

Current producer: `.analysis/ending-inline-tick-canonical-build.log`.
Results: `.analysis/ending-inline-tick-canonical-UNIT.json` for the four script selectors below.
This is one 24-TU context; its real EndingInitialization/ThreadInf providers retain
/EHsc, and existing providers keep their established profiles. Changes to any of
these shared inputs also require these four comparisons.

## Ending work: current state construction and next difference

EndingInitialization.cpp/.hpp now maintain the full state constructor, owner
initializer, Calc and callback. Calc is now exact over 116B/five fields; the 50B
callback remains exact. TickEndingState adds a 32B/two-field exact owner.
The constant-one draw callback at 0x00413720 keeps its independent credit. The 0xF0 state now has a
real ThreadInf-compatible member at +0xD0 and an unknown DWORD at +0xEC; class/TU
identity remains provisional. Its constructor builds members, memsets all 0xF0
bytes, creates scripts **68+i**, performs three ID resolutions per VM, writes
mode bytes/flags and resets three timers. The prior script-stride hypothesis was
wrong: target ADD EBX,0x44 adds a base to loop index i. No wrong body was credited.

The complete 714B constructor replays all eighteen fields and differs at four
ordinary bytes (offsets 278..281). Target copies returned ID ESI into ECX before
storing the slot; source stores then reloads ECX from the slot. Keep it a frontier.
A real /GL provider naturally recovers the two-stack call and RET 8; initializer
is now 521/521B, still rejected for other field/instruction placement. Calc is
116/116B and now exact: a shared inline script/timer sequence restores the
observed update-first block layout. Its complete standalone copy at 0x00413A00
normalizes completion to one and otherwise increments the captured state timer.

The inlined ThreadInf provider must retain /EHsc in this context. Target FuncInfo
at 0x004AE17C ends one; default-EH ThreadInf changes the /EHsc constructor's descriptor
to zero and adds a three-byte exit state write. A same-primary-object control
isolates that provider change. Primary without /EHsc loses the target EH frame.
Do not change unrelated ThreadInf contexts from standalone byte similarity alone.

Current producer: `.analysis/ending-inline-tick-canonical-build.log`.
Current results: `.analysis/ending-inline-tick-canonical-UNIT.json` for the five initialization selectors below.
Current owners/fields are `.analysis/ending-inline-tick-canonical-owners.json`.
Control: `.analysis/ending-state-thread-default-control.log` and
`ending-state-thread-eh-control.json`. Target evidence includes
`ending-state-eh-{handler,info}-bytes.txt`, `ending-state-member-review.txt`,
`ending-script-constructor-review.txt`, `ending-owner-{constructor,calc}-review.txt`,
`ending-calc-callback-span.txt` and `ending-init-constants.txt` under `.analysis/`.
The owner-constructor filename denotes initialization. The EH disassembly query
failed for an undefined entry; use the later successful attested byte reads.

The constructor still needs the first ID value forwarding. Explicit first lookup
from the named result changes register allocation; raw IDs/scalar lookup parameters retain the
four-byte difference. A snapshot before the slot store worsens allocation; typed
mode fields without the snapshot give 734B. Neither private form was adopted.
Do not repeat those as spelling searches. Earlier Calc guard/ternary/result-local
forms did not recover layout; the observed shared tick wrapper now does.
For interpreter work, duplicating case 6 cleanup and co-locating the real hold-frame
function also left the same code differences. The callee uses ECX/EAX and preserves
EDX; no missing EDX clobber explains the caller register choice. Read the latest
knowledge section. The reviewed separate-ABI lifetime scope above replaces the
old synthetic destructor evidence; the full-provider Chain argument issue remains independent.

## Rebuild only the affected scope

EndingLifetime source/header/probe edits affect only its eleven-TU caller context:

```bash
flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit cbk-ending-sub-dtor --unit eiw-ending-dtor --unit ending-lifetime-destroy
```

All three must remain exact. Shared ANM/ThreadInf/Chain changes also reach it.
The preserved twelve-TU control is separate and is not a current acceptance unit.

ChainWave source/header/probe edits affect one two-TU context and four owners:

```bash
flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit lcw_run_calc_chain --unit cw-run-draw-chain --unit cw-cut-list --unit cw-cut
```

Compare all four selectors; all must remain exact. No other recipe consumes
ChainWave.cpp. Adding its known cut implementation requires reviewing the
independent interface and original ownership, not silently changing that ABI.

EndingScript source/header/probe edits affect only its new 24-TU context:

```bash
flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit ending-script-run --unit ending-image-load-thread --unit ending-image-load --unit ending-image-load-global-copy
```

Compare all four with `compare-linked-function.py --unit NAME`; all three image
loaders must remain exact, while the interpreter rejects for field positions.

EndingInitialization source/header/probe edits affect its original eleven-TU context
and the new script context above (nine primary owners total):

```bash
flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit ending-owner-initialize --unit ending-owner-calc --unit ending-owner-calc-callback --unit ending-script-state-constructor --unit ending-state-tick
```

Also build the four script selectors above, then compare all nine selectors.
Calc, tick, callback and three image loaders must remain exact; the initializer,
constructor and interpreter frontiers reject.
The original ten support TUs include real ThreadInf (/EHsc), Chain,
GameErrorContext, ZunTimer and ANM core providers. Changes to those shared inputs
also reach the script context; scene mesh/effect/ring body-only edits do not.

Ring source/header/probe edits affect one seventeen-TU context and four owners:

```bash
flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit scene-ring-effect-draw --unit scene-ring-effect-update --unit scene-ring-point-polar --unit scene-ring-line-draw
```

Then compare all four selectors with `compare-linked-function.py --unit NAME`.
Draw must remain exact; the other three currently reject. The next useful work
for this scope is the renderer count/byte-count lifetime, checking its exact caller.
Count-first parameter ordering did not solve it; both new private logs are recorded
in the knowledge section and maintained ring inputs are unchanged.

Mesh body/header/probe edits now affect three contexts / thirty-eight TUs and nine
owners (creator, factory, emission draw and ring draw exact; five frontiers):

```bash
flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit scene-mesh-constructor --unit scene-mesh-create-vm --unit scene-effect-factory --unit scene-effect-emission-update --unit scene-effect-emission-draw --unit scene-ring-effect-draw --unit scene-ring-effect-update --unit scene-ring-point-polar --unit scene-ring-line-draw
scripts/repo-python scripts/compare-linked-function.py --unit scene-mesh-create-vm
scripts/repo-python scripts/compare-linked-function.py --unit scene-effect-factory
scripts/repo-python scripts/compare-linked-function.py --unit scene-effect-emission-draw
scripts/repo-python scripts/compare-linked-function.py --unit scene-effect-emission-update
scripts/repo-python scripts/compare-linked-function.py --unit scene-mesh-constructor
```

Also compare all four ring selectors after mesh edits. Effect source/header/probe
edits need its three `scene-effect-*` selectors plus these four ring selectors:
two contexts / thirty TUs, seven owners. Its primary owner uses /EHsc; explicit
support profiles retain the existing /GL contexts. No shared ANM, timer, angle,
RNG or ending source changed. SceneFlash.hpp does not reach the ring context.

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
