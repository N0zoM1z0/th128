# TH128 reconstruction handoff

Written 2026-12-24 for a new agent. Counts live in [progress](PROGRESS.md),
which is generated from the ledgers; do not copy them here.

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

## Operator direction

- The goal is 100% exact reconstruction. Work one function at a time and take
  the large and hard ones first, with the small functions they depend on.
  Do not pick easy leftovers instead.
- Commit and push often (`origin main` is authorized). Plain English commit
  messages: no model or tool prefix, no co-author or other trailers.
- Replay only what a change affects, never every unit.
- Watch CPU and memory. The machine is shared with other reconstructions that
  run heavy builds: one build at a time, niced, and do not touch processes
  that are not yours. Load above 100 has been seen; a single linked build
  then takes many minutes, so run replays and sweeps in the background.

## Working loop

1. `scripts/repo-python scripts/wip/align.py UNIT` rebuilds one unit and
   prints only the instruction hunks that differ (left candidate, right
   target). `whole.py --unit` / `--diff` underneath is the same build.
2. To try source shapes, write `VARIANTS` in a scratch file and run
   `scripts/repo-python scripts/wip/variants.py SPEC.py UNIT`.
3. Accept only through the canonical pair, then record:

   ```bash
   scripts/repo-python scripts/build-match-unit.py --unit UNIT
   scripts/repo-python scripts/compare-linked-function.py --unit UNIT
   # remove the unit's `frontier = true` line, then
   scripts/repo-python scripts/record-source.py UNIT --module M \
     --convention C --signature S --notes N --boundary B --exact EVIDENCE
   scripts/repo-python scripts/progress.py
   scripts/repo-python scripts/validate-tracking.py --require-target
   ```

4. Before committing a source change, replay its exact consumers:
   `scripts/repo-python scripts/wip/replay-consumers.py src/Changed.cpp`.
   For a changed header, pass the `.cpp` files that include it.
   `replay-exact-units.py --source` covers primary owners only.

Things that cost time before:

- A failed compile leaves the previous objects in place. `align.py` and
  `variants.py` check for it; raw `whole.py` output does not warn you.
- A match unit needs the function's object to be the **primary** source of the
  link. If it lives in a support source, move it or make that source primary.
- When a candidate differs only in registers, argument passing or frame setup,
  suspect the link context before the source: LTCG picks private conventions
  from the callers and callees that are present.
- A `frontier = true` line commented "Superseded" is an old alternate unit for
  an address that is already exact. It is not open work.

The newest entries at the end of [the knowledge base](KNOWLEDGE_BASE.md)
record recurring causes and recent levers; see also
[the codegen profile](KNOWLEDGE_BASE.md#vc10-whole-binary-codegen-profile-and-subsystem-map-2026-11-25).

## Closest open functions

Diagnostic measurements on 2026-12-24, not exact evidence. "Differ" counts
positionally different instructions (`whole.py`); "unaligned" counts target
instructions `align.py` cannot pair, which is the better measure when the
candidate has one instruction more or less.

| Unit | Bytes (cand/target) | Differ / unaligned (of) | Where it stands |
| --- | --- | --- | --- |
| `ending-script-state-constructor` | 714/714 | 2 / 1 (226) | Set aside. |
| `stage-fog-step` | 735/735 | 2 / 2 (254) | One x87 pair in `vel1 = vel1 + end` loads in the other order. |
| `text-texture-draw` | 696/696 | 4 / 0 (263) | Instructions align; stack slot order around the `/GS` buffer. |
| `joystick-merge-input` | 815/812 | 9 / 3 (268) | Only the empty logger call: `EAX` must survive it. |
| `bullet-shoot-single` | 2196/2196 | 4 / 4 (578) | Set aside. |
| `popup-show` | 1072/1072 | 6 / 3 (328) | |
| `anm-vm-view-corners-mode0-linked` | 1209/1209 | 8 / 8 (302) | x87 operand order. |
| `anm-vm-view-corners-mode23-linked` | 1020/1020 | 10 / 10 (275) | Same. |
| `app-sound-load-wave` | 746/746 | 14 / 14 (256) | |
| `enemy-item-create` | 830/834 | 17 / 6 (217) | Frame and final colour/return registers. |
| `anm-vm-transition-vector2` | 607/607 | 21 / 14 (233) | |
| `title-main-menu` | 2816/2816 | 2 / 1 (864) | One pair: the original computes `lea eax,[edi+0x2b4]` before `push 0x3c` at the `SetUpdateTimerCurrent` call. References, wrappers and timer helpers do not move it. |
| `ecl-run-call-sub` | 678/677 | 29 / 14 (203) | |
| `score-save` | 841/839 | 32 / 7 (265) | |

## Larger frontiers

The biggest open authored functions with a match unit. Sizes are
candidate/target bytes.

| Unit | Bytes (cand/target) | Differ / unaligned (of) | Next useful gap |
| --- | --- | --- | --- |
| `ecl-run-main` | 7453/7453 | 273 / 47 (1840) | A different `Push` leaves 39 operand orders but breaks the exact standalone `Push`; see "`ecl-run-main` stack helpers" in the knowledge base. |
| `card-effect-manager-update` | 4548/4540 | - / 14 (1221) | Three places left: the laser sampling loop is padded and tests `y < 0` with `jl` instead of `js`; one block order in the rank-up lookup (the original keeps the "found" path behind the later `flags \|= 8` arm). |
| `pause-result-stage-clear` | 2976/2976 | 4 / 4 (815) | The replay-list counter is in `EBX`; the candidate uses `ESI`. |
| `player-update-state` | 2896/2896 | - / 11 (725) | Frame and all but two x87 orders are right. The original calls `SoundManager::StopSfx` without a receiver register at the first two sites and has it inlined at the last two; with the module at its exact profile (no `/Ob1`) the candidate inlines all four. Then `mov eax,1` at the first `return 1`. |
| `laser-curve-initialize` | 1565/1570 | - / 42 (416) | `and esp,-8` is right now. Left: the interval copy keeps its source in `ECX`, argument pops after two calls, and store order in the first-interval branch. |
| `player-shared-system` | 1164/1164 | 4 / 2 (373) | Two scheduled instructions where a shot without a VM is retired: the original reads the manager, stores the state, then reads the secondary id. |
| `enemy-collision-box` | 644/644 | 5 / 1 (211) | One `fxch`: the original loads `delta.y` before the cosine. `enemy-collision-centered-box` and `LaserSweepOverlap` share the code. |
| `item-manager-calc` | 2820/2824 | 119 / 44 (722) | One merge of the two score arms and the x87 order of four position steps; see "When VC10 merges two equal block ends" in the knowledge base. |
| `app-win-main` | 2444/2444 | 43 unaligned (655) | Draft in progress: window fields as members of `g_GameWindow`, `new` results published from a local. Left: which register holds zero at the start and in the `Chain` constructor, and the last block's `EDI`/`ESI` pair. |
| `title-card-history-rows` | 835/851 | 122 / 60 (253) | The original keeps the record array base in `EBX` and spills the record pointer (see the knowledge base). |

`-`: positional count from a diagnostic run earlier on 2026-12-24, not
re-aligned.

`scripts/repo-python .analysis/tools/frontier_scan.py OUT.tsv`, run from a work
copy, builds every open unit once and lists size and aligned counts (201 open
units, 127,595 bytes on 2026-12-26). 29 of them differ in frame alignment; see
"When VC10 aligns a frame" in the knowledge base.

Gaps recorded before 2026-12-24 and not re-examined:

| Unit | Next useful gap |
| --- | --- |
| `ending-script-run` | Wait-5 manager lane and wait-6 +1 B; preserve `IDIV` and the two live line-ID samples. |

Before editing a unit, protect its exact neighbours: its `support_sources` in
[match-units.toml](../config/match-units.toml) name them. `enemy-drop-emit`,
`anm-vm-update-frame` and `replay-manager-dtor` are accepted and should not be
reopened because of older notes.

## Functions without source or a unit

`scripts/repo-python scripts/wip/sourceless.py` lists 8 functions, all of
which look like library code: D3DX vector length inlines (`0x00432C10`,
`0x00440760`, `0x00463160`; origin review open), `time.h` wrappers
(`0x004423A0`, `0x00442440`, `0x0044F410`) and `std::string` error helpers
(`0x00452DC0`, `0x00452EF0`).

Some mapped functions have source but no match unit, so they are not in the
tables above. `config/functions.csv` notes give their gaps.

| Address | Owner | Remaining gap (measured 2026-12-23) |
| --- | --- | --- |
| `0x00412E40`, `0x0043E460` | `SceneRingPoint::SetPolar`, `PlayerOptionOrbitPoint::SetPolar` | Untried: 32 B `FSINCOS` helpers with the same body as the exact `0x00432E20`; their sources still call `cos` and `sin` and predate the `__asm` exception in AGENTS.md. |
| `0x004154B0` | [EclResourceIncludes.cpp](../src/EclResourceIncludes.cpp) | 340/341 B. The original reloads `includes` from the stack after the animation loop; the candidate keeps it in `ECX`. |
| `0x0046BB20`, `0x0046BD20`, `0x0046B950` | [GeometryHits.cpp](../src/GeometryHits.cpp), [CoreInputCollision.cpp](../src/CoreInputCollision.cpp) | 505/504 B, 487/480 B, 460/460 B with 4 instructions differing from reused parameter slots. |
| `0x0043FFC0`–`0x00440690` | [PlayerShotUpdate.cpp](../src/PlayerShotUpdate.cpp) | Five shot callbacks; only `0x00440580` has a unit. The beam one inlines `StopSfx` (give it more callers). |
| `0x0040B7D0` | [BulletReturnStep.cpp](../src/BulletReturnStep.cpp) | `/GS` cookie for a 12-byte result that the target does not emit. |
| `0x00438030` | [GuiDialogResult.cpp](../src/GuiDialogResult.cpp) | 309/310 B; `EBX` is saved late. |
| `0x0043E590` | [PlayerShotInit.cpp](../src/PlayerShotInit.cpp) | 737/736 B; registers. |
| `0x00466440` | [AnmDrawChainWave.cpp](../src/AnmDrawChainWave.cpp) | 327/328 B; frame 4 bytes short. |
| `0x004123A0` | [SmallForwarders.cpp](../src/SmallForwarders.cpp) | 121/121 B; one store pair order. |
| `0x00436A10` | [PauseReplayDraw.cpp](../src/PauseReplayDraw.cpp) | 1143/1159 B. |
| `0x004203C0` | [GuiStageReset.cpp](../src/GuiStageReset.cpp) | 1691/1708 B. |

## Laser functions

Every laser function has source. The erase, touch and burst helpers, the
manager spawn and draw, and the two strip quads are exact; most per-type
virtual slots are not. Vtable slot 8 is the box cancel, 9 the circle cancel
and 10 the box count.

`scripts/repo-python scripts/wip/refs.py ADDR` gives callers and vtable slots.

## Storage and recovery

**Never run `git clean -fdx`.** Preserve the target, `.tools/` (compiler and
the isolated Wine prefix), `ghidra-project/` and `.analysis/`.

`build/` was removed on 2026-12-24 (and earlier on 12-22/23). Everything in
it is rebuilt from tracked recipes, so **cold-build a unit before comparing
it**; the first `whole.py` run also recompiles its object cache and is slow.
The compiler payload is already trimmed (see
[tools](TOOLS.md#local-tool-selection)).

`build-match-unit.py` without `--unit` builds every recipe; do not use that
casually.

Source drafts from removed experiment trees are in
`.analysis/archive/drafts-2026-12-22.tar.xz`, under their original paths.
Knowledge base entries that link to removed files cite them as provenance
only. `.analysis/recipes/` holds older per-owner build scripts and
`.analysis/HANDOFF.md` indexes them by address (private, not in Git).
Documentation and knowledge changes need diff review only. See
[architecture](ARCHITECTURE.md) and
[historical checkpoints](RE_CHECKPOINT_NOTES.md) for other owners and prior
results.
