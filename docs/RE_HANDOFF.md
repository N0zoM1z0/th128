# TH128 reconstruction handoff

The target is the original
Japanese TH12.8 v1.00a, not a patch or later build. The compiler is pinned
VC10 RTM. [Progress](PROGRESS.md) is generated from the canonical ledgers;
the complete game's authored-code denominator is still unknown. The native
Windows product has not been linked or runtime-validated. Diagnostic links
are not playable builds. The two largest previously unowned `.text` spans
are DirectInput tables plus padding and five VC10 `memcmp.obj` contributions,
not missing game functions. Four more CRT gaps contain eight contributions
from the locale, signal and environment code, with all 113 code fields
verified. Five further CRT gaps cover **1,108 B** of demangler, exception,
file-handle and x87 dispatcher code, including the full `__alloc_osfhnd`
contribution that replaces two interior candidates. Seven further gaps
contain **1,199 B** of CRT code and four `INT3` bytes, including the full
`__open_osfhandle` owner and the `_printf` versus `_wprintf` distinction.
[Gap evidence](KNOWLEDGE_BASE.md#seven-neighboring-crt-gaps-contain-1199-bytes-of-library-code).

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

For a focused restart, compare `ecl-run-main` against its existing receipt:

```bash
scripts/repo-python scripts/compare-linked-function.py --unit ecl-run-main
```

The last result validates the full 7,453 B owner and 180 fields but reports
25 ordinary byte differences. Borrowing the instruction and clock through
one resume context fixes the integer-add tag at `+0x483`; it does not fix
the three return loads. The [C2 phase proof](../.analysis/replay/ecl-run-sib-addrmode-input-proof.log)
traces three role reversals in the return-word control to ordered address
inputs already exchanged at `AddrModes` entry. The fourth (the saved-word
load) is already reversed at `Lower` exit. Inspect the definitions feeding
`AddrModes`, not scheduler order or the final tag compares.
The recipe uses `EclRunMainUnalignedCaller`; `EclRunMainCaller` is the
comparison context for `ecl-run-call-sub`, not `Run`. Build only the selected
unit if its receipt is missing or stale;
neither condition is a mismatch verdict. Private evidence links are local
conveniences and are absent from a fresh clone.

## Difficult open owners

Sizes are candidate/target unless equal. “Positions” are diagnostic listing
differences; “ordinary bytes” means differences after strict field replay.

| Unit | Last measured frontier and useful next question |
| --- | --- |
| `ecl-run-main` | **7,453 B / 180 replayed fields / 25 ordinary bytes, all scale-one SIB base/index exchanges.** Keep the resume context's instruction/clock pair, the scalar float reader for equality and inequality, and the tagged reader for 68/70/72. All branch edges agree. Replacing the frame pops or unifying all float comparisons regresses. [Strict result](../.analysis/replay/ecl-run-resume-pair-cold-strict.json) · [Resume controls](../.analysis/replay/ecl-return-resume-context-cohorts.log). |
| `ecl-run-call-sub` | **678/677 B / 28 positions / five external identities.** The integer payload load at `+0xC4` now uses the target SIB. Keep that live cursor; the remaining extent drift is in the checked frame write, with `FindSub` and the error log each one byte late. [Field and pop proof](../.analysis/replay/ecl-call-sub-live-pop-cursor-cold-field-and-pop-proof.log). |
| `card-effect-manager-update` | **4,540 B / 40 positions / 123 of 171 external fields positioned.** The sweep adds 13 bytes at entry, then folds the signed row tests, leaving a +5 shift through the five switch arms until the pulse list walk. A separate row scope removes the alignment but adds a result test and still fails field replay. Grid countdown and survivor count join the wrong existing stack homes; swapping the whole colors would break the earlier sweep. Preserve the matched rank/HUD suffix. [Fields](../.analysis/replay/card-sweep-hud-canonical-fields.log) · [Grid color proof](../.analysis/replay/card-grid-color-homes.log). |
| `item-manager-calc` | **2,824 B / 31 positions / 113 field identities, 109 positioned.** Returning the upper-clamped power rank before checking the floor preserves the three Y additions and leaves only X in states 1/3 and Z in state 4. Kind 3 still joins kind 8 at `+0x5EA`; the lower clamp belongs after retirement. Both score award/popup pairs are positioned. [Cold listing](../.analysis/replay/item-power-ceiling-cold.list) · [Field and byte proof](../.analysis/replay/item-power-ceiling-cold-proof.log). |
| `title-main-menu` | **2,816 B / 118 replayed fields / 8 ordinary bytes** in the last strict result. The entrance address/push order differs before machine scheduling. A value-first setter fixes it in isolation but breaks exact ANM, pause and dialogue owners; don't repeat scheduling-only trials. [Strict result](../.analysis/replay/title-main-pointer-first.json) · [Trace controls](../.analysis/work/focus/title-main-clock-scope.log). |
| `laser-curve-run-ex` | **1,976 B / 105 positions / 29 of 31 external identities, three positioned.** Both **27 B** pre-append windows, the **38 B** hold tail and the complete **175 B** field-free volley setup agree at their respective offsets. Keep the live command cursor. The private split reaches **2,008 B / 31 identities, eight positioned** and matches case 4's **119 B** first interval at its target offset. The split still fails extent. [Maintained windows](../.analysis/replay/curve-ex-line-volley-byte-proof.log) · [Split proof](../.analysis/replay/curve-ex-split-owner-window-proof.log). |
| `bullet-frame-update` | **1,804 B / 63 replayed fields / one ordinary byte.** Capture delayed-effect age by value to restore all six Y/Z x87 add pairs. Only the graze `SUB` versus `CMP` at `+0x515` remains. An ordinary graze `if` loses the early center; switching on the nonzero collision-enable bit keeps the center and graze `CMP` but widens the enable test. Keep the `0x20` frame and same-expression factory-to-resolver handoff. [Strict result](../.analysis/replay/bullet-frame-delayed-age-snapshot-cold-strict.json) · [Value keys](../.analysis/replay/bullet-frame-motion-value-keys.log) · [Enable controls](../.analysis/work/focus/bullet-frame-collision-enable-dispatch.log). |
| `laser-line-cancel-box` | **1,773 B / 34 replayed fields / 18 ordinary bytes.** Keep raw origin and live promoted half-steps. The leading-cut sums and both short branches agree. The exchanged count and rotation/effect scratch colors tie at five uses; the first-sample world loads precede the half-step locals in the final peephole trace. [Strict result](../.analysis/replay/line-box-independent-world-axes-strict.json) · [Color and operand proof](../.analysis/replay/line-box-current-color-and-operands.log). |
| `gui-overlay-draw` | **1,750 B / 47 positions / 86 field identities, 78 positioned.** Keep the live high-score alpha/score reads and raw coordinate writes. The first percentage row's X/Z stores agree; its Y/depth schedule, score publication and boss-timer setup remain. [Cold listing](../.analysis/replay/gui-overlay-percent-coordinate-words-canonical.list) · [Fields](../.analysis/replay/gui-overlay-percent-coordinate-words-fields.log). |
| `laser-line-commands` | **1,734 B / 23 replayed fields / 22 ordinary bytes.** Copy the lookahead flags as a raw word, keep color across the live cursor advance and translate X before reading the packet. The 170 B volley tail through `ShootEnemyVolley` and the rebind window agree. Only the turn mode load, bounce mask register, volley zeroing pointer and X operand order remain. [Strict result](../.analysis/replay/line-ex-early-x-canonical-strict.json) · [Window audit](../.analysis/replay/line-ex-lookahead-flag-word-canonical-windows.log). |
| `ending-script-run` | **1,696 B / 62 positions / 44 of 69 external fields positioned.** Wait-6's sound, timer reset and global clear agree. The dispatch EAX choice and two-instruction ID reload after the first draw already exist before scheduling. Shared held-key gates regress; the narrow `DrawTextAt` width does not change this caller. [Cold listing](../.analysis/replay/ending-wait-owned-cleanup-canonical.list) · [Fields](../.analysis/replay/ending-wait-owned-cleanup-canonical-fields.log) · [Tuple pairing](../.analysis/replay/ending-dispatch-and-slot-schedule.log). |
| `player-move-from-input` | **1,657/1,682 B / 180 positions / 38 external identities, one positioned.** Byte-index the direction table and copy the pair for a matched **37 B** rebased window. The **104 B** clamp window is still exact. Next recover the right-button/focus entry and the focus factory's result slot; the factory is nine bytes early. Preserve the eight-option loop and post-return tail. [Cold window proof](../.analysis/replay/player-movement-byte-index-proof.log) · [Stack homes](../.analysis/replay/player-movement-option-stack-homes.log). |
| `laser-curve-initialize` | **1,570 B / 28 replayed fields / 22 ordinary bytes.** Only `+0x191..+0x1A6` remains. A complete word snapshot recovers the early Y load and `FUCOMPP`, but moves Z and the stores; keep the current copy. [Strict result](../.analysis/replay/curve-init-independent-end-strict.json) · [Snapshot controls](../.analysis/work/focus/curve-init-position-snapshot-and-allocation.log). |
| `laser-reflect` | **1,484/1,469 B / 39 external identities / 385 of 386 target instructions paired.** At `Color` exit the bottom success loads Y/X then the manager; the separate capacity reject loads X/Y. Keep the real angle and intersection providers; inspect why the two edges reload the coordinates in opposite order. [Phase proof](../.analysis/laser-reflect-current/reflect-reload-global-proof.log). |
| `player-active-system` | **1,444/1,454 B / 79 positions / 12 of 64 external fields positioned.** Three extra `PlaySfx` receiver loads remain; the `StopSfx` receivers are gone but the private ID register still differs. The 213 B HUD window agrees at a −10 B rebase. A private real-menu link with singleton `PlaySfx`, live charge reads and `/Ob1` reaches **1,454 B / 64 replayed fields / 40 ordinary bytes**, all in VM retirement and style. It is not a replacement for the exact Player Update link. [Cold fields](../.analysis/replay/player-singleton-boundaries/player-active-system-fields.log) · [Real-menu controls](../.analysis/work/focus/player-active-real-sound-menu-context.log). |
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
**84 external identities and addends** resolve, **35** positioned without
losing a prior field. The local destinations still differ; strict replay
rejects the field layout. Preserve the positioned play call at `+0x4E6`
while investigating the BGM command and zero lifetimes.
[Cold fields](../.analysis/replay/sound-queue-command-and-fade-cold-fields.log).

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

`player-update-state` and `player-option-beam-update` now have canonical
exact rows. The singleton `StopSfx` change passed all [146 affected exact
consumers in 69 contexts](../.analysis/replay/player-singleton-boundaries/affected-cold-replay.log).
`app-win-main`, `game-thread-shutdown`, `replay-load-slot`, `pause-replay-draw`,
`laser-beam-frame` and `laser-infinite-frame` also have canonical exact rows.
Don't reopen them based on an older diagnostic or on mismatches in their
support copies. In particular, keep caller `/EHsc` for shutdown and the
replay loader alongside its constructor.

## Working loop

1. Read the selected [recipe](../config/match-units.toml), source, and
   [owner](../config/function-boundaries.csv) and [mapping](../config/functions.csv)
   rows. Check real callers/providers before changing source or flags.
   `scripts/repo-python scripts/ghidra.py` is the attested analyzer route.
2. Use one bounded, low-priority build at a time. `scripts/repo-python
   scripts/wip/align.py UNIT` makes a diagnostic link; `--listing FILE`
   reuses a listing. `whole.py --dir DIR --diff UNIT --full` does not establish
   freshness. A scratch copy is optional; compare its recipe, sources and
   transitive headers with the primary checkout. `variants.py` edits files
   in place and restores them on normal exit or SIGTERM, not SIGKILL.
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
`whole.py`) and superseded trial images can be removed; keep useful text/JSON
and unique source drafts. A fresh clone needs the private target and pinned
toolchain, then can rebuild missing canonical contexts from their recipes.
Don't copy a shadow image into a canonical directory. `build-match-unit.py`
without `--unit` selects all recipes and is not needed for routine handoff.
