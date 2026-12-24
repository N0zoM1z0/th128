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
[match-units.toml](../config/match-units.toml). These ledgers supersede older
per-file totals. [PROGRESS.md](PROGRESS.md) is the generated aggregate.
The handoff carries the current work and next command; the knowledge base
retains target/compiler findings and failed hypotheses.

Source families for navigation:

| Source family | Scope and status |
| --- | --- |
| `AppMain.cpp`, `AppDevice.cpp`, `AppImageChecksum.cpp` | WinMain and the image checksum are frontiers. Device initialization and the 99 B startup viewport are exact, the latter in the linked context that retains the actual renderer receiver. |
| `ReplayLoad.cpp`, `FileSystem.cpp`, `PbgFile.cpp`, `PbgArchive.cpp`, `PbgArchivePaths.cpp` | `RibReplayMgr::LoadReplay`, `Pbg::File::Read` and `Pbg::ReadFromPath` are exact; `pbg-archive-read-header` and `pbg-archive-read-entry` are frontiers. FileSystem uses `DebugLog46C320` (`0x0046C320`), while Archive uses `DebugPrint` (`0x0044FD30`). The [OpenPath lifetime trials](OPEN_PATH_LIFETIMES.md) describe a private joined model, not the canonical boundary. |
| `EnemyFrame.cpp/.hpp`, `EnemyFrameAdapter.cpp`, `EnemyFrameMotion.cpp`, `EclRunMath.cpp` | The 4,609 B frame update, 11 B adapter, 162 B direction-animation factory, and position-composition helper shared with Dispatch are exact. Pair interpolation and the ANM-shared `InterpolateVector` remain frontiers. |
| `EnemyExtension.cpp/.hpp`, `EnemyDeath.cpp` | The 18,784 B `EnemyExtensionData::Dispatch` is exact. The counted drop emitter, its 53 B wrapper, 32 B `EnemyDropPosition::SetEllipseOffset`, `UpdateBossesAfterDialog` (374 B) and the 613 B rotated-box enemy query are separate exact owners. Script-group retirement was last recorded as a frontier. |
| `BulletCommands.cpp`, `BulletFrame.cpp`, `BulletFrameEx.cpp`, `BulletTurnSteps.cpp`, `BulletPolarVelocity.cpp` | EX dispatch, the XY polar helper and the initial-speed and angular-acceleration EX steps are exact. Shoot-one, immediate cancellation, the frame update and the three turn modes remain frontiers. |
| `EnemyGetIntVar.cpp`, `EnemyGetFloatVar.cpp`, `ZeroCallMedium.cpp` | Enemy variable interface: the integer and float getters and both lvalue lookups are exact in their canonical contexts; XY distance remains a frontier. |
| `CardEffectUpdate.cpp`, `FreezeManagerGrid.cpp`, `FreezeBulletVm.cpp` | Freeze-manager update is a 4,540 B target frontier. The grid overlap and ANM bullet clone have separate exact owners. |
| `EclVmRun.cpp/.hpp`, `probes/ecl-run-caller-context.cpp` | The 7,453 B target interpreter, scheduler and `CallSub` remain frontiers. The 150 B integer-argument getter and 145 B async allocator are exact in the real caller context. |
| `AnmVmScript.cpp`, `AnmManager.cpp`, `AnmVm.cpp`, `AnmVmCtor.cpp`, `AnmResource.cpp` | The complete 13,604 B [`AnmVm::Update`](KNOWLEDGE_BASE.md#the-complete-anm-update-matches-with-byte-mode-decoding-in-the-duration-arms) is exact (`anm-vm-update-frame`, 460 linked fields). The 364 B `AnmResource::CreateVmByScript`, pool allocation, reuse reset, VM construction and child-VM spawn have separate exact recipes. |
| `GuiCalc.cpp`, `GuiDialogExecute.cpp`, `GuiDialogTick.cpp`, `GuiDialogResult.cpp` | `GdGuiCalc` and `GuiDialogScriptState::ExecuteScript` remain frontiers. The 33 B `Tick` wrapper and 342 B replay-end helper are exact; neither proves the executor. |
| `LaserLaunch.cpp`, `LaserCurveInit.cpp`, `GuiLaserWave.cpp` | The line, infinite and curve initializers remain frontiers. The separate 244 B `GlwLaserMgr::Spawn` is exact with its linked constructor context. |
| `LaserLineFrame.cpp`, `LaserLineEx.cpp`, `LaserPoint.cpp` | The line frame and 1,773 B box-cancel owner share a linked context with the real slot-8 call. Line EX commands (`laser-line-commands`) are a separate frontier. Other virtual slots and the manager chain have separate owners. Every laser function has source; the [handoff](RE_HANDOFF.md#laser-functions) lists what is still open. `ZunVec3::SetPolarXY` is separately exact (32 B). |
| `EndingScript.cpp`, `EndingInitialization.cpp`, `EndingLifetime.cpp`, `ChainWave.cpp` | 1696B interpreter frontier, exact image-loading/tick/Calc/lifetime helpers and reviewed Chain dispatch. Current receipts and scopes come from canonical recipes. |
| Scene draw/mesh/effect/ring owners | Exact main Draw and selected factories/callbacks alongside STD interpreter, mesh-constructor and motion/rendering frontiers. Detailed findings remain in the knowledge base. |
| `TextImageLifetime.cpp`, `TextImageHelpers.cpp`, `GdiFont.cpp`, `AnmText.cpp`, `TextTexture.cpp` | Font lifetime, surface copies, sprite-text dispatch, and the two texture writers are separate owners. The [writer ABI comparison](KNOWLEDGE_BASE.md#rectangle-first-writer-declarations-recover-the-exact-sprite-renderer) records the renderer checkpoint; consult the ledger in this checkout for acceptance. |
| `CardInf.cpp`, `CardInfActions.cpp`, `AsciiInf.cpp`, `PopupNotifications.cpp` | Lifecycle, drawing, score and notification owners with mixed exact/frontier status. The 1,496 B `CardInfActions::Start` is exact in its own linked context. `Finish` and Dispatch remain frontiers. |
| Supervisor frame/Present/screenshot/surface/device owners | The three Present variants, screenshot capture and write, and camera initialization are exact; `HandleScreenshot` and other whole-frame owners are open. |
| `Title*.cpp` | One source per title mode. The options, difficulty, card history and key configuration pages are exact; replay, route, main menu and Music Room are near or open frontiers. |

This is a navigation map. Source presence and an exact subset do not prove
native product closure or runtime behavior. Historical phase totals and
older per-owner measurements remain in
[RE_CHECKPOINT_NOTES.md](RE_CHECKPOINT_NOTES.md); use current ledgers before
turning them into a present-tense status claim.
