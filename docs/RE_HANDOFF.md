# TH128 reconstruction handoff

Resume exact reconstruction of the original Japanese 1.00a with VC10 RTM.
Use [generated progress](PROGRESS.md) and `config/matches.csv` for accepted
state. The inventory is provisional; the reconstructed Windows product has
not been linked or runtime-validated. Sizes and field counts below are last
measured candidates, not exact credit or claims about current local receipts.

## Resume safely

Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md), and
[Oracles](ORACLES.md). Use the ignored `resources/th128.exe` only:

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Keep TH128's [Wine and Ghidra state](SHARED_TOOLS.md) isolated and run heavy
jobs serially. Stage explicit paths. Preserve the unrelated
`probes/ecl-vm-run-context.cpp` edit and the untracked `src/` and `probes/`
drafts (184 at handoff). The maintained ECL caller is
`probes/ecl-run-caller-context.cpp`; the modified probe is not selected.
Check the live worktree before staging. The transfer patches in
`.analysis/handoff-2026-12-13-transfer/` describe the old pre-checkpoint
worktree; do not reapply them over these commits.

## Latest Dispatch checkpoint

`src/EnemyDeath.cpp` retains the count-array base across emission and
clears all ten counts through it. The cold Dispatch link verifies the
19 B `0x199` arm after rebasing by 16 B. Only one ordinary byte changed
in the 18,784 B owner; all 838 bindings and both jump tables stayed put.
All **20** affected exact units passed: six in the same Dispatch image
and fourteen in the scoped cold replay. Dispatch remains a frontier.
[Cold owner proof](../.analysis/enemy-dispatch-g206/drop-owner-proof.log) ·
[Affected exact replay](../.analysis/enemy-dispatch-g206/drop-scope.log).

The **53 B drop wrapper** and **32 B ellipse offset** are exact in the
primary recipe with the real Dispatch caller and `Rng.cpp`. The counted
emitter calls the real polar method, binds all **25 fields over 431 B**,
and now differs only in the `0x24` versus `0x20` frame allocation.
Do not add padding or switch back to the larger enemy-frame recipe.
[Wrapper, ellipse and counted emitter proof](KNOWLEDGE_BASE.md#the-dispatch-caller-and-real-rng-close-the-drop-wrapper).

The mature-bullet volley callback now has the target fixed-origin X add.
In `EnemyDeathDispatch` it is **293 B / three fields**, with ten ordinary
byte differences due to the cursor/count initialization order.
The primary Dispatch graph still emits 319 B. All twelve affected exact
units pass. [Callback evidence](../.analysis/bullet-ex-g222/mature-drop-pair.log).

## ANM VM update frontier (`0x00459D90`)

`anm-vm-update-frame` is **13,604 B / 258 of 460 positioned fields**.
Keep the 738 B, 3,562 B and 1,283 B positioned windows. The last now
covers `+0x2885..+0x2D88`: the X texture multiply loads the rate first,
and the ring and arc retain their previous operand order.
[Cold scroll checkpoint](KNOWLEDGE_BASE.md#a-widened-x-scroll-rate-closes-the-1283-byte-anm-window).
Branch-local resource binding makes opcode 102's 238 B match after rebasing and
closes the only ordinary residual in its 1,501 B plateau. The plateau is
still 159 B late because the rewind/hold block is placed before rather
than after it. Two additional slices (**751 B** and **1,868 B**) also
match after rebasing; fix rewind placement and the one-byte accumulator
XOR expansions in 61/62 before revisiting those slices. Preserve the
matched scroll and view/position code. Opcode 80's separate color-mask staging
closes the **312 B / five-field** ring loop and tail at `+0x2EE2`. The
named parent position views restore **78 B** of the center setup; only
two X operand-order pairs remain there. A separate arc countdown closes
its **37 B** count guard and the **117 B** timer epilogue. The arc still
swaps the live vertex cursor and color registers.
[Ring/center proof](KNOWLEDGE_BASE.md#separate-parent-position-views-recover-three-ring-center-adds) ·
[Arc and timer proof](KNOWLEDGE_BASE.md#a-separate-arc-countdown-restores-the-count-guard-and-timer-epilogue) ·
[Rebased opcode 102 and plateaus](KNOWLEDGE_BASE.md#branch-local-resource-binding-closes-the-displaced-anm-opcode-102) ·
[Rewind layout](KNOWLEDGE_BASE.md#the-shared-anm-script-advance-restores-the-rewinds-register-schedule) ·
[World Z](KNOWLEDGE_BASE.md#the-world-position-z-add-closes-a-1271-byte-anm-window).

```bash
scripts/repo-python scripts/compare-linked-function.py --unit anm-vm-update-frame
```

## Enemy extension dispatch (`0x00417FF0`)

`enemy-extension-dispatch` is **18,784 B**, with **425/838** positioned
fields and **75/155** positioned main switch entries. The maintained
animation change matches the full **46 B / three-field** `0x113` at
`+0xF88` and realigns `0x10D`, `0x112`, and `0x114`. The camera helper
and explicit stack-tag switch preserve the 729/362/356/560 B spawn
windows, 126 B difficulty delay, 235 B `0x147`, and 500/422/394 B laser
windows. The strict whole-owner Oracle still rejects the fields.
[Animation and spawn proof](KNOWLEDGE_BASE.md#the-animation-interrupt-matches-with-both-spawn-sibs-preserved).

In `0x25A`, the depth comparison now follows the command copy and its
literal field is in place. `REP MOVSD` is still 11 B late. Separating the
fixed Z address alone fixes the branch immediately after `FCOMP`, not
the copy position, and loses the 244 B moving suffix and laser-peer
fields. Do not repeat the byte-stride controls; keep all three peers.
[Line packet proof and Z controls](KNOWLEDGE_BASE.md#the-line-depth-field-is-positioned-without-losing-any-laser-peer).

In `0x103`, keep the matching 69 B prefix and 58 B rebased
finalizer. The target keeps the layer in ESI across the third argument
read; the candidate keeps the slot pointer there and spills the layer.
[Allocation proof](../.analysis/enemy-dispatch-g149/103-layer-timeline.txt).
The private menu UI-tail context restores all four raw factory stack
arguments in `0x110`, but changes the owner extent and animation peers;
do not use it as the dispatch recipe.
[Factory proof](KNOWLEDGE_BASE.md#a-real-nonzero-factory-policy-recovers-the-raw-animation-abi-not-the-arm).
All four related ANM world/UI registration owners are exact: **119 B**
for each head insert, **124 B** for each tail insert, one field each.
Keep the separate ID snapshot for the zero guard. The scoped replay
preserved Update, Dispatch, and Bullet EX and passed 20 exact peers.
[Registration proof](KNOWLEDGE_BASE.md#the-world-head-registrations-zero-id-guard-needs-an-id-snapshot).
`0x112`/`0x114` have two/six ordinary differences; the private **104 B**
exact `0x114` control still regresses `0x112` and `0x147`.

In the cold Dispatch link, the 3,931 B volley region is uniformly
16 B early: all 162 linked fields agree after rebasing. `0x209`'s two
speed spill/load pairs now match, with the whole spawn and laser windows
preserved. The remaining ordinary residuals in the volley region are
only the two higher-rank stack operands in `0x1B4`. A shared scalar in
`0x115` or `0x116` recovers the slot but folds the fourth destination
getter into `0x11B`. Sharing `0x1C8` X with the `0x11B` fallback also
recovers that getter in a private control, but moves the found-actor,
easy-rank and hard-rank spills and regresses the laser peers. Preserve
the maintained tails. `0x141/143` pairs cleanly apart from five missing
EAX reloads and two rebased branch bytes.
Two more reloads are missing in `0x135/137`; the
`0x138/139` width is a four-byte cone handoff minus one missing reload.
All 14 and 32 fields respectively pair after rebasing. The maintained
VC10 backend consumes the EAX-preserving summary at all 14 setter calls;
materializing the velocity global does not change the missing reloads.
Fix the preceding motion widths before tuning the volley region.
[Scratch-mask trace](../.analysis/enemy-dispatch-g165/velocity-consume-proof.log) ·
[Steering proof](KNOWLEDGE_BASE.md#the-current-steering-arm-needs-only-the-five-receiver-reloads-and-placement) ·
[Orbit and cone proof](KNOWLEDGE_BASE.md#orbit-and-cone-widths-depend-on-the-same-missing-setter-reload) ·
[Placement proof](KNOWLEDGE_BASE.md#dispatchs-volley-region-is-uniformly-sixteen-bytes-early).
Both `0x12C/12E` (**181 B / four fields** at `+0x10A1`) and
`0x12D/12F` (**307 B / 13 fields** at `+0x11CD`) match in place.
Keep both duration reads in `0x12D`; operand resolution can pop the stack.
`0x145/146` also matches all **375 B / nine fields** at `+0x1300`.
`0x13C/13D` still has seven ordinary differences; the three boss-read
SIBs in `0x265` now match, but the final jump still takes the name in
EAX instead of ECX.
[Regular transition proof](KNOWLEDGE_BASE.md#the-regular-motion-transition-matches-its-full-307-bytes) ·
[Hermite proof](KNOWLEDGE_BASE.md#the-hermite-transition-matches-with-direct-tangent-reads).

`0x1A6` enters seven bytes early, but its decoder and rank paths already
match **134 B / six fields** in place. In its own recipe, the target
callee `CardInfActions::Start` is **1,492/1,496 B**, with **12/63**
positioned after recovering
the duration store before the first stage read. Preserve the **202 B**
positioned bonus window and the **157 B** rebased route window while
fixing the frame and manager-load order.
[Card evidence](KNOWLEDGE_BASE.md#card-activation-publishes-the-duration-before-selecting-the-bonus).

```bash
scripts/repo-python scripts/compare-linked-function.py --unit enemy-extension-dispatch
# Only if missing or stale, then compare again:
scripts/repo-python scripts/build-match-unit.py --unit enemy-extension-dispatch
```

[Cold comparison and affected scope](../.analysis/enemy-dispatch-g154/cold.log) ·
[Spawn and delay findings](KNOWLEDGE_BASE.md#an-indexed-absolute-spawn-word-preserves-both-spawn-tails-and-restores-the-delay) ·
[Motion publication](KNOWLEDGE_BASE.md#the-three-dispatch-motion-publications-use-the-same-rotated-word-registers) ·
[Laser packets](KNOWLEDGE_BASE.md#the-line-packets-moving-tail-matches-in-dispatch).

## Other large owners

- **`enemy-frame-update`: 4,596/4,609 B in the cold primary link.** All
  135 field identities resolve, 65 at target positions. The by-value heading
  publisher restores both float stores before the VM lookup. Binding the
  parent's secondary position restores the X add; that 42 B translation
  still has six wrong scratch displacements. The animation path reloads
  the ID receiver, and the mesh scratch slots differ. Keep the `0x54`
  frame: the mesh control with the right extent widens it to `0x5C`.
  Compare in the primary `enemy-frame-update` recipe.
  [Heading and scratch evidence](KNOWLEDGE_BASE.md#a-by-value-heading-publisher-keeps-the-targets-two-float-rounds).
- **`anm-vm-transition-angle`: 597 B / 8 of 19 positioned fields.**
  Retain the expiry spill at `+0x27`. Its packed-basis control recovers
  four qword homes but shifts the tail.
  [Angle peer](../.analysis/anm-update-g133/cold-proof.log).
- **`ecl-run-main`: 7,141/7,453 B, 3 of 180 fields positioned.** Run still
  gets incoming alignment instead of its target `0x130` local frame.
  The maintained scheduler is **163 B**
  but differs from the target's frame; the private Dispatch-rooted scheduler
  shrinks to **155 B**. Joining the six-slot actor and real Frame path does
  not change Run. C2's
  weight five is CFG loop depth, not five call sites; the loop spellings
  tested do not remove it. Keep the scheduler/async graph and 79/80/88 math
  shapes. The Y reference in opcode 86 restores the binary32 round and
  preserves the full opcode 72 body. The interpolation tail is **208/219 B**
  with the target loop-entry jump/alignment restored; frame operands and
  the back edge still differ. `ecl-run-call-sub` keeps its 208 B rebased
  suffix; restoring the local-pointer helper worsens prefix field placement.
  [Y rounding evidence](KNOWLEDGE_BASE.md#binding-ecl-opcode-86s-y-temporary-preserves-opcode-72) ·
  [Alignment trace](KNOWLEDGE_BASE.md#the-schedulers-weight-five-comes-from-cfg-loop-depth) ·
  [Actor join](KNOWLEDGE_BASE.md#constructing-the-six-slot-actor-still-leaves-ecl-run-incoming-aligned) ·
  [CallSub controls](../.analysis/ecl-run-g139/callsub-suffix-proof.log).
- **`bullet-ex-process-commands` (`0x00409A90`): 3,680 B / 85 of 85 fields.**
  The wide scale/type snapshot and animation-case grouping close the
  **487 B / 18-field** `0x200` arm. Keep the pool root, 332 B volley,
  436 B move transition and `0x3E4` frame. Only **nine** ordinary differences
  remain: five aim receiver operands and four saved Y/Z load operands.
  Fixing ECX alone removes the nested stack reservation in `0x40000`;
  do not trade that match for the receiver. The last measured three EX
  turn peers match all 29 fields and differ in 39/25/36 bytes.
  [Cold rebind proof](KNOWLEDGE_BASE.md#a-wide-rebind-snapshot-closes-the-full-0x200-ex-arm) ·
  [Scheduling and ABI](KNOWLEDGE_BASE.md#vc10s-ex-scheduler-sees-a-scale-store-dependency-and-a-position-load-tie) ·
  [Turn findings](KNOWLEDGE_BASE.md#the-three-ex-turn-owners-recover-their-complete-timer-tails).
- **`bullet-shoot-single`: 2,200/2,196 B, 49/73 positioned.** Preserve the
  speed slots and 219 B rebased rewind. **`laser-line-commands`: 1,743/1,734 B,
  11/23 positioned.** The common cursor latch removes the redundant rebind
  check; its **50 B / one-field** tail pairs one byte late. Continue with
  the rebind receiver and volley packet schedule. Keep the recovered cancel
  mask and the separate exact XY polar and EX initial-speed leaves.
  [Line latch proof](KNOWLEDGE_BASE.md#line-laser-rebind-uses-the-common-cursor-test).
  [Line and aim findings](KNOWLEDGE_BASE.md#the-real-line-laser-ex-caller-does-not-change-the-aim-abi).
- **`gui-dialog-execute-script`: 6,208/6,204 B, 142 of 322 fields positioned.**
  Keep the 954 B choice slice, 1,043 B rebased speaker region and the
  **125 B rich-text position tail / 57 B clear arm**, which pair after
  rebasing the latch jumps. The fourth blank's color-array view restores
  its string push and color/draw sequence; the font register and handle
  stack slot still differ.
  Fix the portrait factory ABI and widths before the speaker region; don't pad
  the face loop to compensate. The `0x0E` mode-1 script push now precedes
  the parent address in its 323 B arm; ECX/EDX and stack-slot differences
  remain. In `0x15`, C2's depth-first block reorder moves the shared replay
  call after both score calls. Tested guard and loop rewrites did not
  restore the target placement; duplicating the exit adds call sites.
  The menu-tail wrapper restores the four-argument factory ABI but regresses
  the exact 342 B replay-end owner. No nonzero flags were found among 129
  direct calls. In the separate 364 B factory link, shrink-wrapping inserts
  three restores too early; the exact menu factory keeps its return address
  live across release. **`gui-calc`: 5,442/5,438 B, 14 positioned.**
  Continue with world-to-UI reads and marker lookup.
  [Rich-text tails](KNOWLEDGE_BASE.md#the-second-rich-text-width-controls-the-position-and-clear-tails) ·
  [Portrait transfer](KNOWLEDGE_BASE.md#alternate-portrait-a-pushes-the-script-before-forming-the-parent-address) ·
  [Factory ABI](KNOWLEDGE_BASE.md#the-dialogue-factory-abi-explains-most-of-the-positional-loss-not-exactness) ·
  [Replay layout](KNOWLEDGE_BASE.md#dialogue-route-matches-isolate-replay-placement-and-the-clear-counter-update).

Use the [source map](ARCHITECTURE.md) and [knowledge base](KNOWLEDGE_BASE.md)
for full evidence and rejected alternatives. Both candidate and target extents
must agree before a linked frontier can be accepted.

## Comparison scope

Compare first if a receipt exists; rebuild only the selected context if it is
missing or stale. A stale receipt is not a byte-difference verdict.
`compare-linked-function.py --unit NAME` emits JSON on a completed comparison
without `--json`. For source changes, include affected exact consumers of
recursive headers and support sources. `replay-exact-units.py --source`
selects by primary source only; pass explicit `--unit` selectors for consumers.
Omitting both selectors requests every configured exact unit. A supplied
selector with no exact matches does no replay. Prose and storage cleanup
require no rebuild.

## Storage and recovery

The handoff cleanup archived **2,069** generated binaries/objects/PDBs
and **62** raw compiler tuple dumps from selected retired Dispatch `g141`–`g154`
trials. Net reclaimed: **805.1 MiB**. Both archives were checked against the
loose files before deletion. Source snapshots, logs, MAPs, named baselines,
receipts, and the current `g206` trials remain. Cleanup did not touch
canonical `build/match*`, the target, compiler, Wine prefix, Ghidra project,
or drafts. **Never use `git clean -fdx`.**

Local archive hashes and member lists live in
`.analysis/handoff-2026-12-13-transfer/`. Validate and extract only the
needed members from the repository root. Restore the matching PE/MAP/PDB
family and any receipt-bound inputs together; a MAP alone is not replayable.

```bash
bundle=.analysis/handoff-2026-12-13-transfer
sha256sum -c "$bundle/archive.sha256"
rg 'enemy-dispatch-g145/' "$bundle/archive-members.txt" "$bundle/tuple-members.txt"
# Binaries: .analysis/archive/retired-dispatch-wip-g141-g154.tar.zst
# Tuples:   .analysis/archive/retired-dispatch-tuples-g141-g154.tar.zst
# tar -I zstd -xf "$archive" --keep-old-files -- PATH...
```

Older archive references, including `retired-wip-2026-12-13.tar.zst` for
`g112`–`g118`, are historical and were not present in this checkout at
handoff. Treat missing evidence as unavailable locally, not as a failed
comparison. Git does not transfer private archives, original binaries,
tools, or uncommitted work; provision or transfer those separately through
the approved private route.
