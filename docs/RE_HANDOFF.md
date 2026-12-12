# TH128 reconstruction handoff

The line-laser box-cancel owner now has maintained source and a complete
comparison contract. Its polar helper `ZunVec3::SetPolarXY` is exact (32 B);
the box-cancel and frame owners remain frontiers. [Progress](PROGRESS.md) is
generated from the canonical ledgers. Neither the complete inventory nor a
native linked/runtime-tested product is proven.

## Resume a private checkout

Use only the original Japanese TH12.8 v1.00a at `resources/th128.exe`.
Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md), and
[Oracles](ORACLES.md) before editing. Run the identity checks once before
new target-dependent work:

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Preserve the pre-existing changes to `probes/ecl-vm-run-context.cpp` and
the untracked `src/` and `probes/` drafts. The former local SVG is backed up
at `.analysis/laser-line-cancel-g53/progress-before-refresh.svg`; the README
shows the ledger-generated `resources/progress.svg`. The maintained ECL
runner probe is `probes/ecl-run-caller-context.cpp`.
Stage explicit paths. Keep Wine and Ghidra work serial and use this game's
isolated [shared tools](SHARED_TOOLS.md).

## Recommended next work

### Enemy opcode dispatcher

`enemy-extension-dispatch` (`src/EnemyExtension.cpp`, `0x00417FF0`)
stays **18,784/18,784 B**, **407/838** positioned fields and **72/155**
main destinations with the current ANM and ECL providers. For line
creation `0x25A`, preserve the **244 B** suffix from `+0xC9`, including
its raw exit. The command-copy/depth and fixed-origin blocks remain open.
Coordinate-view changes in `0x116` recover X in `0x13C/13D` but
perturb other cases in the dispatcher; do not select by that one case.
[Current parity and controls](KNOWLEDGE_BASE.md#the-line-packets-moving-tail-matches-in-dispatch).

The `0x1A6` activation callee `card-start` (`src/CardInfActions.cpp`) is
**1,492/1,496 B**, with all **63** field identities and **11** positioned.
Keep the recovered 55 B timer/name-copy window. The ESI save/restore and
second switch table still differ.
[Activation evidence](KNOWLEDGE_BASE.md#card-activation-matches-the-timer-and-first-name-copy-window).

### ANM update frontier

`anm-vm-update-frame` (`src/AnmVmScript.cpp`, `0x00459D90`) is
**13,604/13,604 B**, **236/460** positioned fields, **64/116 + 4/4** positioned
table destinations. The current comparison rejects the exhaustive **field
layout**, not extent. Start with:

```bash
scripts/repo-python scripts/compare-linked-function.py --unit anm-vm-update-frame
# Cold-build only this context if the receipt is stale or missing.
```

- Preserve fetch `+0x8A`, marker scan `+0x140`, and shared advance `+0x27AF`.
  Keep the first 17 positioned case entries and the two byte-checked
  windows at `+0x236..+0x518` and `+0x1A9B..+0x284B` (738 B and 3,504 B,
  with raw branches). Preserve the separately checked opcode 97 (144 B,
  after rebasing) and opcode 102 (238 B, two differences) slices.
  [Positioned window evidence](KNOWLEDGE_BASE.md#anm-update-has-two-long-positioned-windows-to-preserve).
- The rewind/hold chain occupies `+0x538`, the target's completion slot.
  Completion already agrees over 53 B when rebased. C2 loop membership,
  not label order, moves both groups. The outside-switch trial put rewind
  at `+0xE21` (target `+0xE66`) and displaced hold and completion to the
  end. A bottom-tested loop was byte-neutral. Sharing opcode 75's advance
  with the first 1, 2 or 6 eligible cases also displaced the nearby blocks
  without improving placement. Explicit post-loop outcomes also kept
  rewind at `+0x538` and lost positioned fields. Do not repeat these
  [controls](../.analysis/anm-g58/outcomes.log) without a new hypothesis.
- `transition-step-int` now matches **335 B and all six fields** in
  `Update`'s own cold link. This migrates the existing standalone exact
  record without counting it twice. Update and the exact easing helper
  did not change. The 607 B Vec2 scale step still has a frame/schedule
  mismatch; [scope and proof](KNOWLEDGE_BASE.md#anm-integer-interpolation-matches-inside-the-update-context).
- `anm-vm-transition-angle` now uses the same linked context. The cold
  candidate covers **597 B** and all **19** field identities, but only two
  positions match. Preserve the binary32 ratio and Hermite weights. The
  timer spill, x87 factor setup, and post-call accumulation still differ.
  Update and both tables stayed unchanged; all 171 affected exact units
  passed. [Angular-step evidence](KNOWLEDGE_BASE.md#the-anm-angular-step-is-owned-by-the-update-link).
- Rewind needs ESI/EDX after `ZunTimer::Add`. The late strip cursor needs
  ESI for mode and EBX for the count-to-vertex handoff. Opcode 63's first
  109 B agree after checking the two hold exits; its 20-byte timer argument
  copy and final cursor store still have the wrong schedules.

[Findings](KNOWLEDGE_BASE.md#anm-updates-vm-register-is-decided-by-c2-coloring-not-by-the-extent-2026-12-09) ·
[C2 compaction trace](../.analysis/anm-g26/g26-loop-members.log) ·
[C2 work kit](../.analysis/anm-update-ra/README.md) ·
[Cold parity](../.analysis/anm-g38/full-cold-parity.log).

### Current laser frontier: `Ow20LaserThreeVm::CancelInBox`

`0x0042C180` (`src/LaserLineFrame.cpp`) is **1,784/1,773 B**, with **34/34**
field identities in order and **9/34** positioned. The strict Oracle rejects
its extent. The same cold link includes the real frame caller (slot 8),
constructor and ECX polar provider. Resume with:

```bash
scripts/repo-python scripts/compare-linked-function.py --unit laser-line-cancel-box
```

Keep the shared low/middle effect check, the 0x4D4 frame and the whole
0x354-byte clone. The packet accessor, positive length test, and a nested
first-run guard recover the exit order. Assigning world stride Z after the
polar call recovers the shared doubled-Z temporary. Scalar rectangle inputs
and one reusable position scratch put `+0x4B4..+0x53D` at its **target
position**, with three ordinary stack-displacement bytes differing after
replaying the cookie call. Keep that alignment while recovering the X
rotation scheduled too late, the early receiver/argument saves, and the
late manager spill. Moving counter declarations alone did not improve them.
All 16 exact consumers of the header passed; the two line owners are
frontiers.
[Findings](KNOWLEDGE_BASE.md#line-laser-box-cancel-keeps-the-first-surviving-run) ·
[Cold owner report](../.analysis/laser-line-cancel-g54/scalar-report.log).

### Continue the startup checkpoint

- `app-device-initialize` is **exact (1,284 B, all 119 fields)**. The retry
  loop selects a backend or terminal failure; the ordered post-loop
  publication yields the fatal→REF→software→hardware layout. Both the
  device and the 99 B viewport agree in the WinMain context too.
- `app-win-main`: **2,380/2,444 B**, **219/223** identities, **23 positioned**.
  The configuration gate keeps common teardown after the frame loop; explicit
  null branches keep one publication each for Chain and ANM. The real
  `ThreadInf::Stop` recovers the ESI call boundary. Keep the 101 B opening
  and the 69 B clock/registration span now at `+0x292` (target
  `+0x29C`). The private receiver control restores ECX/EAX for the two
  `MpwSupervisor` calls; the maintained link still specializes them away.
  The 134 B suffix now agrees after rebasing: restore the three saved
  power/screen-saver active flags and guard startup-allocation deletion.
  Recover the critical-section EBX/ESI assignment and window-flag loads.
  `app-image-checksum` is **249/256 B**, still passing the filename in EAX
  rather than on the stack.

- `app-input-presence` is **exact (79 B, seven fields)** in the dedicated
  input recipe, not in the singleton-specialized WinMain context. Its
  `app-input-directinput` provider is **439/441 B**, with all 28 identities;
  only the joystick null test and reload at `+0x13F` differ.

- `app-sound-startup-thread` is **exact (57 B, seven fields)**. The real
  startup initializer is **733/737 B**, with all 28 identities. Its WAV
  loader is **746/746 B** and replays all 39 fields, leaving 17 ordinary
  bytes in the EBX/EDI roles and RIFF search-size reuse.

[Sound evidence](KNOWLEDGE_BASE.md#sound-startup-reuses-the-real-sample-loader) ·
[Input evidence](KNOWLEDGE_BASE.md#directinput-startup-preserves-the-owner-and-presence-flags) ·
[Device evidence](KNOWLEDGE_BASE.md#device-startup-retains-the-display-mode-and-viewport-receiver) ·
[WinMain evidence](KNOWLEDGE_BASE.md#winmain-keeps-the-aligned-frame-and-two-clock-samples).

### ECL interpreter and transition helper

The current real-caller link has `Run` at **7,125/7,453 B** (180 fields)
and `CallSub` at **680/677 B** (five fields, three one byte late).
The ECL scalar interpolation provider (`src/EclRunMath.cpp`) keeps the
332 B extent and recovered prefix/return while reducing Hermite differences
with one rounded progress value. Its `3.0` field remains five bytes early.
`CallSub` now has the target's `EBP-4` write cursor and `EBP-8` decoded
operand. Its 71 B float arm matches one byte late after replaying the two
calls. A separate time publication also recovers the complete 208 B suffix
(three bytes late). Preserve both windows and the exact async allocator while
recovering the integer addressing and frame writes that precede the suffix.
For `Run`, 89 B of the deficit across nine late arms come from local
addressing, not different computation. Work on the aligned frame before
rewriting those arms. The independent `61` push displaces `72` and does
not restore alignment; do not retain it in isolation.
[CallSub proof](KNOWLEDGE_BASE.md#callsub-separates-the-popped-payload-from-the-decoded-argument) ·
[Scalar](KNOWLEDGE_BASE.md#scalar-hermite-uses-one-rounded-progress-value-in-the-ecl-link).

### Dialogue executor

`gui-dialog-execute-script` (`src/GuiDialogExecute.cpp`) now uses
`GuiDialogRegistered`: **6,172/6,204 B**, with 19 positioned external
fields and 2 of 44 table destinations. Keep the five `0x15` rank prefixes,
126 B `0x19` height suffix, 57 B `0x06` arm and 41 B slow-clock tail.
Three more `0x15` windows agree after rebasing (72 B bonus, 40 B completion,
29 B stage advance); the counter update and shared replay block still differ.
The manager delta is three missing case-local reads (`0x0F`/`0x10`/`0x19`)
and one extra loop-back reload. A pre-test loop with the out-of-line timer
comparison restores the prologue and all three arms, but adds two calls
absent from the target. Do not adopt it; recover that receiver lifetime
with direct comparisons.
[Registered caller proof](KNOWLEDGE_BASE.md#the-registered-gui-caller-recovers-dialogues-slow-clock-and-state-arguments) ·
[Route and manager evidence](KNOWLEDGE_BASE.md#dialogue-route-matches-isolate-replay-placement-and-the-clear-counter-update) ·
[Loop control](KNOWLEDGE_BASE.md#a-loop-boundary-call-isolates-dialogues-anm-receiver-lifetime).
`anm-resource-create-vm` uses `AnmFactoryGui`: **363/364 B**, with a
byte-checked 234 B prefix and both binding callees intact. Registration
ABIs and result publication still differ. In the registered dialogue
link the factory is **208 B**, with state in EAX but flags pruned.
In a private five-caller link, using `&managerNode` directly for world-head
insertion restores EBX/stack-result/`RET 4` and the complete screen-effect,
spatial-effect and player-indicator factories. Next: replay the affected
`AnmVmScript.cpp` exact scope and cold-build both caller primaries before
keeping that one-line change or promoting the callers.
[Factory context proof](KNOWLEDGE_BASE.md#the-gui-factory-graph-restores-both-vm-binding-calls) ·
[Recovered world-head ABI](KNOWLEDGE_BASE.md#the-embedded-node-receiver-restores-the-world-head-call-abi).
Its parent `gui-calc` (`src/GuiCalc.cpp`, `GuiCalcRegistered`) is now
**5,438/5,438 B**, with **63/87** positioned fields and the aligned
`0x54` frame. Preserve the positioned 557 B countdown/absent-boss window
and 220 B fill/inner window. Marker visibility through its loop-back
(`+0x7A3`, 301 B) is positioned except the branch to the slightly early
ID load and two Z-add stack operands. From `+0x8D0` through the return only
four bytes differ, in the embedded dialogue slow-timer add. The seven
factory result slots and stores agree. Existing ABI-probe controls
recover the entire 331 B fade/result prefix and the 377 B clamp/factory
block (the latter remains five bytes early). They are not the maintained
caller graph. Resolve real ABI ownership, the health gate and the outer
lookup before adjusting any result fetches.
[Positioned fill and factory slots](KNOWLEDGE_BASE.md#fill-handle-resolution-positions-the-arc-and-center-stores) ·
[Marker and tail evidence](KNOWLEDGE_BASE.md#explicit-marker-lookup-positions-the-rotation-and-far-prelude) ·
[ABI controls](KNOWLEDGE_BASE.md#existing-abi-probes-isolate-two-specializations-in-the-gui-caller).

The [source map](ARCHITECTURE.md) and [knowledge base](KNOWLEDGE_BASE.md)
cover other large owners (Enemy Dispatch, ECL Run, dialogue, pause, title,
player and item). The longer frontier table is preserved at
`578c67a:docs/RE_HANDOFF.md`; its counts and receipt statements are snapshots.

## Scope and evidence

A matching case, owner size or normalized peer comparison is not an exact
claim. Only the complete Oracle comparison belongs in `config/matches.csv`.
`replay-exact-units.py --source` selects primary owners only. Find additional
consumers using the canonical units and their recursive inputs; replay those
explicitly with `--unit`. **An empty selection replays everything.** Rebuild
only a selected stale context. Do not run the compiler or analyzer for prose
changes.

## Storage and recovery

This handoff removed **300.6 MiB** of generated PE/PDB/COFF files in
`build/wip/` only. Maps, logs, source variants, receipt-bearing families,
named baselines and private `.analysis/` evidence were retained. The local
removal list is `.analysis/handoff-g52/cleanup-plan.tsv`. A map without an
image/PDB is historical evidence, not a live comparison; rerun only the
selected recipe or scratch control if needed.

The target, `.tools/` and its Wine prefix, `ghidra-project/`, canonical
`build/match*` families, and existing dirty/untracked work were not changed
by cleanup. **Never run `git clean -fdx`.** For older pruned evidence, verify
`.analysis/handoff-2026-12-07-final/archive.sha256` and inspect
`.analysis/archive/retired-wip-final-2026-12-07.tar.zst` before extracting only
needed members without overwriting live files. Git does not carry private
artifacts, the target or local drafts; provision the target and tools
separately and use an approved private route for any needed evidence.
