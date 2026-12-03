# TH128 reconstruction handoff

The reconstruction is incomplete. Recent local checkpoints match the
Chain shutdown entry, ANM draw-buffer reset and shutdown error-log flush.
Exact totals come from the ledgers.

## Start here

Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md),
[Oracles](ORACLES.md) and [shared tools](SHARED_TOOLS.md). Inspect the worktree
before editing:

```bash
git status --short --branch
git diff --stat
```

[PROGRESS.md](PROGRESS.md) is generated from the canonical ledgers. Source
presence, private candidate passes and successful commands do not add canonical
exact credit. The previous factory/startup source checkpoint `16dcc6c` was
pushed and remote-verified; do not infer remote state for newer local commits.

A new agent must run these once before target-dependent work; the previous
agent's completed preflight is not a new session's preflight:

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Only target: ignored `resources/th128.exe`, **752640B**, SHA-256
`ba515750ece845b56640fe440592fc39ebb7bdd1ed87c541b67a19b148e767d4`.
Use VC10 RTM **cl 16.00.30319.01 / link 10.00.30319.01**, retain `/GL`
ownership and use attested `scripts/ghidra.py` for analysis. Keep compiler and
Ghidra serial, one CPU at nice 10; Ghidra uses a 768 MiB heap. Preserve this
game's Wine prefix, analyzer project and Java cache.

## Verified source checkpoint

`DebugPoolConstruction.cpp/.hpp` supplies the complete **197B factory** at
0x00408450 and **247B startup** at 0x004081C0. Recipe IDs
`eba-create-bullet-mgr` and `ow22-bullet-manager-init` are retained with new
source/symbols. Both use the real pool/entry model and direct ChainElem
registration; their migrated contexts do not use the old fabricated probe.

The affected **13 owners / 1758B / 138 fields**, five cold families, all
pass. This preserves existing exact credit rather than counting 444B twice.
Evidence: `.analysis/bullet-pool-construction/canonical-results.json`,
`canonical-replay.log` and `final-context-replay.log`. The latter rebuilt only
the two owners affected by the final probe lifetime correction.

Menu construction/destruction, bullet-entry lifetime, both pool destructors
and both global release entries are also exact in their respective recipes.
Older definitions remain for unchanged consumers; they are not the migrated
owners' canonical primary sources. Original TU partition and native product
closure remain unresolved.

The **19B helper at 0x00408520 is unaccepted**. Actual construction context
still emits a 31B generated deleting helper. Explicit null-check then delete
also leaves it at 31B. Those controls are recorded in the knowledge base;
do not repeat them unchanged or author a pointer-return imitation.

## Bullet-pool frame work

`src/BulletPoolFrame.cpp` has exact owners `bullet-pool-update` (281B at
0x00408D50) and `bullet-pool-calc` (40B at 0x004091A0). The old recovery patch
is historical; do not reapply it. Read the knowledge note and local evidence
in `.analysis/bullet-pool-frame/`. The shared `BulletFrame.hpp` consumers are
listed in `affected-scope.json`. The individual 1804B `bullet-frame-update`
remains a frontier even though its caller is exact.

For work confined to the two pool-frame owners:

```bash
nice -n 10 scripts/repo-python scripts/replay-exact-units.py \
  --unit bullet-pool-update --unit bullet-pool-calc
```

`src/BulletPoolDraw.cpp` has the exact `bullet-pool-draw-callback` (29B at
0x004091D0). Its real callee `bullet-pool-draw` (416B at 0x00408E70) is a
frontier in the same family. The single-layer renderer (387B at 0x00409010)
is a separate owner. Target evidence: `owner-review.txt`, `callback-spans.txt`
and `draw-constants.txt` in `.analysis/bullet-pool-frame/`. Both renderers
use x + 128 + 192, y + 16 and float pi/2; their target VM draw calls pass the
VM in EAX and manager on the stack. Preserve the physical loop alignment.

```bash
nice -n 10 scripts/repo-python scripts/replay-exact-units.py --unit bullet-pool-draw-callback
```

## Enemy script and volley follow-up

`src/EnemyScriptArgs.cpp` has exact int (16B at 0x0041E0C0) and float
(14B at 0x0041E110) value readers and the float destination reader
(98B at 0x0041E120). The integer destination helper at 0x0041E0D0 has a
private 61B candidate with two ordinary differences; see
`.analysis/nearby-leaves/` and the knowledge note. The 147B volley at 0x0040A8F0 remains a private
151B candidate; `.analysis/bullet-ex-followup/NEXT.md` records the result.

## ASCII startup and callbacks

`ascii-startup` (482B at 0x004010B0) matches all 21 linked fields and
registers the four exact `AsciiChainCallbacks` entries. The layer-0 entry
had a false CRT signature with its only call masked. `ascii-release-global`
(28B at 0x00401560) and `ascii-draw-layer1` (104B at 0x00402590) also
match in their own families. The resource-side sprite binding fixes
argument scheduling in startup; do not substitute the VM-member alias.
Evidence: `.analysis/ascii-startup/` and the knowledge base.

`ascii-startup-factory` (69B at 0x004014F0) and its generated
`ascii-startup-scalar-delete` (18B at 0x00401540) both match. Their family
uses normal COFF for the VM constructor; startup keeps a separate LTCG
reset context. The original vtable holds `GetStructSize`, not the
destructor. Adjacent frontiers: popup update at 0x00402890 (360B; see
`.analysis/ascii-popup-update/NEXT.md`) and consolidation of the 140B
constructor / 583B destructor into the startup class. Existing exact
recipes for both are unaffected. For edits to the startup layout:

```bash
taskset -c 0 nice -n 10 scripts/repo-python scripts/replay-exact-units.py \
  --unit ascii-startup --unit ascii-startup-factory --unit ascii-startup-scalar-delete
```

## ANM and player storage

`anm-reset-and-bind` (34B at 0x00403000) matches, but its VM reset callee
(345B at 0x00402EA0) does not. Private field-complete trials match the
size and the save/memset prefix; review the remaining x87 and state-store
scheduling before changing shared `AnmVm.cpp`. Evidence and source trials:
`.analysis/anm-reset-bind/`. A change there needs the known consumer scope.

`player-storage-vector-ctor` (32B at 0x00403160) is compiler-generated,
using the two exact empty element constructors at 0x004030C0 / 0x0043E430.
The old 0x004030C0 ASCII self alias was migrated, not counted twice.
The 284B player constructor at 0x0043A400 has an equal-sized candidate
but differs in exception-state scheduling and alignment.

`gui-dialog-has-name-vm` (49B at 0x0043A3C0) matches in its own family.
To recheck only the new helpers without changing their dependencies:

```bash
taskset -c 0 nice -n 10 scripts/repo-python scripts/replay-exact-units.py \
  --unit anm-reset-and-bind --unit player-storage-vector-ctor \
  --unit player-storage-item-a-ctor --unit player-storage-item-b-ctor \
  --unit gui-dialog-has-name-vm
```

## Player option work

Five integer pair operations match in the `PlayerOptionPairCopy` family.
The fixed-point converter and primary VM ID getter match in separate
recipes under `.analysis/player-orbit-leaves/`. The three 8B option
update wrappers match with their real callees; the 252B wrapped-orbit
and 495B orbit bodies do not. Next relevant replay:

```bash
taskset -c 0 nice -n 10 scripts/repo-python scripts/replay-exact-units.py \
  --source src/PlayerOptionDispatch.cpp
```

The aligned-frame angle leaves and the two reversed ADDs in the 61B
integer operand destination remain private, not exact.

## Menu UI animation and render state

`menu-anm-create-vm` (181B at 0x0043A0B0) matches. Initializing the
returned ID before clearing VM mode bits is significant. Allocation and
UI-tail registration remain frontier callees. The latter is still
118/124B even with the real menu caller and with inline sequence or
ID-assignment grouping. See `.analysis/anm-list-register/`.

The two 54B depth-write toggles and 45B generic render-state wrapper
are exact. Their context includes a genuine dynamic-manager sprite flush
to avoid singleton specialization. The CRT `localtime64` and `gmtime64`
archive identities were corrected by replaying both call fields; only the
two separate 10B application forwarders add codegen credit.

```bash
taskset -c 0 nice -n 10 scripts/repo-python scripts/replay-exact-units.py \
  --unit menu-anm-create-vm --source src/AnmDepthWriteState.cpp
```

## Supervisor and loading screen

The loader stop, both Supervisor lock-lifecycle routines, and the 1B
retail scene/screenshot trace at 0x004360F0 match. The two 267B
loading-screen startup entries and the 92B cancel function match using
a contiguous three-ID array. The startup addresses have separate primary
PDB owners; their original source relationship remains unresolved.
The Finish context is unchanged. See `.analysis/loader-neighbors/`.

The scene calc callback (169B at 0x00433650), first draw callback
(329B at 0x00433700), and five later draw callbacks (375B from
0x00433990 through 0x00433B1B) match. Replay the latter with
`--source src/SupervisorDrawSceneTail.cpp`. The 723B dispatcher still
differs in register allocation and early exits; the 1324/1356B sound
queue provider is uncredited. The 375B `Apply3DView` still differs at the right.y
multiplication. Include `--unit supervisor-scene-calc` when changing its
dispatcher or sound provider, and `--unit supervisor-draw-scene-start`
when changing the camera provider. The older chain registration recipe
is unchanged. See `.analysis/mother-scene-frame/` and
`.analysis/supervisor-camera-setup/`.

The archive bootstrap (171B at 0x00433B20) and registration initializer
(231B at 0x00433BD0) now match. The preload thread (107B at 0x00457A30)
and slot reader replay together after changes to `SoundEffectSlot.hpp`.
The renderer initializer (490B) is down to 17 ordinary byte differences:
the first position copy still precedes the last zero UV store. See
`.analysis/supervisor-registration/` before trying new controls.

The draw-buffer reset (56B at 0x0045EF20) and shutdown log flush
(102B at 0x004535E0) now match. Replay only `--unit anm-draw-reset-buffers`
or `--unit game-error-flush-log` for those leaf contexts. Both Chain
shutdown entries (124B at 0x00453520 and 135B at 0x00454360) match.
Replay `--source src/SupervisorChainShutdown.cpp` for the pair. Each
EH handler and its two unwind actions were reviewed separately.
The 371B surface-copy body remains open. The isolated 46B Direct3D 9
factory at `0x004552F0` matches; replay `--unit supervisor-direct3d-initialize`.
The no-lock clock at `0x00455270` is still open (130/125B with extra
stack alignment in the candidate). See `.analysis/supervisor-frame-leaves/`.

The 74B vector cross product at 0x00435E70 matches without resolving
D3DX-header versus game origin. The overlay mesh VM factory at 0x00435C70
(168B) separately matches script 85/state 30 setup.
For the last affected mesh owner only:

```bash
taskset -c 0 nice -n 10 scripts/repo-python scripts/replay-exact-units.py \
  --unit scene-mesh-create-overlay-vm
```

## Streaming sound

The BGM reopen-by-name (69B) and selected playback (44B) wrappers, and
DirectSound Play (139B) and Resume (77B), are exact in their own recipes.
Track lookup at 0x00457C40 remains 205/223B; the real ReopenTrack provider
inlines ResetFile in the minimal streaming context, so its older exact
recipe is retained. See `.analysis/sound-bgm-owners/` before changing
the shared sound providers. The sound-test singleton deletion at
`0x00443BE0` matches using the real destructor and explicit `operator delete`.
Its destructor recipe is unchanged; replay `--unit sound-test-destroy-global`
for the new owner.

## ANM arithmetic

The signed RGB subtraction, scale and addition at
`0x0045DF50`/`0x0045DF70`/`0x0045DFB0` match using constructed result
values, with a const member operator for addition. Replay
`--source src/AnmRgbArithmetic.cpp` for all three. The older AnmInterp
context is unchanged. The adjacent 16B XY add matches in its own
`--unit anm-vec2-add-value` context; game versus vector-header origin
is unresolved. See `.analysis/anm-vector-helpers/`.

The frame-change wrapper at `0x0044F5B0` matches with the real Update
provider; the 13,604B interpreter is not certified by this match.
Replay `--unit anm-seek-frame` for the wrapper. The separate 5B render
state tail entry and 4B scalar duration getter match; see
`.analysis/anm-readiness/`. The title child lookup and frame-2/3
interrupt wrappers also match; replay `--unit title-find-child-id` or
`--source src/TitleVmInterrupt.cpp` for the respective owners.
The 128B manager interrupt/update body now has its own
`--unit anm-manager-set-interrupt-and-update` recipe; the real
interpreter is a provider, not a matched body in that recipe.
The four ID-based position/angle setters match in
`--source src/AnmPositionSetters.cpp`. The five ordinary binding
wrappers share `build/match-linked/AnmBindHelpers`; replay the
`anm-helpers-bind-*` units rather than the whole helpers source.
Keep-state binding at `0x004596F0` remains a 291/300B frontier.
Its three wrappers match; `--source src/AnmBindKeepState.cpp` replays
all three without claiming the provider.
World VM update at `0x00466AF0` now matches with a 33-group scratch
table; replay `--unit anm-manager-update-world-vms`. The UI update
and broad ANM core context are unchanged. Draw callback 20 now
matches after clearing both the screen shake and singleton view offsets;
replay `--unit anm-manager-draw-layer-20`. Layer 31 establishes the
primary viewport and matches separately (`--unit anm-manager-draw-layer-31`).
Layer 4 is still open at 126B; its fog-disable sequence differs.

## Replay header and score cleanup

The buffer release at `0x00442D60` and manager deletion at
`0x00443670` match. Replay `--unit score-file-release-buffers` or
`--unit score-manager-destroy`; neither changes the existing score
loader or destructor recipe. Their deleting peers remain open.
The 26B replay data-header constructor at `0x004425A0` matches;
replay `--unit replay-data-header-ctor`. The stage constructor still
has a stack-cleanup scheduling difference.

## Other maintained frontiers

- Debug-menu Update: **1201/1228B**, three merged zero leaves. Draw:
  **688/780B**, merged text/transform paths. Prior source-order controls failed;
  see `.analysis/menu-debug/` and `.analysis/menu-draw/` before new experiments.
- FreezeMask Add/Clear: **308/312B**, all 16 fields pass, but **60/67 ordinary
  differences** remain. Sources and failed controls are in
  `.analysis/freeze-mask-matrix/` and the knowledge base.
- FreezePulse allocating/direct Start and Update remain frontiers. Their
  complete scopes and failures are recorded in `.analysis/freeze-pulse-start/`
  and `.analysis/freeze-pulse/`.
- Shared `ZunTimer.cpp` still has the documented lower-threshold debt and
  legacy noinline/volatile controls. Private natural timer trials are not
  canonical replacements. Repair shared inputs only with their complete known
  consumer scope; do not copy those controls into new source.

The [knowledge base](KNOWLEDGE_BASE.md) retains older findings and failed
approaches as dated snapshots. Canonical recipes/ledgers define current
per-owner status. Exact functions do not establish a runnable native game or
portability. `--source` selects primary owners only; include affected support
and header consumers explicitly.

## Storage and recovery

Cleanup retained the recent menu/pool contexts and four BulletFrame-related
canonical caches. Other generated contexts, the private pool prototype binary
and all `build/wip` outputs were moved into:

`.analysis/archive/retired-builds-handoff-2026-12-03.tar.xz`

The original tar was compared in full against the files before deletion;
the XZ conversion is checked against that verified tar's complete payload.
Generated build storage fell from about 294 MiB to 40 MiB; the archive is
15.4 MiB, for about **239 MiB net reclaimed**.
The archive and private source/evidence are ignored and **not pushed**.
This recovery procedure assumes the same workspace; a fresh clone needs the
private target, tools and any desired local patch/archive transferred separately.

```bash
tar -tJf .analysis/archive/retired-builds-handoff-2026-12-03.tar.xz
tar -xJf .analysis/archive/retired-builds-handoff-2026-12-03.tar.xz \
  --keep-old-files build/match-linked/BulletPoolFrame
```

Storage accounting, archive hash and member/path lists are under
`.analysis/handoff-2026-12-03/`. Older archives remain in `.analysis/archive/`;
inspect their member lists and extract only a needed family. A historical
receipt grants no credit unless its executable inputs and comparison settings
still match. Missing caches require a selective rebuild, not a whole-game replay.

The target, `.tools/`, game-specific prefixes, Ghidra project and
`.analysis/factory-runtime/` Java state are preserved. The original dirty
`probes/ecl-vm-run-context.cpp` and **186 untracked source/probe drafts** also
remain unchanged; their hashes are in `.analysis/core-motion/preserved-work.json`.
Never `git clean -fdx` or prune useful Git history. Documentation/storage
cleanup needs diff review only; do not run compiler/analyzer/full CI for it.
