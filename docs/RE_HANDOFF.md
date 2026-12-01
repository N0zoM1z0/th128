# TH128 reconstruction handoff

Updated 2026-12-01 for the operator's handoff request. Reconstruction is stopped;
no build, query or push job is pending. The last source checkpoint is
`de88f0a` (`gpt-6.1-sol: Join enemy pair interpolation and recover frame allocation`),
pushed to `origin/main` and independently verified through GitHub.
This cleanup changes documentation and removes reproducible diagnostic build
artifacts; executable sources, comparison recipes and exact ledgers are unchanged.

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
**1533 exact / 121203B**, including **1499 authored / 119829B**; **1670 source
mappings**, **135 authored source frontiers**. The native product is not yet
linked or runtime-validated. Source presence and equal size give no exact credit.

Four historical claims / 399B remain withdrawn: `zun-timer-add` (97B),
`zun-timer-increment` (88B), `zc2-fade-on-calc` (193B), and `SaSinF` (21B).
The first three bind the wrong double threshold: target 0x004A6698 widens
`0.99f` (`3FEFAE1480000000`), not binary64 `0.99`. The old sine binding points
to `__CIatan` at 0x0048FBE0. Shared source repairs remain open. Historical
result files are unchanged; independently proved callers keep their own credit.

## Large-function work to continue

The operator requested large/key functions. Current focus is the 4609B enemy
frame owner, joining real providers to recover its code generation naturally.

| Owner / unit | Maintained candidate and remaining issue |
| --- | --- |
| `EnemyFrameData::Update`, 0x00416160, `enemy-frame-update` | **4455/4609B**, all 135 field identity/addend counts; real pair provider restored ECX entry, ESI data pointer and target 0x54 frame. First call fields 161/183/192 agree. Snapshot scheduling, result storage and later instructions differ. |
| `ComposePosition`, 0x00416030, `enemy-frame-compose-position` | **276/300B**, both fields; EDI receiver versus target ESI. |
| `StepEnemyFramePair`, 0x0041EB00, `enemy-frame-step-pair` | **577/607B**, all four field identities; EDI input / EBX output, frame 0x2C versus target 0x28. Field offsets 21/67/303/497 versus 21/70/336/527. |
| `AnmVm::Update`, 0x00459D90, `anm-vm-update-frame` | **13628/13604B**, 432/436 fields, frame 0xCC versus 0xEC; aggregate lifetimes and folded calls remain. |
| `EclRunContext::Run`, 0x0046E100, `ecl-run-main` | **7141/7453B**, 179/180 fields; alignment is hoisted into RunAllContexts and one async-spawn call is folded. |
| Enemy extension dispatcher, 0x00417FF0 | Complete **18784B** target review, still unmapped. Opcode 0x20E explains real mesh-construction EH; decompiler selector labels are not opcodes. |
| Ending interpreter, 0x00413A20, `ending-script-run` | **1696/1696B**, full 88-field / 18-DWORD contract; first field mismatch 610 versus 609. Three image-loading owners remain exact. |

All listed candidates remain frontiers. The latest maintained enemy code is
`src/EnemyFrame.cpp/.hpp` and `src/EclRunMath.cpp`; seven logical provider
interfaces remain unresolved. Pair interpolation shares the real ECL easing
body and preserves float rounding at vector products and partial sums.

The final **unadopted** experiment directly reads each known pair output buffer
instead of consuming the returned pointer. It emits **4468/4609B**, matches the
first eight call-field offsets and the pair's stack slot, but grows the frame
to **0x5C**; it does not close the owner. Maintained code stays at 4455B / 0x54.
Source: `.analysis/enemy-frame-pair-buffer-caller.cpp`; observations:
`.analysis/enemy-frame-pair-buffer.{json,asm}`. Its generated WIP binaries were
removed during cleanup. Earlier POD/non-POD value-return experiments also
remain unadopted. Do not treat these as exact or as settled original types.

Next review the **existing** 783B `InterpolateVector` source in
`src/AnmVmScript.cpp` against target 0x004065D0 before joining the frame's
opaque vector interface. It is currently private to an anonymous namespace;
reconcile that implementation rather than add another copy. The observed frame
caller passes interpolator EDI / output EBX and reads EAX. A useful complete
read-only query after session checks is:

```bash
scripts/repo-python scripts/ghidra.py query .analysis/enemy-frame-vector-review.txt review_span 0x004065D0 0x004068DE
```

For the pair expiration path, using the existing real
`ZunTimer::SetCurrent(duration)` is a separate **untried** source hypothesis:
the target repeats the duration stack copy before lazy initialization.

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

The last source pass cold-built **three contexts** and compared **eight
selectors**: GetIntArg passes; seven frontiers reject. `EclRunMath.cpp` edits
reach all three contexts. `EnemyFrame.cpp/.hpp` edits reach the two enemy
contexts. `EclVmRun.cpp/.hpp` also reaches the ECL context. Build only affected
contexts, then compare all their selectors:

| Build once per affected context | Compare selectors |
| --- | --- |
| `enemy-frame-update` | `enemy-frame-update`, `enemy-frame-compose-position` |
| `enemy-frame-step-pair` | `enemy-frame-step-pair` |
| `ecl-run-main` | `ecl-run-main`, `ecl-run-all-contexts`, `ecl-run-get-int-arg`, `ecl-run-get-int-arg0-ptr`, `ecl-run-stack-push` |

Use `scripts/repo-python scripts/build-match-unit.py --unit NAME` and
`scripts/repo-python scripts/compare-linked-function.py --unit NAME`.
The getter must stay exact. `AnmVmScript.cpp` edits reach its 105 known
accepted consumers; the pair-only pass did not change their inputs or replay them.
For other shared inputs, derive the affected owners from current recipes and
quoted includes rather than old handoff scope totals. No full cold replay is
needed for routine work.

## Preserved work and storage cleanup

The only tracked dirty source is `probes/ecl-vm-run-context.cpp`: an old,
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
