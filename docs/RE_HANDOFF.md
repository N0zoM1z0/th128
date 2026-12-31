# TH128 reconstruction handoff

The target is the original Japanese TH12.8 v1.00a, not a patch or later
build. Use the pinned VC10 RTM compiler. Read [generated progress](PROGRESS.md)
for counts and [matches.csv](../config/matches.csv) for accepted units.
Inventory closure and the complete authored-code denominator are still
unproved. The native Windows product has not been linked or runtime-validated;
diagnostic images are not playable builds. Do not count the independently
classified DirectInput tables and [CRT gaps](KNOWLEDGE_BASE.md#seven-neighboring-crt-gaps-contain-1199-bytes-of-library-code)
as missing authored code.

## Resume here

Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md), [Oracles](ORACLES.md)
and [linked acceptance](LINKED_ORACLE.md). Use the unpatched private
`resources/th128.exe` and the [TH128-local runtime](SHARED_TOOLS.md). Inspect
and preserve any dirty work. Before target-dependent work, attest once:

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

`title-main-menu` is now **exact: 2,816 B / 118 linked fields**. Returning
the entrance clock directly from each VM lookup path recovers the timer
setup order without changing the shared setter. All
[eight affected exact units](../.analysis/replay/title-main-returning-clock-exact-consumers.log)
passed. See the [cold comparison](../.analysis/replay/title-main-returning-clock-cold-strict.json)
and [phase proof](../.analysis/replay/title-main-returning-clock-phase-proof.log).
The primary `ItemManagerCalcFrontier` receipt was cold-refreshed after
`CollectPoint`; it reproduces the 2,824 B frontier.

For ECL, use `EclRunMainUnalignedCaller` for `Run`; `EclRunMainCaller` is for `CallSub`.
Keep the unary float tag at `+0x11CE` and the neighboring OR context borrow
at `+0x1221`. The [C2 trace](../.analysis/replay/ecl-run-sib-addrmode-input-proof.log)
is candidate evidence, not an observation of the original compiler run.
The [integer predicate control](../.analysis/replay/ecl-run-int-predicate-phase-proof.log)
reaches 22 differences by repairing two tag SIBs and reopening OR's tag.
The reversal is present at address formation, not scheduling. In the
[split-lane control](../.analysis/replay/ecl-run-ordered-tag-lanes.log),
changing even one tag read in `>` or `>=` reroutes the same four branches;
changing all four restores their SIBs but leaves 25 differences. Result
publisher substitutions did not recover the original joins. Keep the
canonical 23-byte frontier.

For ItemManager, use `ItemManagerCalcFrontier`, not the incidental
`ItemManagerCalc` support copy. The [rebased block proof](../.analysis/replay/item-calc-post-point-retirement-layout.log)
accounts for the four displaced fields. The [placement trace](../.analysis/replay/item-calc-current-rank-placement-proof.log)
finds the floor ahead of retirement before `Color` or final flow. Keep the
movement and score windows; avoid more late layout and slot-boundary controls.
`item-collect-point` now matches all **231 B and 19 fields** with the
real kind-1 Calc caller and the existing PlayerOptions entry.
[Cold replay](../.analysis/replay/item-collect-point-joined-options-cold-strict.json) ·
[Joined proof](../.analysis/replay/item-collect-point-joined-options-proof.log).
`RebuildOptions` aligns locally in this context, removing the point
helper's outgoing alignment pad while retaining Calc's incoming edge.
The complete joined Calc is unchanged and remains a frontier.
For CardEffect, the unpadded row-scope control transfers its early mark
during `Color`. The [scoped value proof](../.analysis/replay/card-sweep-scoped-entry-allocation-proof.log)
identifies the split values as sample X and distance. Preserve their
lifetimes and isolate the extra null-result path; returning a sample
pointer alone still pads the entry. Preserve the [rebased hit body](../.analysis/replay/card-sweep-rebased-handler-proof.log):
the 458 B volley window differs only in two exits to the unmoved clear;
the 154 B UI loop suffix already agrees at its original offset.

If a receipt is missing or stale, run `scripts/repo-python
scripts/build-match-unit.py --unit UNIT` and compare again. A receipt error
means the artifacts cannot be used; a rejected extent or field set on a
valid receipt is a frontier result, not a reason to rebuild unchanged code.
These measurements are checkpoints, not a freshness audit. `.analysis/`
links point to private evidence; a fresh clone may need a selected build
or query to recover it.

## Difficult open owners

Sizes are candidate/target unless equal. “Positions” are diagnostic listing
differences; “ordinary bytes” means differences after strict field replay.

| Unit | Last measured frontier and useful next question |
| --- | --- |
| `ecl-run-main` | **7,453 B / 180 replayed fields / 23 ordinary bytes, all scale-one SIB base/index exchanges.** Keep the resume, unary-test and OR context borrows. Applying the context-relative tag read to the ordered binary comparisons changes `>=` and OR join edges; preserve both result families. [Strict result](../.analysis/replay/ecl-run-unary-context-cold-strict.json) · [Remaining SIBs](../.analysis/replay/ecl-run-unary-context-sib-proof.log). |
| `ecl-run-call-sub` | **678/677 B / 28 positions / five external identities.** The integer payload load at `+0xC4` now uses the target SIB. Keep that live cursor. The legacy body matches the rebased 208 B resume suffix, including both calls, but shifts the operand loop and is 680 B. The current `FindSub` and error calls are each one byte late. [Frame and binding proof](../.analysis/replay/ecl-call-sub-post-point-frame-proof.log). |
| `card-effect-manager-update` | **4,540 B / 40 positions / 123 of 171 external fields positioned.** The sweep adds 13 bytes at entry, then folds the signed row tests, leaving a +5 shift through the five switch arms until the pulse list walk. A separate row scope removes the alignment but adds a result test and still fails field replay. Grid countdown and survivor count join the wrong existing stack homes; swapping the whole colors would break the earlier sweep. Preserve the matched rank/HUD suffix. [Fields](../.analysis/replay/card-sweep-hud-canonical-fields.log) · [Grid color proof](../.analysis/replay/card-grid-color-homes.log). |
| `item-manager-calc` | **2,824 B / 25 positions / 113 field identities, 109 positioned.** Keep both live-slot awards and the shared rank updater. The rank join at `+0x5EA`, motion adds and score/popup calls agree. Retirement rebases `+0x613 → +0x600` and the floor block `+0x602 → +0x63E`; the large-award pan order/register also differs. [Cold snapshot](../.analysis/replay/item-rank-shared-update-cold.json) · [Rebased block proof](../.analysis/replay/item-retirement-layout-proof.log). |
| `laser-curve-run-ex` | **1,976 B / 105 positions / 29 of 31 external identities, three positioned.** Both **27 B** pre-append windows, the **38 B** hold tail and the complete **175 B** field-free volley setup agree at their respective offsets. Keep the live command cursor. The private split reaches **2,008 B / 31 identities, eight positioned** and matches case 4's **119 B** first interval at its target offset. A **2,004 B** end-lvalue control keeps all 31 identities and restores the rebased **67 B** rebind, but regresses three first-interval bytes and needs a diagnostic call boundary. Neither split passes extent. [Maintained windows](../.analysis/replay/curve-ex-line-volley-byte-proof.log) · [Split proof](../.analysis/replay/curve-ex-split-owner-window-proof.log) · [End-lvalue proof](../.analysis/replay/curve-ex-terminal-end-rebased-proof.log). |
| `bullet-frame-update` | **1,804 B / 63 replayed fields / one ordinary byte.** Capture delayed-effect age by value to restore all six Y/Z x87 add pairs. The graze `SUB` versus `CMP` starts at `+0x515`; the differing byte is `+0x516`. An ordinary graze `if` loses the early center in general-register splitting, before `RewriteAsReal`; branch order and geometry views do not recover it. A nonzero enable switch retains the center and graze `CMP` but widens `TEST AL,2`. Keep the `0x20` frame and same-expression factory handoff. [Strict result](../.analysis/replay/bullet-frame-post-ecl-cold-strict.json) · [Split proof](../.analysis/replay/bullet-frame-split-center-proof.log). |
| `laser-line-cancel-box` | **1,773 B / 34 replayed fields / 18 ordinary bytes.** Keep raw origin and live promoted half-steps. The leading-cut sums and both short branches agree. The exchanged count and rotation/effect scratch colors tie at five uses; the first-sample world loads precede the half-step locals in the final peephole trace. [Strict result](../.analysis/replay/line-box-independent-world-axes-strict.json) · [Color and operand proof](../.analysis/replay/line-box-current-color-and-operands.log). |
| `gui-overlay-draw` | **1,750 B / 47 positions / 86 field identities, 78 positioned.** Keep the live high-score alpha/score reads and raw coordinate writes. The first percentage row's X/Z stores agree; its Y/depth schedule, score publication and boss-timer setup remain. [Cold listing](../.analysis/replay/gui-overlay-percent-coordinate-words-canonical.list) · [Fields](../.analysis/replay/gui-overlay-percent-coordinate-words-fields.log). |
| `laser-line-commands` | **1,734 B / 23 replayed fields / 22 ordinary bytes.** Copy the lookahead flags as a raw word, keep color across the live cursor advance and translate X before reading the packet. The 170 B volley tail through `ShootEnemyVolley` and the rebind window agree. Only the turn mode load, bounce mask register, volley zeroing pointer and X operand order remain. [Strict result](../.analysis/replay/line-ex-early-x-canonical-strict.json) · [Window audit](../.analysis/replay/line-ex-lookahead-flag-word-canonical-windows.log). |
| `ending-script-run` | **1,696 B / 62 positions / 44 of 69 external fields positioned.** Wait-6's sound, timer reset and global clear agree. The dispatch EAX choice and two-instruction ID reload after the first draw already exist before scheduling. Shared held-key gates regress; the narrow `DrawTextAt` width does not change this caller. [Cold listing](../.analysis/replay/ending-wait-owned-cleanup-canonical.list) · [Fields](../.analysis/replay/ending-wait-owned-cleanup-canonical-fields.log) · [Tuple pairing](../.analysis/replay/ending-dispatch-and-slot-schedule.log). |
| `player-move-from-input` | **1,666/1,682 B / 169 positions / 38 external identities, six positioned.** The neutral reset keeps the right-direction branch; the **37 B** direction lookup and focus factory field are now positioned. The **104 B** clamp window is still exact rebased. Next recover the shared ECX age threshold and factory result slot without shrinking the `0x20` frame. [Cold proof](../.analysis/replay/player-movement-idle-input-view-proof.log) · [Stack homes](../.analysis/replay/player-movement-option-stack-homes.log). |
| `laser-curve-initialize` | **1,570 B / 28 replayed fields / 22 ordinary bytes.** Only `+0x191..+0x1A6` remains. A complete word snapshot recovers the early Y load and `FUCOMPP`, but moves Z and the stores; keep the current copy. [Strict result](../.analysis/replay/curve-init-independent-end-strict.json) · [Snapshot controls](../.analysis/work/focus/curve-init-position-snapshot-and-allocation.log). |
| `laser-reflect` | **1,484/1,469 B / 39 external identities / 385 of 386 target instructions paired.** At `Color` exit the bottom success loads Y/X then the manager; the separate capacity reject loads X/Y. Keep the real angle and intersection providers; inspect why the two edges reload the coordinates in opposite order. [Phase proof](../.analysis/laser-reflect-current/reflect-reload-global-proof.log). |
| `player-active-system` | **1,444/1,454 B / 79 positions / 12 of 64 external fields positioned.** Three extra `PlaySfx` receiver loads remain; the `StopSfx` receivers are gone but the private ID register still differs. The 213 B HUD window agrees at a −10 B rebase. A private real-menu link with singleton `PlaySfx`, live charge reads and `/Ob1` reaches **1,454 B / 64 replayed fields / 40 ordinary bytes**, all in VM retirement and style. It is not a replacement for the exact Player Update link. [Cold fields](../.analysis/replay/player-singleton-boundaries/player-active-system-fields.log) · [Real-menu controls](../.analysis/work/focus/player-active-real-sound-menu-context.log). |
| `anm-vm-view-corners-mode0-linked` | **1,209 B / three replayed fields / 30 ordinary bytes** in an `AnmDrawLeafProbe` diagnostic link. Four x87 input pairs differ. A fresh parent reference gives 25 differences but breaks 18 previously matching bytes; no source retained. The canonical receipt was not rebuilt. [Listing](../.analysis/replay/anm-view-mode0-lanes-baseline.list) · [Controls](../.analysis/work/focus/anm-view-mode0-lanes.log). |
| `title-frame-update` | **1,148/1,180 B / 88 positions.** Keep `/EHsc` with real replay lifetime and page providers. Mode 1 merges two call sites and still passes the receiver on the stack; idle-demo division and stage publication also differ. [Cold listing](../.analysis/replay/title-frame-real-preview-and-pages-canonical.list). |

The [knowledge base](KNOWLEDGE_BASE.md) also covers player initialization and
movement, line EX commands, reflection, sound queue, and curve cancellation.
`player-shot-emit` is **998/1,023 B / 42 external identities, 13 positioned**.
The ordered `1000.0` jitter test now matches its rebased opcode pair and
both RNG windows remain exact. Keep both real callers; the late origin/ESI
lifetime and final VM lookup/publication still differ.
[Paired cold proof](../.analysis/replay/player-shot-ordered-angle-proof.log).
`CreateGameWindow` has a primary linked recipe with the real `WinMain` caller:
**566 B / 43 fields / 12 ordinary bytes**, all the width/`GetSystemMetrics`
register swap. [Strict window result](../.analysis/replay/create-window-linked-owner-strict.json).

`sound-queue-update` now covers all **1,356 B** of `SmwSoundMgr::Update`
(`0x00458620`), including the eight-entry BGM table at `+0x52C`. All
**84 external identities and addends** resolve, **35** at target positions;
none of the nine local fields agrees in both position and destination. Strict
replay rejects the field layout. Preserve the positioned play call at
`+0x4E6`. The early fade conversion control loses 18 positioned fields; the
open issue is the BGM command/dispatch-zero lifetime and play continuations.
[Cold fields](../.analysis/replay/sound-queue-command-and-fade-cold-fields.log) ·
[Phase controls](../.analysis/replay/sound-queue-dispatch-fade-phase-proof.log).

`numeric-popup-draw` now has a primary **827 B** frontier linked through
its real lifecycle. All 22 field identities resolve, 20 positioned; the
two stacked vertex addresses and digit/alpha registers still differ.
The adapter, registration and allocation agree in the joined image.
[Cold fields and joined proof](../.analysis/replay/numeric-popup-draw-field-proof.log).

`enemy-collision-circle`, a BulletFrame provider, now matches the full
**232 B / five fields**. The live shape pointer slot restores its graze
reload. All [19 exact consumers](../.analysis/replay/enemy-circle-live-shape-slot-consumers.log)
passed; BulletFrame itself still has the one-byte graze difference.
For the related laser helper, `enemy-collision-box` in `EnemyCollisionBox`
replays **644 B / seven fields / three ordinary bytes**. The cosine/Y load
order and resulting `FXCH` already differ before machine scheduling.
The 594 B copy in `EnemyCollision` is not this context.
[Cold box result](../.analysis/replay/enemy-collision-box-real-context-strict.json) ·
[Phase proof](../.analysis/replay/enemy-box-rotation-schedule-parity.log).

Do not reopen `player-update-state`, `player-option-beam-update`,
`app-win-main`, `game-thread-shutdown`, `replay-load-slot`,
`pause-replay-draw`, `laser-beam-frame`, or `laser-infinite-frame` based on
an old diagnostic or a mismatching support copy: they have canonical
exact rows. Keep the scoped caller `/EHsc` for shutdown and the replay
loader alongside its constructor.

## Working loop

1. Read the selected [recipe](../config/match-units.toml), source, and
   [owner](../config/function-boundaries.csv) and [mapping](../config/functions.csv)
   rows. Check real callers/providers before changing source or flags.
   `scripts/repo-python scripts/ghidra.py` is the attested analyzer route.
2. Use one bounded, low-priority build at a time. `scripts/repo-python
   scripts/wip/align.py UNIT` makes a diagnostic link; `--listing FILE`
   reuses a listing without building. `whole.py --dir DIR --diff UNIT --full`
   does not establish freshness. Compare the scratch recipe and inputs
   before interpreting its result. `variants.py` edits files in place and
   restores them on normal exit or SIGTERM, not SIGKILL; check `git diff`
   after an interrupted trial.
3. For a viable change, `scripts/repo-python scripts/build-match-unit.py
   --unit UNIT` and the matching [comparator](TOOLS.md) cover the entire
   owner, including tables/tails and all fields. Pairing, equal extent or
   normalized equality is not exact. `record-source.py` can record a reviewed
   source mapping without an exact claim; pass `--exact` only after strict
   proof. Regenerate progress only for ledger changes.
4. `scripts/repo-python scripts/wip/replay-consumers.py --list src/Changed.cpp`
   lists exact users and link groups. Include `.cpp` includers for changed
   headers; the script does not follow includes. Replay just those consumers;
   `replay-exact-units.py --source` selects primary owners only. Finish with
   `git diff --check` and a plain commit. Docs-only changes need diff review.

[Matches](../config/matches.csv) is authoritative. A frontier marked
**Superseded** may be an alternate context for an exact address. A local
frontier TSV is historical; `scripts/wip/sourceless.py` lists only a subset
of unmapped candidates, not an inventory-closure check. Some unclassified
candidates still need origin or boundary review.

## Storage and recovery

**Never run `git clean -fdx`, or follow `.tools` symlinks during a scan.**
Wine's `z:` points outside the repository. Keep the private target, compiler,
Wine prefixes, analyzer project, and Factory state. Keep primary canonical
receipts together with their PE/MAP/PDB, objects and anchors. A saved JSON or
listing alone cannot replay a build.

The ignored [local handoff](../.analysis/HANDOFF.md), when present, indexes
retained drafts, logs and diagnostic listings. Old knowledge-base links can
point to pruned experiments. After builds finish, `build/objcache/` (used by
`whole.py`) and verified superseded trial images can be removed by explicit
path. Keep useful comparisons, unique drafts, and any diagnostic donor still
needed for a decision. Drop duplicate generated listings only if an identical
copy remains and no handoff or tool needs the original path.

A fresh clone needs its own private target and pinned toolchain, then can
rebuild missing canonical contexts from their recipes. Don't copy a shadow
image into a canonical directory. `build-match-unit.py`
without `--unit` selects all recipes and is not needed for routine handoff.
