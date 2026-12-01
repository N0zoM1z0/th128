# TH128 reconstruction handoff

Updated 2026-12-01 after accepting the complete **158B angular bullet step**.
Canonical exact is now **1536 / 121904B**. Native product closure remains open.

## Active reflection cold comparison

New `src/BulletFrameBounce.cpp` contains the bottom-wall 81B and full 347B
reflection step; both are privately zero-difference with exhaustive fields.
The source uses a single-radius point bound, real left/right wall and sound
providers, and the original declared polar boundary. Four binary64 constants,
including the actual speed sentinel **-990**, are independently read.
BulletFrame.hpp only refines observed sound/bounce fields and adds the real
bottom method; existing offsets stay asserted.

The serial cold producer `.analysis/bullet-bounce-replay.py` is tool session
**23183**, log `bullet-bounce-replay.log`, results `bullet-bounce-replay-results.json`.
It covers **six owners / four contexts**: two new bounce owners, the existing
initial/angular pair, bullet Update and graze. All-kind scope is
`bullet-bounce-all-kinds-scope.json`; the existing 158B angular exact is the
only preexisting accepted consumer. Keep executable inputs fixed, inspect
all primary results and literal payloads, verify all four receipts, and only
then update matches/progress and commit the source. Source/config work is
pending; preserve ECL dirty work and 186 older untracked drafts.

## Angular bullet step checkpoint

`BulletFrameOwner::StepExFlag8` at **0x0040ADF0 / 158B** is exact through
`bullet-ex-angular-acceleration`: complete primary-TU PDB contribution,
all **five** DIR32/REL32 fields and ordinary bytes replay with **zero
differences**. Source `src/BulletFrameEx.cpp` joins real LTCG AngleMath and
shared timer source, retaining the original unjoined XY-polar interface.
No register annotation, forced inline, volatile field or profile search is
used. The 32B FSINCOS provider and correct shared Increment threshold remain
separate unresolved owners; caller exactness does not close either body.

The same source's initial-speed step is **119/116B**, with four identities,
and remains frontier. BulletFrame.hpp refines observed fields at +0xD5C,
+0xDEC, +0xE00/+0xE04 and +0xE20; all earlier offsets stay asserted.
The complete bullet Update is still **1744/1804B / 61 fields** in its primary
context, and graze **163B / 11 fields / 73 byte differences**. Neither gains
exact credit. Bullet's 1684B emission in graze's support context is separate.

`bullet-ex-replay.py` completed **four owners / three cold contexts**:
one exact pass and three expected owned-size/field-position rejections.
The new Ex, bullet and graze receipts, plus the unchanged rectangle receipt,
verify. Both artifact-kind contracts select only these four; no preexisting
exact owner consumed the changed inputs. No full-game replay was run.
Evidence: `bullet-ex-{affected-units,all-kinds-scope}.json`, matching
replay log/results and per-owner files, `bullet-ex-angular-accepted.result.json`,
`bullet-ex-final-<first-unit>-{methods,family}.{json,asm}`,
`bullet-ex-final-graze-diagnostic.json` and accepted tracking log.

Private failed polar/math joins and complete compiler observations are in
`bullet-ex-{private,providers,angle}*`. The natural polar body emits 34/32B;
joining it changes caller registers, so it is unadopted. The two new ex
methods are real bullet dependencies; the existing Update probe remains the
only bullet API root. Preserve ECL dirty work and 186 older drafts.

## Rectangle checkpoint (unchanged)

`EnemyFramePlayer::CollideRectangle` at **0x0043C410** is exact through
`enemy-collision-rectangle`: complete primary-TU PDB owner, all **five**
fields replayed with **zero byte differences**. Both actual literal payloads
(0.5 and 24.0) independently match attested target reads. The ordinary source
uses two IbVec2 bounds and a shared final zero return, without ABI hints,
padding or changed compiler flags. Target player +0xF1C/+0xF28 bounds are
named in the partial view; +0xF24/+0xF30 stay unknown. Original class names
and allocation size remain provisional.

The separate **660B** centered rotation owner is maintained as
`CollideCenteredBox`, still **527B / six fields**, not exact. Its X and Y
intervals are +/-length/2 and +/-width/2; existing 644B CollideBox uses
X=[0,length]. No incoming reference for the centered owner was found.
Do not infer original retention from the diagnostic API root.

Final `enemy-rectangle-replay.py` completed **16 owners / six cold linked
contexts**, one exact rectangle and 15 explicit nonexact rejections. Both
COFF and linked recursive contracts confirm that scope; no preexisting accepted
owner consumed this changed header. All six final receipts verify. No replay,
compiler or analyzer from this checkpoint remains running. No full-game
replay was run. The earlier shared reset's **103 consumers / 38 contexts**,
including **50 exact owners / 7199B**, were already compared and still have
unchanged executable inputs (`a4dbb82` / `474bcce`).

Evidence under `.analysis/`:

- Scope: `enemy-rectangle-affected-units.json` and
  `enemy-rectangle-all-kinds-scope.json`.
- Full final results: `enemy-rectangle-replay.log`,
  `enemy-rectangle-replay-results.json`, per-owner `.json/.err` files.
- Accepted Oracle: `enemy-rectangle-accepted.result.json`; literal/full-byte
  cross-check: `enemy-rectangle-canonical-literals.json`.
- Final PDB/code/fields: `enemy-rectangle-final-<first-unit>-observations.*`
  for all six contexts. Tracking: `enemy-rectangle-accepted-tracking.log`.
- The initial missing IbVec2 include failure and corrected build remain
  separate as `enemy-rectangle-collision-build.log` / `-resume.log`.
- Successful private derivation: `enemy-rectangle-shared-zero*`. Earlier
  scalar/vector rejects remain in `enemy-rectangle-initial-*`,
  `enemy-rectangle-vector-bounds*`, `enemy-centered-three-vectors*`.

## Next useful work

Three turn-mode owners are fully reviewed at **0x0040AE90 / 433B**,
**0x0040B050 / 427B** and **0x0040B200 / 453B**. Private natural sources
in `bullet-turn-source/` reach all three complete sizes and every field
position/identity, but still have **8 / 8 / 9 ordinary byte differences**.
They remain unadopted: original player-angle argument is ECX, the joined
Ow7 provider chooses EAX; slow-tick x87 operands are also reversed. Changing
reset store order removes ten earlier differences. Compound addition and a
speed-value snapshot do not fix the remaining slow-tick bytes in this context.

Target/full compiler evidence: `bullet-ex-modes-review*`,
`bullet-turn-{initial,refined,speed-snapshot}-observations.*` and producers.
Attested `bullet-turn-player-angle-users*` finds 16 direct calls and no
reported pointer reference. Do not add an unused function-address escape or
register hint to lock ECX. Existing OpusWave07.hpp declares a namespaced
AddAngles while the real joined implementation is global; private mode
sources explicitly call `::AddAngles` to keep the correct provider binding.
The new bounce cold replay above is running; keep its executable inputs fixed.

```bash
sed -n '1,240p' .analysis/bullet-turn-refined-observations.asm
```

The flag-40 owner at 0x0040B550 / 347B is also fully reviewed in the same
mode query and remains unimplemented. It uses existing left/right reflection
providers and an unjoined bottom-wall helper at 0x0040B4F0. Scalar ownership
at 0x0040CCF0 remains internal to AnmVmScript.cpp; trial shared exposure
privately before changing its accepted consumers.

Keep six physical gap bytes of the 737B owner at 0x0043CDD0; Ghidra lists
only 731 addresses. No source claim is made for it or the 561B laser owner.
Preserve `probes/ecl-vm-run-context.cpp` and all 186 old untracked drafts;
keep heavy tools serial on CPU 1, nice 10, through the shared lock.

## Current enemy frontiers

These are measurements in each owner's maintained primary context, not exact
claims. Numeric field counts alone do not prove positions or identities.

| Owner / unit | Candidate / target; remaining finding |
| --- | --- |
| `enemy-frame-update` | **4438/4609B**, 135 fields; snapshot/result storage and later scheduling differ. |
| `enemy-frame-compose-position` | **276/300B**, two fields; receiver and arithmetic scheduling differ. |
| `enemy-frame-create-animation` | **162/162B**, all 11 fields replay; **30 byte differences**. |
| `enemy-frame-step-pair` | **577/607B**, four fields; frame 0x2C vs 0x28 and field positions differ. |
| `enemy-frame-collect-damage` | **914/959B**, 19 fields; extra negative-half literal and missing gauge reference. |
| `enemy-damage-shot-collect-hit` | **563/563B**, 16 fields; complete comparison rejects field positions. |
| `enemy-finish-death` | **375/369B**, 17/18 fields; gauge reload absent. |
| `enemy-world-animation-create` | **228/228B**, all 14 fields replay; one byte at +5, frame 0x0C vs 0x10. |
| `enemy-drop-emit` | **419/431B**, 25 fields; two widened-pi references still lack an ownership anchor. |
| `enemy-drop-emit-all` | **55/53B**, four fields; register/stack choices differ. |
| `enemy-item-create` | **945/834B**, 16 fields; both pool paths and full VM setup are maintained. |
| `enemy-collision-circle` | **226/232B**, five fields; pointer retention/scheduling differ. |
| `enemy-collision-box` | **570/644B**, seven fields; full rotation/range checks remain nonexact. |
| `enemy-collision-centered-box` | **527/660B**, six fields; aligned frame and float copies differ. |
| `enemy-collision-apply-hit` | **691/691B**, 27 fields; six field positions and **152 bytes** differ. |

The hit remains 691B with 27 fields and 152 full replay differences; same
size grants no exact credit. World creator's single frame byte at +5 survives
value-constructor, lock, separate-TU and ID-type trials; see `enemy-world-*`.
Do not pad the frame or repeat unchanged hypotheses. The unnamed widened-pi
pool still lacks an ownership anchor (`enemy-item-anonymous-pi-owner.json`).
Shared AnmId and ZunTimer definitions stayed fixed. The 32B polar helpers'
FSINCOS source issue remains recorded under Laser classes in the knowledge
base; they remain external in this source family.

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
**1536 exact / 121904B**, including **1502 authored / 120530B**; **1687 source
mappings**, **149 authored source frontiers**.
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

## Other retained work

The previous accepted advance was **Ow10GradientCalc at 0x00456D90, 193B**, unit
`screen-gradient-on-calc`, nine fields/five checked literals, zero differences.
The independent SceneCalc rectangle setter remains **303B / six fields /
12 differing bytes** at two x87 additions; its 131B strip-copy provider is
byte-identical in those contexts. No new scene replay was needed here.

Other maintained frontiers: ANM Update **13628/13604B**, 432/436 fields;
ECL Run **7141/7453B**, 179/180 fields; Ending interpreter **1696/1696B**,
first field at 610 vs 609. The complete 18784B enemy extension dispatcher is
reviewed but unmapped. Do not substitute support-context emissions for the
owners' own canonical measurements.

Useful earlier experiments and their paths are in
[KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md), especially the enemy frame/vector,
damage/menu, animation ownership, world-frame and collision sections.
Private typed vectors can reach 783B but still differ; pair-output-buffer
reads grow the enemy frame to 0x5C. Neither model is adopted. A real menu
context can restore the 33B shot timer, but remains a private frontier and
does not settle the original resource/flag consumers. Keep existing per-TU
profiles and shared-input consumers explicit when changing that context.
