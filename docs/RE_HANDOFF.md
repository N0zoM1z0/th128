# TH128 reconstruction handoff

## Start here

Use [AGENTS.md](../AGENTS.md), then the [workflow](RE_WORKFLOW.md),
[Oracle policy](ORACLES.md), and [linked acceptance rules](LINKED_ORACLE.md).
The only target is original Japanese TH12.8 v1.00a (`resources/th128.exe`),
with **VC10 RTM**. [`matches.csv`](../config/matches.csv) records acceptance,
with totals in [generated progress](PROGRESS.md). The native Windows
product is not linked or runtime-validated.

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

The previous workspace and its untracked drafts are unavailable. The GUI
registered baseline can be cold-built from this checkout; historical `.analysis/`
links below describe prior work, not inputs present in a fresh clone. The
maintained ECL caller is `probes/ecl-run-caller-context.cpp`; do not apply
old transfer patches.
Use the [game-local Wine prefix and Ghidra project](SHARED_TOOLS.md).
Run heavy work serially and stage explicit paths. Push verified checkpoints
by fast-forward to `origin/main` and check the remote tip; keep experiments
and target artifacts local.

## Active frontier: GUI dialogue executor

The operator paused ECL Run and selected another large owner. Work on
`gui-dialog-execute-script`, `th128::GuiDialogScriptState::ExecuteScript` at
`0x004231F0` (6,204 B), in `src/GuiDialogExecute.cpp`. This is the largest
remaining reviewed, source-present owner after excluding the parked Run.
Use the registered VC10 RTM `/GL` family in `build/match-linked/GuiDialogRegistered`.
The cold [shared portrait spawn configuration](KNOWLEDGE_BASE.md#one-portrait-request-positions-the-registered-dialogue-owner)
in `0x14` preserves the original factory argument lanes without a
variable-argument probe. The strict comparator now replays the complete
**6,204 B / 322 fields / 44 table entries** and reports **74 ordinary
differences** (`0x11`: 66, `0x0D`: 0, `0x0E`: 6, `0x15`: 2). The
[effect arguments](KNOWLEDGE_BASE.md#passing-pose-before-selector-fixes-the-first-dialogue-effect-schedule)
restore the first effect call's load order; [explicit palette inputs](KNOWLEDGE_BASE.md#explicit-palette-inputs-restore-the-formatted-draw-schedule)
recover the second formatted draw's color/spacing schedule. The
[fourth blank and effect extent](KNOWLEDGE_BASE.md#the-fourth-blank-can-share-the-raw-style-schedule)
fix another seven bytes without changing the slow tick. This
supersedes the 6,208 B registered baseline and the separate positioned
private factory link. The family also contains the 364 B general factory
and 181 B menu factory with real `ResetForReuse` support. `ExecuteScript`
itself is still nonexact. Its [result-screen provider](KNOWLEDGE_BASE.md#the-dialogue-result-screen-is-exact-with-a-resource-slot-snapshot)
is cold exact (338 B / 25 fields) in `gui-dialog-result-screen`. The
[capture helper](KNOWLEDGE_BASE.md#the-texture-index-snapshot-recovers-the-complete-menu-capture)
is also cold exact (103 B / 8 fields) in `gui-dialog-menu-vm-capture`.
The [dialogue constructor](KNOWLEDGE_BASE.md#native-snapshots-match-the-dialogue-constructor)
is cold exact (888 B / 30 fields); its `StartGuiDialog` caller remains
169/171 B. [Cold executor comparison](../.analysis/gui-dialog-fresh/capture-texture-cold-gui-dialog-execute-script.json).

Preserve the [stage-16 and ranked clear-counter lanes](KNOWLEDGE_BASE.md#one-score-file-snapshot-restores-both-dialogue-counter-addresses),
the common text position and stop, the early replay call and ranked
`IDIV`. The [local cursor trace](KNOWLEDGE_BASE.md#the-dialogue-residuals-mix-global-colors-and-a-local-register-cursor)
separates the remaining register picks from the [real `AddScore` provider's](KNOWLEDGE_BASE.md#the-real-addscore-provider-fixes-ranked-result-global-colors)
global-color repair. Do new byte work in the registered context. The
historical [96-caller WPA control](KNOWLEDGE_BASE.md#ninety-six-real-factory-calls-still-propagate-a-zero-flags-argument)
shows that adding more known zero-flag callers is not a substitute for
the portrait request's source shape. The [post-setter choice copy](KNOWLEDGE_BASE.md#copying-the-choice-after-the-setter-restores-the-ranked-suffix)
removes one local pick and reproduces the 353 B ranked suffix without
moving fields. Only the choice load/push still uses EAX instead of EDX.
The earlier pre-setter snapshot is diagnostic only. In the current
[allocation traces](KNOWLEDGE_BASE.md#the-remaining-dialogue-text-registers-come-from-two-allocation-passes),
the draw flags are assigned globally, but the speaker indexes and both
plain-line effect selectors are local. All six flag loads already admit
EDX; the registered compiler chooses EAX on a score tie. Do not expect
one cursor change to fix the whole text case. The [real texture writer pair](KNOWLEDGE_BASE.md#both-real-texture-writers-recover-the-sprite-renderers-aligned-frame)
restores the renderer's aligned frame but not its writer ABI or any
executor bytes. The 696 B outline writer's only residual is the rectangle
and texture stack-slot exchange. The [scratch pitch snapshot](KNOWLEDGE_BASE.md#the-scratch-pitch-snapshot-restores-the-scalar-alternate-fill)
restores the alternate writer's scalar fill and the 817 B transparent
color pass (6/14 fields positioned). The [native RGB4444 pixel](KNOWLEDGE_BASE.md#a-native-rgb4444-pixel-positions-every-alternate-writer-field)
positions all 37 fields of the 584 B alternate writer. Its six residual
bytes are the same two stack slots and four inline `strlen` register bytes.

The real caller `GdGuiCalc` now gets 14 more field positions from a
[shared flash registration request](KNOWLEDGE_BASE.md#one-flash-registration-request-restores-the-gui-calc-prefix).
Its first 384 B have all 18 fields and two ordinary differences. The
[fill lookup](KNOWLEDGE_BASE.md#returning-the-fill-vm-restores-the-center-field-positions)
now returns the VM from each walk, positions the center fields, and
preserves the exact 177 B far-ring loop. Sampling the [marker manager before
outer-center publication](KNOWLEDGE_BASE.md#the-marker-loop-carries-the-manager-between-visible-draws)
and refreshing it after the trig calls recovers two manager reads and
brings Calc to 47/87 positioned fields. The [shared indicator reset](KNOWLEDGE_BASE.md#a-shared-indicator-reset-also-positions-the-preceding-delete-call)
now positions the dialogue deallocation and two subsequent globals:
50/87 fields in a 5,412/5,438 B body. The first ring release and much of
the dialogue teardown still differ. The executor remains the primary
frontier.

```bash
scripts/repo-python scripts/build-match-unit.py --unit gui-dialog-execute-script
scripts/repo-python scripts/compare-linked-function.py --unit gui-dialog-execute-script
```

## Parked frontier: ECL Run

After `anm-vm-update-frame`, the largest reviewed, source-present authored
owner still open is `ecl-run-main`: `th128::EclRunContext::Run` at
`0x0046E100`, 7,453 B, in `src/EclVmRun.cpp`. Keep the maintained
`probes/ecl-run-caller-context.cpp` link family; do not transfer the old
probe patch. Start by checking its current receipt and full comparison:

```bash
scripts/repo-python scripts/compare-linked-function.py --unit ecl-run-main
```

The maintained **7,141 B** contribution fails the extent check; Run
inherits alignment (`0x12C` frame) instead of aligning itself. The only
maintained source delta from the recent pass is [opcode 92 operand reuse](KNOWLEDGE_BASE.md#reusing-opcode-92s-decoded-pair-fixes-six-stack-layouts)
(`54e0d72`); all 31 scoped exact consumers passed. The broader
[real-caller experiments](KNOWLEDGE_BASE.md#the-six-scheduler-call-sites-do-not-move-alignment-into-run)
do not explain the target frame. Do not add a caller to fix it.

For local byte work, use `build/wip/ecl-run-g276/positioned-rotate-root`.
It keeps the scheduler entry family and roots the existing in-place rotation
probe; no extra caller of Run is needed. [The late C2 trace](KNOWLEDGE_BASE.md#rooting-the-in-place-rotation-reproduces-ecl-runs-local-frame)
shows `sin(float)` propagating the local-alignment flag into Run after the
early edge decision. This is a diagnostic link, not the canonical recipe.
The [paired real-Enemy-Frame proof](KNOWLEDGE_BASE.md#the-original-float-math-wrappers-reproduce-the-ecl-alignment-mechanism)
also gets the scheduler's unaligned frame, and the three `/Gz` header
wrappers reproduce their original 31 B bodies. These controls don't change
the remaining Run differences or justify changing the canonical profile.
[Separating the ECL helper TUs](KNOWLEDGE_BASE.md#splitting-ecl-helpers-across-ltcg-objects-leaves-run-unchanged)
or binding the real x87 CRT providers does not substitute for retention.
[The reachability trace](KNOWLEDGE_BASE.md#early-math-reachability-and-final-wrapper-emission-are-separate)
shows that the math edge can affect Run even when final wrapper bodies
are discarded; do not infer early graph membership from entry xrefs alone.
[Explicit `/Ob1` inlining](KNOWLEDGE_BASE.md#explicit-inline-boundaries-reproduce-the-same-ecl-run-under-ob1)
also reproduces the same positioned body and remaining differences.
[A shared stack declaration](KNOWLEDGE_BASE.md#one-th128-stack-type-can-supply-all-eight-exact-stack-leaves)
replays all eight stack leaves, but is also neutral for Run. When testing
split typed readers, keep a [real generic float Pop](KNOWLEDGE_BASE.md#one-generic-float-pop-preserves-the-full-standalone-conversion-body)
so LTCG does not specialize away the standalone conversion. Adding the
[manager Calc path into Enemy Frame](KNOWLEDGE_BASE.md#both-real-enemy-frame-call-paths-leave-ecl-run-alignment-unchanged)
or moving the 94 B rotation provider into a separate object still does not
replace math retention. [Joining the actual Scene/ANM sine paths](KNOWLEDGE_BASE.md#real-scene-and-anm-sine-edges-still-leave-the-wrapper-incoming-aligned)
adds only already-aligned edges, even with the full exact ANM body. The
direct `sinf`/`sqrtf`/`cosf` spelling with retention adds one SIB mismatch.

The best private link `float-pop-owner-reader.word-copy` positions all
180 fields and both tables at 7,453 B. The strict comparison leaves
**36 base/index SIB bytes and no branch differences**. The
[tagged reader proof](KNOWLEDGE_BASE.md#a-shared-tagged-reader-recovers-the-last-ecl-branch-leaving-36-sib-bytes)
recovers the last 63 → 61 edge. Run agrees fully with this diagnostic
in the real Frame link with sine retention; both unretained callers
still leave the shorter, incoming-aligned Run. Keep the existing
canonical recipe. The earlier
[split transfer proof](KNOWLEDGE_BASE.md#splitting-the-integer-operand-transfer-leaves-one-wrong-run-exit)
separates the four other integer comparisons from opcode 63. In the older all-integer
reference control the extra guard/tag block is in **66**, not 64. Its
[tag-store trace](KNOWLEDGE_BASE.md#opcode-66-retains-the-extra-comparison-push-head)
explains why restoring 66 by itself can move 61's push to 67. Keep the
42/54/61 push entries distinct. [Both 73 true branches follow late tail
selection](KNOWLEDGE_BASE.md#ecl-opcode-73-follows-the-surviving-comparison-tail):
work on the 66/68/70 publisher group before changing 73's operands or test.
[Native-width stack addresses](KNOWLEDGE_BASE.md#native-width-stack-addresses-can-retarget-opcode-73-without-setcc)
recover the 73 → 72 true edges without `SETcc`. The
[comparison path trace](KNOWLEDGE_BASE.md#comparison-decision-edges-and-physical-push-heads-can-recover-separately)
also recovers 66/68/70 → 60's zero in that family, but both groups still
publish in the wrong Push heads and the owner is shifted. The newer
[checked cursor-write control](KNOWLEDGE_BASE.md#a-checked-cursor-write-separates-the-numeric-and-logical-ecl-publishers)
recovers both actual publishers and opcode 73's complete 149 B span at
its target offset. It is 7,473 B: opcode 76 retains a 26 B guard/tag head.
It is useful as the non-merging comparison for the earlier 55-byte control.
[The opcode-50 trace](KNOWLEDGE_BASE.md#ecl-address-order-can-change-when-an-automatic-symbol-hash-wraps)
shows why a later expression can change an earlier SIB without changing
register allocation. The [whole-owner key census](KNOWLEDGE_BASE.md#one-receiver-key-cannot-recover-ecl-stack-address-order)
rules out a single receiver threshold with the observed cursor keys held
fixed. Changing both Pop addresses moves many SIBs but disrupts publisher
layout. [The byte-buffer accessor trace](KNOWLEDGE_BASE.md#a-byte-buffer-accessor-changes-push-joins-without-changing-the-emitted-sib-census)
changes which Push tails match before emission even when all 151 emitted
SIB orders stay the same. [Computing one Pop address from its cursor update](KNOWLEDGE_BASE.md#consuming-one-pop-cell-into-its-address-is-not-additive-with-consuming-both)
improves paired SIB order but still moves the Push heads.
[The 7,469 B shifted control](KNOWLEDGE_BASE.md#the-word-side-pop-control-can-keep-the-exact-integer-getter-and-float-math-spans)
restores the value getter and the three unary math paths into opcode 44.
[The 61 GOPT trace](KNOWLEDGE_BASE.md#gopt-can-sink-opcode-61s-predicate-through-the-capacity-test)
separates its correct extent from the sunk predicate and shows why fixing
its store order can move the extra publish head into 63 instead. The
[integer lvalue dependency](KNOWLEDGE_BASE.md#the-integer-lvalue-sum-is-regrouped-in-gopt-before-optfuncexpr)
regroups its local address in GOPT; generic-index specialization is neutral
for Run and is not evidence to rename the maintained source signature.
[Separating Push's buffer and cursor](KNOWLEDGE_BASE.md#splitting-pushs-buffer-and-cursor-changes-unchanged-ecl-reads)
fixes all 18 comparable writes in a shifted diagnostic and preserves the
standalone Push. Combining the Push and Pop changes loses address parity;
use the shifted diagnostic separately. With the scratch source chain in
place, reproduce the best private comparison with:

```bash
scripts/repo-python .analysis/ecl-run-g276/ecl-float-pop-cursor-owner.py numeric.buffer.expected typed-predicates.buffer reader.word-copy
scripts/repo-python .analysis/ecl-run-g276/equality-residuals.py float-pop-owner-reader.word-copy
```

The [local resume note](../.analysis/ecl-run-g276/resume.md) has the control
matrix. To relink and inventory the original 143-byte diagnostic:

```bash
test -f build/wip/ecl-run-g276/eq-transfer-copy-after-check-direct/source.ltcg.obj || \
  scripts/repo-python .analysis/ecl-run-g276/equality-word-transfer.py eq-transfer-copy-after-check-direct
scripts/repo-python .analysis/ecl-run-g276/scheduler-root.py --rotate-root-only
scripts/repo-python .analysis/ecl-run-g276/equality-residuals.py positioned-rotate-root
```

## ANM Update: exact

`AnmVm::Update` at `0x00459D90` is exact in its pinned VC10 RTM `/GL`
context: **13,604 B**, **460 fields**, **116 + 4** table entries, zero
differences. Opcode 107 copies the packed mode byte in each duration arm;
93 captures the origin before publishing mode. The `vm` references keep
the original X/Z world-offset loads and global addends. Preserve the
specialized direct calls and the positioned wait and strip paths.
[Strict comparison](../.analysis/anm-update-roi/opcode-exact-strict.log) ·
[Matching shapes and retained alternatives](KNOWLEDGE_BASE.md#the-complete-anm-update-matches-with-byte-mode-decoding-in-the-duration-arms).

## Accepted status versus local receipts

`enemy-extension-dispatch` was accepted at `7c4bb7c`: **18,784 B / 838
fields**, complete switch tables and zero differences. The script-first
`AnmResource::CreateVmByScript` remains exact (**364 B / 18 fields**).
The migration replay passed 508 affected exact units in 154 contexts.
The independent `MotherPauseWave` interruption was separately restored;
it is not part of that migration's closure. Do not reopen these owners
on the basis of superseded private candidates.

The latest ANM delta passed **192 affected exact comparisons across 75
contexts** with a cold primary build and receipt-bound private relinks.
[Scoped replay](../.analysis/anm-update-roi/opcode-exact-replay-audit.log) ·
[Frontier peers](../.analysis/anm-update-roi/opcode-exact-peers.log).
Only the primary canonical receipt was refreshed; 74 cached contexts
still record older `AnmVmScript.cpp` inputs. Read-only checks
of Dispatch, Card Start and the ANM factory reject stale receipts. This
is a cache condition, not a withdrawal from `config/matches.csv`. If a
fresh strict result is needed, rebuild only the selected context:

```bash
scripts/repo-python scripts/build-match-unit.py --unit UNIT
scripts/repo-python scripts/compare-linked-function.py --unit UNIT
```

For source changes, select affected exact consumers explicitly with
`replay-exact-units.py --unit …`; `--source` selects primary owners only.
Use [the architecture map](ARCHITECTURE.md) for other owners. The ANM-shared
`InterpolateVector` is still a frontier: use `anm-vm-transition-vector3-linked`,
not the older normal-COFF trial.

## Storage and recovery

**Never use `git clean -fdx`.** Preserve `resources/th128.exe`, `.tools/`,
`ghidra-project/`, source drafts, and useful `.analysis/` notes and scripts.
Canonical `build/match-linked/` and `build/match/` products are caches, not
the ledger. Rebuild a missing canonical product from its recipe, not from
another game's prefix or a private variant. `build/wip/` retains the active
ECL controls and the ANM final proof inputs; superseded experiment binaries,
old replay images and duplicate debugger relinks were removed. `.analysis/`
retains the source variants, scripts and compact logs. Old links to raw dumps
are provenance, not prerequisites. Git does not carry the ignored private
evidence or drafts; use the same workspace if handing them to another agent.
