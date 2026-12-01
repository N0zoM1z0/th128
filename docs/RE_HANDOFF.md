# TH128 reconstruction handoff

Updated 2026-12-01 after the complete bounded item/collision replay.
Exact remains **1534 / 121396B**; native product closure is still open.

## Active rectangle collision verification

After pushed checkpoint `474bcce` and knowledge checkpoint `08aeed7`, two
complete owners are joined: rectangle **0x0043C410 / 350B / five fields**,
centered rotated box **0x0043CB30 / 660B / six fields**. The rectangle's
ordinary IbVec2 bounds plus shared final zero return yield a **private 350B
zero-difference candidate**, all five fields and both literal payloads equal.
Evidence: `enemy-rectangle-shared-zero-diagnostic.json` and matching complete
observations. No exact credit has been entered pending canonical verification.
The centered scalar source emits **527/660B / six fields** privately; existing
3D XY-local trials are unadopted. See the latest knowledge section.

Tool session **56650** is running the final cold replay:
`.analysis/enemy-rectangle-replay.py`, log `enemy-rectangle-replay.log`,
results `enemy-rectangle-replay-results.json`. Scope
`enemy-rectangle-affected-units.json` selects **16 frontier owners / six
linked contexts**, no existing accepted owner. All six cold-build against
fixed current source; do not reuse the earlier scalar collision receipt.
The first compile's missing direct IbVec2 include is corrected; preserve
`enemy-rectangle-collision-build.log` failure and `-resume.log` separately.
Source/probe/header and two new ledgers are still pending their checkpoint.

After all 16 comparisons finish, inspect the rectangle's official complete
result and candidate literal bytes. Enter exact only after canonical zero,
then update tracking/progress and commit/push the explicitly owned source
changes. Preserve the unrelated ECL probe and original untracked drafts.
The prior replay below belongs to `474bcce` inputs and need not be repeated.

## Current checkpoint and comparison scope

The timer flag repair is committed and pushed as `a4dbb82`: remove only
`timer070.controlFlags = 0x40` from `AnmVm::ResetForReuse`. It set raw timer
bit 0x80 after memset; target never writes that flags word. VM stateFlags
0x40 is separate and retained. The **103 existing consumers / 38 contexts**
were compared, including **50 retained exact owners / 7199B**, all passing.

This source checkpoint joins complete item allocation (834B), member
circle/box collision (232B/644B), and the actual 691B player hit reaction.
`EnemyFrame.hpp` supplies the partial physical Player layout; +0xF78 is state.
Ordinary member calls recover the observed LTCG cleanup without ABI hints.
`EnemyDeath.cpp` corrects the radial multiplier to `0.5 + random * 0.5`.
All owners remain frontiers; matches.csv is unchanged.

The initial replay completed **114 owners / 43 contexts**, retaining all 50
exact owners. Its first five enemy contexts used superseded source and remain
historical evidence in `enemy-item-before-radial/`. The final serial replay
cold-built **14 enemy owners / six contexts** against the maintained member
model. All 14 completed with nonexact rejection; no infrastructure error or
new exact candidate was found. Replacing the old 11 enemy results gives
**117 owners / 44 contexts** of effective final affected coverage.
No replay from that earlier checkpoint remains running.

Evidence below is private under `.analysis/`:

- Original scope/results: `enemy-item-reset-previous-units.json`,
  `enemy-item-reset-retained-exact.json`, `enemy-item-replay-results.json`
  and `enemy-item-replay.log` (114 complete, all 50 retained passing).
- Final scope/results: `enemy-hit-affected-units.json`,
  `enemy-item-radial-replay-results.json`, `enemy-item-radial-replay.log`
  and each `enemy-item-radial-replay-<unit>.{json,err}`.
- Final whole PDB/code/field observations:
  `enemy-item-final-<first-unit>-observations.{json,asm}` for the six contexts.
- Fresh full-byte diagnostics: `enemy-item-final-death-exact-diagnostic.json`,
  `enemy-item-final-frame-exact-diagnostic.json`,
  `enemy-item-final-shot-diagnostic.json`,
  `enemy-hit-canonical-complete-diagnostic.json`.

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
| `enemy-collision-apply-hit` | **691/691B**, 27 fields; six field positions and **152 bytes** differ. |

The hit reaction sets state 4, creates script 83 and 32 script-84 effects,
resets hit time, sets protection current 6 / previous 5, binds player script
0 and applies the card bonus/flag branches. No life-count write occurs in
this owner. Its four literals match; the middle 465B agrees after field
replay, granting no partial exact credit. Remaining differences concentrate
in entry scheduling/nonvolatile saves and final bonus/epilogue ordering.

The world creator's one-byte frame difference survived a three-coordinate
value constructor, RAII section lock and unchanged body in a separate LTCG
TU. A consistent default-zero AnmId constructor model adds an absent store;
an alternate world-ID constructor changes final test/copy ordering. All are
unadopted: `enemy-world-{value-position,lock-lifetime,separate-unit,id-type,
id-constructors,id-constructor}*`. Do not pad the frame or repeat them unchanged.
Shared AnmId and global timer inputs remain fixed.

The unnamed widened-pi pool is inside a 24B `* CIL *` PDB contribution with
no object name or public/static MAP symbol (`enemy-item-anonymous-pi-owner.json`).
Do not bind a neighboring public object. The 32B polar helpers use target
FSINCOS and remain external; the existing natural-source codegen issue is
recorded under Laser classes in [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md).

Next useful work: investigate the hit's real position/resource lifetimes or
circle's shape-pointer lifetime using a bounded private context. Compare the
whole owner and fields before adopting a source model. Preserve the unrelated
`probes/ecl-vm-run-context.cpp` edit and 186 original untracked drafts.
Keep compilation serial on CPU 1, at nice 10, through the shared tool lock.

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
**1534 exact / 121396B**, including **1500 authored / 120022B**; **1681 source
mappings**, **145 authored source frontiers**.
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

Last accepted advance is **Ow10GradientCalc at 0x00456D90, 193B**, unit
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
