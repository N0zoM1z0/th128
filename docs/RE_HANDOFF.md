# TH128 reconstruction handoff

The maintained baseline targets the original Japanese TH12.8 v1.00a with
VC10 RTM. [Progress](PROGRESS.md) is generated from the canonical ledgers;
it is not a complete authored-code denominator. The native Windows product
has not been linked or runtime-validated. Match binaries are diagnostic
links, not the game.

## Resume safely

Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md),
[Oracles](ORACLES.md) and [linked acceptance](LINKED_ORACLE.md). Use your own
unpatched `resources/th128.exe` and the [TH128-local environment](SHARED_TOOLS.md).
Check for dirty work and running local jobs, then verify once before any
target-dependent work:

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

If resuming WinMain on this machine, start with the existing receipt:

```bash
scripts/repo-python scripts/compare-linked-function.py --unit app-win-main
```

The expected result is **exact**: **2,444 B**, **223 linked fields**, zero
differences. For a missing or stale receipt, build `app-win-main` before
comparing. The detached Chain node initializer closes the startup schedule;
all [230 affected exact consumers](../.analysis/replay/winmain-chain-consumers.log)
passed in 85 build groups, including the [core Chain group](../.analysis/replay/app-chain-link-detached-core.log).
`CreateGameWindow` has its own primary linked recipe with the same real
caller, but is not exact.

`pause-replay-draw` (`th128::Ow19DrawTimedPair`) is now **exact**: **1,159 B,
73 fields** including both dispatch tables. The shared route/entry time
accessors and the name-entry row spill close the owner.
[Strict proof](../.analysis/replay/pause-replay-draw-strict.json).

## Open functions

Focus on one difficult owner and the helpers it actually depends on. If a
fresh hypothesis stalls, switch owners rather than sweeping easy matches.
These are last measured candidate/target extents, not exact credit. Private
logs cited below are available only on the originating machine.

| Unit | Bytes | Next useful gap |
| --- | --- | --- |
| `ecl-run-main` | 7453/7453 | The typed float reader restores both result edges in 62/64/66. All 180 fields replay; 47 ordinary bytes remain (31 scale-one SIBs and six branches), down from 68. Next: 68/70 still use the wrong writer and false block, and opcode 73's true paths join 66 rather than 72. Keep `Push` and `GetIntArg` unchanged; all 41 prior exact consumers passed. [Strict result](../.analysis/replay/ecl-float-operand-byte-view-strict.json) · [Cold listing](../.analysis/replay/ecl-float-operand-byte-view-canonical.list). |
| `card-effect-manager-update` | 4548/4540 | A local hit loop with an explicit distance exit removes the sample-entry jump and emits `JS`, but duplicates the coordinate conversions at the latch and outlines the pulse VM lookup. A shared latch restores one conversion site at the cost of the entry gap. No source change. Next: rank VM/HUD join or a different owner, not another signed-bound spelling. [Latch controls](../.analysis/work/focus/card-sweep-latch-and-inline-lookup.log). |
| `player-update-state` | 2896/2896 | The private singleton-sound and borrowed-bounds control now uses the real timer increment shape: all 102 fields replay with 17 ordinary bytes left. Two bound sums, two rank joins and the active `MOV EAX,1` still differ. A static sound-stop declaration fixes the receiver in isolation but needs a separate shared-API checkpoint. [Private comparison](../.analysis/player-stop-current/player-real-clock-strict.json). |
| `player-active-system` | 1449/1454 | HUD, indicator creation and positioning agree only as rebased windows. Next: fire tick reload, charge timer and sound receiver/stop ABI; four extra sound receiver fields remain. [Windows](../.analysis/replay/player-active-indicator-scale-windows.log) · [Fields](../.analysis/replay/player-active-indicator-scale-fields.log). |
| `bullet-frame-update` | 1840/1804 | Both 36 B x87 rectangle windows agree. The active rectangle still uses an EBX-relative center instead of EDI and is late; track its position lifetime, two effect-ID slots and drift vector. Preserve the exact `StepExFlag20000` helper. [Fields and windows](../.analysis/replay/bullet-frame-scaled-hitbox-fields.log). |
| `gui-overlay-draw` | 1750/1750 | Reading the live score between the high-score alpha and packed-color writes restores the missing alpha store. All 86 field identities resolve, 78 are positioned, and 52 diagnostic differences remain. Focus next on the score sampler and position publication order, percentage reload, and boss-timer setup. [Cold listing](../.analysis/replay/gui-overlay-high-score-publication-canonical.list) · [Fields](../.analysis/replay/gui-overlay-high-score-publication-field-positions.log). |
| `player-initialize` | 1485/1485 | Separate failure checks share one early error block; reading the two adjacent shot selectors together restores the first idle-VM resource spill. All 43 field identities resolve, nine are positioned, and 35 diagnostic differences remain. Shot-load setup is still one byte short; timer/preset lifetimes and the first bounds X sum differ. [Cold listing](../.analysis/replay/player-init-raw-profile-selection-canonical.list) · [Fields](../.analysis/replay/player-init-raw-profile-selection-fields.log). |
| `laser-line-commands` | 1736/1734 | `0x400` advances the live cursor and `0x800` reuses the zero latch. Next: `0x200` resource/script order, the immediate VM word, and the volley fields. [Windows](../.analysis/replay/line-ex-cursor-latches-windows.log). |
| `laser-line-cancel-box` | 1773/1773 | Independent world-coordinate references restore the leading-cut Y/Z sums. All 34 fields replay; **18 ordinary bytes** remain at 14 instruction positions. Both short branches and all three exact peers still pass. Next: exchanged sample-count/rotation slots and x87 operand selection in the first sample. [Strict result](../.analysis/replay/line-box-independent-world-axes-strict.json) · [Cold listing](../.analysis/replay/line-box-independent-world-axes-canonical.list). |
| `laser-reflect` | 1484/1469 | Making `NormalizeAngle` visible to LTCG recovers the side-wall manager use and final `-192.0f` reload. Next: move the bottom-wall manager reload ahead of the two x87 loads. The capacity-reject edge currently duplicates those loads and jumps back from the left allocator. [Cold diff](../.analysis/laser-reflect-current/angle-visible-cold.diff). |
| `title-frame-update` | 1148/1180 | The maintained link uses the real replay lifetime and page providers; 88 diagnostic differences remain, down from 252. Mode 1 still shares two call sites where the target has distinct calls, and its receiver uses the stack instead of EAX. The idle-demo comparison/remainder, stage stores and clamps also differ. All 21 prior exact `TitleFrame.cpp` consumers passed. [Cold listing](../.analysis/replay/title-frame-real-preview-and-pages-canonical.list) · [Strict extent rejection](../.analysis/replay/title-frame-real-preview-and-pages-strict.log). |

`replay-load-slot`, the title preview loader at `0x004410F0`, is now
**exact: 177 B, 10 fields**. Keeping it with the replay manager constructor
lets VC10 inline the 17-slot EH vector construction. All 15 affected
prior exact units pass. [Strict proof](../.analysis/replay/replay-load-slot-shared-lifetime-strict.json).

`game-thread-shutdown` is now **exact: 1,233 B, 124 fields, zero differences**.
Keep the shared Mother pause helper and `/EHsc` on the shutdown caller, not
just the pool destructor provider. The two pool calls now pass `this` in
EAX. The only affected exact consumer, `game-play-time-accumulate`, also passes.
[Strict proof](../.analysis/replay/game-shutdown-ehsc-caller-strict.json).

`create-game-window` now uses the real `WinMain` linked context instead of
normal COFF. **566 B, 43 replayed fields, 12 ordinary differences**, all
from the exchanged frame-width and `GetSystemMetrics` registers. The
canonical `WinMain` proof still passes. [Strict window result](../.analysis/replay/create-window-linked-owner-strict.json).

`laser-infinite-frame` (`th128::LaserInfiniteFrame::Update`) is now
**exact: 852 B, 28 fields, zero differences**. Copying the boss position as
coordinate words restores the X-motion operand order while keeping the raw
copies, phase table, hold-to-shrink fallthrough, and both sprite-size reloads.
[Strict proof](../.analysis/replay/infinite-frame-boss-position-copy-strict.json).

`laser-curve-initialize` replays all **28** fields at 1,570 B, with **22**
ordinary byte differences (down from 30). Independent destination references
restore the default interval X/end store order. Only the initial copy at
`+0x191..+0x1A6` remains: the target loads Y and runs `FUCOMPP` before
publishing the sample buffer. [Strict result](../.analysis/replay/curve-init-independent-end-strict.json).
The new `laser-curve-cancel-box` recipe restores the original `EBP-0x380`
frame through the real rectangle-segment caller. It emits **1,057/1,065 B**
and all 18 binding identities but fails the extent gate. Next: the head
compaction loop and the split factory's manager/count lifetime.
[Cold listing](../.analysis/work/focus/curve-cancel-box-real-segment-cold.list).

`laser-beam-frame` is now **exact: 1,410 B, 39 fields, zero differences**.
The inline origin move restores the early Z add without reversing the nine
sweep sums. [Strict result](../.analysis/laser-beam-current/move-origin-strict.json).

The beam's three ray helpers (`laser-beam-object-limit`,
`laser-beam-enemy-limit`, `laser-ray-circle-intersect`) have frontier
recipes with the same caller. All three still inherit its stack alignment,
where the target realigns in the helpers. In-place rotation leaves the
object limiter at 141/143 paired; the enemy limiter still differs in its
squared-distance test. The ray/circle helper still needs its ordered rejection
branches and rounded squared-distance comparison.
[Cold comparisons and controls](KNOWLEDGE_BASE.md#the-two-beam-blocker-calls-inherit-the-wrong-frame-alignment).

Other leads: `item-manager-calc` has all 113 bindings at 2,824 B, 109
positioned. The kind-8 lower clamp sits ahead of retirement instead of behind
it. The kind-3 rank add already joins the kind-8 publication at `+0x5EA`;
explicitly sharing the clamp and retirement does not recover the lower edge.
Both score popup/award pairs are positioned. The kind-3 pan and movement
x87 pairs remain. [Field audit](../.analysis/replay/item-rank-retirement-maintained-fields.log).
`title-main-menu` independently replays all
118 fields at 2,816 B; the eight ordinary differences are the swapped
address setup and argument push at the entrance timer call. The private
value-first signature matches the menu but breaks exact ANM, pause and
dialogue contexts. [Strict title result](../.analysis/replay/title-main-pointer-first.json).
Borrowing both step coordinates in the 303 B scene mesh
rectangle changes exact `scene-calc`. Consult the
[knowledge base](KNOWLEDGE_BASE.md) by owner or address for those controls and
for movement, GUI overlay and the curve lasers.

`laser-curve-run-ex` publishes volley ways and layers after the angles:
**1,976 B / 160 positions**, down from 165. The cancel dispatch now uses
EAX. Both timed successor bodies still need their own polar call and end
literal; the maintained link has 29 of 31 external identities. All five
prior exact consumers passed. [Cold listing](../.analysis/replay/curve-ex-late-volley-counts-canonical.list).

`ending-script-run` links the real texture writers and now matches the slow
fractional tick's x87 operand order: **1,696 B / 68 positions**, down from
70. All eight affected exact consumers passed. The first-line ID spill and
wait-6 sound block still displace fields. [Cold listing](../.analysis/replay/ending-live-fraction-canonical.list) ·
[Field census](../.analysis/replay/ending-live-fraction-fields.log).

Use [functions.csv](../config/functions.csv) and
[match-units.toml](../config/match-units.toml) for source-present owners without
recipes. A `frontier = true` recipe marked **Superseded** may be an alternate
context for an address already in [matches.csv](../config/matches.csv), not
open work. `scripts/repo-python scripts/wip/sourceless.py` lists one subset of
unclassified rows without a mapping or recipe; it is not an inventory-closure
check. Some entries are library candidates still awaiting origin review.

## Working loop

1. Inspect the relevant sources and recipe first. Register, call ABI and frame
   differences often come from the link context: check real callers and
   providers before changing source shape. Use `scripts/ghidra.py` through
   `scripts/repo-python` for attested Ghidra queries.
2. Run trial edits in `.analysis/work/shadow/`. A new work copy needs `config`,
   `docs`, `probes`, `scripts`, `src` and links to the local `.tools` and
   `resources`. In an existing copy, diff the selected recipe, support sources
   and transitive headers before use. Preserve private drafts; never overwrite
   the canonical manifest wholesale from a work copy. Use one bounded,
   low-priority build at a time and leave other workloads alone.
3. `scripts/repo-python scripts/wip/align.py UNIT` makes a diagnostic link and
   aligns the instruction stream. Use `--listing FILE` to read a saved full
   listing instead (one function per file). Pairing ignores some operand and
   branch differences; it is not byte equality. `whole.py --dir DIR --diff
   UNIT --full` inspects an existing image and does not prove build freshness.
4. Validate a viable change with `build-match-unit.py --unit UNIT` and the
   matching linked or COFF comparator. Review the declared field identities
   against the target; `scripts/wip/auditlinks.py` is a diagnostic aid, not a
   substitute for that review. The complete extent, physical tables/tails and
   exhaustive field replay must agree before removing `frontier = true` and
   accepting with `scripts/record-source.py UNIT --exact EVIDENCE` and its
   required metadata. Regenerate progress only if the ledgers change.
5. Use `scripts/repo-python scripts/wip/replay-consumers.py --list src/Changed.cpp`
   to find exact consumers and group them by link context. Pass the affected
   `.cpp` includers for a header edit; the tool does not follow includes.
   Reuse current receipts or rebuild just those contexts and check each unit.
   `replay-exact-units.py --source` selects primary owners only. Finish with
   `git diff --check` and a plain local checkpoint. Documentation-only edits
   need diff review, not replay.

## Storage and recovery

**Never run `git clean -fdx` or follow `.tools` symlinks during a scan** (Wine's
`z:` points outside the repository). Keep the target, `.tools/`, the isolated
Wine prefix and `ghidra-project/`. Keep the primary checkout's canonical build
receipts **with** their PE/MAP/PDB, objects and anchor files; a receipt JSON
alone cannot replay. Prune duplicate shadow links, superseded object caches
and diagnostic binaries before deleting anything needed by a current receipt.

`.analysis/HANDOFF.md` is the private map of retained listings, logs and drafts.
`work/shadow/` is a scratch copy, not a synchronized checkout. Some old
knowledge-base links point at removed experiments and are provenance only.
Rebuild a missing canonical context from its recipe, not by copying old
artifacts into it. `build-match-unit.py` without `--unit` builds every recipe;
there is no need for that on a routine restart.
