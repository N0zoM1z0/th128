# TH128 reconstruction handoff

Prepared on **2026-12-02**. The operator stopped the reconstruction goal to
prepare this handoff. Reconstruction has since resumed; current work is
listed below. Current
counts and exact bytes come from [PROGRESS.md](PROGRESS.md) and the canonical
ledgers; this note keeps the restart state and useful next work.

## Restart here

Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md),
[Oracles](ORACLES.md) and [shared tools](SHARED_TOOLS.md), then inspect:

```bash
git status --short --branch
git diff --stat
```

Before new target-dependent work, run the three once-per-session checks:

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Only target: original Japanese TH12.8 v1.00a, **752640B**, SHA-256
`ba515750ece845b56640fe440592fc39ebb7bdd1ed87c541b67a19b148e767d4`.
Use VC10 RTM **cl 16.00.30319.01 / link 10.00.30319.01**, direct attested
`scripts/ghidra.py`, and repository Python through `scripts/repo-python`.
Keep Ghidra and Wine/compiler jobs serial, one CPU at nice 10, Ghidra heap
768 MiB. Preserve /GL and each recipe's support profiles.

Use [functions.csv](../config/functions.csv),
[matches.csv](../config/matches.csv) and
[match-units.toml](../config/match-units.toml) for per-owner status. Search
relevant sections of [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md), rather than
reading the whole journal. Complete exact functions do not establish native
product closure, runtime behavior or portability.

## Latest pulse-start source checkpoint

Both reviewed starts are now maintained in `src/FreezePulseStart.cpp/.hpp`:
**0x004101D0 / 273B** allocates from two slots and copies/clears the ice
gauge; **0x004102F0 / 211B** initializes a supplied pulse directly. Real
area, animation and sound providers emit both complete target lengths with
**13/nine fields**, but exhaustive field positions still fail. They remain
frontier. The direct entry remains unreferenced with medium boundary
confidence. No exact credit was added by this source checkpoint.

Scoped cold comparison covered these two new owners and the only changed
header consumer, pulse Update: **three owners / two families**. Update
remains 146B/nine fields and rejected. Evidence:
`.analysis/freeze-pulse-start/affected-{scope,results}.json` and
`canonical-replay.log`. The previous four exact area owners had no changed
executable input and were not replayed again.

Private source controls are recorded in the latest knowledge entry. Common
inline initialization outlined an 8B wrapper; the adopted explicit bodies
retain full entries. Local-manager caching did not improve allocation and
made direct initialization 212B, so it was rejected. Remaining differences
are entry manager/gauge order and vector-copy/manager-load scheduling.
Do not repeat those unchanged controls. No compile is running at this
checkpoint.

Next useful independent scope: adjacent unmaintained **0x004106E0 / 308B**
and **0x00410820 / 312B**, or fresh evidence for the starts' vector/caller
context. Inspect through the existing attested wrapper:

```bash
scripts/repo-python scripts/ghidra.py query \
  .analysis/tracked-area/neighbor-review.txt review 0x004106E0 0x00410820
```

## Latest tracked-area checkpoint

Four new canonical exact owners in `src/FreezeTrackedArea.cpp/.hpp`:
Initialize **0x00410480 / 114B**, Clear **0x00410500 / 138B**, Create
**0x00410590 / 206B**, InsertIntoLists **0x00410660 / 126B**. The new
four-TU cold family passes **584B / 15 fields**, including all six Create
alignment bytes. Results: `.analysis/tracked-area/canonical-results.json`.

The shared BombTrackedObject now names its node, active, phase timer and
state fields; the complete area adds two VM IDs, counter and second node.
Pulse +0x38 is a typed area pointer. All five affected existing contexts
were cold-built: reset/emission remain exact (**486B / ten fields**),
advance/pulse/player update remain frontiers (**447/146/2744B**).
Evidence: `.analysis/tracked-area/affected-{scope,results}.json` and
`affected-replay.log`. No unrelated replay was performed.

The pulse starts are subsequently maintained in the latest checkpoint above.
Their radius is confirmed **50.0f**. Actual animation and sound providers
are present in that new diagnostic context; their separate exact/frontier
statuses and native product limitations still apply.

## Latest card-effect callback checkpoint

**0x004101B0 / 5B** calculation and **0x004101C0 / 7B** drawing adapters are
now canonical exact in `src/CardEffectCallbacks.cpp/.hpp`. One new two-TU
cold family verifies both complete owners and the two REL32 fields, zero
differences. Real initialization references are 0x0040E897/0x0040E8E7.
Evidence: `.analysis/card-effect-callbacks/canonical-{calc,draw}-result.json`
and `canonical-build.log`. Existing providers and registration source were
unchanged. The manager's actual ECX context interface and plain returns are
reviewed; its full 4540B implementation remains unmaintained. No build is
running at this checkpoint.

## Earlier freeze pulse checkpoint

The 146B real motion caller at **0x004103D0** is now maintained in
`src/FreezePulse.cpp/.hpp`, unit `freeze-pulse-update`. It advances motion,
uses `(manager.field6B200 - 2000)/80` as its timer threshold, stops the VM,
calls the real tracked-object reset and handles completion/sound. The
0x54-byte partial view agrees with the earlier exact constructor's timer bit.
The old opaque CheckExpire view is not used by this recipe.

One new eight-TU canonical family emits the complete **146B / nine-field**
owner but fails exhaustive field positions; it remains frontier. Target
entry/EBX lifetimes and an extra four stack bytes differ. The generic manager
consumer is required; reset-entry exposure and a live-interrupt control do
not improve the owner. Evidence:
`.analysis/freeze-pulse/canonical-{build.log,observations.json,compare.log}`.
Existing providers, accepted profiles and consumers were unchanged.

The adjacent **0x004101D0 / 273B** allocates from two ordinary pulse slots,
copies/clears the ice gauge, initializes motion/timer and creates the world
VM. **0x004102F0 / 211B** initializes a supplied pulse directly and has no
registered entry reference. Their complete reviews are
`.analysis/freeze-pulse/adjacent-review.txt`. Both call the subsequently exact
**0x00410590 / 206B** tracked-area creator and retain its result at pulse
+0x38. The creator is maintained in the latest checkpoint above. The scalar at
0x004A6B18 has since been attested as 50.0f.

```bash
scripts/repo-python scripts/ghidra.py query \
  .analysis/freeze-pulse/tracked-area-create-review.txt review 0x00410590
```

## Earlier shared motion checkpoint

`CoreMathHelpers.cpp/.hpp` now correct the nested angle-difference call to
two float arguments. The apparent third stack float belongs to the later
FromPolar call. The old probe's +1 quantizer stub is replaced by the real
hundredth-position quantizer. New maintained frontier units cover
**0x0046AE80 / 398B**, **0x0046B010 / 373B**, and **0x0046C180 / 99B**.
Canonical outlined candidates are **360/333/86B**, not exact; frame alignment
and store lifetimes remain unresolved. No accepted profile was changed.

The scoped serial replay finished **33 owners / 14 cold contexts**. All
**10 previously accepted owners / 1353B / 35 fields** remain exact; all 23
frontiers still fail complete comparisons. Evidence:
`.analysis/core-motion/{affected-scope.json,affected-replay.log,affected-results.json}`.
Current enemy-frame/composer/pair-step/item candidates are 4438/276/577/945B.
The world creator's 228B/one-byte frame difference is the old known frontier.
No unrelated context was replayed, and no compile is running at this checkpoint.

A private local member-pointer call control yields aligned ESP frames but
**404/373/103B** owners with normal ECX entries; all strict comparisons fail.
It is not adopted. Evidence: `.analysis/core-motion/member-observations.json`.
Keep the canonical direct-call probe and the existing profiles.

The separate PlayerUpdateMotion view still declares its update interface;
joining this real shared provider requires a consistent private type/caller
model first. The 146B motion consumer at 0x004103D0 is maintained above.

## Latest player update checkpoint

The main update at **0x0043B680 / 2896B** now has maintained source in
`src/PlayerUpdate.cpp` and partial views in `PlayerUpdate.hpp`. The complete
physical owner includes **17 alignment bytes and a five-DWORD local switch
table**; Ghidra's sparse 2859B body is not its exact extent. Target has
102 fields. The new canonical cold candidate is **2744B / 107 fields**,
strictly size-rejected, with full local table ownership checked. It remains
frontier; declared private callees do not establish their linked contexts.

Its registered calculation callback **0x0043C260 / 7B** is canonical exact,
including the complete PDB owner and sole call relocation. Evidence:
`.analysis/player-update/canonical-{build.log,callback-compare.json,observations.json}`.
Only these two new units were built; accepted shared consumers were unchanged.

The adjacent drawing cohort is now maintained in `src/PlayerDraw.cpp`:
**0x0043C1D0 / 138B** translates VM0, copies it to VM1, and draws VM1 then
VM0 when state != 2. The new canonical candidate is **137B / seven fields**,
strictly rejected. Register allocation/scheduling around the manager loads
remains different. Actual `AnmDraw.cpp` plus a dynamic manager consumer
naturally yields private ESI player/EAX VM inputs, without ABI hints.
The registered adapter **0x0043C270 / 10B** is canonical exact, including
its complete owner and call field. Evidence:
`.analysis/player-draw/canonical-{build.log,callback-compare.json,observations.json}`.
The earlier update inputs were unchanged. `PlayerDraw.hpp` keeps the new
declarations separate. Attested target review:
`.analysis/bomb-state/player-update-entry-span.txt`.

Gauge adjustment **0x00427300 / 150B** is now maintained in
`src/PlayerBombGauge.cpp`, unit `player-bomb-gauge`. Actual SoundManager and
PopupNotifications providers give a complete **146B / nine-field** owner,
strictly rejected. This reproduces the older popup-interface blocker: target
passes kind in EAX and on the stack and keeps an extra frame slot. Do not
repeat the same providers/stubs or invent a duplicate source argument.
Evidence: `.analysis/player-bomb-gauge/canonical-{build.log,observations.json}`.

Next useful analysis is the original notification dispatcher's stack-kind
use and its real callers, or an unresolved player-update provider such as
the reviewed **0x0046AE80 / 398B** motion step. Existing target reviews are
under `.analysis/bomb-state/player-update-related-review.txt`; regenerate
only a needed archived notification span through attested Ghidra. The main
update still uses declarations, so these separate bodies confer no new
exact credit on it. No compile is running at this checkpoint.

## Earlier option source checkpoint

Latest exact checkpoint: value-returning pair assignment at
**0x0043E480 / 23B**, unit `player-option-pair-copy`. One new two-TU cold
family passes its whole PDB owner and empty field set with zero differences:
`.analysis/player-option-pair-copy/canonical-replay.log`. Source:
`src/PlayerOptionPairCopy.cpp`. ECX/EDX/EAX private inputs emerge naturally.
No registered entry reference exists; original scalar/class identity and
retention remain unproved, so boundary confidence stays medium.

The value-copy insertion into both motion models finished at **254B / 497B**,
strictly rejected and not adopted. Evidence:
`.analysis/player-option-wrap-copy-value/observations.json`. The exact
isolated copy leaf does not settle either motion's remaining stack operands.
A subsequent mutating member returning the updated position by value gives
**254B / 461B** and is also rejected:
`.analysis/player-option-wrap-mutator-value/{observations.json,disassembly.txt}`.
No source/profiles changed for this private control. Avoid repeating the
getter/copy/return controls without independent type or caller evidence.

Latest maintained option cohort: **495B orbit / 252B wrapped orbit** in
`src/PlayerOptionOrbit.cpp`, with complete owners matching the target lengths and all
**30 address fields replayed**. Ordinary bytes still differ: **four** for
the orbit's stack operands and **12** for the wrapped stack/store ordering.
They remain frontier; no exact count increase. The shared placement member
and unified partial option view improve the former 461B frontier. The polar
body is now in its own `/GL` TU `src/PlayerOptionOrbitPoint.cpp`: **38B / two
fields**, strict rejection against target 32B/FSINCOS. Caller /GL ownership
and the ordinary attested ABI are preserved; original TU identity is open.

Current cold evidence:
`.analysis/player-option-wrap-member/retained-{build.log,observations.json}`
and `*-retained-{result.json,error.txt}`. Both affected caller owners and the
changed leaf recipe were checked; no unrelated exact family was replayed.
The latest knowledge table records the rejected Vec3/GS, constructor and
value-return controls, so do not repeat them unchanged.

New independent evidence: the adjacent **0x0043E480 / 23B** copies a receiver
and a separate eight-byte result, supporting a value-returning assignment
hypothesis. Its attested review is
`.analysis/bomb-state/player-option-pair-copy-review.txt`. The focused private
value-copy candidate is subsequently rejected above; its full observations
are retained. The isolated 23B copy leaf is subsequently exact above.

Earlier source checkpoint: ring option updater **0x0043DD20 / 495B** and
polar leaf **0x0043E460 / 32B**, `src/PlayerOptionOrbit.cpp`. One new cold
family yields **461B / 20 fields** and **44B / two fields** respectively;
both have strict full-size rejection and remain frontier. Exact count stays
1580; source totals come from [PROGRESS.md](PROGRESS.md). The main gap is
EBP/0x0C versus aligned ESP/0x14 frame layout; the leaf still uses natural
cos/sin instead of target FSINCOS. Target constants and strict comparisons
are recorded in the latest knowledge entry. Evidence:
`.analysis/player-option-orbit/canonical-{build.log,observations.json,disassembly.txt}`.
Next inspect the polar leaf's other real caller, **0x0043DC10 / 252B**, for
point construction/layout evidence before further source controls:

```bash
scripts/repo-python scripts/ghidra.py query \
  .analysis/bomb-state/player-option-offset-review.txt \
  review_span 0x0043DC10 0x0043DD0B
```

Latest exact checkpoint: option focus transition at **0x0043DF20 / 108B**,
unit `player-option-update-focus`. A natural two-coordinate copy assignment
and a focus write after the branches recover the target scheduling and ESI
receiver. One new cold family passes all **three fields**, zero differences:
`.analysis/player-option-focus-assignment/canonical-replay.log`.
Trivial assignment gave 112B; scalar shared-tail copies gave 108B with 32
ordinary differences. Existing source/header inputs were unchanged.
The adjacent 495B orbit owner is subsequently source-present above.

Latest bounded follow-up: adjacent **0x00407E90 / 26B** forwards a real
AnmId result from CreateVm with null position/flags zero. Its private resource
member model gives **17B / one field**; adding actual AnmVm registration
leaves the normalized wrapper unchanged. No source/exact row was adopted.
Target span: `.analysis/bomb-state/adjacent-helper-review.txt`; controls:
`.analysis/anm-origin-{wrapper,real-vm}/`. Original class/consumer is open;
no registered entry references were found. Avoid repeating the provider-only
control. The independent 108B option focus owner is subsequently exact above.

Latest exact checkpoint: `BombItemEmitter::Emit`, **0x0043DF90 / 249B**,
unit `bomb-player-emission`, is exact with all three fields. Its bounded
2000-record ring search reproduces both RET 24 exits and the three alignment
bytes omitted from Ghidra's body. The shared player view's accepted reset
consumer was also cold-built and compared: **two families / 486B / 10 fields**,
zero differences. Results:
`.analysis/bomb-emission-bounded/canonical-{emission,reset}-result.json`.
The build log `canonical-replay.log` retains the initial source-ledger gate
rejection; the two final comparison files follow the reviewed source mapping.
The known updater consumer was separately cold-built and compared: unchanged
**447B / 21 fields**, identical owner hash, still rejected against 471B.
Evidence in the same directory: `advance-{build.log,error.txt,observations.json}`.
Current progress is generated in [PROGRESS.md](PROGRESS.md).

Latest updater source: `AdvanceBombEffect`, **0x00407C50 / 471B**, now has
`src/BombAdvance.cpp` and frontier unit `bomb-effect-advance`. Its one-family
canonical cold build is **447B / 21 fields**, with strict owner-size rejection
against target 471B/21. Real providers include the accepted grid reset.
Generic laser/sound consumers give 524B/23 fields by expanding the positive
StopSfx path; a second sound consumer does not help. These private controls
are `.analysis/bomb-advance-generic{,-pair}/`; don't repeat them unchanged.
Canonical evidence is `.analysis/bomb-advance/canonical-{build.log,error.txt,observations.json}`.
Next investigate actual call visibility/inline boundaries and generic
parameter use for CancelAll and StopSfx, without hints/profile sweeps. The
player emission owner is subsequently exact above.

Latest reset helper checkpoint: `ResetBombTrackedObjects`,
**0x00410A60 / 237B**, unit `bomb-tracked-objects-reset`, is exact with all
seven fields in one new cold family. Log:
`.analysis/bomb-grid-reset-rows/canonical-replay.log`. Its flat 80-cell view
uses group-local cursors; signed random remainder and the promoted `3.8f`
double scale preserve the target's arithmetic. The player emission interface
is reviewed in
`.analysis/bomb-state/player-emit-review.txt`, with its scale read in
`.analysis/bomb-state/emit-scale.txt`.
The **471B updater at 0x00407C50** is subsequently source-present above;
the **249B player emission callee** is subsequently exact above, including
its complete physical span and the three skipped alignment bytes.

Latest Bomb activation checkpoint: `ActivateBombState`, **0x00407810 / 159B**,
unit `bomb-state-activate`, is exact with all eight fields. The expanded
BombState layout was checked against all three existing header consumers:
**four cold families / 384B / 22 fields**, zero differences. This is the
current input evidence for constructor/tick/factory as well as activation:
`.analysis/bomb-activate/canonical-replay.log`.

The real `StartBombEffect` source in the same TU is a maintained frontier:
target **0x00407A70 / 478B / 20 fields**, candidate **532B / 21 fields**,
strict size rejection. It expands Chain::CreateAndRegisterCalcImmediate and
has an extra RegisterCalc field. Joining the real generic screen-effect Start
TU leaves 532B/21 fields; a natural inline generic factory/Start view emits
361B/17 fields and retains the Start call. Neither is adopted; activation
stays exact in both controls. See `.analysis/bomb-effect-{callers,generic}/`;
do not repeat these controls or add noinline hints/profile sweeps.
Evidence: `.analysis/bomb-activate/start-canonical-observations.json` and
the target/constant reads under `.analysis/bomb-state/start-effect-*`.
The **471B updater at 0x00407C50** remains a separate open owner.
Its **237B helper at 0x00410A60** is subsequently accepted above. The target
review remains `.analysis/bomb-state/advance-reset-review.txt`; source and
callee/scale evidence now replace the earlier pending review commands.

Latest Bomb factory checkpoint: `CreateBombState`, **0x00407700 / 108B**,
canonical `bomb-state-factory`, passed one cold family / seven fields with
zero differences. It uses the natural inline constructor view in
`src/BombStateInline.hpp`, while the old standalone constructor unit retains
`src/BombState.cpp`. These isolated definitions are not a native-product link
plan. Evidence: `.analysis/bomb-factory-inline/canonical-replay.log`.
Only new executable inputs changed; no prior accepted consumer was affected.
Activation is subsequently accepted above; the effect-start and advancing
updater bodies remain the next lifecycle scope.

Latest Bomb tick checkpoint: `TickBombState`, **0x00407790 / 70B**, unit
`bomb-state-tick`, uses a nonzero active guard and a state switch. Its four
fields and the header's existing 47B constructor consumer pass in two cold
families: **107B / seven fields**, zero differences. Log:
`.analysis/bomb-tick-guarded-switch/canonical-replay.log`. The effect updater
at **0x00407C50 / 471B** has a verified one-stack-pointer / integer / RET 4
interface, but no maintained implementation yet. Full reviewed factory,
callback and activation entries are in `.analysis/bomb-state/callback-review.txt`.
The factory and activation are subsequently accepted above.

Latest Bomb checkpoint: `BombState::BombState`, **0x00407460 / 47B**,
canonical `bomb-state-constructor`, passed one-owner / three-field cold replay.
New source/header/probe use the real ZunTimer and AnmVm members; no existing
shared input changed. Log: `.analysis/bomb-state/canonical-replay.log`.
The global deletion wrapper at **0x004077F0 / 27B** is now exact in
`src/BombGlobal.cpp`, unit `bomb-global-destroy`. Four calls in the existing
417B `GcwEnemyFlagMgr::Cleanup` owner now use the real DeleteVmByIdPtr source.
That visibility naturally resolves EDI selection. Both canonical owners pass
**444B / 45 fields**, zero differences; evidence:
`.analysis/bomb-provider-delete/canonical-replay.log`. The provisional cleanup
class name remains; exact source does not establish native product closure.
The only other known consumer, `game-thread-shutdown`, was cold-built and
compared: **1237B / 124 fields** versus target **1233B / 124 declared fields**;
strict owner-size rejection, still frontier. Evidence is in
`.analysis/bomb-provider-delete/shutdown-{build.log,result.json}`. Next useful
work is its complete instruction/layout difference; the previous 125-field
controls are historical and should not be substituted for this new context.
The subsequent full diagnostic confirms all 124 field identities and nine
literal payloads, but **339 instructions versus target 332**. Scene switch
control gives 1245B/128 fields; value-slot assignment, explicit disposal in
the new context, and shared-label mode exits all reproduce the same complete
1237B candidate. Do not repeat those controls. See the 2026-12-02 shutdown
knowledge entry and `.analysis/shutdown-{switch,slot-value,disposal-real-context,mode-exits}/`.
Earlier five-difference controls remain in `.analysis/bomb-global/`;
target reviews in
`.analysis/vector-{scale,last}-neighbor.txt` and
`.analysis/bomb-state/destructor-review.txt`.

Subsequent exact checkpoint: `NormalizeScaledVector`, **0x00407230 / 42B**,
in `src/VectorNormalize.cpp`. Canonical `vector-normalize-scaled` passed
one-owner / one-DIR32-field cold replay with zero differences; log:
`.analysis/vector-normalize/canonical-replay.log`. Its ordinary stdcall
declaration naturally acquires ESI output / EAX input / RET 4 under LTCG.
No existing shared source changed. The Ascii leaf reviews in
`.analysis/{leaf-next-review,ascii-leaf-span}.txt` are observations only;
their existing helper bodies have not acquired new exact claims.

`GetAnmVmDrawPosition`, **0x004630F0 / 108B**, now matches with two natural
constructed vector-value additions in `src/AnmDraw.cpp`. The prior aggregate
return reversed eight X-addition bytes. The full public primary-TU PDB owner
and exhaustive empty field set now pass in canonical unit `anm-draw-position`.

Complete affected-only cold comparison: **157 prior exact claims plus this
new owner = 158 units / 31 families / 718 fields**, all zero differences.
Final receipts agree with the current executable inputs; no accepted source
consumer is omitted. Evidence: `.analysis/anm-position-value/canonical-scope.json`,
`canonical-results.json`, `canonical-replay.log` and `final-audit.txt`.
The source adoption is complete and no build is running; do not restart this
completed scope without a new executable-input change.

The earlier `PixelAlignedSprite` **52B** and `UnrotatedSprite` **55B**
checkpoint remains accepted. Its header adoption already completed **181
units / 45 families / 835 fields**; do not restart that historical scope.
The independent XY rotation pair (**54B each**) and quad rollback (**17B**)
also remain accepted in their two small families.

## Useful frontiers

| Scope | Retained state and next useful action |
| --- | --- |
| ANM Mode0 / Mode23 corners | Best private parent-getter model: full **1209B / 44 differences**, **1020B / 34 differences**, all remaining gaps are x87 operand order. Source/driver: `.analysis/anm-view-parent-getter/`; diffs: `.analysis/anm-view-typed/parent-getter-Mode{0,23}-diff.txt`. Scalar-add and typed-corner controls did not improve it. |
| Rotated sprite wrappers / Mode1 | Target Mode1 is **623B**, FSINCOS, RET 4. A consistent private stdcall control reaches both target wrapper lengths (**48B**) but leaves **31 ordinary differences each**, with different corner registers and field positions. Keep frontier status; do not adopt merely for length. `.analysis/anm-mode1-cleanup/`; knowledge checkpoint `dec392c`. |
| StageFog Step / vector transition | StageFog target **735B**, maintained candidate has 16 raw byte differences at two addition sites. Five completed controls did not improve it: derived construction and separate packing give **628B**; f0 reversal, call reversal and a value-argument helper retain **735B / 16 differences**, including all 16 fields. See the 2026-12-02 StageFog knowledge entry and `.analysis/stage-fog-{constructed-value,f0-order,call-order,value-argument,value-pack}/`. Next investigate source/context affecting load scheduling; avoid repeating these spelling controls. Best independent vector helper: **783B / 26 differences**, `.analysis/vector-free-mode17/`. |
| OpenPath / archive | Best joined private OpenPath is **442/445B**, 34 resolved identities, 243 differences: `.analysis/open-path-natural/external-failure.cpp`, `distinct-unit.json`, `trial-summary.json`. FileSystem uses `DebugLog46C320`; Archive uses `DebugPrint`. Earlier visibility, logger and label controls are recorded; do not repeat them. |
| ResourceFile::Open | Canonical frontier `pbg-resource-open`, **173B / 47 differences**. Nested error labels and break loops merge two exits and emit 155B. Sources/evidence: `.analysis/resource-file-natural/`, `.analysis/resource-nested-label/`. Next inspect source flow that places shared failure cleanup before the copy block. |
| TextImage / GdiFont | Genuine std::string member lifetime is used; destructor/recreation are exact, while constructor, setter and drawing remain frontiers. `_Grow` visibility and extra ESP alignment are open. `.analysis/gdi-font-construction/`; explicit string instantiation and RECT-member controls failed. Alpha blend stays a maintained **645B / 217-difference** frontier. The later private **647B** model recovers frame slots but still differs in 4444 arithmetic and physical alignment: `.analysis/text-blend-natural/sharedpitch-diff.txt`, `handoff-observations.json`. It was not adopted. |
| Larger interpreters / draw owners | ECL, ANM, Ending, enemy-frame and ASCII draw source mappings remain incomplete in exactness. Use their canonical frontier recipes and knowledge entries; accepted helper subsets do not close the interpreters. Older candidate sizes in historical notes are not current acceptance results. |

Other recent accepted work is saved: TextImage bidirectional copies
**224B each** (`b63d2a9`), D3D clock/lifetime **five owners / 534B / 51 fields**
(`0bfe3eb`), replay loader **494B**, archive path family **208B / 251B / 47B**,
archive memory opener **130B** and registry-slot mount **37B**. Their current
recipes and receipts are retained. The D3D 16B destruction entry's original
source entry kind and StartWorker callback bridge remain provisional.

No broad cohort replay is needed for handoff, prose or storage cleanup.
For a future source change, compare complete affected owners, fields and
known consumers. `replay-exact-units.py --source` selects primary owners
only; it does not discover all support-source consumers automatically.

## Preserved work and storage cleanup

The dirty `probes/ecl-vm-run-context.cpp` and **186 untracked source/probe
drafts** are preserved unchanged. They are unvalidated experiments: do not
stage them into an unrelated checkpoint or discard them as disposable builds.
The exact source checkpoint above is separate from those drafts.

The final cleanup archived and removed **464 redundant binary/cache files
and temporary staging snapshots**, saving approximately **58 MiB net**.
Archive members were hash-checked before removal. The dirty probe and all
186 drafts were content-checked across this cleanup. Local records:

- `.analysis/handoff-final/cleanup-record.txt`
- `.analysis/handoff-final/preserved-work.txt`
- `.analysis/archive/wip-retired-handoff-2026-12-02.tar.gz`

Current canonical build caches, best private ANM/OpenPath/vector/font
models, sources, MAPs, logs, target/compiler evidence and prior archives
remain. Some rejected private binary builds now require selective archive
restoration; historical receipts alone cannot replay missing files.

A single-CPU/nice-10 Git repack saved roughly another **17 MiB**, without
pruning objects or expiring reflogs. This is additional to the latest
archive's 58 MiB; earlier cleanup savings are historical and are not counted
again. TextImage follow-up sources and observations remain directly under
`.analysis/text-blend-natural/`, even where the binary cache is archived.

Inspect or restore only a needed subset, keeping existing files intact:

```bash
tar -tzf .analysis/archive/wip-retired-handoff-2026-12-02.tar.gz
tar -xzf .analysis/archive/wip-retired-handoff-2026-12-02.tar.gz \
  --keep-old-files --wildcards 'build/wip/AnmPositionValue/*'
```

Earlier cleanup records are `.analysis/handoff-cleanup-2026-12-02.txt` and
`.analysis/cleanup-2026-12-02.txt`. Older sources/dumps and builds are in
`.analysis/archive/analysis-retired-2026-12-02.tar.xz` and
`build-retired-2026-12-02.tar.xz`; list with `tar -tJf`, then extract a needed
subset with `tar -xJf` to `.analysis/restored/`.

Archives and private evidence are ignored and are **not pushed**. Another
machine needs this retained workspace or selective regeneration. The original
target, compiler, game-specific prefixes, Ghidra project and Java/cache state
remain untouched. Never use `git clean -fdx`, prune useful Git history or
inherit another game's Wine prefix. Checkpoint as
`gpt-6.1-sol: <English summary>` and verify the push separately.
