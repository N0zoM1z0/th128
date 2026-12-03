# TH128 reconstruction handoff

The project is not 100% exact and does not yet produce a verified native game.
[PROGRESS.md](PROGRESS.md) is generated from the canonical ledgers. A source
mapping, a private candidate match, or an exact caller does not certify a
callee or the whole executable.

## Start here

1. Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md),
   [Oracles](ORACLES.md), and [shared tools](SHARED_TOOLS.md).
2. Inspect the worktree and history before editing. The existing local changes
   to `probes/ecl-vm-run-context.cpp` and the untracked source/probe drafts are
   working material, not cleanup candidates. Use the current refs to see what
   is local; `origin/main` is a locally recorded remote-tracking ref.

   ```bash
   git status --short --branch
   git diff --stat
   git log -8 --oneline --decorate
   git rev-list --left-right --count origin/main...HEAD
   ```

3. Run the one-time preflight for the new session before target-dependent work:

   ```bash
   scripts/repo-python scripts/verify-target.py
   scripts/repo-python scripts/validate-tracking.py --require-target
   scripts/repo-python scripts/verify-toolchain.py --check
   ```

The only target is the original Japanese TH12.8 v1.00a at ignored
`resources/th128.exe`, 752,640 bytes, SHA-256
`ba515750ece845b56640fe440592fc39ebb7bdd1ed87c541b67a19b148e767d4`.
Use VC10 RTM (`cl 16.00.30319.01`, `link 10.00.30319.01`), keep established
`/GL` ownership, and query the saved project through `scripts/ghidra.py`.
Run compiler and Ghidra jobs serially with `taskset -c 0 nice -n 10`;
the Ghidra configuration uses a 768 MiB heap.

## Current frontiers

Sizes below are **candidate / target** unless otherwise noted. All entries
here are nonexact. See the linked evidence before repeating a trial.

| Owner | Current finding and next useful check |
| --- | --- |
| Enemy extension ECL, `0x00417FF0` | **18,520/18,784B**, frame **0x490/0x470**. Real laser lookup and volley calls recover local ABIs; `0x1C0` now rounds before subtracting. See `.analysis/enemy-extension-opcodes/volley-canonical/`. The volley is **140/147B**, the laser factory **260/244B**. Remaining large differences include spawn tails, rank arms and folded float destinations. `enemy-extension-hook` is exact independently; it does not certify the switch. |
| ANM interpreter, `0x00459D90` | **13,768/13,604B**, 434/436 linked fields. Child lookup, timer hold, scroll publication and the separate geometry loops follow the reviewed target paths. All 139 affected exact owners replayed unchanged. See `.analysis/anm-interpreter-dispatch/canonical-scroll-observations.json`; next compare folded allocation and resource-bind paths. |
| Generic ECL runner, `0x0046E100` | **7,109/7,453B** and 180/180 linked fields; all three async-spawn calls now emit. The 116B constructor and 145B async allocator are exact independently. `CallSub` remains **698/677B** despite matching the allocator call's private registers. See `.analysis/ecl-run-continuation/`; next compare the typed operand loop and the runner's unaligned frame. |
| Bullet EX interpreter, `0x00409A90` | **3,808/3,680B**, **84/85 fields** in `BulletCommands` with both real callers. All 54 DIR32 uses now emit; one turn-angle call still folds. Shoot-one is **2,196/2,196B** but fails field placement. The independent 1,038B `StepExFlag100` now matches in the real frame/pool context; this does not certify the frame owner. See `.analysis/bullet-ex-dispatch/NEXT.md` for remaining frame alignment and physical turn tails. |
| Bullet frame / move-to step | Private live motion and Music Room callers restore the view ABI and bring the frame to **1,812/1,804B, 63/63 fields**. The **409B** move-to step has **zero private differences** with either value-return interpolator view. The real title-registration link instead emits **383B**; do not use `/INCLUDE` to force alignment for acceptance. See `.analysis/owner-44e9a0/template-step/`. |
| Title frame and Music Room | Maintained `src/TitleFrame.cpp` and `src/TitleMusicRoom.cpp`: **1,180/1,180B, 97/97 fields** and **2,356/2,480B, 86/87 fields**. Only 23 title-frame field positions coincide. The **10B** calculation adapter at `0x00445C80` remains exact after cold replay; it does not certify either owner. Next bind the real replay factory/destructor and compare the displaced timer and mode tails. See `.analysis/owner-44e9a0/title-entry/bgm-canonical.log`. |
| Keep-state ANM bind, `0x004596F0` | **291/300B**. Four linkage identities are known; the target uses an aligned frame, saves EBX, and shares the timer sentinel in EDI. The three wrappers are exact independently. Inspect `src/AnmBindKeepState.cpp` and `.analysis/anm-interrupt-update/keep-state-target.txt`; compare `--unit anm-bind-script-keep-state` and replay the three exact wrappers after a provider edit. |
| ANM layer 4, `0x00466710` | **126/126B**. In the small real-viewport context, the fog clear lands after COM vtable lookup instead of before it. An explicit local device did not change that. See `.analysis/anm-frame-callbacks/fog-before-dispatch.log`. Layers 20 and 31 are exact; this does not certify `Set2DView`. |
| ANM text bridge, `0x00466130` | **210/210B** in the private writer-address context. Texture/text register moves are reversed in both writer calls. The plain and centered text wrappers are separate frontiers. Start with `.analysis/anm-text-small/writer.log` and `render-target.txt`; do not rerun the broad `AnmText` family just to reproduce the private trial. |
| UI-tail VM registration, `0x00466E60` | **118/124B**. Stored sequence retest/wrap is unresolved even with the real menu caller. See `.analysis/anm-list-register/`; the exact 181B menu factory does not certify this callee. |
| Replay stage constructor, `0x004425F0` | **63/63B**. The stack cleanup for `memset` occurs one store too early. Chaining self assignments and reversing their source order failed. See `.analysis/core-leaves/replay-owner-first.log`. This is not the exact 26B data-header constructor. |
| ECL jump-to-sub, `0x004708A0` | **28/28B** in `.analysis/core-leaves/ecl-jump-build.log`. The minimal real `FindSub` call still pushes the name from EAX instead of ECX and uses different scratch registers for the two active-context reloads. Do not modify the pre-existing dirty ECL run probe to chase this isolated leaf. |
| Supervisor shutdown and surface copies | Shutdown `0x00433CC0`: **466/475B**, differing receiver/save schedule and extra-data-address lifetime. Surface copies `0x004537D0`: target **371B**; the private variants are 369B and 388B. See `.analysis/supervisor-device-leaves/`. The two Chain shutdown entries are exact and separate. |
| Supervisor renderer and timing | Renderer init `0x00464320`: **490/490B**, 17 differences in UV/position publication (`.analysis/supervisor-registration/`). Unlocked timer `0x00455270`: **130/125B**, extra aligned frame (`.analysis/supervisor-frame-leaves/`). |
| Supervisor scene and audio | The 723B scene dispatcher has register and early-exit differences; include its tables and destinations, not just the instruction bytes. `Apply3DView` differs in one x87 component. Sound queue update remains 1324/1356B; BGM track lookup remains 205/223B. See `.analysis/supervisor-camera-setup/`, `.analysis/mother-scene-frame/`, and `.analysis/sound-bgm-owners/`. |
| Bullet pool and volley | Pool update/calc and draw callback are exact. `bullet-pool-draw` (416B) and the single-layer renderer (387B target) are not; preserve physical loop alignment. The volley `0x0040A8F0` is **151/147B**. See `.analysis/bullet-pool-frame/`, `.analysis/bullet-pool-draw/`, and `.analysis/bullet-ex-followup/NEXT.md`. |
| VM reset, player and ASCII | VM reset `0x00402EA0` has a private 345B trial with x87/timer/state differences. Player constructor `0x0043A400` is **284/284B** with exception-state and timer differences. ASCII popup update `0x00402890` is **333/360B** in the maintained diagnostic. See `.analysis/anm-reset-bind/` and `.analysis/ascii-popup-update/NEXT.md`. |

Other reviewed frontiers (DebugMenu, freeze mask/pulse, timer threshold, enemy
integer destinations, and option orbits) are indexed by address in the
[knowledge base](KNOWLEDGE_BASE.md). Its dated entries are historical, not a
replacement for the current ledgers. The older debug-pool construction and
bullet-pool recovery patches are historical; do not reapply them.

## Replay only affected owners

Use `config/match-units.toml` for recipe IDs and executable inputs, and
`config/matches.csv` for exact claims. Name frontiers explicitly with `--unit`.
`--source` selects exact **primary** owners; explicitly include consumers if a
header, support provider, or shared probe changes. A source change needs the
whole owned extent and every linked field, including tables, tails and direct
consumer impacts. Do not replace genuine providers with stubs to force ABI
matches.

For example, after an edit to the keep-state binding family, cold-replay its
exact wrappers, then measure the frontier against the same rebuilt artifact:

```bash
taskset -c 0 nice -n 10 scripts/repo-python scripts/replay-exact-units.py \
  --source src/AnmBindKeepState.cpp
scripts/repo-python scripts/compare-linked-function.py --unit anm-bind-script-keep-state
```

Run the frontier comparison separately: the replay runner stops at the first
failure, and a size rejection of the provider does not invalidate passing
wrapper comparisons.

| Changed family | Focused selectors / consumers |
| --- | --- |
| World ANM update; layer callbacks | `--unit anm-manager-update-world-vms`, `--unit anm-manager-draw-layer-20`, `--unit anm-manager-draw-layer-31` as applicable. The UI update has a separate recipe. |
| ANM position or RGB arithmetic | `--source src/AnmPositionSetters.cpp` or `--source src/AnmRgbArithmetic.cpp`. These are independent of the broad `AnmHelpers` and `AnmInterp` contexts respectively. |
| Ordinary ANM binding probe | All five units: `anm-helpers-bind-script-by-id`, `anm-helpers-bind-own-resource`, `anm-helpers-bind-resource-tail`, `anm-helpers-bind-resource-tail-peer`, `anm-helpers-bind-resource-by-id`. Both 5B tails have independent PDB contributions; their original source relationship is unresolved. |
| Supervisor dispatcher, sound, or camera provider | Include `supervisor-scene-calc` for dispatcher/sound and `supervisor-draw-scene-start` for the camera. The draw-tail callbacks replay with `--source src/SupervisorDrawSceneTail.cpp`. |
| Supervisor shutdown leaves and sound slots | `--source src/SupervisorChainShutdown.cpp` for both Chain bodies. Changes to `SoundEffectSlot.hpp` affect both `sound-effect-load-slot` and `sound-effect-preload-thread`. |
| ASCII startup layout or bullet-pool frame | Include `ascii-startup`, `ascii-startup-factory`, and `ascii-startup-scalar-delete` for the startup layout. Pool update/calc: `bullet-pool-update` and `bullet-pool-calc`; consult `.analysis/bullet-pool-frame/affected-scope.json` for the shared header. |
| Replay header and score cleanup | `replay-data-header-ctor`, `score-file-release-buffers`, or `score-manager-destroy` as applicable; their older provider recipes are independent. |

Commit coherent verified changes as `gpt-6.1-sol: <English summary>`. Update
progress only when its ledger inputs change. Ordinary documentation or storage
cleanup requires diff review, not a compile, analyzer run, or full CI.

## Storage and recovery

The latest handoff cleanup removed only generated `.obj`, `.exe`, `.pdb`, and
`.map` files under `build/wip/` (1,659 files, about **101 MiB** reclaimed).
WIP logs, JSON, rebuild recipes, and experiment sources remain. The canonical
`build/match-linked/` cache was not touched; older missing canonical caches
still need selective restoration or replay. A private relink that needs a
removed support object must first rebuild that experiment's base context.

Older artifacts, including private experiments that are not in Git, are in
`.analysis/archive/`. For example, inspect the previous handoff archive
before restoring only the family you need:

```bash
tar -tJf .analysis/archive/retired-builds-handoff-2026-12-03.tar.xz
tar -xJf .analysis/archive/retired-builds-handoff-2026-12-03.tar.xz \
  --keep-old-files build/match-linked/BulletPoolFrame
```

Previous storage accounting and archive hashes are under
`.analysis/handoff-2026-12-03/`. Archives and `.analysis` evidence are ignored,
not pushed; a new clone needs its own authorized target, tools, and any local
drafts or archives it needs. Historical receipts cannot certify missing
binaries or changed executable inputs.

Do not delete the target, `.tools/`, game-specific Wine prefixes,
`ghidra-project/`, or `.analysis/factory-runtime/`. The preserved-work manifest
`.analysis/core-motion/preserved-work.json` covers original tracked and
untracked work, including the dirty ECL probe. Always inspect actual Git
status for the current untracked set. Never run `git clean -fdx`.
