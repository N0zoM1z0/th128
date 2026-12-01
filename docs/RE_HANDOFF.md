# TH128 reconstruction handoff

Updated 2026-12-01 during the item-provider/shared-reset replay. The exact
count remains **1534 / 121396B**; no new owner is accepted in this pass.

Current source changes are **pending verification**, not yet checkpointed:
`src/EnemyItem.cpp` implements the complete 834B item provider at 0x004293D0;
`src/AnmVm.cpp` removes the wrong timer flag assignment in ResetForReuse;
`src/EnemyDeath.cpp` corrects the radial factor to `0.5 + random * 0.5`.
DC C9 writes ST1; the earlier interpretation was wrong. Both expressions
use the same 0.5 payload, so literal payload checks alone did not expose it.
The four source ledgers/recipes and generated progress are also pending.
`src/EnemyCollision.cpp` now supplies the two complete collision providers;
the frame header and its two call-field symbols correctly return int.
Only the previously finished five enemy contexts consume that header;
`enemy-collision-affected-units.json` records the final 13 selectors / six
contexts. None of the remaining reset consumers includes it.

**A bounded replay is running; do not restart it or edit its source inputs.**
`taskset -c 1 ... .analysis/enemy-item-replay.py` (PID 1247798, tool session
12855) covers **114 units / 43 contexts**, including **50 retained exact
owners / 7199B**. It aborts on any retained exact rejection. Status and
results: `.analysis/enemy-item-replay.log`, `enemy-item-replay-results.json`.
The minimal shared reset repair reaches 103 preexisting units / 38 contexts;
the five item/death/enemy contexts make up the rest. No full-game replay is
required. Keep AnmVm.cpp and the remaining contexts' inputs fixed.

The first five contexts finished before the radial expression was corrected.
Their old source and receipts are preserved in `enemy-item-before-radial/`.
A serial follow-up waits for the existing replay, cold-builds the five changed
enemy contexts and verifies **13 final owners / six contexts**: tool session 98775, queue log
`enemy-item-radial-queue.log`, final producer `enemy-item-radial-replay.py`,
log `enemy-item-radial-replay.log`. It requires the initial 114 results and
all 50 retained exact owners to pass before starting. Final current evidence
must use those fresh 13 results, not the initial five contexts' old source.
The separate collision-primary context has finished (tool session 83568;
`enemy-collision-canonical-build.log`); both owners strictly reject size.
The queued follow-up verifies and reuses that current receipt rather than
cold-building it twice.

The official comparator confirms the world animation creator is **228B**
with all **14 fields** and **one differing byte at +5**: candidate frame
0x0C versus target 0x10. Do not add padding or dummy locals. The other
animation creator is **162B / 30 ordinary differences**. Evidence:
`enemy-item-replay-enemy-world-animation-create.json`,
`enemy-item-replay-enemy-frame-create-animation.json`. The new item source's
first emission is **945/834B**, 16 fields. Unequal extents are strict
rejections, not exact claims. Full-reset and direct-ID-initialization trials
remain unadopted; see the latest knowledge section.

The direct collision providers are fully reviewed and now maintained as
frontiers in `src/EnemyCollision.cpp`: `enemy-collision-circle` (232B / five
fields), `enemy-collision-box` (644B / seven fields). Actual target evidence:
`enemy-collision-provider-review.{txt,log}`, `enemy-collision-hit-review.{txt,log}`
and `enemy-collision-circle-constants.{txt,log}`. The 691B hit callback remains
an external stdcall declaration. Both collision functions return 0/1/2.
Circle uses the sum of squared radii and max(radius/2.5,40) graze expansion;
it returns 1 even when positive protection suppresses the callback, while
box returns 0 in that case. A private precision-corrected pair emits
226/232B and 551/644B, respectively; `enemy-collision-pair-observations.*`
contains the complete owned extents and fields. The canonical source also
snapshots the initial player radius and reuses the box half-width. Its
current extents are **220/232B / five fields** and **556/644B / seven fields**.
Complete observations: `enemy-collision-canonical-observations.{json,asm}`.
Keep these inputs fixed until the final six-context verification completes.

Private ABI/math trials are finished and unadopted: fastcall recovers EAX
position and RET4/RET12 but emits 226/570B; float radius + sinf/cosf emits
234/582B; IbVec2 bounds give a 529B box. Full source/log/observations use
`enemy-collision-{fastcall,float-math,vectors}*`. Canonical sources and the
running replay inputs remain unchanged by those private trials. The real
1804B caller at 0x00408640 tests result==1 at two sites and owns a five-entry
tail table; see `enemy-collision-caller-code*` and `enemy-collision-caller-table*`.
Its initial linear-span query failed on the table; do not reuse that partial
file as a complete review or shrink its owned extent.


Next useful command: `tail -20 .analysis/enemy-item-replay.log` followed by
`cat .analysis/enemy-item-radial-queue.log`. After both complete, inspect all
retained results, record the final owned extents/fields, review the explicit
source/ledger diff, commit and push. Preserve the unrelated probe and 186
untracked drafts listed below.

Last accepted advance remains **Ow10GradientCalc, 0x00456D90, 193B**,
unit `screen-gradient-on-calc`, nine fields/five checked literals and zero
differences. The independent SceneCalc setter remains **303B / six fields /
12 differing bytes**. Its 131B strip-copy support is byte-identical in the
prior mesh contexts. The earlier **105 accepted owners / 10,501B / 29 contexts**
ANM replay remains valid for unchanged inputs; neither was repeated here.

## Resume and accepted state

Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md),
[Oracles](ORACLES.md), [linked Oracle](LINKED_ORACLE.md) and
[shared tools](SHARED_TOOLS.md). Inspect `git status --short --branch` first.
Before new target-dependent work, run the three once-per-session checks:

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

The sole target is ignored `resources/th128.exe`: original Japanese v1.00a,
752640B, SHA-256 `ba515750ece845b56640fe440592fc39ebb7bdd1ed87c541b67a19b148e767d4`.
Use VC10 RTM cl16.00.30319.01 / link10.00.30319.01, retain `/GL`, and use this
game's Wine prefix and Ghidra project. Wrappers use one CPU at nice 10; keep
Wine builds serial. No compiler, analyzer or replay is needed for ordinary notes.

[PROGRESS.md](PROGRESS.md) is generated from canonical ledgers. Current totals:
**1534 exact / 121396B**, including **1500 authored / 120022B**; **1680 source
mappings**, **144 authored source frontiers** (pending item/collision ledgers).
The native product is not yet linked or runtime-validated. Source presence and equal size give no exact credit.

Three historical claims / 206B remain withdrawn: `zun-timer-add` (97B),
`zun-timer-increment` (88B), and `SaSinF` (21B). The two shared timer
implementations still compare with binary64 0.99 instead of the observed
widened `0.99f`; the sine recipe still binds target `__CIatan` as `__CIsin`.
The 193B gradient claim is now restored through the real callback context
and correct literal identity. Do not alter historical results or rename
sine to atan merely to reproduce a call.

Private natural timer input `.analysis/zun-timer-natural/` corrects both
thresholds and removes Add's forced volatile accesses and the probe's unused
global address escape. Increment reaches 88B with matching fields/ordinary
bytes; ordinary float-local Add becomes **81/97B**, merging its two target
conversion paths. A double-fast-path trial retains both conversion calls but
emits **103/97B**, rounding through the argument slot rather than the target
field. Neither shared repair is adopted. An ordinary inline conversion helper
taking `const float &` also stays 103B; it is unadopted and is the private current input. All source/observation
snapshots are retained. Changing ZunTimer.cpp reaches **182
accepted owners / 42 contexts**; scope lists are `zun-timer-repair-*-scope.json`.
Settle natural Add storage/conversion before starting that affected replay.

## Large-function work to continue

The operator requested large/key functions. Current focus is the 4609B enemy
frame owner, joining real providers to recover its code generation naturally.

| Owner / unit | Maintained candidate and remaining issue |
| --- | --- |
| `EnemyFrameData::Update`, 0x00416160, `enemy-frame-update` | **4441/4609B**, 135 fields; real pair and shared vector providers retain ECX entry, ESI data pointer and target 0x54 frame. First call fields 161/183/192 agree. Snapshot scheduling, result storage and later instructions differ. |
| Animation creator, 0x0041F520, `enemy-frame-create-animation` | **160/162B** canonical; all 11 field identities, hidden-result member ABI. Binding receiver and copy scheduling differ. |
| Damage collector, 0x0043FBF0, `enemy-frame-collect-damage` | **914/959B**, 19/19 fields; extra negative-half literal and one missing gauge reference, frame/alignment differs. |
| Shot hit, 0x0043EB20, `enemy-damage-shot-collect-hit` | **551/563B**, all 16 field identity/addend counts; clipping control flow, stack locals and timer specialization differ. |
| `ComposePosition`, 0x00416030, `enemy-frame-compose-position` | **276/300B**, both fields; EDI receiver versus target ESI. |
| `SceneMesh::SetRectangle`, 0x00412550, `scene-mesh-set-rectangle` | **303/303B**, all six fields replay; 12 differing bytes at two x87 additions. Real shared strip-copy provider. |
| `SceneFlashOwner::Calc`, 0x00403A70, `scene-calc` | **1834/1831B**, 57 fields; remains a frontier in its own canonical scene context. |
| `StepEnemyFramePair`, 0x0041EB00, `enemy-frame-step-pair` | **577/607B**, all four field identities; EDI input / EBX output, frame 0x2C versus target 0x28. Field offsets 21/67/303/497 versus 21/70/336/527. |
| `AnmVm::Update`, 0x00459D90, `anm-vm-update-frame` | **13628/13604B**, 432/436 fields, frame 0xCC versus 0xEC; aggregate lifetimes and folded calls remain. |
| `EclRunContext::Run`, 0x0046E100, `ecl-run-main` | **7141/7453B**, 179/180 fields; alignment is hoisted into RunAllContexts and one async-spawn call is folded. |
| Enemy extension dispatcher, 0x00417FF0 | Complete **18784B** target review, still unmapped. Opcode 0x20E explains real mesh-construction EH; decompiler selector labels are not opcodes. |
| Ending interpreter, 0x00413A20, `ending-script-run` | **1696/1696B**, full 88-field / 18-DWORD contract; first field mismatch 610 versus 609. Three image-loading owners remain exact. |

The earlier death/drop checkpoint measurements (before the pending item join) are:

| Unit / target | Current evidence |
| --- | --- |
| `enemy-finish-death`, 0x00417370 | **374/369B**, 17/18 fields; whole-enemy ESI recovered naturally, one gauge reload absent. |
| `enemy-world-animation-create`, 0x00407EC0 | **226/228B**, all 14 field identity/addend counts; generic API probe retains the state test and RET12. |
| `enemy-drop-emit`, 0x004148E0 | **418/431B**, 25 fields; two pi fields lack a public MAP symbol; position EBX/area EDI versus target position EDI/area stack and RET4. |
| `enemy-drop-emit-all`, 0x004148A0 | **56/53B**, all four field identity/addend counts; register/stack choices differ. |

The direct player-collision interfaces and item allocation are now joined,
pending verification. The death body is real; the polar constructor (32B)
and player-hit callback (691B) remain external. All per-source profiles
are retained. Original TU/visibility boundaries remain open; the constant-return fold and eliminated
gauge reload are codegen frontiers, not reasons to guess flags or force loads.

The final **unadopted** experiment directly reads each known pair output buffer
instead of consuming the returned pointer. It emits **4468/4609B**, matches the
first eight call-field offsets and the pair's stack slot, but grows the frame
to **0x5C**; it does not close the owner. That historical pass maintained
4455B / 0x54; the shared-vector-only snapshot was 4452B / 0x54, before the mesh join.
Source: `.analysis/enemy-frame-pair-buffer-caller.cpp`; observations:
`.analysis/enemy-frame-pair-buffer.{json,asm}`. Its generated WIP binaries were
removed during cleanup. Earlier POD/non-POD value-return experiments also
remain unadopted. Do not treat these as exact or as settled original types.

The existing vector helper is now shared through
`src/AnmVectorInterpolation.hpp`, retaining its body in `src/AnmVmScript.cpp`.
The enemy caller no longer uses an opaque `StepEnemyFrameVector` declaration.
The target ratio, vector products and partial sums round to float; the source
uses the existing `IbVec3` operators. The current helper is **741/783B**, with
target EDI input / EBX output, target 0x4C frame and all four field identities.
The complete contract is `anm-vm-transition-vector3-linked`; it remains a
frontier. ANM Update stays **13628/13604B**, 432 fields, in its own canonical
context. Do not use its 13208B emission in the enemy-only support context as
the maintained ANM owner measurement.

The complete 959B target damage collector review also corrected a real
caller ABI error: target 0x0043FBF0 takes **three stack arguments**, returns
with **RET 0xC**, and has no second position parameter. The declaration is
now three-parameter `__stdcall`. Its body is maintained in `src/EnemyFrameDamage.cpp`. Evidence:
`.analysis/enemy-frame-damage-review.txt` and target caller at 0x0041659B in
`.analysis/ecl-large-enemy-calc-caller.txt`. The enemy owner emitted
4452B immediately after this repair, before the mesh join; correctness of this interface is not exact credit.

Unadopted snapshots of the initial vector in modes 7/17 emit 777B; using
member duration reads and typed assignments emits 780B and recovers the
repeated duration store. Operand order, copy scheduling and output stores
still differ. A matching pair snapshot trial emits 597/607B. These remain
private hypotheses, not maintained source. The real `ZunTimer::SetCurrent`
trial outlined an extra call (539B); an inline setter remained 577B. Neither
was adopted. See the latest section of [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md)
for paths and the rejected POD vector experiment.

A private real-menu context has now restored the timer to **33/33B, all
bytes equal**. Its full 864B options source passes 60, while shot passes 4;
shot becomes **555/563B**. The private menu itself emits **848/864B** and is
unadopted. It fixes the old draft's erroneous break after case 0. Its large
highlight provider and generic resource flag consumers remain open; no
artificial modulus consumer or hidden output argument was introduced.
Evidence: `.analysis/enemy-damage-menu-timer-byte-check.json`,
`enemy-damage-menu.*` and `enemy-damage-menu-build.log`. Moving the shot's
amount initialization alone leaves 555B; separate early checks emit 531B.
Neither shot variant was adopted. The source's canonical context still
contains only the shot roots, so its timer/shot remain **30/551B** there.

The 162B resource-animation owner at **0x0041F520** is now maintained as
`EnemyFrameAnimationResource::Create` in `src/EnemyFrame.cpp` with a separate
partial resource-view header. The former free-function hypothesis emitted
a scalar ID; the member restores the target hidden result, ECX resource,
EAX position and `RET 12`. Separate ID declaration/assignment retains the
target copy boundary. Whole struct position copying preserves target bits.
Canonical **160/162B** has all 11 field identity/addend counts, but different
field placement and ordinary instructions. Do not force the remaining VM
register move before BindVmAtPosition. Complete target and sole-caller
evidence: `.analysis/enemy-frame-create-animation-review.txt` and
`.analysis/ecl-large-enemy-calc-caller.txt`.

Options evidence remains `.analysis/enemy-damage-options-code.txt` and
`enemy-damage-options-tail.txt` (842B code, 2B filler, 20B owned table). The
preserved `TitleScoreWave` draft is untouched and unmapped. Its provisional
dispatch decompilation is `.analysis/title-options-dispatch-hypothesis.txt`;
the real caller is 0x00445AD5 inside the 1180B owner at 0x00445770.

The next ownership evidence is now retained: BindVmAtPosition has two
discovered sites, 0x0041F585 and generic CreateVm's 0x0046718D. The complete
CreateVm query finds **128 direct references without truncation**:
`.analysis/enemy-animation-create-all-xrefs.txt`. The first combined query
was capped at 100 for that owner. The cached enemy-extension code at
0x00418CA1 proves **state 9 / flags 0**, so state-23-only specialization is
incomplete; a real nonzero/variable flags user is not yet established.

The 26B owner at 0x00407E90 fills an ID buffer via CreateVm and returns it,
with null position, flags 0 and incoming script/state. No incoming reference
is found. It may be an ID constructor or value factory. A non-POD ID value
could also explain a free function's hidden result; the maintained resource
member is an ABI hypothesis, not proof of original class ownership. The
next useful bounded experiment is a natural value-factory/copy model from
that evidence, keeping definitions consistent and leaving the shared AnmId
header untouched until settled. Full reviews: `enemy-animation-create-early-callers.txt`
and the 39B title slot helper in `enemy-animation-create-small-callers.txt`.
See the latest knowledge section before treating either as a real root.

Retain existing per-source flags. Do not change shared ANM headers or replay
accepted contexts merely for private ownership experiments.

The typed vector value-return trial remains available for later source-shape
work; no shared ANM change is needed merely to review these damage bodies.

The latest private typed vector trial reaches **783/783B**, all four field
positions and 292 instructions, but still has ordinary instruction differences.
It is not adopted. Source: `.analysis/enemy-vector-value-typed/`; observations
and diagnostic diff use the same prefix. Named vector values are important:
direct expression returns emit 751B and lose target float-copy boundaries.
The unchanged template member body is also tested privately with real callers.
A vector-base inheritance trial retains 783B but worsens the remaining code
differences, so it is not adopted.

`src/EnemyFrameDamage.cpp` now maintains both complete bodies with partial
player/shot/area views, using real timer, GUI projection, sound, ANM helper
and resource providers. Contracts declare all 19/16 target fields; the gauge
uses `g_Ow9Game + 0xAC`. The shot and the three original enemy owners have
matching field identity/addend counts. The collector's equal field count
hides an extra negative-half literal and a missing gauge reference.
These counts do not settle placement or bytes. `CbmAddPower` stays an
external declaration; do not duplicate its existing unmapped body.

The private float-negation trial removes the extra negative-half literal,
but emits **898/959B, 18/19 fields** and still lacks one gauge reload. It is
not adopted; source, builder and observations use
`.analysis/enemy-damage-negate-float*` / `build/wip/EnemyDamageNegateFloat`.
No artificial address escape or redundant clipping branch was added.

The `.analysis/ending-args-view/` trial is now built in
`build/wip/EndingArgumentsView` with a consistent private probe header. It
retains 1696B / 88 fields and the same first mismatch 610 versus 609; it is
not adopted. Producer/diff: `ending-args-view-build.log` / `ending-args-view-diff.txt`.
The meaningful ID constructor trial in `.analysis/enemy-animation-id-constructor/`
also remains 160/162B and does not settle original class ownership; it is
unadopted. Use its retained builder/comparison before repeating that hypothesis.

## Evidence and affected comparisons

Current evidence is in `.analysis/` and retained:

- Enemy target: `enemy-frame-large-provider-review.txt`,
  `enemy-frame-large-constants.txt`, `ecl-large-enemy-calc-caller.txt`.
- Enemy final code/fields: `enemy-frame-pair-{math,frame}-snapshot.{json,asm}`;
  producers: matching `-build.log`; strict result files share those prefixes.
  `enemy-frame-pair-snapshot-field-counts.json` includes addends.
- ECL current: `enemy-frame-pair-ecl-snapshot-*`; the complete 150B GetIntArg
  comparison passes with its one `__ftol2_sse` relocation and zero differences.
- ANM target/final: `anm-update-large-target-{review,code}.txt`,
  `anm-update-large-complete-observations.json`,
  `anm-update-large-affected-replay.log` (105 retained exact owners / 29 contexts).
- Enemy dispatcher: `enemy-ecl-hook-large-{code,tables}.txt`.
- Ending current: `ending-large-reset-canonical-*`. The older
  `ending-inline-tick-*` family is historical for the script owner.

The initial math-primary trials accidentally lost four support files' inherited
`/Ob1` settings. Only the corrected **snapshot** family is current evidence.
The canonical units now explicitly retain every source's original profile.

The completed vector integration replay covered **105 accepted owners / 29 contexts**
through `AnmVmScript.cpp`. The recursive current contracts select that scope;
no full cold replay is needed. Reproduce with the retained private selector
and `.analysis/enemy-vector-replay.py`, or pass its named units to existing
repository build/compare scripts only after new changes affect those inputs.

The current death join cold-built only EnemyDeath, EnemyFrame, EnemyFrameMath
and EnemyFrameDamage: `.analysis/enemy-death-affected-units.json`. No accepted
contract changed. The independent SceneCalc and ANM contexts listed below
remain unchanged and need no new replay.

The separate current frontier contexts/selectors are:

| Build context | Compare selectors |
| --- | --- |
| `enemy-finish-death` | `enemy-finish-death`, `enemy-world-animation-create`, `enemy-drop-emit`, `enemy-drop-emit-all` |
| `scene-calc` | `scene-calc`, `scene-mesh-set-rectangle` |
| `enemy-frame-collect-damage` | `enemy-frame-collect-damage`, `enemy-damage-shot-collect-hit` |
| `enemy-frame-update` | `enemy-frame-update`, `enemy-frame-compose-position`, `enemy-frame-create-animation` |
| `enemy-frame-step-pair` | `enemy-frame-step-pair` |
| `anm-vm-update-frame` | `anm-vm-update-frame` |
| Already covered by accepted ANM color context | `anm-vm-transition-vector3-linked` |

All three enemy recipes preserve each support source's original profile,
including the ANM support source's `/Ob1`. The damage source and real timer,
GUI projection, resource, rectangle, strip-copy and death/drop providers are
shared by those contexts.
EclVmRun/EclRunMath sources were not changed in this pass, so their separate
ECL caller context is unaffected; do not replay it for these changes.

Prior vector-integration observations use `.analysis/enemy-vector-frame-class.*`,
`enemy-vector-math-final.*`, `enemy-vector-anm-final.*`, and
`enemy-damage-abi-{frame,math}-final.*`; strict comparisons reject all new
frontier owned lengths. `.analysis/enemy-vector-final-field-counts.json` confirms
all field identities/addends for the 135/2/4/4-field frame/composer/pair/vector
contracts; matching counts do not settle placement or bytes. The pre-ABI vector-only frame is also 4452B. Historical pair snapshots
remain evidence for their original sources, not the current source state.

## Preserved work and storage cleanup

The preexisting tracked dirty source is `probes/ecl-vm-run-context.cpp`: an old,
inactive synthetic experiment with obsolete vector types and fake providers.
It is preserved, excluded from canonical contexts, and supplies no exact credit.
The original three-file ECL snapshot is in `.analysis/pending/ecl-large-20261201/`.
**186 untracked source/probe drafts** are also preserved unchanged. Never add
all or assume those drafts are maintained owners. The earlier scene/STD draft
snapshot remains in `.analysis/pending/scene-std-20261201/`; newer maintained
mesh source and exact creator supersede that old constructor/creator draft.

This handoff cleanup removed **467 generated files**, **23.78 MiB logical /
24.50 MiB allocated**: WIP `.obj/.exe/.pdb/.map`, the obsolete noncanonical
`build/match-linked/EndingLifetime` control's generated family, and five ECL
support objects outside current receipts. That old control's receipt is now
historical; the accepted context is `EndingLifetimeBoundary`, which is retained.
All current canonical receipt-listed artifacts, private target, compiler,
TH128 Wine prefix, Ghidra project, experiment sources/logs/dumps and dirty work
remain. Private removal list: `.analysis/storage-cleanup-handoff-20261201.txt`.

`build/wip/` retains logs, anchors and historical receipts; its compiled trial
families are absent. Old private incremental drivers may need their selected
base rebuilt before reuse. Cleanup does not invalidate retained canonical
receipts and is not a reason to replay unchanged owners. Never use
`git clean -fdx`.

Older scene/Ending details and reproduction scopes are available in Git at
`de88f0a:docs/RE_HANDOFF.md`. [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) preserves
the findings and failed approaches; [RE_CHECKPOINT_NOTES.md](RE_CHECKPOINT_NOTES.md)
contains explicitly historical snapshots. Use current ledgers and recipes
before promoting an old measurement or next-step instruction to current state.
