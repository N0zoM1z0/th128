# TH128 reconstruction handoff

Updated 2026-12-01 after accepting the complete **350B rectangle collision**.
Canonical exact is now **1535 / 121746B**. Native product closure remains open.

## Active ex-provider cold comparison

`src/BulletFrameEx.cpp` now contains the real 116B initial-speed and 158B
angular steps. BulletFrame.hpp refines only their observed timer/acceleration
fields and keeps existing offsets. Shared ZunTimer/AngleMath source is fixed.
The private angular comparison is **158B / five fields / zero differences**
with real LTCG AngleMath and the original unjoined polar boundary. This is
not yet exact ledger credit. A joined cos/sin polar candidate emits 34/32B
and changes caller registers; its failed evidence is retained privately.

Canonical cold producer `.analysis/bullet-ex-replay.py` runs as tool session
**32501**, PID **2227121**, log `bullet-ex-replay.log`, results
`bullet-ex-replay-results.json`. Scope is **four owners / three contexts**:
new initial/angular owners share BulletFrameEx primary, followed by the
changed bullet-frame and graze contexts. Both artifact-kind contracts select
only those four; no preexisting exact consumer is affected. Keep executable
inputs fixed until the job ends, inspect complete primary results, verify all
three receipts, then accept only actual Oracle passes and regenerate progress.

## Bullet frame and graze source checkpoint

New source/headers/probes represent the complete **1804B** bullet frame at
0x00408640 and **163B** graze reward at 0x0043E090. The bullet view reuses two
real VMs; +0x430 is anmFileEntry and +0x438 is integerVariables[0]. All five
states, the 20B owned table, ex loop, collision, motion, bounds and VM tail
are retained. Literal checks establish cancel velocity factor **10.0** and
timeout step **-1.0f**. No shared timer/header definition changed.

Final primary contexts give **1744/1804B / 61 fields** for bullet Update and
**163/163B / 11 fields / 73 full replay byte differences** for graze. The
Oracle rejects bullet's complete owner size and graze's field positions.
Both remain source frontiers; matches.csv and all exact totals are unchanged.
The 1684B bullet emission in graze's support context is a separate observation.

The private 1812B variant also remains nonexact: its 63 fields include two
outlined vector-helper calls replacing two TimeScale references. Only the
preceding 1864B variant matched external identity counts; that inventory does
not carry forward. Final bullet context additionally lacks two CamPos address
arguments. See `bullet-frame-*-final-inventory.json` and complete observations.

`bullet-frame-replay.py` completed **two owners / two cold linked contexts**;
log/results share that prefix, per-owner .err files retain both rejections.
Complete primary/support PDB and field observations are
`bullet-frame-final-<unit>-observations.{json,asm}`. Graze's complete diagnostic
is `bullet-frame-final-graze-diagnostic.json`. Both new receipts and the prior
rectangle receipt verify; all **1706** preexisting recipes are unchanged.
Both COFF and linked recursive contracts select only the two new contexts:
`bullet-frame-all-kinds-scope.json`. No full-game replay was run.

Preserve the unrelated ECL probe edit and 186 old untracked drafts. The
unjoined ex methods at 0x0040AB10 and 0x0040ADF0 are now fully reviewed;
`bullet-ex-entry-review*`, `bullet-ex-entry-bytes*` and
`bullet-ex-predecessor-review*` retain the evidence. The apparent interior
READ into flag 1 requires out-of-range switch index 8; the actual guard is
index <=6. Existing 384B predecessor ownership remains correct. Scalar ownership
at 0x0040CCF0 remains internal to AnmVmScript.cpp; trial any real shared exposure
privately before changing its accepted consumers.

## Current checkpoint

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

Next trial: derive natural ex providers from the complete review, then
compare their new owner contexts and the two bullet/graze consumers. Flag 1
uses 5.0 - timer.currentF * 5.0 * 0.0625, rounded before adding base speed;
flag 8 uses AddAngles and acceleration. Both call the same 32B XY-only
FSINCOS provider and the still-nonexact shared Increment. Preserve those
boundaries and ordinary source ABIs. No experiment is running. Useful read:

```bash
sed -n '1,240p' .analysis/bullet-ex-entry-review.txt
```

Graze ownership trials through the existing startup view and a position member
both preserve **163B / 11 identities / 73 byte differences**. The maintained
free function uses the startup view. Independent-counter spelling gives
166B / ten fields and loses a gauge reload. Target startup/replay/base-method
users are in `player-graze-state-users*` and `player-graze-game-state-review*`;
they do not settle original global object ownership. Do not merge/split globals
or add address escapes merely to force alias effects.

Keep all six gap bytes of the neighboring 737B owner at 0x0043CDD0: Ghidra
lists only 731 addresses across three body ranges. No new source claim is
made for that owner or the reviewed 561B laser-collision owner.

Preserve `probes/ecl-vm-run-context.cpp` and the 186 original untracked drafts.
Keep heavy tools serial on CPU 1, nice 10, through the shared tool lock.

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
**1535 exact / 121746B**, including **1501 authored / 120372B**; **1685 source
mappings**, **148 authored source frontiers**.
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
