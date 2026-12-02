# TH128 reconstruction handoff

Updated **2026-12-02**. Work resumed from the operator handoff. The epsilon
repair and the atan wrapper repair below have completed their affected cold
comparisons. The formerly interrupted private typed-vector path trial has
now completed and is rejected below. The remaining pi repair is in flight:
`.analysis/angle-remaining-replay.py` cold-builds the 148-owner / 28-context
recursive scope serially. Source edits and two binding edits are uncommitted;
all five repaired selectors stay frontier until the whole scope completes.
Inspect the live process/session and `angle-remaining-replay.log` before
resuming; do not restart a live replay. Three AngleMath primary COFF owners
have passed, with their actual widened literal payloads checked.

## Authoritative state

[PROGRESS.md](PROGRESS.md), generated from the canonical ledgers, records
**1539 exact / 121871B**, including **1504 authored / 120476B**.
There are **1694 source mappings / 154 authored frontiers**. Native Windows
i386 product closure and runtime validation remain open.

The pi audit withdrew ten claims / 1486B; five / **874B** are now restored
with corrected source and literal bindings after the full affected replay.
The five AngleMath/OpusWave07 claims / **612B** still need repair. Including
the two timer claims, **seven claims / 797B** currently remain withdrawn.
Historical results are untouched. Four new shot callbacks add **95B**; the
original 35B shot callback remains exact in the expanded context.

| Owner | Current evidence |
| --- | --- |
| `ow18-laser-move-step-a` / `-b` | **231B each exact**; widened 0.0001f literal checked. |
| `ow18-bullet-accel-step` / `-ex` | **317B / 273B exact**; same literal checked. |
| Shot callback family, 0x0043FFB0..0x00440633 | **11 / 35 / 11 / 5 / 68B exact**; five separate complete owners, six fields, one six-TU context. |
| `SaAtanF`, 0x0045E040 | **21B exact**, one __CIatan call; renamed from incorrect SaSinF. Compiler-generated origin remains excluded. |
| `bullet-reflect-bottom`, 0x0040B4F0 | **81B exact**, one field; binary64 448 checked. |
| `bullet-ex-reflection-step`, 0x0040B550 | **347B exact**, nine fields; all four literals checked. |
| `bullet-ex-angular-acceleration`, 0x0040ADF0 | **158B exact**, five fields; retained through epsilon repair. |
| `bullet-ex-initial-speed`, 0x0040AB10 | 119/116B, four identities; frontier. |
| `bullet-frame-update`, 0x00408640 | 1744/1804B, 61/63 fields; frontier, full jump table remains owned. |
| `player-graze-register`, 0x0043E090 | 163/163B, 11 identities; field positions differ. |

## Pi literal repair scope

Fresh attested reads and a fresh canonical-profile VC10 object prove that
0x004A6580 is **400921FB60000000** and 0x004A6578 is **401921FB60000000**,
while AngleMath.cpp emits **400921FB54442D18 / 401921FB54442D18**. The bounded
manifest audit covers 21 owners referencing these addresses: ten formerly
exact owners have wrong bindings; seven retained exact owners name the
correct widened values. This is a binding audit, not a new replay of those
seven retained owners. Withdrawn units are listed in
`.analysis/angle-constant-invalid-claims.json`, with compiler bytes in
`angle-constant-compiler-audit.json` and Ghidra reads in
`angle-constant-identity-read.txt`.

CoreMath / OpusWave05 / OpusWave16 / OpusWave17 now use explicit widened
binary32 pi/two-pi. All **19 affected owners / four cold contexts** pass,
all four receipts verify, and all **26 literal uses** agree with the original
PE. Scope was checked through recursive input closure. Full evidence is
`.analysis/angle-small-repair-*`; the five repaired recipes are exact again.

AngleMath and OpusWave07 remain unchanged. Their combined direct source/support
scope is **148 owners / 28 contexts**, listed in
`angle-constant-remaining-scope.json`; check recursive closure before editing.
The updated scope includes all five shot-family consumers of AngleMath.
Repair the two sources together to avoid replaying overlapping Bullet contexts twice.
Keep every per-TU /GL profile. The initial six-source scope (162 / 31) remains
in `angle-constant-affected-{units,by-source}.json` as audit history.

## Shot callback family

`src/PlayerShotHitSound.cpp` now covers the five definition-table slots
0x004B1CDC..0x004B1CEC. The two reset callbacks clear shot tracked-target
pointer/ID at +0x54/+0x64; the hit callback clears height +0x6C and plays
SFX 21 at global player x +0xECC; the no-op callback returns zero; the last
callback selects an option with signed definition +0x1C, 0xE4 stride and
primaryVm offset +0xB0, then normalizes VM float variable +0x440 twice into
shot velocity.y. Names/views remain provisional; fastcall and RET 4 are
observed. The original +0x30 hit caller ABI has a complete separate review.

The first private last-callback candidate is 62/68B: one global-manager-only
caller lets LTCG specialize the receiver into GetVmById. The retained context
also exercises GetVmById on a genuinely supplied unknown manager. It restores
the caller's real EDX global-manager argument without any ABI annotation,
barrier, dummy clobber or unused address escape. All five canonical owners
then pass (**130B, six fields**) in one six-TU cold context. The original 35B
owner is included in that complete affected comparison. Its source/header
are consumed only by these five recipes.

Evidence: `.analysis/shot-callback-{neighborhood-span,small-a,small-b,small-c}.txt`,
`shot-callback-family-{initial,general}-observations.json`, and
`shot-family-canonical-*`. The family source joins actual AnmManager,
AngleMath and SoundManager bodies. This does **not** restore the angle
callee's withdrawn literal identity or prove product/runtime closure.

## Completed repairs and remaining timer work

The binary64 value at **0x004A6818** is widened binary32 `0.0001f`, bits
**3F1A36E2E0000000**. `src/OpusWave18.cpp` now uses `(double)0.0001f`, and
all four recipes use `__real@3f1a36e2e0000000`. The complete affected scope
is **17 owners / seven cold contexts**: 14 exact passes, three frontier
rejections. All seven receipts verify and all **21 literal uses** agree
with the original PE; epsilon also agrees with the fresh attested Ghidra
read. Scope, producer, log, per-owner comparisons and literal checks are in
`.analysis/epsilon-repair-*`. `epsilon-repair-frontiers.json` records the
complete sizes and field diagnostics for the three rejected frontiers.

`SaAtanF` uses a real source `atan` call. The pinned `_atan_.obj` section
uniquely places __CIatan at 0x0048FBE0, agreeing with the complete attested
wrapper. All **11 owners / one cold context** pass with the corrected
source, header and probe. Evidence is `.analysis/atan-wrapper-*`.
Compiler profiles and per-TU LTCG ownership are unchanged. No whole-game
replay was run.

Shared timer code still uses binary64 0.99 instead of widened 0.99f. The
private natural Increment candidate already reaches 88B with matching fields
and ordinary bytes; the natural Add candidate is 103/97B. Do not promote
that private Increment result or retain the old Add volatile accesses as a
codegen remedy. Review `.analysis/zun-timer-natural-*` and the affected
scope lists before changing the shared source; all known consumers need
their affected comparison. The latest unannotated assignment-expression
trial also gives Increment **88B exact in private diagnostics**, Add **103/97B**;
see `.analysis/zun-timer-assignment-*`. Neither trial changes canonical credit.

## Useful private frontiers

The newest small-context typed free-function candidate for the **783B** vector
helper at 0x004065D0 has **26 ordinary byte differences**, improved from the
unchanged member's 200. All four field positions agree; binary64 3.0 is
payload-checked. It remains a private frontier, with no exact credit. Inputs:
`.analysis/vector-free-mode17/`; producer `vector-free-mode17-build.py`;
full comparison `vector-free-mode17-observations.json` and instruction diff
`vector-free-mode17-diff.txt`. Sequential operator assignments and rhs-first
operator spelling reproduce the member's same 200 differences. Reversing the
free-function's final addition leaves the 26-difference result unchanged.
Naming the mode-17 result also retains 26 differences. Implementing operator+
through a copied left value and operator+= expands the owner to 899B and is
rejected. Next inspect mode-17 Y/Z additions and output/start stores against
the full target export; preserve the 26-difference candidate before another trial:

```bash
cat .analysis/vector-free-mode17-diff.txt
cat .analysis/vector-free-mode17/source.cpp
```


Three turn modes at 0x0040AE90 / 433B, 0x0040B050 / 427B and 0x0040B200 /
453B reach their complete sizes and field sets, with **8 / 8 / 9** ordinary
byte differences. Player-angle argument is EAX versus target ECX, plus a
reversed slow-tick x87 addition. Direct timer code, compound addition and a
slow-branch speed snapshot do not fix it. A whole-tick snapshot adds 6B.
The const-point-member hypothesis does not resolve the argument register.
Do not introduce an unused address escape or register hint. Keep explicit
`::AddAngles` when including the legacy namespaced OpusWave07 declaration.

The path step at 0x0040B7D0 / 409B has a complete target review. Its current
private C-style vector-output candidate is **385/409B / five identities**
with corrected epsilon and atan2f. The 379B direct atan2/double-local forms
are earlier failures; their original epsilon binding was also wrong. The
later typed `TransitionStep<IbVec3>` value-return trial now completes at
**386/409B / five provisional identities** and is rejected on full size.
Its helper has the target's 783B size and four field positions, but the same
template in the current canonical TransitionSteps context has **200 ordinary
byte differences** after full replay. Matching size/field positions do not
prove the provider. Evidence: `bullet-path-value-{resumed-build.log,functions.json,
observations.json}` and `transition-step-vec3-initial-comparison.json`. Retain
all source hypotheses separately.
The 1038B owner at 0x0040BA40 has complete code in
`bullet-ex-flag100-full-code.txt`; the earlier 250-instruction review is
truncated. It includes a real GS cookie, D3DXVec2Normalize and two cleanup
paths. Do not remove cookie/frame work to make a candidate fit.

Original class names, TU ownership and ABI hypotheses remain provisional.
The vector interpolator at 0x004065D0 has a shared public implementation in
AnmVmScript.cpp; scalar 0x0040CCF0 remains internal. Trial any shared exposure
privately before touching accepted consumers. The fresh full helper export is
`transition-step-vec3-target-full-code.txt`: all 783B / 292 instructions
agree with the original PE. The ordinary 250-instruction review is truncated.
Before another trial, read the earlier typed free-function source and its
57-normalized-instruction diff, selectively restored from the local archive:

```bash
sed -n '623,674p' .analysis/restored/.analysis/enemy-vector-value-typed/AnmVmScript.cpp
cat .analysis/restored/.analysis/enemy-vector-value-typed-diff.txt
```

The generic member's first difference at +0xA3 is mode-7 component-load and
x87 operand scheduling. Use the earlier free-function trial as another input;
its instruction-diff metric differs from the current 200 byte offsets. Trial
changes privately before touching the shared ANM source. The polar FSINCOS leaves remain
unreconstructed. Older enemy/ANM/Ending measurements and failed approaches
belong to [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md), not this current-state guide.

## Preserved work and storage cleanup

Preserve `probes/ecl-vm-run-context.cpp` and the **186 original untracked
source/probe drafts**. Their contents were not cleaned or staged. Private
source hypotheses and current evidence stay in `.analysis/`; older material
and redundant builds are archived locally under `.analysis/archive/`.
Local cleanup record: `.analysis/cleanup-2026-12-02.txt`.
The two verified archives are:

- `.analysis/archive/build-retired-2026-12-02.tar.xz` (about 13.8 MiB):
  inactive builds, private wip output and obsolete support objects.
- `.analysis/archive/analysis-retired-2026-12-02.tar.xz` (about 2.4 MiB):
  older logs, dumps and source snapshots.

Both archives are ignored and are not pushed. Current bullet/epsilon/timer
inputs, producers and evidence remain directly available. Nine canonical
cache directories remain: the seven epsilon-scope contexts, EnemyCollision
and ScreenGradient. Retired cache deletion does not remove accepted ledger
history; regenerate a selected context when needed. Inspect archive contents
and extract only the needed paths into a scratch directory:

```bash
tar -tJf .analysis/archive/analysis-retired-2026-12-02.tar.xz
mkdir -p .analysis/restored
tar -xJf .analysis/archive/analysis-retired-2026-12-02.tar.xz -C .analysis/restored .analysis/enemy-world-id-type
```

Build/analysis directory usage fell by about **278 MiB**; Git object packing
saved another **74 MiB** (about **79 MiB → 4.4 MiB**), for about **352 MiB**
released in total, including archive storage. Target/tool/prefix/project
sizes were unchanged. Git objects were compacted without pruning objects or
expiring reflogs. The original draft files and ECL dirty edit were
content-checked after cleanup. Treat the dirty ECL probe and untracked drafts
as unvalidated experiments; they confer no exact credit.

The target, `.tools/msvc1000`, `.tools/wineprefix-msvc1000`,
`ghidra-project/TH128*` and this game's Java/cache state remain in place.
No prefix, database, tool payload or game data should be removed to save space.

## Resume rules

Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md),
[Oracles](ORACLES.md), [linked Oracle](LINKED_ORACLE.md) and
[shared tools](SHARED_TOOLS.md). Inspect dirty work before starting. Use the
three once-per-session identity checks before new target-dependent work:

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Target: original Japanese 1.00a, 752640B, SHA-256
`ba515750ece845b56640fe440592fc39ebb7bdd1ed87c541b67a19b148e767d4`.
Use pinned VC10 RTM cl16.00.30319.01 / link10.00.30319.01, direct attested
`scripts/ghidra.py` and `scripts/repo-python`. Keep heavy work serial on CPU 1,
nice 10. Rebuild only affected complete owners and known consumers. Notes
need diff review only; Git records provenance, not prose freshness gates.
