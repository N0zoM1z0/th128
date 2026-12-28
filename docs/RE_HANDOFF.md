# TH128 reconstruction handoff

Counts live in [progress](PROGRESS.md), which is generated from the ledgers;
do not copy them here.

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

Check the worktree and any running background replay before editing. The
reconstructed Windows product has not been linked or runtime-tested.

## Operator direction

- The goal is 100% exact reconstruction. Work one function at a time and take
  the large and hard ones first, with the small functions they depend on.
  Do not pick easy leftovers instead. If one function is stuck for long, take
  another.
- Commit and push often (`origin main` is authorized). Plain English commit
  messages: no model or tool prefix, no co-author or other trailers.
- Replay only what a change affects, never every unit.
- Watch CPU and memory. The machine is shared with other reconstructions that
  run heavy builds: one build at a time, niced, and do not touch processes
  that are not yours. Under load one linked build takes one to several
  minutes, so run replays in the background.
- Delete useless artifacts after a few batches.

## Working loop

Experiment in a work copy so that replays in this tree see stable inputs:

```bash
S=.analysis/work/shadow; mkdir -p $S
cp -r config docs probes scripts src $S/
ln -s "$PWD/.tools" $S/.tools; ln -s "$PWD/resources" $S/resources
```

Do not edit `src/`, `probes/` or `config/match-units.toml` here while a replay
runs. Never copy whole config files back from a work copy; copy single unit
blocks.

1. `scripts/repo-python scripts/wip/align.py UNIT` rebuilds one unit and
   prints only the instruction hunks that differ (left candidate, right
   target). `whole.py --unit` / `--diff` underneath is the same build.
2. **Check the link context before the source.** If the difference is in
   registers, argument passing or frame setup, copy the `support_sources` of an
   exact unit that uses the same callees, make the probe reach the function
   through its real callers, and assign in the probe every global that the
   original assigns.
3. To try source shapes: `scripts/wip/variants.py` builds one variant at a
   time. `scripts/wip/search.py` puts about 14 spellings of a virtual method
   into each build and recombines the best ones, about 700 in nine minutes. It
   closed `LaserLineCancel::CancelInCircle` from 319 of 371 without further
   analysis, but it only helps when the structure is already right.
4. Accept only through the canonical pair, then record:

   ```bash
   scripts/repo-python scripts/build-match-unit.py --unit UNIT
   scripts/repo-python scripts/compare-linked-function.py --unit UNIT
   # remove the unit's `frontier = true` line, then
   scripts/repo-python scripts/record-source.py UNIT --module M \
     --convention C --signature S --notes N --boundary B --exact EVIDENCE
   scripts/repo-python scripts/wip/auditlinks.py
   scripts/repo-python scripts/progress.py
   scripts/repo-python scripts/validate-tracking.py --require-target
   ```

   The comparison trusts the symbol names in `linkages`. `auditlinks.py`
   checks them against the import table and for two addresses under one name;
   see "Wrong bindings can pass the linked comparison" in the knowledge base.
5. Before committing a source change, replay its exact consumers:
   `scripts/repo-python scripts/wip/replay-consumers.py src/Changed.cpp`.
   For a changed header, pass the `.cpp` files that include it.
   `replay-exact-units.py --source` covers primary owners only.

Things that cost time before:

- A failed compile leaves the previous objects in place. `align.py` and
  `variants.py` check for it; raw `whole.py` output does not warn you.
- A match unit needs the function's object to be the **primary** source of the
  link. If it lives in a support source, move it or make that source primary.
  Units that share an `output_dir` must have the same primary source.
- A `frontier = true` line commented "Superseded" is an old alternate unit for
  an address that is already exact. It is not open work.
- `find -L .tools` follows Wine's `z:` link and scans the whole disk.

The [knowledge base](KNOWLEDGE_BASE.md) is very long. Its sections from
2026-12-24 on, at the end of the file, are the useful ones: operand order, stack
slots, frame alignment, link context, aliasing of globals.

## Open functions

Sizes are candidate/target bytes. "Unpaired" is the number of target
instructions that `align.py` cannot pair. Measured on 2026-12-26 unless a
later date is given; not exact evidence. `scripts/repo-python
.analysis/tools/frontier_scan.py OUT.tsv`, run from a work copy, measures every
open unit again (hours under load); its last output is `.analysis/frontier.tsv`.

### Large

| Unit | Bytes | Unpaired (of) | Next useful gap |
| --- | --- | --- | --- |
| `ecl-run-main` | 7453/7453 | 11 (1840), 12-28 | Separate integer publication preserves exact generic `Push`. Move the comparison writeback back before the less-than case; stack SIB orders remain. |
| `card-effect-manager-update` | 4548/4540 | 14 (1221), 12-28 | Sharing `x`/`y` fixed the sweep slots. Next: rows-remaining/surviving-area slot pair, sweep entry/`js`, rank VM block order, and the physical table. |
| `player-update-state` | 2896/2896 | 11 (725) | Two x87 orders, and `SoundManager::StopSfx`: called without a receiver register at the first two sites, inlined at the last two. Then `mov eax,1` at the first `return 1`. |
| `item-manager-calc` | 2824/2824 | 22 (722), 12-28 | Separate kind-8 retirement restores both score call pairs and 109/113 field offsets. Next: the displaced kind-8 lower clamp, the kind-3 pan load, and eight x87 operand pairs across four step adds. |
| `title-main-menu` | 2816/2816 | 1 (864) | The value-first timer setter reproduces the whole main menu in isolation, but regresses exact ANM, pause and GUI callers. Keep the maintained setter unchanged. |
| `app-win-main` | 2396/2444 | 76 (655), 12-28 | Real configuration I/O restores ECX at `LoadConfig`. Next: the Chain zero and store order, ANM allocation join, frame entry/reset, and extra metrics import. |
| `create-game-window` | 566/566 | 12 (166), 12-28 | In WinMain's link: only the ESI/EDI swap between width and the cached metrics import remains. |
| `laser-curve-run-ex` | 1976/1976 | 84 (514), 12-28 | Opcode, bounce and volley lanes improved. Split the two interval-successor tails to recover a polar call and the end literal. The remap bytes agree; dispatch targets still differ. |
| `bullet-frame-update` | 1840/1804 | 14 (493), 12-28 | Both scaled-rectangle x87 windows agree. Next: keep the active position in EDI and restore the two effect-ID slots and drift storage. |
| `laser-line-cancel-box` | 1781/1773 | 2 (525), 12-28 | Two near branches account for the eight extra bytes. A leading-scan gate shortens both but regresses x87 schedules; initial X and slot assignments remain. |
| `gui-overlay-draw` | 1739/1750 | 51 (423), 12-28 | Copy the VM ID value before lookup; keep its address for the miss path. Next: preserve the world-VM alpha write before the inline full-color store, then recover vector copies and Boss argument registers. |
| `laser-line-commands` | 1736/1734 | 24 (386), 12-28 | `0x400` advances the memory cursor and `0x800` reuses the zero-reload latch. Next: `0x200` resource/script scheduling and the volley packet. |
| `ending-script-run` | 1696/1696 | 50 (514), 12-28 | Borrow the wait-6 timer before its first test: 16/19 local fields now agree. Next: line-3 slot lifetime and wait-6 sound exit; keep both live line-ID samples and signed `IDIV`. |
| `player-move-from-input` | 1649/1682 | 74 (432), 12-28 | Focus-byte reload and display interpolation restore all 38 field identities and the EDI option cursor. Next: direction branch/table scale, stack homes, and the interpolation divide and clamp schedule. |
| `laser-curve-initialize` | 1570/1570 | 13 (416), 12-28 | Scope the time publication and keep the default interval's timing together. Next: distance-copy and default-origin scheduling; the end literal is six bytes late. |
| `player-initialize` | 1483/1485 | 41 (323), 12-28 | All 43 field identities and the 41-byte power-cost publication agree in a rebased window. Next: error/cache block order and timer/config register lifetimes. |
| `laser-reflect` | 1387/1469 | 182 (386), 12-27 | The playfield test is inline with `0.0f` margins; `SpawnLaser(g_GlwLaserMgr, &shot)` has its own copy of the manager. |
| `player-active-system` | 1377/1454 | 95 (344), 12-28 | Real cadence restores EDI player and EBX tick. Negative fire startup and cold charge increment are in place; next: gauge reloads, text scale stores and indicator retirement. |
| `laser-beam-frame` | 1454/1410 | 58 (416), 12-27 | One `offset` vector serves as side and as second step; the ray loop is `for (ray = 0; ray < width; ray += 1.0)`; the player position pointer is a local. |
| `game-thread-shutdown` | 1237/1233 | 52 (332) | |
| `title-frame-update` | 1180/1180 | 142 (305) | |
| `laser-curve-cancel-box` | 1071/1065 | 70 (281), 12-27 | `malloc(state.curveParameter)`; the timer advance is inlined with `*speed > (double)0.99f && *speed < 1.01f`. |
| `player-shot-emit` | 998/1023 | 114 (302) | |

### Close

| Unit | Bytes | Unpaired (of) | Note |
| --- | --- | --- | --- |
| `scene-mesh-set-rectangle` | 303/303 | 4 (107), 12-28 | All six fields replay; only the two x87 step-add pairs differ (12 bytes). The parent `scene-calc` is exact. |
| `anm-vm-view-corners-mode0-linked` | 1209/1209 | 8 (302) | x87 operand order. 18,000 spellings stay at 7 or more. |
| `anm-vm-view-corners-mode23-linked` | 1020/1020 | 10 (275) | Same block; see "Id conditions for three x87 order frontiers". |
| `popup-show` | 1072/1072 | 3 (328) | |
| `laser-infinite-frame` | 848/852 | 11 (240), 12-27 | |
| `laser-curve-count-in-box` | 744/741 | 11 (226), 12-27 | `g_FreezeEnemyMgr` belongs in `EBX`; see "Float compares, ranges and the stack slot order". |
| `joystick-merge-input` | -/812 | 2 (268) | Only the empty logger call: `EAX` must survive it. |
| `stage-fog-step` | 735/735 | 2 (254) | One operand pair in `vel1 = vel1 + end`. |
| `ending-script-state-constructor` | 714/714 | 1 (226) | Set aside. |
| `text-texture-draw` | 696/696 | 0 (263) | Stack slot order around the `/GS` buffer. |
| `enemy-collision-box` | 644/644 | 1 (211) | One `fxch`: the original loads `delta.y` before the cosine. `enemy-collision-centered-box` shares the code. |
| `text-texture-draw-alternate` | 584/584 | 4 (207) | |
| `anm-manager-load-anm` | 511/515 | 3 (160) | |
| `bullet-ex-turn-absolute`, `-aimed`, `-relative` | equal | 1, 2, 3 (~103) | |
| `app-input-directinput` | 439/441 | 2 (161) | |
| `cancel-player-bullets` | 411/411 | 1 (109) | |
| `score-save` | 841/839 | 7 (265) | |
| `enemy-item-create` | 830/834 | 6 (217) | Frame and final colour/return registers. |
| `title-card-history-rows` | 835/851 | 60 (253) | Not close, but known: the original keeps the record array base in `EBX` and spills the record pointer. |

## Functions without source or a unit

`scripts/repo-python scripts/wip/sourceless.py` lists 8 functions, all of
which look like library code: D3DX vector length inlines (`0x00432C10`,
`0x00440760`, `0x00463160`; origin review open), `time.h` wrappers
(`0x004423A0`, `0x00442440`, `0x0044F410`) and `std::string` error helpers
(`0x00452DC0`, `0x00452EF0`).

About 80 mapped functions have source but no match unit, so they are not in the
tables above. List them by comparing `config/functions.csv` (status
`unclassified` with a source file) with the units' `target_address`. The notes
column gives their gaps. The larger ones:

| Address | Owner | Remaining gap (measured 2026-12-23) |
| --- | --- | --- |
| `0x00458620` | `SubSoundManager::Update` | 1356 B, not measured. |
| `0x00436A10` | [PauseReplayDraw.cpp](../src/PauseReplayDraw.cpp) | 1143/1159 B. |
| `0x00443CB0` | [NumericPopupDraw.cpp](../src/NumericPopupDraw.cpp) | 870/827 B. |
| `0x0043E590` | [PlayerShotInit.cpp](../src/PlayerShotInit.cpp) | 737/736 B; registers. |
| `0x004358E0` | `SupervisorSceneTransition::Apply` | 723 B, not measured. |
| `0x004327F0` | [LaserStripDraw.cpp](../src/LaserStripDraw.cpp) | 636/636 B; 2 instructions besides registers. |
| `0x0043FFC0`–`0x00440690` | [PlayerShotUpdate.cpp](../src/PlayerShotUpdate.cpp) | Five shot callbacks; only `0x00440580` has a unit. The beam one inlines `StopSfx` (give it more callers). |
| `0x0046BB20`, `0x0046BD20`, `0x0046B950` | [GeometryHits.cpp](../src/GeometryHits.cpp), [CoreInputCollision.cpp](../src/CoreInputCollision.cpp) | 505/504 B, 487/480 B, 460/460 B with 4 instructions differing from reused parameter slots. |
| `0x004154B0` | [EclResourceIncludes.cpp](../src/EclResourceIncludes.cpp) | 340/341 B. The original reloads `includes` from the stack after the animation loop. |
| `0x00438030` | [GuiDialogResult.cpp](../src/GuiDialogResult.cpp) | 309/310 B; `EBX` is saved late. |
| `0x00466440` | [AnmDrawChainWave.cpp](../src/AnmDrawChainWave.cpp) | 327/328 B; frame 4 bytes short. |

`SceneRingPoint::SetPolar` (`0x00412E40`) and `PlayerOptionOrbitPoint::SetPolar`
(`0x0043E460`) are 32 B `FSINCOS` helpers with the same body as the exact
`0x00432E20`. Their sources still call `cos` and `sin` and predate the `__asm`
exception in AGENTS.md; nobody has tried the `__asm` form.

## Laser functions

Every laser function has source. Vtable slot 4 is the frame update, 5 the draw,
8 the box cancel, 9 the circle cancel and 10 the box count.

| Laser | Exact | Open |
| --- | --- | --- |
| Line | update, circle cancel, box count, erase, touch | box cancel, initializer, EX commands, draw |
| Infinite | both cancels, box count, touch | update, initializer, EX commands, draw, erase |
| Curve | update, erase, touch, samplers | both cancels, box count, initializer, draw, EX commands |
| Beam | - | update, spawn, object and enemy limits |

The four `Slot00` helpers (58 B each) and `LaserSweep*`, `LaserStripDraw::Draw`
and `IlLaserMgrCalc` are open too. [LaserSampling.hpp](../src/LaserSampling.hpp)
has the vector helpers in the form that matched the counts and cancels; use it
for the curve and beam functions.

`scripts/repo-python scripts/wip/refs.py ADDR` gives callers and vtable slots.

## Storage and recovery

**Never run `git clean -fdx`.** Preserve the target, `.tools/` (compiler and
the isolated Wine prefix), `ghidra-project/` and `.analysis/`.

`build/` and the work copy hold regenerable artifacts. Use a current receipt
or cold-build the selected unit before comparing it. The first `whole.py` or
`align.py` after a cache prune recompiles missing objects. Keep current inputs
and logs; prune superseded object variants after a few batches.

`build-match-unit.py` without `--unit` builds every recipe; do not use that
casually.

`.analysis/HANDOFF.md` (private, not in Git) describes the local tools, among
them the `gdb` scripts that trace C2's symbol ids, value ids, stack slots and
colouring. Source drafts from removed experiment trees are in
`.analysis/archive/`. Knowledge base entries that link to removed files cite
them as provenance only.

Documentation and knowledge changes need diff review only. See
[architecture](ARCHITECTURE.md) and
[historical checkpoints](RE_CHECKPOINT_NOTES.md) for other owners and prior
results.
