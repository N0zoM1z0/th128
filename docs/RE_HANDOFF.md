# TH128 reconstruction handoff

Updated 2026-12-01. Goal remains 100% exact original Japanese v1.00a.
Latest exact work: main scene Draw (1411B / 93 address fields), adding one
function / 1411B. It passes complete primary-TU PDB ownership and field replay
with zero byte differences. Its existing five-byte callback is not counted
again. Secondary draw (865B) and its third callback (10B) remain exact.
Layer drawing (744B target), object culling (1592B target), the 3D camera
(375B target), Calc and rectangle setup remain frontiers. Main Draw now
provides the complete real caller for the scene's layers 0..7.
Scene initialization (622B), its Calc/Draw entries (5B each), the 299B STD
loader and scene destruction (601B) remain exact. Calc (1831B target) and
rectangle setup (303B target) remain frontiers; the rectangle has twelve
remaining bytes and Calc retains the ordered weight/NaN correction.
Frame and startup bodies remain frontiers. Totals are in PROGRESS.md.
The 30B game-thread constructor, 79B two-bomb-piece grant,
35B screen-coordinate and 61B life-piece owners remain exact. Score-display
update is a full 278B frontier (273B candidate); dialogue construction and AddLife also remain nonexact.
Totals are in PROGRESS.md.
Read [workflow](RE_WORKFLOW.md), [Oracles](ORACLES.md),
[LINKED_ORACLE.md](LINKED_ORACLE.md) and [shared tools](SHARED_TOOLS.md).
Use the existing single-CPU/nice wrappers and one Wine build at a time.
Verify target, tracking and toolchain once per new session as in AGENTS.md.

Current totals come from [PROGRESS.md](PROGRESS.md), generated from canonical
ledgers. Source presence, analyzer hypotheses and diagnostic normalized diffs
carry no exact credit.

## Latest work

- STD interpreter target review: use the complete 3056B extent at
  0x004055F0..0x004061DF, including one NOP and both jump tables. Successful
  attested code/byte queries are
  `.analysis/scene-std-interpreter-{code-span,owned-bytes}.txt`. Opcode 0
  skips command advance and script-timer increment but still updates camera
  interpolators/motion. Modes 5/6/7 use a float-rounded
  `2*pi*t/period - pi` sine input without angle normalization. The final
  knowledge section records command/layout observations. The first private
  C++ diagnostic is 3316B and lacks the target EH frame; its motion formula
  has since been corrected in the draft. It has no source mapping or exact
  credit. Next: review mesh construction at 0x00412430 and compile the
  corrected `.analysis/scene-std-interpreter.cpp` with target-supported EH,
  then compare the whole owned extent. First diagnostic:
  `.analysis/scene-std-interpreter-first.log`.

  Camera output-reference and scalar pointer-output helpers were rejected:
  the first moves the two-instruction difference to right.x; the second
  changes size/frame to 369B/0x24. Maintained camera source is unchanged.
  See `.analysis/scene-camera-cross-{output,pointer}.log`; do not repeat
  these shapes alone. Totals remain 1526 exact functions / 120506B.

- `src/SceneMainDraw.cpp`: exact `scene-main-draw`, complete 1411B at
  0x004041A0 / 93 fields, with real layer, camera, VM, screen-effect and
  chain implementations. Current cold result:
  `.analysis/scene-main-draw-generic-callback-canonical.result.json`; producer:
  `.analysis/scene-main-draw-generic-callback-canonical-build.log`. The owning ECX member,
  0x2C protected frame and five-byte diagnostic callback arise naturally.
  The original registration callback remains independently mapped; no
  duplicate credit or native-product closure is claimed.

  Keep the actual type-three creation/lazy timer steps, captured packed
  color, timer pointer and manager reload after the 2D/3D transition. The
  typed counter/flag view permits the target flag test before counter
  stores. A separate bool snapshot worsened codegen. The 34-frame clear
  threshold is signed; retain the local cast rather than changing the
  shared header's provisional counter type. Findings and failed variants
  are in the final knowledge section.

  Only the new source/probe and its recipe were added; no existing source
  or header changed. A main-body or main-probe edit needs its eleven-TU
  context and complete 1411B comparison:

  ```bash
  flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit scene-main-draw
  scripts/repo-python scripts/compare-linked-function.py --unit scene-main-draw
  ```

  Shared layer input edits need the six-owner recipe below. Existing
  main-Draw entry/initializer contexts retain their reviewed ECX declaration.
  Next useful scene work is the remaining 3D-camera multiplication order,
  layer frame/branch shape, cull temporaries or the complete STD interpreter
  at 0x004055F0. Exact totals: 1526 functions / 120506B.

- `src/SceneLayerDrawing.cpp`: full `scene-layer-draw` (744B / 29 fields)
  and `scene-object-cull` (1592B / fourteen fields) frontiers. Complete target
  review includes the nine-byte layer alignment gap, all sixteen culling
  samples, ordered depth/rectangle tests and unordered-distance continuation.
  Candidate layer is 741B / 198 instructions with frame 0x1C versus 0x14;
  cull is 1541B / 443 with aligned 0x20C frame versus unaligned 0x1FC.
  Neither earns exact credit. Current shapes and results:
  `.analysis/scene-layer-drawing-final-shapes.log` and
  `.analysis/scene-layer-{scene-layer-draw,scene-object-cull}-canonical.result.json`.

  The new six-TU family includes the real secondary draw, AnmManager,
  ZunTimer and AnmDraw sources plus the registration/generic API probe.
  The secondary draw's existing canonical family now includes the real
  layer/culling and VM Draw definitions too. Both exact owners still pass
  complete comparison (865B / 69 fields and 10B / one field); camera retains
  its four-byte mismatch. Current results:
  `.analysis/scene-layer-{scene-secondary-draw,scene-secondary-draw-callback,scene-camera-apply-3d}-canonical.result.json`.
  No existing source/header or compiler/Oracle tool changed.

  Layer source/header/probe edits now also affect the main-draw consumer.
  Rebuild only these three contexts (23 TUs total) and compare all six owners:

  ```bash
  flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit scene-layer-draw --unit scene-object-cull --unit scene-secondary-draw --unit scene-secondary-draw-callback --unit scene-camera-apply-3d --unit scene-main-draw
  scripts/repo-python scripts/compare-linked-function.py --unit scene-layer-draw
  scripts/repo-python scripts/compare-linked-function.py --unit scene-object-cull
  scripts/repo-python scripts/compare-linked-function.py --unit scene-secondary-draw
  scripts/repo-python scripts/compare-linked-function.py --unit scene-secondary-draw-callback
  scripts/repo-python scripts/compare-linked-function.py --unit scene-camera-apply-3d
  scripts/repo-python scripts/compare-linked-function.py --unit scene-main-draw
  ```

  Layer/cull/camera are expected rejections. Keep the plain vectors and
  full physical extents. Vector constructors worsened culling; independent
  depth-write conditions, manual position stores and a source fastcall form
  did not recover the remaining frame/branch shape. Target-derived constants,
  failed commands and context findings are in the final knowledge section.
  Main Draw is now independently exact above; these frontiers gain no byte
  credit from that caller. Current totals are in PROGRESS.md.

- `src/SceneSecondaryDraw.cpp`: exact `scene-secondary-draw`, complete 865B
  at 0x00404730 / 69 fields, and `scene-secondary-draw-callback`, complete
  10B at 0x00404AC0 / one REL32. Both pass current-input cold VC10 RTM /GL
  primary-TU PDB comparison. Results:
  `.analysis/scene-secondary-draw-canonical.result.json` and
  `.analysis/scene-secondary-draw-callback-canonical.result.json`.

  The third callback naturally saves/restores EBX around the draw call.
  Keep the manager captured across the timer update and the shared Supervisor
  device/fog view: reloading the global manager and splitting the graphics
  state change target bytes. The real generic camera call in the probe is
  needed to retain the camera receiver; a single fixed-camera caller lets
  LTCG remove it. No ABI/register hints or compiler profile changes were used.

  `scene-camera-apply-3d` covers all 375B and fourteen fields at 0x004351F0.
  Current strict result is four differing bytes (280,281,283,284), at the
  second product in right.y. Reversing the source multiplication operands
  does not change codegen. Result:
  `.analysis/scene-camera-apply-3d-canonical.result.json`. Do not credit it.
  The physical camera view is isolated in SceneSecondaryDraw.hpp. Its
  canonical context now uses the real layer/culling and VM Draw sources;
  use the scoped recipe above. The camera result remains an expected mismatch.

- `src/SceneCalc.cpp`: full `scene-calc` frontier, 1831B / 57 fields including
  the five-byte gap Ghidra omitted. Candidate is 1834B / 485 instructions
  versus 484, frame 0x4C versus 0x44. It implements guards, background/script
  and world/overlay VM updates, camera publish, CardInf-controlled mesh
  visibility, both distortion modes, phase/RNG updates and the frame counter.
  Its complete 303B / six-field `scene-mesh-set-rectangle` helper also has
  matching size/instruction count, all six fields replayed, and 12 remaining
  byte differences at the Y/X additions. Scalar step locals recover the
  target spills; four normalized instruction differences remain. Neither
  earns byte credit. Current results:
  `.analysis/scene-calc-refinement-canonical.log` and
  `.analysis/scene-rectangle-refinement-canonical.log`.

  Target 0x00403EFA tests C0 after comparing weight with zero; unordered
  values follow the alpha-zero path too. The maintained `weight >= 0`
  condition fixes the previous inverted-negative test. Keep this semantic
  correction even though it increases candidate size by one byte. New
  guarded-loop, POD-vector, color-union and rectangle consumer/view
  diagnostics did not explain the remaining frame or addition order. See
  the final knowledge section before repeating them.

  A genuine three-element float buffer recovers the GS cookie and ECX
  receiver without ABI hints. Sharing it across both modes keeps mode-one
  sine work before the interior-vertex test and removes most of the extra
  instructions. Its five-byte probe adapter now agrees diagnostically.
  Non-POD vector displacement, scalar-only phase loads and the grid-step
  object did not solve the owner. Two incomplete private pair contexts were
  discarded; use only the fresh four-TU/canonical logs described in the
  latest knowledge section.

  SceneFlash.hpp now names camera direction/view offsets and the radius,
  phase and overlay fields, retaining size 0x3960. STD names are corrected:
  +0x14 is the relocated object table; parser branch 0x0040568C confirms
  +0x1C as the command base. +0x18 retains a working instance-record name.
  Initialization copies the same camera through its typed 0x004D329C view.

  New body/rectangle edits need only the four-TU Calc family with real
  Rng.cpp and AnmVmScript.cpp; preserve the observed ECX callback boundary.
  Header edits require all eight contexts / 68 TUs and nine existing exact
  consumers. No shared ANM/Rng source changed. The real object updater is
  still 149/154B here; legacy object-update/CopyPairs/Hide exact owners remain
  independently mapped and gain no duplicate credit.
  All nine affected exact consumers passed in
  `.analysis/scene-calc-affected-*.result.json`; frame/startup still reject
  1221/1227B and 1422/1467B. Final shapes:
  `.analysis/scene-calc-final-shapes.log`. A final three-float vector
  constructor test leaves rectangle codegen unchanged; do not repeat it
  alone as an explanation for the spills. Exact totals are unchanged.

- `src/SceneOwnerInitialization.cpp`: exact `scene-owner-initialize`, full
  622B / 21 fields, plus `scene-owner-calc-callback` and
  `scene-owner-draw-callback` (5B / one REL32 each). It loads the STD, copies
  the third Supervisor camera, initializes four vectors/distance, registers
  three entries at priorities 13/2/5, and resets the +0x38 timer and state.
  Failure uses Fatal at 0x0046A320. Calc now has the complete frontier above;
  Main Draw and the third callback are now independently exact above.
  Results: `.analysis/scene-owner-initialize-canonical.result.json` and
  `.analysis/scene-owner-{calc,draw}-callback-canonical.result.json`.

  `src/SceneStdLoading.cpp`: the existing 299B / eleven-field STD loader
  also passes in its own primary-TU context. Its mapping replaces CbfLoadStd
  under the legacy `cbf-load-std` unit ID; do not count it twice. Real
  PreloadAnm/LoadAnm closure recovers the filename EAX / stack receiver
  interface and changes the initializer from 620B to exact 622B. The generic
  second caller alone did not fix it. Evidence:
  `.analysis/scene-std-loading-canonical.result.json`.

  Factory allocation and camera-copy extent establish the 0x3960 physical
  view in SceneFlash.hpp. The old +0x3840 messageData name is corrected to
  rawStageData (STD buffer), with size +0x3844 and camera +0x3848. Original
  class/TU identity and section-role names remain provisional. The explicit
  new/SetCallback/Register operations retain all three target expansions;
  no register hints, padding or compiler-profile search were used.

  Seven contexts / 64 TUs were cold-built: two new eight-TU contexts and
  the five existing consumers below. Initializer/loader edits require both
  new contexts and all four comparisons (initializer, two callbacks, loader).
  Shared SceneFlash.hpp edits additionally require lifecycle, frame, flash,
  constructor and startup. All unchanged ANM contexts stay outside this scope.
  Use the commands in the latest knowledge section with the Wine lock.
  All nine canonical comparisons passed, including the five existing exact
  consumers in `.analysis/scene-owner-init-affected-*.result.json`. Full
  frame/startup comparisons still reject 1221/1227B and 1422/1467B; current
  shapes are in `.analysis/scene-owner-init-final-shapes.log`.

- `src/SceneOwnerLifecycle.cpp`: exact `scene-owner-dtor`, complete
  601B / 49 fields including the owner-qualified EH handler reference.
  It cuts three chain entries, frees three buffers, cleans/deletes the
  background, releases the selected ANM slot, clears owner globals and
  automatically destroys the three/eight GuiVmStorage arrays. SceneFlash.hpp
  now joins these members to the previously observed flash flags/timer.
  The initializer/factory now establish the 0x3960 allocation view above;
  original class and TU identity remain unproved.
  Evidence: `.analysis/scene-owner-dtor-canonical.result.json` and
  `.analysis/scene-owner-destruction-review.txt`.

  Capturing the background and resource-slot pointers recovers the owned
  lifetimes; ordinary typed delete recovers the remaining scratch loads.
  The existing reviewed ECX/EDX CbcChainCut boundary is retained separately
  from its unchanged exact /GL owner. Direct Class::CutImpl in this context
  instead chooses a different private interface. See the latest knowledge
  section before changing that boundary; no ABI hints or fake bodies were used.

  Only the new six-TU lifecycle and four affected contexts were cold-built:
  frame (21 TUs), flash (7), constructor (3), startup (11). All four existing
  exact owners above passed; frame remains 1221/1227B and startup 1422/1467B.
  Results: `.analysis/scene-owner-affected-*.result.json` and
  `.analysis/scene-owner-{frame,startup}-frontier.log`.
  After lifecycle-body edits, build `--unit scene-owner-dtor` and
  `--unit gt-game-thread-draw-hook` with the Wine lock, then compare those
  two units and `game-thread-frame`. Shared SceneFlash.hpp edits additionally
  require flash, constructor and startup contexts. No unrelated cold replay.

- `src/PlayerOptions.cpp`: complete `player-options-rebuild` frontier,
  2168B including two 24B pointer tables, all 68 address fields. Candidate
  is 1908B with a natural incoming EDI receiver. Its real 175B indicator
  creator (`player-indicator-create`) emits 174B; registration's private
  receiver/result ABI still differs. Neither new owner is exact.
  Code/data evidence: `.analysis/player-rebuild-code-span.txt` and
  `.analysis/player-rebuild-tables.txt`. Do not instruction-decode the tables.
  Current canonical sizes: `.analysis/player-options-final-shapes.log`;
  complete owner rejections: `.analysis/player-options-final-*-compare.log`.

  PlayerStageResetState now names the 8/C chain pointers and eight 0xE4-byte
  option slots at +0x87B4, retaining reset/timer offsets. Frame uses that same
  typed player pointer for chain enabling and RebuildOptions, eliminating
  two duplicate alias loads. Canonical frame is 1221B; its first
  249 normalized instructions agree. The redundant transition null test,
  effect priority/type private ABI and record-counter scheduling remain
  nonexact. Disposal now uses the exact typed scene destructor above.
  The old 1233B closure
  before view unification is in `.analysis/player-options-consumer-shapes.log`.

  Direct aggregate assignment and `.id` scalar-member assignment were both
  measured privately: each gives 1748B / 0x3C frame and merges target branches.
  Neither explains the target's twelve temporaries and 0x40 aligned frame.
  Evidence: `.analysis/player-options-{direct-return,scalar-member}.log`.
  Maintained source is unchanged; preserve natural C++ and both owned tables.
  Current real caller closure uses 8-TU options, 10-TU reset, 21-TU frame and 11-TU startup
  contexts. Exact owners there are the startup entry and real Calc callback.
  Do not replay unrelated exact families.

- `src/LoadingScreenCleanup.cpp`: exact `loading-screen-finish`, complete
  93B / eleven fields. Success sends interrupt one to three loading VM IDs,
  clears IDs/state and the visible flag; startup failure uses interrupt two
  and state two. This replaces the earlier input-mode interpretation.
  Evidence: `.analysis/loading-screen-cleanup-canonical.result.json`.
  Its three-TU context uses the real AnmManager.cpp and remains independent
  of frame/player header edits. Those ANM changes now require this consumer.

- `src/GameThreadStartup.cpp`: complete 1467B / 152-field frontier and the
  exact 5B forwarding entry at 0x00426420 (one REL32 field). The worker
  is 1422B / 358 instructions versus 1467B / 366 after real player closure,
  now with target alignment and 0xC frame; no body credit.
  Evidence: `.analysis/game-thread-startup-entry-canonical.result.json` and
  `.analysis/game-thread-startup-canonical-compare.log`. It includes waits,
  game/score/power setup, chain and subsystem creation, BGM and both cleanup paths.
  Its eleven-TU context includes the real cleanup, player rebuild and ANM
  closure, with normal-COFF AngleMath and no-/Ob1 AnmVm.
  StartupFps uses observed four-byte member packing (+0x24/+0x2C doubles).
  Worker and factory callback typing remain separate from exactness credit.
  The existing launcher already has an exact canonical owner; its C++ bridge
  to these zero-input plain-RET workers is still unresolved.

  The old player-rebuild declaration omitted its real incoming receiver.
  Frame, reset and startup now call PlayerStageResetState::RebuildOptions.
  The 2168B body is now present above, naturally recovering private EDI.
  Preserve ordinary source thiscall; do not force the remaining interfaces
  with register hints or false ABI declarations.

- `src/GameThreadConstruction.cpp`: exact `game-thread-construct`, 30B at
  0x00425E40, both REL32 calls. Natural timer/config member initialization
  followed by whole-object memset reproduces the private EDI receiver.
  Factory 0x00426910 allocates 0x78 and repeats that sequence; settings at
  +0x24 are 60B. Boundary confidence remains medium: the standalone owner
  has no known incoming references. Names/TU identity remain hypotheses.
  Evidence: `.analysis/game-thread-construct-canonical.result.json`.

  Constructor-only edits require its three-TU context. Shared
  `GameThreadFrame.hpp` changes require constructor, frame and startup;
  changes to GuiLaserWave.cpp/header additionally require construction.
  Next commands after constructor edits:
  `flock .analysis/wine-build.lock scripts/repo-python scripts/replay-exact-units.py --unit game-thread-construct`.
  Compare `game-thread-frame` explicitly after its affected build.

- `src/GameThreadFrame.cpp`: full `game-thread-frame` frontier, target
  1227B / 94 fields. It handles stage startup/restart, chain restoration,
  transition disposal, score updates and clocks. A used double time snapshot
  retains target AND ESP,-8 / SUB ESP,0x5C. After the receiver correction,
  real callee closure recovers its stack argument / RET4. View unification
  emits 1221B against 1227B; see the latest work above. The
  real Calc callback is registered at priority 11 and its complete 7B owner
  now passes comparison in this context.
  Its legacy unit ID gt-game-thread-draw-hook is retained, with one mapping
  and no duplicate credit. Evidence:
  `.analysis/player-options-real-calc-callback.result.json` and
  `.analysis/player-options-final-frame-compare.log`.

- `src/PlayerStageReset.cpp`: full `player-stage-reset` frontier, 399B /
  twelve fields. The real callee returns it to 399B / 86 instructions,
  but ESI lifetime and ID/global scheduling still differ.
  Earlier timer-order and real-reset context experiments did not close it.
  Earlier real-ANM helper diagnostics had zero normalized differences; the
  reset itself receives no exact credit.
  Evidence: `.analysis/player-options-final-reset-compare.log` and
  `.analysis/player-options-reset-consumer-diff.log`.

  The previous checkpoint cold-built its 15-TU frame, four-TU reset and
  two-TU destroy-entry contexts. Build and compare
  these frontiers explicitly after edits; the frame consumes the reset and
  GuiScoreDisplay.hpp, while both also consume GuiScoreRewards.hpp through
  the reset. The existing DestroySelf source is now a complete 18/20B frontier,
  missing PUSH/POP ECX; no padding is added. Details and failed approaches are
  in the last knowledge section.

  A normal OnCalc member source gave the identical 1191B result; the
  canonical free-function source is retained with the later time snapshot.
  Do not repeat that class-source change without new evidence.

  0x004269D0 is the game-thread Calc body despite the legacy Draw working
  names. The prior score-update boundary label is corrected. Large callee
  entry/interface reviews are not full body reconstructions. Source coverage
  and these observations add no exact credit.

- `src/GuiBombPieces.cpp`: exact `gui-add-two-bomb-pieces` at 0x00427100
  (79B, ten fields), first natural candidate. It clears fragments at bomb
  count >=9, otherwise adds two, clears fragments at >=5 before AddBomb and
  refreshes the global meter. Overshoot is discarded. The caller overwrites
  EAX immediately; original unspecialized prototype/name remain unproved.
  Evidence: `.analysis/gui-bomb-pieces-canonical.result.json`.

  Only the new four-TU family was cold-built, with real OpusWave08.cpp and
  SoundManager.cpp. Shared inputs did not change. After edits replay
  `--unit gui-add-two-bomb-pieces` with the Wine lock. Those two shared support
  sources/headers now additionally require this consumer. AddBomb emits 63/64B
  here and gains no new credit; its prior 64B canonical context is unchanged.

- `src/GuiScoreDisplay.cpp`: complete `gui-score-display-update` frontier
  at 0x00424A60, target 278B and nineteen fields. Candidate is 273B/68
  instructions versus 278B/71. Separate threshold early returns recover the
  target branch shape; score register allocation and the private Show call
  still differ. The owned OR/TEST/Show(3,0) path is retained naturally.
  No exact credit. Evidence: `.analysis/gui-score-display-canonical-compare.log`.

  The existing game-state header now names observed high-score, rank, metadata,
  threshold-index and flags fields. Lives/pieces retain +0x3C/+0x40. Only the
  existing reward family and new ten-TU display family are affected. Replay
  of `gui-life-pieces` is in `.analysis/gui-score-display-affected-replay.log`;
  compare `gui-life-add` separately after that build. Future reward source/header
  edits now require both families. No shared GUI or notification source changed.

  Named AnmId returns reduce Show's frame from 0x34 to the target's 0x10,
  but neither those temporaries, real constant-argument callers nor parameter
  reuse recover its private interface. Those bounded experiments are restored
  and recorded in the last knowledge section. Keep the generic probe and
  original Show source until further target/source evidence changes the decision.

- `src/GuiScreenPosition.cpp`: exact `gui-game-position-to-screen` (35B,
  three double-constant fields). A natural ZunVec3 value return recovers the
  hidden EAX result and ECX source on the first candidate. Keep the separate
  double additions x+128.0+192.0, y+16.0 and final float stores. Evidence:
  `.analysis/gui-screen-position-canonical.result.json`. Only its new two-TU
  family was cold-built; no shared source/header changed.

- `src/GuiScoreRewards.cpp`: exact `gui-life-pieces` (61B, five fields),
  with complete `gui-life-add` (76B) frontier. Partial game state has lives
  +0x3C, pieces +0x40; fragments reset at >=5 before AddLife, discarding excess.
  The 61B owner has no known incoming refs: preserve medium confidence.
  Evidence: `.analysis/gui-score-rewards-canonical-pieces.result.json`.
  AddLife remains 72/76B because real Show's private receiver/kind interface
  differs; caller exactness is not callee credit. No ABI declarations were
  fabricated to recover it.

  Only its new nine-TU family was cold-built, using real SoundManager,
  notifications and ANM bodies. After source/header edits replay
  `--unit gui-life-pieces` with the Wine lock, then compare `gui-life-add`.
  PopupNotifications.cpp, SoundManager.cpp and the real ANM support now have
  this additional consumer. The coordinate family is separate: replay only
  `--unit gui-game-position-to-screen` after its own edits.

  The adjacent 278B owner at 0x00424A60 is now implemented as the complete
  score-display frontier above. It advances displayed score and checks reward
  thresholds before calling AddLife. Full target review:
  `.analysis/gui-dialog-string-review.txt`. Do not confuse it with string
  processing or omit its owned notification path after the OR/TEST bit 4.
  The 69B local-static coordinate frontier remains unbound; do not repeat
  guessed static-owner bindings. Details are in the last knowledge section.

- `src/GuiDialogConstruction.cpp`: complete `gui-dialog-construct` (888B,
  30 target fields) and `gui-dialog-start` (171B, nine fields) frontiers.
  The object is 0x1B0, with three ZunTimers and the real MenuCursor at +0x78.
  Named AnmId returns recover 888B/270 instructions; 22 normalized scheduling
  differences remain. The factory is 169B/55 instructions, missing the target's
  8B frame allocation (candidate 4B). No exact credit for either.
  Evidence: `.analysis/gui-dialog-construction-canonical-{construct,start}.log`;
  full target/failed-source evidence is in the last knowledge section.

  Only the new eight-TU family was cold-built. Shared sources are unchanged.
  After edits build `--unit gui-dialog-construct` with the Wine lock, then
  explicitly compare both new units. GuiStageCleanup.cpp/header, MenuCursor.hpp
  and real ANM support edits now additionally require this consumer.
  Do not repeat the ordinary-delete or progress-setter experiments, add frame
  padding, or change compiler profiles to force the last bytes. The new full
  layout can guide the script parser at 0x004231F0; parser credit remains zero.

- `src/GuiScriptEvents.cpp`: exact `gui-dialog-effect-value` (188B, four
  fields), plus complete `gui-stage-bonus` (206B) and
  `gui-dialog-effect-create` (254B) frontiers. Passing source resolves ID +0x68
  through an inline child-by-ID lookup; it captures each script index before
  GetVmById, visits scripts index+138/index+150, and writes float variable 0.
  Both post-return found-child paths belong to the exact 188B owner.
  Evidence: `.analysis/gui-dialog-effect-value-canonical.result.json`.

  The bonus candidate has 206B/48 instructions but five scheduling differences
  and a strict field-offset rejection; all eight target fields, including the
  timer game-speed pointer immediate, are recorded. Effect creation has 253B
  versus 254B, a 12B frame versus 16B and a delayed EBX save/restore. Its seven
  target fields and post-return paths are retained. No credit for either.
  Flat score/stage views and scalar ID assignment did not improve bonus;
  a shared setter introduced calls, and a vector constructor left 253B.
  Keep the simple source; do not force inlining or insert frame padding.

  Only the new eight-TU family was cold-built. Shared inputs are unchanged.
  After source edits cold-replay `--unit gui-dialog-effect-value` with the Wine
  lock, then explicitly compare `gui-stage-bonus` and `gui-dialog-effect-create`.
  This new family consumes GuiVmActions.cpp and GuiStageCleanup.hpp: changes
  to those inputs now additionally require this family. The stage-bonus table
  declaration does not establish its original bounds or definition.

- `src/GuiVmActions.cpp`: exact `gui-row-vm-create` (49B) and
  `gui-player-vm-replace` (55B), three fields each. Real CreateVm, DeleteVmByIdPtr,
  manager, script and VM bodies recover the member-return temporaries and
  private ECX / EAX-EDI interfaces on the first candidate. Partial GUI/player
  views do not claim allocation sizes or original class spelling.
  Evidence: `.analysis/gui-vm-actions-canonical-replay.log` and per-owner JSONs.
  Only this new seven-TU family was cold-built; no shared input changed.
  After edits replay GuiVmActions.cpp and its new GuiScriptEvents.cpp consumer
  with the Wine lock (three exact owners across two families).

  The factory remains 363B/364B in this context; caller acceptance is not
  factory credit. Its registration result/private interfaces remain different.
  The real delete helper stays 70B with zero normalized differences.

  The adjacent bonus/dialogue actions from
  `.analysis/gui-vm-actions-neighbors-review.txt` are now implemented above.
  Preserve the natural CreateVm AnmId return and the script child lookup.

- `src/GuiValueHelpers.cpp`: exact `gui-point-distance-squared` (32B, no
  address fields), plus `gui-rounded-value` frontier (44B versus 38B, one
  target DIR32 at +7). The point method's first expression already matches
  every byte, including the final float store/reload. Its source is a partial
  two-coordinate view; original type identity remains unproved.

  The getter computes `value - value % 10` after state +0x1C / 100. Target
  uses signed IDIV 10; the direct expression uses reciprocal multiplication.
  Calling div() instead produced 51B and an extra CRT call. Both failures are
  retained; do not invent a constant divisor argument or change profiles to
  force the target shape. Only the new two-TU context needed cold replay;
  no shared inputs changed. Evidence:
  `.analysis/gui-point-distance-squared-canonical.result.json` and
  `.analysis/gui-rounded-value-canonical-compare.log`.
  After edits replay `--unit gui-point-distance-squared`, then compare
  `--unit gui-rounded-value` explicitly, using the Wine lock for the build.

  The 49B/55B VM actions are now exact above. They use player 0x004B8A80,
  resource +0x10; this is distinct from Mother/ASCII state.

- `src/GuiDialogTick.cpp`: exact `gui-dialog-tick` (33B, two REL32 fields).
  A nonzero ExecuteScript result returns 1; otherwise the embedded timer at
  +4 advances through the real ZunTimer::Increment and the wrapper returns 0.
  ExecuteScript's ECX/plain-RET interface is target-reviewed and stays opaque;
  no substitute parser body was added. Original type/spelling and the absent
  wrapper references remain unproved. The explicit span has padding on both
  sides and no interior refs; keep medium boundary confidence.
  Only the new three-TU context was cold-built. Shared inputs did not change.
  Evidence: `.analysis/gui-dialog-tick-canonical.result.json`.
  After edits, replay only `--unit gui-dialog-tick` with the Wine lock.

  The parser at 0x004231F0 has a direct call from GUI Calc at 0x00421CAA.
  Do not assume that caller uses this out-of-line wrapper. Ghidra's sparse
  parser body has 6011 addresses; the inventory's 6204B owner also includes
  physical tails/tables. The wrapper does not prove parser reconstruction.

- `src/GuiOverlay.cpp`: exact `gui-overlay-callback` (10B, one REL32).
  The real 1750B overlay source supplies the private EBX body interface
  naturally. The body remains 1741B/420 instructions versus 1750B/423;
  canonical `gui-overlay-draw` rejects its complete extent before 86 fields.
  No body credit. The source restores the text state, uses real queue/VM/
  duration APIs and copies color alpha, not font. Full observations, failed
  natural variants and private evidence are in the last knowledge section.

  Only six affected families were cold-built: the new overlay family,
  three expanded registration families and the two shared-header consumers.
  All ten units passed (new callback plus nine existing). Four affected
  frontiers were compared separately: overlay 1741/1750, draw 137/138,
  resource initialization 301B with its existing field-offset failure,
  shutdown 788/749. None gained exact credit. Evidence:
  `.analysis/gui-overlay-affected-replay.log` and
  `.analysis/gui-overlay-canonical-owner-sizes.txt`.

  After changing only the overlay, replay its four real-source families:
  `flock .analysis/wine-build.lock scripts/repo-python scripts/replay-exact-units.py --source src/GuiOverlay.cpp --source src/GuiDrawing.cpp --source src/GuiConstruction.cpp --source src/GuiResources.cpp`.
  A shared GuiStageCleanup.hpp edit additionally requires GuiLifecycle.cpp,
  GuiStageCleanup.cpp and GuiScriptEvents.cpp. Then compare the affected frontiers explicitly.
  Packed-alpha reference, named timer-ID pointer and whole-color-value
  variants all left 1741B; keep the simple source. Original color operations
  and alias knowledge remain a source question; do not add barriers or hints.

  Fresh bounded reviews are in `.analysis/gui-small-remaining-review.txt`,
  `.analysis/gui-small-4231c0-span.txt` and
  `.analysis/gui-small-425a10-span.txt`. The 33B wrapper is now exact above;
  the remaining getter and squared-distance candidates are the next scope.

- `src/AsciiNumber.cpp`: exact `ascii-number-with-commas` (270B, twelve
  fields). The cold context uses real AsciiInf.cpp; a natural member UDT
  return recovers result ESI, value ECX and stack position with RET 4.
  The old cbf-format-comma record is replaced, not duplicated: its probe
  CbfSetText used a synthetic body and incorrect output API. Old files/results
  remain unchanged. Explicit-output and free-value-return candidates were
  280B and 276B; keep the natural member-return form. Evidence and commands
  are in the final knowledge section. Shared ASCII inputs did not change.
  The new overlay now makes four GUI families real consumers of this source.
  After a formatter edit replay AsciiNumber.cpp plus GuiOverlay.cpp,
  GuiDrawing.cpp, GuiConstruction.cpp and GuiResources.cpp.

  The overlay source copies VM color **alpha** at +0x3F3 into
  AsciiInf color alpha at +0x1C84F. The previous knowledge note incorrectly
  called this a font byte. Real font is at +0x1C854. The attested full span,
  constants and formatter review are under `.analysis/gui-overlay-*`.

- `src/GuiDrawing.cpp`: exact `gui-draw-callback` (10B, one call field).
  Real AnmVm::Draw and the owned VM arrays recover the registered ECX entry
  and EBX body call naturally. `gui-draw` at `0x004225F0` remains 137B against
  138B; the final scalar draw loads/pushes manager via EAX instead of ECX
  around the VM LEA. The full extent comparison fails before seven observed
  fields. Keep the whole owned extent; do not add padding.

  The old `cbk-gui-draw` exact claim is withdrawn: its probe renderer uses
  four GetTickCount calls and volatile sink arithmetic. Old source/results
  are preserved, but this is not valid natural-source evidence. Adding the
  real 10B callback while removing 138B gives -128 exact bytes and no net
  function-count change. Both source forms, known failures and evidence are
  in the final GUI draw knowledge section.

  Named argument captures, a manager-first inline forwarder and alternate
  probe call sites did not recover the missing byte. Keep the direct real
  VM API and the registered-only body caller. The renderer and drawing
  callback are now in both existing registration contexts; all three exact
  consumers passed their scoped cold replay. No shared source/header changed,
  so the other five stage/lifecycle units were not rebuilt.

  After changing only this source, replay its callback and the three real-source
  consumer families with:
  `flock .analysis/wine-build.lock scripts/repo-python scripts/replay-exact-units.py --source src/GuiDrawing.cpp --source src/GuiConstruction.cpp --source src/GuiResources.cpp --source src/GuiOverlay.cpp`.
  Then compare `gui-draw` and `gui-resource-initialize` explicitly; both remain
  expected frontier failures. The next source question is the real renderer/
  caller context for the final manager/VM argument preparation. The paired
  1750B overlay draw and its 10B callback have fresh target evidence in
  `.analysis/gui-overlay-draw-review.txt` and the complete untruncated
  `.analysis/gui-overlay-draw-span.txt`; use the complete span when changing
  that source. Its callback at `0x00422D80` is now exact. The
  ordinary review is truncated; the explicit span decodes all 1750 bytes.
  Its six callees and initial unknown GUI fields are listed in the final
  knowledge section. It formats/enqueues ASCII text and returns 1.

  The existing 7B calc callback remains a natural opaque-call comparison;
  its probe contains no synthetic GdGuiCalc body. New attested bytes in
  `.analysis/gui-calc-callback-abi-bytes.txt` confirm the push-ECX/call/return
  wrapper and support the core's one-stack-pointer/RET-4 interface. Keep
  that existing credit and avoid duplicating it when modernizing its view.

- `src/GuiResources.cpp`: new `gui-resource-initialize` frontier (301B),
  with all sixteen target fields recorded. The strict comparator rejects
  the score-field offset: candidate +266 versus target +272. The whole
  primary PDB contribution is 301B/88 instructions; three normalized
  scheduling differences remain at the final timer reset. No exact credit.
  Keep the simple inline reset and existing aggregate score view. Assignment
  swaps, float setters, nested/by-value helpers and a combined creation TU
  did not solve this; private logs and failed snapshots are in the final
  knowledge section. Do not repeat those variants without new evidence.

  `gui-dialog-trace` is the complete exact 1B release logger at `0x00425BD0`.
  Its sole caller pushes format/path; the empty ellipsis-only source keeps
  those pushes naturally and replaces the old no-argument GdNoOp view once.
  The format bytes are confirmed as `%s load Skip\n`. The header now names
  +0x5904 as a resource pointer, +0x58FC as a score snapshot and two -1 fields.

  Five stage/lifecycle owners and the two construction owners all passed
  scoped cold comparison. The construction context now includes the real
  resource source and runtime callers. For changes only to GuiResources.cpp,
  rebuild its family plus GuiConstruction, GuiDrawing and GuiOverlay; header
  changes additionally affect GuiLifecycle/GuiStageCleanup/GuiScriptEvents.

  Next useful command for this frontier:
  `scripts/repo-python scripts/compare-linked-function.py --unit gui-resource-initialize`.
  Its current field-offset rejection is expected. The real draw source and
  callback are now the exact/frontier pair above; the old synthetic 138B
  draw claim has been withdrawn. The resource family now includes that real
  callback/renderer and retains its complete extent and field-offset frontier.

- `src/GuiConstruction.cpp`: exact `gui-initialize` (121B, twelve fields)
  and `gui-create` (146B, seven fields). Net new credit is 121B. Real ANM
  loading and runtime preload/Chain callers preserve the private interface;
  an all-constant context specialized arguments, and an opaque LoadAnm body
  chose EAX instead of ECX. Keep the established support profiles and real
  implementations. The original no-argument initialization declaration was
  rejected after callee review; do not restore it. Full evidence and failed
  contexts are in the final GUI knowledge sections.

  Construction proves size 0x5A40, owner flags +0 and timers at +0x58E0/
  +0x5A08. The new constructor remains 186B versus 184B with the current
  storage view wrapping AnmVm construction. Its 12B wrapper is not the original
  116B callback. Do not replace the old Cbg constructor exact record yet.

  The resource initializer is now implemented as the frontier above. The
  expanded real-source context passed both complete construction owners and
  all their fields in `.analysis/gui-resources-construction-consumers-replay.log`.
  Replay this family when its real resource dependency changes:
  `flock .analysis/wine-build.lock scripts/repo-python scripts/replay-exact-units.py --source src/GuiConstruction.cpp`.

- `src/GuiLifecycle.cpp`: exact `gui-clear-dialogue` (381B). Three 0x54-byte
  row records plus the real indexed setter recover the final store order;
  direct stores, repeated ORs and bit-fields hoisted the OR too early.
  `gui-clear-row-state` (15B) and `gui-vm-storage-dtor` (34B) replace older
  views without new credit. Both changed-header consumers, GUI dialog destroy
  and stage cleanup, passed scoped cold replay. Only two affected contexts
  were cold-built. See the final knowledge sections for evidence.

- `gui-shutdown`: complete 749B target, current 788B PDB contribution.
  The recipe records 45 target fields; canonical comparison rejects its
  extent before replaying them. Four target unwind groups are confirmed:
  two arrays of eight VMs and two inline VMs, all using callback `0x00403090`.
  The new real members generate these cleanups; register allocation,
  post-return child-path placement and scalar EH-state updates remain wrong.
  Keep the entire owned tail. No destructor credit.

  Avoid repeating the retired separate VM TU, bit-field, pointer-loop or
  `throw()` experiments. The real creation factory and its failure cleanup
  are now modeled and still leave 788B. The real VM owning type and scalar cleanup states
  remain the useful destructor questions; keep the complete post-return tail.
  The new layout's scoped canonical comparison still rejects 788B against
  749B in `.analysis/gui-shutdown-after-construction-layout.json`.

- `src/GuiStageCleanup.cpp`: exact stage cleanup (136B), dialog destroy
  (94B) and row setter (15B). The family now includes the real lifecycle
  callers and keeps its primary non-EHsc profile. All three complete owners
  and fields passed cold comparison after the row/member layout change.

- `src/PauseVmCreation.cpp`: exact `pause-vm-create-if-missing`, 79B.
  Real MotherAsciiState/AnmResource/AnmId types give the incoming x slot reuse
  naturally on the first candidate. The real MotherCallbacks context and
  its runtime CreateVm caller preserve the private interface. Shared inputs
  are unchanged; only this new family was cold-built. See the last knowledge
  section for the complete owner/field evidence.

- `src/LowFpuWaveB.cpp`: fixes play-time accumulation at `0x00427420` to
  hundredths (`100.0`) and a nonnegative delta (`>= 0.0`). Complete target
  review and constant bytes prove both corrections. New frontier
  `game-play-time-accumulate` gives 106B versus the aligned 119B target;
  canonical comparison rejects the extent before its eight field bindings.
  The real exact clock body does not recover this frame. All six existing
  exact consumers across LowFpuWaveB/OpusWave20 passed scoped cold replay.
  No new exact credit for this owner. See the final knowledge-base section.

- `src/TitleConstruction.cpp`: exact `title-create` and `title-constructor`.
  Net new credit is 106B; the existing 201B constructor owner is replaced,
  not duplicated. TitleInf now embeds the observed menu/timer/thread members
  and uses a real virtual size getter. Existing shared implementations are
  unchanged. The expanded header's only existing consumer is `title-shutdown`.
  See the final knowledge-base section for canonical evidence and the
  original callback's plain-RET/address-registration finding.

- `src/TitleShutdown.cpp`: `title-shutdown` remains a complete 609B target
  frontier, with a 730B candidate and 37 unpassed target fields. The expanded
  header was cold-replayed in its existing context: the PDB owner is still
  730B and the comparator rejects the extent before field replay. The new
  real construction/caller context also leaves the destructor at 730B.
  Keep the current source; do not repeat the isolated helper/profile variants.

  Next inspect game shutdown at `0x00426430`, the remaining missing owner
  in the Mother scene-exit context. Its complete 1233B target is in
  `.analysis/game-shutdown-span.txt`; provisional decompilation is in
  `.analysis/game-shutdown-decompile.c`. The next useful command is
  `sed -n '1,220p' .analysis/game-shutdown-decompile.c`; cross-check private
  callee arguments against the attested instructions, not Ghidra's extraout
  ECX pseudo-parameters.

- `src/MotherExit.cpp`: new `mother-exit-scenes` frontier at `0x00433ED0`,
  166B vs 168B. Six owners are destroyed in target order. Explicit pointer
  destruction removes the extra pointer moves, but the target saves EBX
  at entry and has a separate PUSH/POP ECX slot. Candidate saves EBX only
  around ending cleanup. Complete canonical extent comparison rejects it.
  ReplayWave1.cpp/hpp are now tracked, unchanged context inputs; their
  owners have no new exact credit. See the last knowledge-base section.

- `src/MotherShutdown.cpp`: exact `mother-shutdown`. Real ThreadInf and VM
  extra-data ownership reproduce EH and implicit member destruction. Known
  unlink stays behind its observed ECX-chain/EDX-entry interface; exposing
  either implementation let LTCG swap those inputs. Only the new canonical
  context was cold-built. See the final knowledge-base section for evidence
  and the rejected nearest-public EH binding.

- `src/MotherCallbacks.cpp`: exact Draw at `0x00433510`, calc entry at
  `0x004335B0`, draw entry at `0x004335C0`. Real AnmVmScript binding and a
  runtime CreateVm caller preserve the observed API; named AnmId locals and
  an inline ensure-if-missing helper recover the stack slots/result reads.
  Existing shared source and headers are unchanged. Only this new family
  was cold-built. See the last knowledge-base section for failed contexts.

- `src/OpusWave23.cpp`: exact `mother-startup`. Existing natural source was
  unchanged; the small real Chain/ThreadInf context gives the saved EDI zero
  and complete 245B target. The older large context was 248B. The new probe
  uses ordinary calls with no forced address escape or fake callee. No shared
  executable input changed; only the new context needed cold comparison.

- `src/SceneFlash.cpp`: exact `scene-flash-30`. Creates the real type-2,
  30-frame effect and updates the captured owner's timer/flags. The real
  SetCurrent body inlines with the target store order; manually expanded
  timer stores left three normalized differences. No shared executable
  input changed, so only this new context needed a cold comparison.

- `src/BgmTrackLookup.cpp`: `bgm-track-lookup` at `0x00457C40` is a 205B
  frontier against the complete 223B target. Real SmwSoundMgr/SmwTrackInfo
  layouts recover slash/backslash selection and the record scan. The target
  has two cookie epilogues; VC10 selects zero/index arithmetically and merges
  the epilogues. Both if orientations and a switch give the same result.
  The canonical comparator rejects the complete extent; no exact credit.

- `src/ScreenEffectFactory.cpp`: exact Create at `0x004572B0` and ResetTimer
  at `0x00457320`, including all four linkage fields. Ordinary allocation,
  implicit timer construction, memset and real Start give the 79B factory;
  inline Initialize/reset gives the 59B timer owner. The shared layout now
  names flags +0 and state +0x2C. All 11 existing exact consumers passed
  scoped cold replay across OpusWave10/19/22 and ScreenShakeB contexts.

- `src/ScreenShakeB.cpp`: exact `screen-shake-b-calc` (352B). Decay uses
  unsigned addition before float conversion, while phase comparisons remain
  signed. Real Chain callback registration preserves ECX; a direct-only
  probe instead let LTCG choose a private argument register. Existing Rng
  and ZunTimer support and their profiles are unchanged. See the final
  knowledge-base section for measured failures and target field evidence.

- `src/BgmFadeDispatch.cpp`: new `bgm-fade-dispatch` frontier at `0x00436100`,
  226B vs the complete 243B target. Calls the real four CSoundView fade methods
  in mode order 1/2/4/3, using their original `/O2 /Oy- /GL` context. Target
  counters use load/dec/store and literal zero mode resets; the candidate
  promotes zero/minus-one into saved registers. Larger real caller context
  and explicit counter captures did not solve this difference.

- `src/JoystickMerge.cpp`: new non-exact 812B input-owner frontier at
  `0x004689E0`. Uses SDK packet types and the tracked InputState/JOYCAPSA/
  Supervisor layouts. The target's positive-Y test accounts for POP EDI;
  older candidates incorrectly used X. Native initialization confirms nine
  binding words at InputState+0x234. Logger EAX preservation, aligned-frame
  ownership and remaining register allocation still need explanation.

- `src/StartupShortcut.cpp`: source-present frontier `startup-shortcut-check`
  at `0x00455DD0`, 353B vs the complete 355B target. Corrects the old candidate's
  title-dependent flag update: clear 0x40 for any non-null startup title,
  otherwise set it. The unwanted aligned ESP frame remains; adding the real
  timing caller did not remove it. Real Win32SysWave/FileSystem support and
  their profiles are unchanged. See the final knowledge-base section.

- `src/EclVmRestart.cpp`: exact `ecl-bank-restart-boss-dead` at `0x0041E460`
  and `ecl-bank-restart-boss-escape` at `0x0041E530`. Each walks eight VM
  slots at +0x5C, resets the +0x1434 timer, frees asynchronous contexts/nodes,
  calls the real Reset, then binds its target string. Real LowFpuWaveA and
  EclVmHelpers support retain their established profiles. No shared input
  changed; one cold build compared both complete owners and all fields.

- `src/StageFogStep.cpp`: new complete 735B frontier at `0x004068F0`.
  Its 0xD4 frame, 254 instructions and 16 linkage fields are recovered;
  eight normalized instruction differences remain at two x87 addition sites.
  Inline real fog operators, an outer result object and repeated double
  Hermite expressions reproduce the main structure. No exact credit.
  See the final knowledge-base section for measured failed variants.

- `src/MotionPopupHelpers.cpp`: `bullet-move-reset-timer` is exact at
  `0x0040B970` (206B), including both game-speed DIR32 fields. The real
  ZunVec3 add-assignment and inline timer initialization reproduce x87 order
  and the private EAX receiver naturally. Only this new context was cold-built.
  `numeric-popup-show` at `0x00444010` remains a source-present frontier:
  206B candidate vs 210B target; strict comparison rejects the complete extent.
  Negative-first and explicit-label variants were worse (215B). See the final
  knowledge-base section before trying the same source shapes again.

- `src/AlignedTextDraw.cpp`: exact script-test Draw (516B, `0x00444A80`),
  sound-test Draw (220B, `0x00443810`), FPS Draw (215B, `0x0041FA90`).
  Reuse the whole formatted-text probe and the real AsciiAlignedText/AsciiInf/
  ZunTimer support. Sound uses a source switch; FPS needs distinct positive,
  null and hidden-mode return paths. Its two 10B draw entries are now exact
  too (`0x00443900`, `0x00444CA0`), using natural callbacks forwarded to Draw.
  One cold rebuild verified the new entries and re-compared the three existing
  Draw bodies in the same family. See the final knowledge-base section.

- `src/TransitionProgress.cpp`: four helpers (44/44/44/50B) passed canonical
  cold comparisons. Separate real easing support removes an extra stack slot;
  directly returning the conditional expression preserves the final float
  conversion on both paths. The existing integer Step context was restored
  and its valid-receipt strict comparison passed without a cold rebuild.
- `src/StageValueHelpers.cpp`: 95B timer setter at `0x00407980` passed canonical
  cold comparison. The 69B local-static coordinate helper in the same file
  remains a frontier: its private point/guard have no public MAP bindings.
  Do not bank the diagnostic nearest-public-symbol proposal for its fields.

- `src/AsciiAlignedText.cpp`: `0x00401900` (108B), full canonical cold
  comparison passed. Formats with vsprintf, creates text, and unconditionally
  sets the last entry's alignmentX. Real AsciiInf/ZunTimer support; shared
  sources unchanged. Unit: `ascii-create-aligned-text-format`.

- `7457276`: four StageFog operators/constructor, +240 authored exact bytes.
  New primary `src/StageFogOperators.cpp`, existing StageInterp probe unchanged.
  Keeping `PackRgba` opaque produces the target ESI result pointer naturally;
  compiling its real body alongside these operators instead gives ECX and
  owners two bytes short. Original TU partition remains unknown. Do not link
  this isolated diagnostic TU together with `StageInterp.cpp` in a product.
- `1ecdf22`: four ECL argument decoders, +200 authored exact bytes, in
  `src/EclArgDecode.{cpp,hpp}` and `probes/ecl-arg-decode-context.cpp`.
  All four canonical cold complete-owner and relocation comparisons passed.
  Real `EclVmHelpers.cpp` support keeps its existing `/O2 /Oy- /GL` profile.
  Float decoders require a conditional return expression: an if/assignment
  version wrongly skipped the common float round-trip on its false path,
  despite a zero normalized diagnostic diff.
- Integer transition step `0x0045D6C0`, +335 authored exact bytes, in
  `src/TransitionSteps.cpp`; canonical cold full-owner/field comparison passed.
  Capturing duration in an inline timer setter and delaying the integer cast
  until after the full sum gives the target code naturally. Vec3/Vec2/float
  instantiations in that file remain non-exact; see the final knowledge-base
  section for their measured differences and the bounded diagnostic command.
- The constructor and two VM-view decoder owners have no incoming references
  in Ghidra; their reviewed boundaries retain medium confidence.

Details, failed approaches and private evidence paths:
[knowledge base](KNOWLEDGE_BASE.md#stagefog-operations-require-an-opaque-packrgba-boundary-2026-11-30)
and its following ECL section. No shared executable inputs changed in these
batches, so only the new canonical contexts needed cold comparisons.

Rebuild only when these contexts change:

```bash
scripts/repo-python scripts/replay-exact-units.py --source src/StageFogOperators.cpp
scripts/repo-python scripts/replay-exact-units.py --source src/EclArgDecode.cpp
scripts/repo-python scripts/replay-exact-units.py --unit transition-step-int
scripts/repo-python scripts/replay-exact-units.py --source src/AsciiAlignedText.cpp
scripts/repo-python scripts/replay-exact-units.py --source src/TransitionProgress.cpp
scripts/repo-python scripts/replay-exact-units.py --source src/StageValueHelpers.cpp
scripts/repo-python scripts/replay-exact-units.py --source src/AlignedTextDraw.cpp
scripts/repo-python scripts/replay-exact-units.py --source src/MotionPopupHelpers.cpp
scripts/repo-python scripts/replay-exact-units.py --source src/EclVmRestart.cpp
scripts/repo-python scripts/replay-exact-units.py --unit screen-shake-b-calc
scripts/repo-python scripts/replay-exact-units.py --source src/ScreenEffectFactory.cpp
scripts/repo-python scripts/replay-exact-units.py --unit scene-flash-30
scripts/repo-python scripts/replay-exact-units.py --unit mother-startup
scripts/repo-python scripts/replay-exact-units.py --source src/MotherCallbacks.cpp
scripts/repo-python scripts/replay-exact-units.py --unit mother-shutdown
```

## Next useful work

Continue the complete Calc frontier. Its target has a 0x44 frame, while the
shared-buffer source still has 0x4C; the persistent/temporary geometry
lifetimes and mode-one scheduling remain the useful investigation. Keep the
live float buffer, real Rng/VM support and full 1831B extent including its
gap. A same-size rectangle helper still has wrong field offsets. Rebuild only
`--unit scene-calc --unit scene-mesh-set-rectangle` with the Wine lock, then
compare both owners explicitly. Commands/failed forms are in the latest
knowledge section. Draw at 0x004041A0 remains source-absent; no body credit
follows from the two exact jump entries.
The 0x00404AD0 wrapper is unreferenced and its incoming receiver remains
unsettled; do not force an ABI merely to match its twenty bytes.

For the frame frontier, the scene destructor is now exact and present in
the link. Inspect the remaining redundant transition null test and effect
factory priority/type interface before changing source; deleting the typed
owner alone leaves 1221B. Use the lifecycle/frame commands above and compare
the full frame explicitly. For player options, do not repeat the two failed
return-assignment forms without new target or compiler evidence.

For `mother-exit-scenes`, inspect the actual game/title destructor contexts
before changing source or compiler settings. Missing callee alignment is a
hypothesis for the extra stack slot, not a reason to insert padding. Build
only this frontier after edits with
`flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit mother-exit-scenes`,
then run `scripts/repo-python scripts/compare-linked-function.py --unit mother-exit-scenes`.

Mother shutdown is now exact in its own natural context; the older EhBatchB
placeholder view is preserved. The `0x00443040` call writes `scoreth128.dat`
before the score state is deleted; its observed interface returns an integer
with no arguments. Inspect that call's full physical span
with `scripts/repo-python scripts/ghidra.py query .analysis/score-save-span.txt review_span 0x00443040 0x00443386`
if working on the score-save owner itself. Knowledge grants no exact credit.

For BGM fade dispatch, the small real-method caller is the maintained source.
Expanded logic and the whole CSoundManager probe did not improve its codegen.
The original shared sound sources are unchanged; do not rebuild their existing
exact family for this new frontier. After editing it, use
`flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit bgm-fade-dispatch`
and `scripts/repo-python scripts/compare-linked-function.py --unit bgm-fade-dispatch`.

For joystick merge, keep `/GL` in the owner and the real normal DebugLog.cpp
boundary. Do not repeat the empty-LTCG-logger or same-TU normal diagnostic:
both remove the target call. The known input object has nine bindings, not
an isolated five-word global. Target observations and failed commands are
in the final knowledge-base section. After a source edit, build only
`joystick-merge-input` with the Wine lock, then run its linked comparator.

Startup shortcut detection is a concrete source/context frontier, not a compiler
flag search. The normal diagnostic has no eight-byte alignment; `/GL` adds it.
The real WinMain caller is itself aligned, but modeling its subsequent
GetElapsedSeconds call did not change the candidate. The private timing probe
and both measured logs are retained. A more complete caller/source explanation
is needed before further alignment experiments.
After a source change, build only `startup-shortcut-check` with
`flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit startup-shortcut-check`,
then run `scripts/repo-python scripts/compare-linked-function.py --unit startup-shortcut-check`.

The StageFog Step candidate now isolates two remaining issues: in mode 7
the target loads end.f0 before copying start; in mode 17's velocity update
the target loads end.f0 before velocity.f0. Keep natural C++; do not use
volatile/register hints to force those loads. Its complete canonical frontier
is `stage-fog-step`, separate from the existing exact StageInterp and fog
operator contexts.

After editing that candidate, rebuild and compare only its frontier:

```bash
flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit stage-fog-step
scripts/repo-python scripts/compare-linked-function.py --unit stage-fog-step
```

The current strict result is an expected mismatch, not an accepted unit.

`numeric-popup-show` has the target digit loop, field accesses and private
position-pointer convention, but the target outlines its negative sentinel
after the main return and branches back to count=1. The current positive-first
source keeps it inline; explicit C++ labels did not persuade VC10 to outline it.
Its frontier recipe shares the exact movement context. Do not crop the owner
or count a normalized diagnostic diff as acceptance.

The transition candidates are now a concrete frontier: Vec3 has the target
783B size, Vec2 has 607B but a larger frame, and float is 336B vs 332B.
Continue their source-shape investigation with the `TransitionSteps` command
at the end of [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md). A private scalar-double
expression experiment is retained under `.analysis/transitionsteps-float-double.cpp`;
its casts left the 336B code shape unchanged, so do not repeat that approach.
The 607B sibling at `0x0041EB00` still needs a distinct source type identity.

`Pbg::MemFile::Seek` is a concrete 112B-vs-107B frontier in the complete
real class TU. Its original source is restored; explicit shared failure labels
made it worse (119B). The existing normal-COFF frontier also rejects 112B,
so do not vary its compiler profile. A new small probe and the final knowledge-base
section retain the exact command and target vtable evidence.

For another context, re-run `scripts/repo-python scripts/wip/ctx.py`.
The 735B StageFog interpolator at `0x004068F0` is a candidate for the
opaque-packer finding, but its timer/private-call conventions and source
shape still need verification. ANM rectangle targets `0x004620E0` and
`0x004626B0` contain `fsincos`; do not force them with inline assembly.
`JumpToSub` is still non-exact (28B size matches but six instruction
shape differences); its bounded negative result is in the knowledge base.

Use [scripts/wip/README.md](../scripts/wip/README.md) for the short
analyze/edit/build/compare/bank loop. Only strict canonical comparisons may
enter `matches.csv`. The knowledge-base frontier table preserves previous
near matches. The 18,784B enemy dispatcher, 13,604B ANM dispatcher and
7,453B ECL dispatcher remain non-exact.

## Preserved work

The pre-existing modified `src/EclVmRun.cpp`, `src/EclVmRun.hpp` and
`probes/ecl-vm-run-context.cpp` remain untouched. Many older untracked TUs
and probes also remain in place, including `OpusWave03` and the older
`opus-wave23-context.cpp` (the OpusWave23 source is now tracked and exact).
Inspect `git status --short --branch` before continuing; never discard them.
Private target, Wine prefix, analyzer project, `.analysis/` evidence and
`build/` outputs remain local. Do not run `git clean -fdx`.
