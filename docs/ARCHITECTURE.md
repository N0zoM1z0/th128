# Observed target and source map

Observations from the attested v1.00a target and the initial Ghidra 12.1.4
inventory. Subsystem names are provisional until their owners are reviewed.

## Image layout

| Section | Address range | Notes |
| --- | --- | --- |
| `.text` | `0x00401000..0x00499C14` | 625,685 bytes |
| `.rdata` | `0x0049A000..0x004AF72D` | 87,854 bytes; import tables, constants, RTTI |
| `.data` | `0x004B0000..0x004DCD87` | 183,688 bytes virtual, 31,744 bytes raw |
| `.rsrc` | `0x004DD000..0x004DE53F` | 5,440 bytes |

The game code occupies `.text` from `0x00401000` to about `0x004708BB`.
After it come the `DirectInput8Create` import stub (`0x004708BC`), about
6.7 KB of DirectInput data-format tables (`0x004708D0..0x0047230F`, most
likely the four VC9 SP1 objects in the Rich header, from `dinput8.lib`) and
110 import stubs (`0x00472310..0x004725A3`). The static CRT starts at
`0x004725A4`. The end of `.text` holds 57 exception-unwind funclets
(`0x00499040..0x00499940`), static initializers (`0x004999B0..0x00499B30`)
and atexit destructors (`0x00499B40..0x00499C14`).

A `std::string` instantiation cluster from the VC10 headers sits at
`0x00452D50..0x004534EA` inside the game band.

The gap-classification pass accounts for every byte in the game band;
this is not a claim that every candidate boundary or origin is closed. The
candidate denominator remains provisional. Use [PROGRESS](PROGRESS.md) for
current boundary/origin counts and the knowledge base for the historical
review evidence. The inventory expansion includes small callbacks and
unreferenced dead copies; it does not establish original source ownership.

## Runtime dependencies

Direct imports are `d3d9`, `d3dx9_42`, `DINPUT8`, `DSOUND`, `WINMM`,
`KERNEL32`, `USER32`, `GDI32` and `ole32`. The CRT is static. Game data comes
from `th128.dat`; music streams from `thbgm.dat`. Configuration and scores live
under `%APPDATA%\ShanghaiAlice\th128`. On first start the game shows a display
mode dialog (fullscreen 640×480, window 640×480, 960×720, 1280×960).

## Maintained source

The current source mappings and signatures are in
[functions.csv](../config/functions.csv), exact acceptance is in
[matches.csv](../config/matches.csv), and build/comparison recipes are in
[match-units.toml](../config/match-units.toml). For a target address, find its
[mapped source](../config/functions.csv) and [reviewed extent](../config/function-boundaries.csv),
then check whether `matches.csv` accepts that address. Use the recipe's
`source` and `output_dir`, not a copy emitted as support by another link.
[Progress](PROGRESS.md) is generated from the ledgers. The [handoff](RE_HANDOFF.md)
carries the next command; the [knowledge base](KNOWLEDGE_BASE.md) records
findings and failed hypotheses.

Source families for navigation:

| Source family | Scope and status |
| --- | --- |
| `AppMain.cpp`, `AppDevice.cpp`, `AppImageChecksum.cpp` | Process startup and device setup. `WinMain` is exact in `app-win-main`; that does not establish exactness for its support owners or a runnable product. |
| `ReplayLoad.cpp`, `FileSystem.cpp`, `PbgFile.cpp`, `PbgArchive.cpp`, `PbgArchivePaths.cpp` | `RibReplayMgr::LoadReplay`, `Pbg::File::Read` and `Pbg::ReadFromPath` are exact; `pbg-archive-read-header` and `pbg-archive-read-entry` are frontiers. FileSystem uses `DebugLog46C320` (`0x0046C320`), while Archive uses `DebugPrint` (`0x0044FD30`). The [OpenPath lifetime trials](OPEN_PATH_LIFETIMES.md) describe a private joined model, not the canonical boundary. |
| `EnemyFrame.cpp/.hpp`, `EnemyFrameAdapter.cpp`, `EnemyFrameMotion.cpp`, `EclRunMath.cpp` | The 4,609 B frame update, 11 B adapter, 162 B direction-animation factory, and position-composition helper shared with Dispatch are exact. Pair interpolation and the ANM-shared `InterpolateVector` remain frontiers. |
| `EnemyExtension.cpp/.hpp`, `EnemyDeath.cpp` | The 18,784 B `EnemyExtensionData::Dispatch` is exact. The counted drop emitter, its 53 B wrapper, 32 B `EnemyDropPosition::SetEllipseOffset`, `UpdateBossesAfterDialog` (374 B) and the 613 B rotated-box enemy query are separate exact owners. Script-group retirement, volley shooting, box retirement and the three "nearby bullets" helpers are open. |
| `BulletCommands.cpp`, `BulletFrame.cpp`, `BulletFrameEx.cpp`, `BulletTurnSteps.cpp`, `BulletPolarVelocity.cpp` | `ShootSingleEnemyBullet` (2,196 B, both physical tables), EX dispatch, the pool update, the 1,804 B frame update (`bullet-frame-update`), the XY polar helper and the initial-speed and angular-acceleration EX steps are exact. Immediate cancellation and the three turn modes remain frontiers. |
| `EnemyGetIntVar.cpp`, `EnemyGetFloatVar.cpp`, `ZeroCallMedium.cpp` | Enemy variable interface: the integer and float getters and both lvalue lookups are exact in their canonical contexts; XY distance remains a frontier. |
| `CardEffectUpdate.cpp`, `FreezeManagerGrid.cpp`, `FreezeBulletVm.cpp` | Card-effect sweep and pulse, freeze-grid traversal, and bullet ANM cloning. The update, grid helpers and clone have separate owners. |
| `PlayerInitialization.cpp`, `PlayerMovement.cpp`, `PlayerUpdate.cpp`, `PlayerOptions.cpp`, `PlayerShotEmit.cpp` | Player startup, input/motion, state update, option handling, and shot creation. `player-move-from-input` is separate from the exact `player-update-state` context. Shot emission, cadence and the burst's polar leaf are exact; the burst body is a frontier. |
| `ItemManagerCalc.cpp`, `GuiOverlay.cpp` | Item pickup/retirement and the in-game score, freeze percentage and boss overlay. Start with `item-manager-calc` and `gui-overlay-draw`. |
| `EclVmRun.cpp/.hpp`, `probes/ecl-run-caller-context.cpp` | The 7,453 B target interpreter, scheduler and `CallSub` remain frontiers. The 150 B integer-argument getter and 145 B async allocator are exact in the real caller context. |
| `AnmVmScript.cpp`, `AnmManager.cpp`, `AnmVm.cpp`, `AnmVmCtor.cpp`, `AnmResource.cpp` | The complete 13,604 B [`AnmVm::Update`](KNOWLEDGE_BASE.md#the-complete-anm-update-matches-with-byte-mode-decoding-in-the-duration-arms) is exact (`anm-vm-update-frame`, 460 linked fields). The 364 B `AnmResource::CreateVmByScript`, pool allocation, reuse reset, VM construction and child-VM spawn have separate exact recipes. |
| `GuiStageReset.cpp`, `GameThreadStartup.cpp` | `RebuildFrameGui` (1,708 B) and `RunGameThreadStartup` (1,467 B) are exact in their linked recipes. Neither match proves the original TU boundaries or a runnable startup path. |
| `GuiCalc.cpp`, `GuiDialogExecute.cpp`, `GuiDialogTick.cpp`, `GuiDialogResult.cpp` | `GdGuiCalc`, the dialogue interpreter `GuiDialogScriptState::ExecuteScript`, its `Tick` wrapper and the replay-end helper are exact. `FinishRecordedStage` (310 B) is open. |
| `LaserLaunch.cpp`, `LaserCurveInit.cpp`, `GuiLaserWave.cpp` | The 1,570 B curve initializer (`laser-curve-initialize`), curve frame update and 244 B `GlwLaserMgr::Spawn` are exact. The line and infinite initializers, curve draw and curve EX commands are open. |
| `LaserLineFrame.cpp`, `LaserLineEx.cpp`, `LaserFreezeCount.cpp`, `LaserCancel.cpp`, `LaserSampling.hpp` | The line frame update, the line and infinite box counts, both infinite cancels and the line circle cancel are exact. The line box cancel, the curve box count and the line EX commands are open. `LaserSampling.hpp` holds the shared vector helpers. Vtable slots 4/5 are frame update/draw, 8/9 are box/circle cancel, and 10 is box count. |
| `AnmDraw*.cpp`, `AnmVmView.cpp` | `AnmVm::Draw` and its sprite, world-matrix and fog leaves are exact. View corners for modes 0 and 2/3, the ring draw and the back-buffer copy are open. |
| `EndingScript.cpp`, `EndingInitialization.cpp`, `EndingLifetime.cpp`, `ChainWave.cpp` | 1,696 B interpreter frontier, exact image-loading/tick/Calc/lifetime helpers and reviewed Chain dispatch. Current receipts and scopes come from canonical recipes. |
| Scene draw/mesh/effect/ring owners | `SceneFlashOwner::Calc` (1,831 B), the main draw, the layer draws, the STD script runner and most factories are exact. The ring drawing, mesh constructor and rectangle, and `Apply3DView` are open. Detailed findings remain in the knowledge base. |
| `TextImageLifetime.cpp`, `TextImageHelpers.cpp`, `GdiFont.cpp`, `AnmText.cpp`, `TextTexture.cpp` | Font lifetime and most surface copies are exact; the outlined text draw, the alpha blend and the texture writers are open. The [writer ABI comparison](KNOWLEDGE_BASE.md#rectangle-first-writer-declarations-recover-the-exact-sprite-renderer) records the renderer checkpoint; consult the ledger in this checkout for acceptance. |
| `CardInf.cpp`, `CardInfActions.cpp`, `AsciiInf.cpp`, `PopupNotifications.cpp` | Lifecycle and drawing are exact, as are the 1,496 B `CardInfActions::Start` and 1,072 B `PopupNotifications::Show` (`popup-show`). `CardInfActions::Finish` and three ASCII draw functions remain open. |
| Supervisor frame/Present/screenshot/surface/device owners | The three Present variants, screenshot capture and write, and camera initialization are exact; `HandleScreenshot` and other whole-frame owners are open. |
| `Title*.cpp` | Title dispatch, menu modes and record views. The main menu (`UpdateTitleMode1`) matches its complete linked contribution, including the three dispatch tables, with the shared pointer-first timer setter. Consult the ledger for other modes. |

This is a navigation map. Source presence and an exact subset do not prove
native product closure or runtime behavior. Historical phase totals and
older per-owner measurements remain in
[RE_CHECKPOINT_NOTES.md](RE_CHECKPOINT_NOTES.md); use current ledgers before
turning them into a present-tense status claim.
