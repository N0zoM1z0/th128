# TH128 reconstruction handoff

Start with [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md) and
[Oracles](ORACLES.md). Only the original Japanese 1.00a `resources/th128.exe`
and pinned VC10 RTM are evidence for this reconstruction. Exact credit comes
from [`config/matches.csv`](../config/matches.csv); [PROGRESS.md](PROGRESS.md)
is generated from the ledgers. The inventory denominator is provisional and
there is no linked, runtime-validated native product yet.

## Resume safely

```bash
git status --short --branch
git log -6 --oneline
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Run the three verification commands once before new target-dependent work.
Use the attested local `scripts/ghidra.py` for target queries. Keep heavy
jobs serial; the Wine/Ghidra launchers take the repository lock and restrict
CPU affinity. See [shared tools](SHARED_TOOLS.md) for the local setup.

The current dispatcher provider context and dialogue record checkpoints
leave the pre-existing modified `probes/ecl-vm-run-context.cpp` and untracked
`src/` and `probes/` drafts untouched. Review those separately; do not
bulk-stage them. A local commit does not establish a push.

## Working baselines and next checks

Measurements below are from the cited checkpoints, not freshly rebuilt in
this handoff. Sizes are candidate/target unless stated otherwise.

- **`enemy-extension-dispatch` — `EnemyExtensionData::Dispatch`:**
  **18,784/18,784 B**, 838 fields, frame `0x470`, **70/155** positioned
  table destinations. The 25 rank, difficulty and setter-receiver fields
  now use the replay family's `g_RibGameState`; no ordinary bytes moved.
  [Rank-state parity](../.analysis/enemy-extension-opcodes/card-cohort-next/rank-state-final.txt).
  The real `AngleMath.cpp` pi constants now supply five steering fields
  without moving code or tables. `0x138/139` still has 13 angle-slot
  offset differences and is missing the reload before `SetVel1Global`.
  [Steering proof](../.analysis/enemy-extension-opcodes/steer-frame-next/steering-case-proof.txt).
  Both vector-transition calls use the real 52 B `ResetTransitionTimer`
  with the owner in EAX. `0x12D/12F` is 307 B and
  places the reset at `+0x12F2`; `0x145/146` is 368/375 B and its call is
  seven bytes early. `0x25B`, `0x263`, `0x266` and `0x25A`'s verified
  180 B tail are unchanged. Strict comparison still rejects whole-owner
  fields. Next recover the Hermite relative setup or the `0x25A` depth
  read after the copy. A late relative label compiles identically;
  inverting the test changes 13 bytes but not its block or reset.
  [Branch controls](../.analysis/enemy-extension-opcodes/card-cohort-next/relative-selection-parity.txt).
  The 444 B fixed-X trial regresses `0x25B` and 38 table slots; do not
  promote it. The `0x141/143` receiver reloads remain.
  [Cold owner parity](../.analysis/enemy-extension-opcodes/card-cohort-next/dispatcher-reset-parity.log),
  [reset calls](../.analysis/enemy-extension-opcodes/card-cohort-next/reset-body-proof.txt),
  [laser cases](../.analysis/enemy-extension-opcodes/card-cohort-next/reset-laser-sibling-parity.txt),
  [scoped replay](../.analysis/enemy-extension-opcodes/card-cohort-next/reset-scope.log).
- **`card-start` — `CardInfActions::Start`:** **1,492/1,496 B**, 63 fields.
  Six named `AnmId` results restore all target stack reads. The three other
  factory results are discarded as before. Initial bonus is written before
  current bonus; the second switch's physical arm order is restored. Two
  late spans (**194 B** and **157 B**) agree after replaying 12 fields.
  Three history icons now call the real **396 B** `Zc8AnmSetSprite` without
  changing ordinary bytes or tables. Next recover the early register
  restores, second-table destinations, and position-VM manager load.
  `card-finish` is **374/398 B**; `score-add` stays exact.
  [Sprite binding proof](../.analysis/enemy-extension-opcodes/card-provider-next/position-next/binder-cold.log).
  [Stage proof](../.analysis/enemy-extension-opcodes/card-provider-next/stage-tail-proof.txt).
- **`bullet-ex-process-commands`:** **3,804/3,680 B**, 84/85 fields.
  Opcode `0x400000` uses the real ECL scalar reset with EAX as the owner;
  **66 B** match through the call. The shared 52 B reset matches
  `0x0040CEA0`, including `g_TimeScale`. Next separate the two turn-mode
  `NormalizeAngle` calls inside `0x10` and recover the common cursor exit.
  [Reset proof](../.analysis/bullet-ex-dispatch/scalar-reset-next/cold-proof.txt).
- **`enemy-laser-spawn-packet` — `GlwLaserMgr::Spawn`:** exact, 244 B,
  four-slot table, 14 fields. Preserve the real constructors and
  normal-COFF `AnmVm::AnmVm` boundary. The [last dispatcher replay](../.analysis/enemy-extension-opcodes/infinite-moving-x-next/final-gate.txt)
  kept five exact owners across seven directly affected contexts; the
  other 20 units remained frontiers.
- **Laser init:** `laser-infinite-initialize` **493/540 B** retains two
  secondary flag writes and two distance reads; next recover the aligned
  frame and flag reload. `laser-line-initialize` **766/823 B** is unchanged
  by that edit. `laser-curve-initialize` **1,566/1,570 B** positions the
  second polar call at `+0x238`; compare the shifted clone and sampler calls
  without weakening the first-sample guard.
  [Launch comparison](../.analysis/enemy-extension-opcodes/infinite-moving-x-next/launch-tail-parity.txt),
  [curve notes](../.analysis/enemy-extension-opcodes/curve-tail-cold/NEXT.md).
- **`gui-calc` — `GdGuiCalc`:** **5,052/5,438 B**, 89 fields. `fabsf`
  restores the third binary32 spill in the opacity tail. The ordered
  `>=` restores `TEST AH,1 / JNZ`; the tail is 194/207 B. The 4,726 B
  prefix changes only in three jumps to the moved outer timer; the
  executor is unchanged. Next recover the seven ring result slots and
  aligned frame.
  [Cold check](../.analysis/gui-calc-owner/indicator-byte/cold-check.txt).
- **`gui-dialog-execute-script`:** **6,180/6,204 B**, **320/322** fields,
  all 169 call identities by count, and four tables. Named `AnmId` locals
  restore all nine used `CreateVm` stack result reads. The `0x19` suffix
  matches 126 B; `0x0E` mode 2 has a 48 B case-relative transfer proof.
  Recover the three case-local `g_AnmManager` loads and direct latch edge
  next. The expression case is still 343/323 B. A private generic
  `CreateVm` caller restores flags and initial-state stack arguments but
  the resulting **6,204 B** owner still fails the field gate; do not promote
  the diagnostic graph. [Factory ABI control](../.analysis/gui-script-executor/record-lifetime/factory-context-proof.txt).
  [Cold result slots](../.analysis/gui-script-executor/record-lifetime/expression-factory-cold.txt),
  [case and owner parity](../.analysis/gui-script-executor/record-lifetime/expression-opcodes-cold.txt),
  [mode 2 transfer](../.analysis/gui-script-executor/record-lifetime/expression-b-prefix.txt),
  [scoped consumers](../.analysis/gui-script-executor/record-lifetime/expression-consumer-parity.txt).
- **ANM and options:** `anm-vm-update-frame` **13,756/13,604 B**,
  **460/460** linked fields by count and aligned `0xBC/0xEC` frame. The explicit
  script cursor recovers three independent **85/87 B** allocation arms
  (84/101/114), two cookie checks, and the frame read at `+0x90`.
  [Cursor proof](../.analysis/anm-interpreter-dispatch/child-resolver-next/cold-proof.txt).
  Opcode 89 now reads an immediate, not a resolved variable. Opcodes
  104/105 still need to keep both float resolvers while sharing one
  integer writeback. [Scroll controls](../.analysis/anm-interpreter-dispatch/child-resolver-next/scroll-controls.txt).
  Comparison opcodes 28–39 retain **765 B**, 25 arm-relative fields and
  shared exits; ESI/EBX roles are still swapped. The missing stack cursor
  snapshot is relevant to the child opcodes and arithmetic destination calls.
  [Comparison proof](../.analysis/anm-interpreter-dispatch/branch-compare-next/cold-proof.txt).
  Opcode 40 has both RNG calls with one zero path and one common writeback.
  Opcodes 3/102 now each have their own default archive load and binder
  call. All **123 B** of 3 pair with the target after register mapping,
  including its four arm-relative fields. Case 102 is **239/238 B** with
  both RNG draws, but a spilled divisor and shifted fields. The remaining
  call-count differences are 90's missing child factory and 104's extra
  integer resolver. The five case-relative calls of `0x62` are preserved.
  [Archive and binder proof](../.analysis/anm-interpreter-dispatch/record-tail-next/cold-and-scope.log).
  Opcode 57 now snapshots three source color bytes before resolving its
  operands (first 59 B pair after register/slot mapping; later view
  changes grow the arm to **178/168 B**).
  [Color proof](../.analysis/anm-interpreter-dispatch/record-tail-next/color-cold-and-scope.log).
  Opcodes 59/60/107 use packed transition operands. Scale setters read
  the live VM pairs; 60 restores its dirty bit. Case 107 pairs all 124 B
  after mapping operands, and the live setters have nine residual bytes
  each in this context. [Transition proof](../.analysis/anm-interpreter-dispatch/record-tail-next/scale-cold-and-scope.log).
  View opcodes 56/100 now use their packed records. Their resolver slices
  pair over 68/44 B respectively; the raw destination copy and scratch
  lifetimes remain open. [View proof](../.analysis/anm-interpreter-dispatch/view-staging-next/cold-and-scope.log).
  `SpawnChildVm`/`CreateVm` now have
  exhaustive 14/18-field recipes; compare the head-registration result ABI
  rather than reworking the verified factory prefixes.
  [Cold parity](../.analysis/anm-interpreter-dispatch/spawn-register-next/cold-archive-parity.txt),
  [factory prefixes](../.analysis/anm-interpreter-dispatch/spawn-register-next/factory-prefix-replay.txt).
  The shared scalar step at `0x0040CCF0` now rounds the ratio and Hermite
  weights and has a four-field linked recipe, **326/332 B**. The private
  timer-member trial matches the 108 B timer prefix. Hoisting the widened
  ratio gives 332 B with three positioned fields but still differs in
  Hermite and mode-7 scheduling. ECL and bullet scale are not yet unified.
  [Scalar proof](../.analysis/anm-interpreter-dispatch/scalar-recovery-next/scalar-proof.txt),
  [positioned slices](../.analysis/anm-interpreter-dispatch/scalar-recovery-next/promote-progress-proof.txt),
  [consumer parity](../.analysis/anm-interpreter-dispatch/scalar-recovery-next/consumer-parity.txt).
  The `anm-vm-view-corners-dispatch` callee
  now has an eight-field linked recipe (**96/104 B**); mode 1 still needs
  the register inputs and paired trig. `anm-resource-create-vm` and
  `player-options-rebuild` remain frontiers. Follow the factory's hidden
  result through binding and registration. The normal wrapper is 15/20 B;
  the private LTCG wrapper tail-jumps in 5 B.
  [View call evidence](../.analysis/anm-interpreter-dispatch/update-caller-shape/),
  [Interpreter](../.analysis/anm-interpreter-dispatch/NEXT.md),
  [Effect 10](../.analysis/anm-interpreter-dispatch/effect10/NEXT.md),
  [factory control](KNOWLEDGE_BASE.md#the-menu-ui-tail-path-keeps-all-four-createvm-stack-words-live),
  [option/indicator control](KNOWLEDGE_BASE.md#anm-interpolation-restores-the-indicator-call-abi-with-the-real-option-rebuild).
- **`ecl-run-main` — `EclRunContext::Run`:** **7,141/7,453 B**, 180
  fields, strict extent reject. The wide clock comparison keeps the target's
  entry and latch tests and restores opcode 72's separate status and push
  paths. `atan2f` restores opcode 87's rounded result; its 14 stack
  operands account for the remaining **111/125 B** span difference.
  Reusing `EclRunLocalPtr` restores EAX at both `GetIntArg0Ptr` calls and
  verifies 20 B and 31 B around them; the 48 B callee still differs in two
  ADD operands. `CallSub` remains **698/677 B**: don't replace it with the
  shorter joined-push or rotating-mask controls. Next recover the aligned
  `0x130` frame and opcode 72's false edge without moving case 54's push.
  [Lvalue call proof](../.analysis/ecl-run-continuation/call-sub-frame-next/cold-and-scope.log).
  [Cold diagnostics](../.analysis/ecl-run-continuation/run-clock-next/cold-early.txt),
  [earlier ECL controls](../.analysis/ecl-run-continuation/NEXT.md).

- **Shared `ZunTimer`:** `Increment` is exact (**88 B**, four fields)
  after widening `0.99f`. `Add` also replays all **97 B** and four fields,
  but remains frontier because its inherited volatile accesses force the
  rounding store and reload. All 215 existing exact consumers passed.
  Dispatch, ANM Update, ECL Run, dialogue and GUI Calc retain complete
  normalized parity. [Scoped comparisons](../.analysis/zun-timer-threshold-next/consumer-proof.txt).

For older steering, spawn, item and bullet leads, search
[KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) by owner, opcode or address, then use
[RE_CHECKPOINT_NOTES.md](RE_CHECKPOINT_NOTES.md) for historical snapshots.
Those notes and private `NEXT.md` files may describe superseded trials;
use the recipe, receipt and ledger to check present status.

## Compare before rebuilding

```bash
scripts/repo-python scripts/compare-linked-function.py --unit enemy-laser-spawn-packet
scripts/repo-python scripts/compare-linked-function.py --unit enemy-extension-dispatch
```

The former is expected to pass with current inputs; the latter normally
rejects the field layout. If a receipt is missing or stale, use
`build-match-unit.py --unit NAME` for the affected context, then compare.
A changed shared source or header also requires checks of known consumers.
`replay-exact-units.py --source` selects primary exact owners only, not
support/header consumers. Always name units for a scoped build; omitting
selectors may rebuild the whole recipe set. Documentation-only edits need
only diff review.

## Storage and recovery

This cleanup removed **525** generated `.exe`, `.pdb` and primary `.obj`
files from **175** retired dispatcher trial builds, and moved **843**
generated disassembly and field dumps into a verified compressed archive.
Net reclaimed space was about **299 MiB**. The local
[inventory](../.analysis/handoff-2026-12-06-transfer/cleanup-applied.tsv)
records each affected path. Source snapshots, case summaries, logs, MAPs,
current controls, canonical `build/match*` outputs, the original executable,
compiler/prefix and Ghidra project were retained. Earlier cleanup records
remain under `.analysis/handoff-2026-12-0*/`.

List archive members from the repo root, then extract only a needed path:

```bash
a=.analysis/archive/dispatcher-retired-diagnostics-2026-12-06.tar.gz
tar -tzf "$a" | grep -F '/TRIAL/'
tar -xkzf "$a" -- .analysis/enemy-extension-opcodes/TRIAL/cases.asm
```

The archive contains diagnostic text, not the discarded trial binaries.
Rebuild binaries only if a selected investigation needs them; a recreated
experiment may differ if its inputs changed. Never run `git clean -fdx`.

Git does not carry `.analysis/`, generated builds, dirty files or untracked
drafts. For a handoff to another machine, transfer only the selected notes,
evidence and draft patches through an approved private route. Provision the
pinned tools and original executable separately; never commit them. The
private replay-save draft is under
[`.analysis/owner-44e9a0/replay-select/handoff/`](../.analysis/owner-44e9a0/replay-select/handoff/),
not in the maintained `src/TitleFrame.cpp`.
