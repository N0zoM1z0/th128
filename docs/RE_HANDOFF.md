# TH128 reconstruction handoff

Updated **2026-12-02** for operator handoff. Reconstruction work is stopped;
no compiler, analyzer or replay is running. The last unfinished private
`bullet-path-value-build.py` link was terminated at the operator's request.
Its source remains available; it has no validated result or exact credit.

## Authoritative state

[PROGRESS.md](PROGRESS.md), generated from the canonical ledgers, records
**1534 exact / 121280B**, including **1500 authored / 119906B**.
There are **1689 source mappings / 153 authored frontiers**. Native Windows
i386 product closure and runtime validation remain open.

The latest completed source advance adds **428B**: the bottom-wall helper
and reflection step below. Four earlier epsilon claims / **1052B** were
withdrawn after independently checking their literal payload, so the net
change from the preceding 1536-function checkpoint is **-2 functions / -624B**.
Historical results remain unchanged; they cannot prove the missing data identity.

| Owner | Current evidence |
| --- | --- |
| `bullet-reflect-bottom`, 0x0040B4F0 | **81B exact**, one field; binary64 448 checked. |
| `bullet-ex-reflection-step`, 0x0040B550 | **347B exact**, nine fields; all four literals checked. |
| `bullet-ex-angular-acceleration`, 0x0040ADF0 | **158B exact**, five fields; retained after the bounce join. |
| `bullet-ex-initial-speed`, 0x0040AB10 | 119/116B, four identities; frontier. |
| `bullet-frame-update`, 0x00408640 | 1744/1804B, 61 fields; frontier, full jump table remains owned. |
| `player-graze-register`, 0x0043E090 | 163/163B, 11 fields; field positions differ. |

`src/BulletFrameBounce.cpp` and the refined physical view are the verified
source checkpoint. The completed `bullet-bounce-replay.py` covered **six
owners / four cold contexts**: three exact passes including the retained
angular owner, and three explicit frontier rejections. All four receipts
verify; the prior rectangle context is unchanged. No full-game replay ran.
Literal payloads were checked against both attested Ghidra reads and the
original executable. Evidence is local under `.analysis/bullet-bounce-*`,
especially replay log/results, per-owner JSON/error files,
`bullet-bounce-canonical-literals.json` and both scope lists.

## First repair: four incorrect epsilon bindings

The actual binary64 value at **0x004A6818** is widened binary32 `0.0001f`,
bits **3F1A36E2E0000000**. These four sources/recipes instead use binary64
`0.0001`, bits **3F1A36E2EB1C432D**:

| Withdrawn unit | Owned size |
| --- | ---: |
| `ow18-laser-move-step-a` | 231B |
| `ow18-laser-move-step-b` | 231B |
| `ow18-bullet-accel-step` | 317B |
| `ow18-bullet-accel-step-ex` | 273B |

They remain source frontiers. `src/OpusWave18.cpp` and their old literal
bindings have deliberately not been changed during handoff: doing so requires
the affected cold comparison, rather than a documentation-only assertion.
Next agent should repair all four comparisons with the observed widened
float value, update the four real-symbol bindings, then compare the complete
**17 owners / seven contexts** in `.analysis/epsilon-affected-units.json`.
Exactly this source scope is needed; preserve every per-TU `/GL` profile.
Only restore exact rows after full owner/field comparison and literal checks.

```bash
sed -n '1,100p' src/OpusWave18.cpp
cat .analysis/epsilon-withdrawal-audit.json
cat .analysis/epsilon-affected-units.json
```

Other withdrawn claims remain `zun-timer-add` (97B), `zun-timer-increment`
(88B) and `SaSinF` (21B): **seven withdrawn claims / 1258B** in total.
Timer code still uses binary64 0.99 instead of widened 0.99f; the sine recipe
binds target __CIatan as __CIsin. The 193B gradient owner has already been
restored through `screen-gradient-on-calc`. Keep those independent statuses.

## Useful private frontiers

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
later typed `TransitionStep<IbVec3>` value-return trial was interrupted during
link and **has no measurement**. Retain all source hypotheses separately.
The 1038B owner at 0x0040BA40 has complete code in
`bullet-ex-flag100-full-code.txt`; the earlier 250-instruction review is
truncated. It includes a real GS cookie, D3DXVec2Normalize and two cleanup
paths. Do not remove cookie/frame work to make a candidate fit.

Original class names, TU ownership and ABI hypotheses remain provisional.
The vector interpolator at 0x004065D0 has a shared public implementation in
AnmVmScript.cpp; scalar 0x0040CCF0 remains internal. Trial any shared exposure
privately before touching accepted consumers. The polar FSINCOS leaves remain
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
