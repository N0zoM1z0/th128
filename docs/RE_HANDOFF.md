# TH128 reconstruction handoff

Written 2026-12-23. Counts live in [progress](PROGRESS.md), which is generated
from the ledgers; do not copy them here.

## Resume safely

Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md), [Oracles](ORACLES.md)
and [linked acceptance](LINKED_ORACLE.md). Use the original Japanese TH12.8
v1.00a at `resources/th128.exe`, VC10 RTM, and the
[TH128-local environment](SHARED_TOOLS.md). Before target-dependent work:

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

The reconstructed Windows product has not been linked or runtime-tested.

## Operator preferences

- Commit often. Plain English commit messages: no model or tool prefix, no
  co-author or other trailers.
- Pushing checkpoints to `origin main` is authorized.
- Watch CPU and memory. The machine is shared with other reconstructions that
  run heavy builds; keep one build at a time, niced, and do not touch
  processes that are not yours. A single linked build takes 1–16 minutes (`enemy-extension-dispatch` is the
  slowest seen) and can exceed a foreground command limit, so
  run replays and variant sweeps in the background.

## Current work order

The operator set this order: finish the enemy manager draft, then write source
for the functions that have none, the laser area first. Both are done.

Every function `sourceless.py` still lists (8 on 2026-12-22) looks like
library code, not game code:

| Addresses | What they look like |
| --- | --- |
| `0x00432C10`, `0x00440760`, `0x00463160` | D3DX vector length inlines; origin review open in `config/function-origins.csv` |
| `0x004423A0`, `0x00442440`, `0x0044F410` | `time.h` inline wrappers around `_localtime64` and `_time64` |
| `0x00452DC0`, `0x00452EF0` | `std::string` range and length error helpers |

What remains is turning mapped source into exact matches. Polishing Music
Room-like frontiers pays little. Adding the real callers and callees often
settles the register allocation of large functions, and several recent exact
matches came that way.

```bash
scripts/repo-python scripts/wip/sourceless.py      # what has no source
scripts/repo-python scripts/wip/scan-unmapped.py   # source that already covers one
scripts/repo-python scripts/wip/refs.py 0x0042B2E0 # callers and vtable slots
```

### Recently written, close to exact

Sizes are candidate/target from a diagnostic build; each row's note is in
`config/functions.csv`. The script names are under `.analysis/recipes/`.

| Address | Source | Size | Script |
| --- | --- | --- | --- |
| `0x00438030` | [GuiDialogResult.cpp](../src/GuiDialogResult.cpp) | 309/310; `EBX` is saved late | `rse.py` |
| `0x0043E590` | [PlayerShotInit.cpp](../src/PlayerShotInit.cpp) | 737/736; registers | `psi.py` |
| `0x00466440` | [AnmDrawChainWave.cpp](../src/AnmDrawChainWave.cpp) | 327/328; frame 4 bytes short | `cbb.py` |
| `0x004123A0` | [SmallForwarders.cpp](../src/SmallForwarders.cpp) | 121/121; one store pair order | `sf.py` |
| `0x00436A10` | [PauseReplayDraw.cpp](../src/PauseReplayDraw.cpp) | 1143/1159; same instruction count | `pdraw.py` |
| `0x004203C0` | [GuiStageReset.cpp](../src/GuiStageReset.cpp) | 1691/1708 | `gsr.py` |
| `0x0044D560` | [TitleNameEntry.cpp](../src/TitleNameEntry.cpp) | 1580/1604 | `name.py` |
| `0x0044DF00` | [TitleReplaySave.cpp](../src/TitleReplaySave.cpp) | 1416/1480 | `rsave.py` |

The two title pages compile `% 13` to `idiv`; the original uses the multiply
sequence, which suggests another optimization context for that translation
unit.

### Laser functions

Every laser function has source. Most small owners, the erase, touch and burst
helpers, the manager spawn and draw, and the two strip quads (`0x00462300`,
`0x00462500`) are exact; most per-type virtual slots are not. Vtable slot 8 is
the box cancel, 9 the circle cancel and 10 the box count. The candidate sizes
and main gap of each open one are in `config/functions.csv`; the closest are
the strip draw slot `0x004327F0`, the infinite update `0x0042D770`, the sweep
`0x0042EF60` and the beam update `0x00432260`.

### Untried exact candidates

`0x00412E40` (`SceneRingPoint::SetPolar`) and `0x0043E460`
(`PlayerOptionOrbitPoint::SetPolar`) are 32-byte `FSINCOS` helpers with the
same body as the exact `0x00432E20`. Their sources still call `cos` and `sin`;
they predate the `__asm` exception in [AGENTS.md](../AGENTS.md).

### Near matches written but not accepted

Each is mapped in `config/functions.csv` with its gap in the notes. Only
`0x00440580` has a match unit (`player-shot-update-decelerating`, 3 bytes
differ). The first three rows have a private build script under
`.analysis/recipes/` (run it with `python3`).

| Address | Owner | Remaining gap |
| --- | --- | --- |
| `0x004154B0` | [EclResourceIncludes.cpp](../src/EclResourceIncludes.cpp) | 340/341 B. After the animation loop the original reloads the `includes` pointer from the stack; the candidate keeps it in `ECX`. Every other instruction agrees. |
| `0x0046BB20`, `0x0046BD20` | [GeometryHits.cpp](../src/GeometryHits.cpp) | 505/504 B, rotation expression order; 487/480 B; its caller `0x0042B2E0` now has source ([LaserReflect.cpp](../src/LaserReflect.cpp)). The same script covers `0x0046B950` ([CoreInputCollision.cpp](../src/CoreInputCollision.cpp)): 460/460 B, 4 instructions differ because two parameter slots are reused. |
| `0x0043FFC0`–`0x00440690` | [PlayerShotUpdate.cpp](../src/PlayerShotUpdate.cpp) | Five shot callbacks. The beam one inlines `StopSfx` (give it more callers); the falling one keeps `velocity.x` on the x87 stack. |
| `0x0040B7D0` | [BulletReturnStep.cpp](../src/BulletReturnStep.cpp) | `/GS` cookie for a 12-byte interpolation result that the target does not emit. |

## Working loop

1. `scripts/repo-python scripts/wip/wip.py` for quick build and diff
   ([helpers](../scripts/wip/README.md)).
2. A match unit needs the function's object to be the **primary** source of the
   link. If the function lives in a support source, move it or make that source
   primary.
3. Accept only through `compare-linked-function.py --unit NAME`, then
   `record-source.py`, `progress.py`, `validate-tracking.py --require-target`.
4. After changing a shared header or support source, replay the exact units
   that use it (`replay-exact-units.py --unit ...`; `--source` covers primary
   owners only).

When a candidate differs only in registers, argument passing or frame setup,
suspect the link context before the source. The newest entries at the end of
[the knowledge base](KNOWLEDGE_BASE.md) record the recurring causes; see also
[the codegen profile](KNOWLEDGE_BASE.md#vc10-whole-binary-codegen-profile-and-subsystem-map-2026-11-25).

## Larger frontiers

These have source and match units but do not match. The measurements are the
last recorded ones and were not rebuilt for this handoff; pass the unit ID to
`compare-linked-function.py --unit` after building it.

| Unit | Last measurement | Next useful gap |
| --- | --- | --- |
| `gui-dialog-execute-script` | 6,204 B; all 322 fields and 44 destinations; 74 ordinary differences | Separate `0x11` global font-flag lanes from local speaker/effect picks; preserve portrait factory ABI and ranked `IDIV`. |
| `gui-calc` | 5,412/5,438 B; 85 fields emitted, 52/87 positioned | Restore both fallback manager reads without breaking the clock pairs or `+0xC75` teardown. |
| `ecl-run-main` | 7,141/7,453 B; 180 emitted fields | Recover local alignment through real scheduler inputs. The private aligned reader kept 36 wrong SIB bytes. |
| `scene-script-execute` | 2,912/3,056 B; 88 fields, both tables accounted for | Shared transition resets and local `0xA0` frame. Preserve the camera world-VM guard and rebased shake arm. |
| `stage-fog-step` | Standalone 735 B; 16 positioned fields, 16 ordinary differences | Isolate first-channel mode 7 and mode 17 scheduling. The scene-linked view is distinct (733 B). |
| `card-effect-manager-update` | 4,540 B; 51/177 positioned; all 67 calls ordered | Bullet cursor latch +6 B and laser alignment +7 B; preserve the 339 B query grid and HUD/expiry tails. |
| `item-manager-calc` | 2,824 B; 111/113 fields, 41 positioned | Separate score calls and recover signed division without moving the VM/age tail or `0x5C` frame. |
| `enemy-item-create` | 830/834 B; 15/16 positioned | Remaining frame and final color/return register lanes. The actual velocity provider matters to callers. |
| `pause-menu-tick` | 3,572 B; 161/180 positioned, 15/17 destinations | Real `SaveReplay` ABI; preview and state-6/8 placement. |
| `pause-result-game-over` / `pause-result-stage-clear` | 3,232/3,324 B, 12/177 positioned; 2,952/2,976 B, 45/144 positioned | GameOver's entry/name editor bound and StageClear's child/reopen/cancel; preserve EH and the StageClear choice prefix. |
| `ending-script-run` | 1,696 B; 66/88 positioned, 17/18 destinations | Wait-5 manager lane and wait-6 +1 B; preserve `IDIV` and the two live line-ID samples. |
| `title-main-menu` | 2,820/2,816 B; 80/118 positioned | Case-4 cursor lifetime, timer/null handoff and common exit. |
| `title-music-room-update` | 2,480 B; 62/87 positioned, all 40 calls ordered | 25 displaced state-0 initialization fields and 27 ordinary differences in state 2. Low priority. See [state-2 finding](KNOWLEDGE_BASE.md#store-order-and-a-guarded-scroll-loop-position-every-state-2-field). |

Before editing one, protect its exact neighbours: the unit's
`support_sources` in [match-units.toml](../config/match-units.toml) name them.
`enemy-drop-emit`, `anm-vm-update-frame` and `replay-manager-dtor` are accepted
and should not be reopened because of older notes.

## Storage and recovery

**Never run `git clean -fdx`.** Preserve the target, `.tools/` (compiler and
the isolated Wine prefix), `ghidra-project/` and `.analysis/`.

Cleanup on 2026-12-22 and 2026-12-23 removed the build caches (`build/`), the
old experiment trees and diagnostic outputs under `.analysis/`, and the parts
of the compiler payload that no build uses (see [tools](TOOLS.md#local-tool-selection)).
Source drafts, scripts and notes from the old trees are in
`.analysis/archive/drafts-2026-12-22.tar.xz`, under their original paths.
Knowledge base entries that link to removed files cite them as provenance
only. `.analysis/recipes/` holds the build-and-diff scripts for open
functions; `.analysis/HANDOFF.md` indexes them by address.

Receipts went with `build/`, so cold-build a unit before comparing it:

```bash
scripts/repo-python scripts/build-match-unit.py --unit NAME
scripts/repo-python scripts/compare-linked-function.py --unit NAME
```

`build-match-unit.py` without `--unit` builds every recipe; do not use that
casually. Documentation and knowledge changes need diff review only. See
[architecture](ARCHITECTURE.md) and
[historical checkpoints](RE_CHECKPOINT_NOTES.md) for other owners and prior
results.
