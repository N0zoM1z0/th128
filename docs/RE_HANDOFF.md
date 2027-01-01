# TH128 reconstruction handoff

**Resume with one large owner.** `bullet-frame-update` now compares
exactly at **1,804 B / 63 fields**. Keep the active collision-disabled exit
to the common bounds/animation continuation and the ordinary graze comparison.
`enemy-frame-collect-damage` is exact in `EnemyFrameDamageCollector`; its
shot-hit provider is still open. See [PROGRESS.md](PROGRESS.md) for ledger totals.
The full authored denominator is still unknown. The native Windows product
has not been linked or runtime-validated; diagnostic images are not playable
builds. The reviewed [CRT gaps](KNOWLEDGE_BASE.md#seven-neighboring-crt-gaps-contain-1199-bytes-of-library-code)
and DirectInput tables are not missing authored code.

## Resume here

Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md), [Oracles](ORACLES.md)
and [linked acceptance](LINKED_ORACLE.md). Preserve existing dirty work. The
only target is the private original Japanese TH12.8 v1.00a at
`resources/th128.exe`, with pinned VC10 RTM and the
[TH128-local runtime](SHARED_TOOLS.md). Before new target-dependent work,
attest once per session:

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

`popup-show` now matches **1,072 B / 56 fields**. Keep the staged marker
publication in the two numeric arms and the live separator manager reads.
Other recent exact additions include `laser-curve-initialize`,
`item-collect-point` (**231 B / 19 fields**) and `title-main-menu`
(**2,816 B / 118 fields**).
Keep the point helper's real kind-1 Calc caller and PlayerOptions entry,
and keep the title entrance clock returned directly from each VM lookup.
Their evidence is in [matches.csv](../config/matches.csv); the enclosing
item Calc is not exact.
Do not reopen exact `player-update-state`, `player-option-beam-update`,
`app-win-main`, `game-thread-shutdown`, `replay-load-slot`,
`pause-replay-draw`, `laser-beam-frame`, or `laser-infinite-frame` based on
old listings or support copies. Keep the real replay lifetime and scoped
caller `/EHsc` where the recipe declares it.

## Choose the next owner

These are last measured checkpoints, not a freshness sweep. Equal size,
rebased windows and resolved symbols do not grant exact credit. “Ordinary
bytes” means bytes remaining after the strict field replay succeeds.

| Owner | Current evidence and next useful constraint |
| --- | --- |
| `ecl-run-main` | **7,453 B / 180 replayed fields / 13 ordinary bytes**, all scale-one SIB base/index swaps. Use `EclRunMainUnalignedCaller`. Integer inequality now agrees through its private publisher; the left float `>=` tag reopens. Multiply/divide, float `>`, and integer OR still agree. Keep the new right-hand integer equality reader scoped to opcodes 59 and 61. Work on the remaining address producers without moving the shared exits. [Strict result](../.analysis/replay/ecl-run-equality-operand-strict.json) · [Case/SIB census](../.analysis/replay/ecl-run-equality-operand-sib-proof.log). |
| `card-effect-manager-update` | **4,540 B / 40 listing positions / 123 of 171 external fields positioned**. The **1,251 B** prefix through the first length guard already agrees in place; the **2,062 B** grid/HUD suffix before the table misses only five stack displacements. Recover the sample entry and reject edges before touching the hit body. The rebased **458 B** hit/volley block only misses its two exits to the unmoved clear. The unpadded row-scope control still adds a result test. [In-place windows](../.analysis/replay/card-sweep-residual-windows.log) · [Hit proof](../.analysis/replay/card-sweep-rebased-handler-proof.log) · [Split values](../.analysis/replay/card-sweep-scoped-entry-allocation-proof.log). |
| `item-manager-calc` | **2,824 B / 25 listing positions / 109 of 113 fields positioned**. Use `ItemManagerCalcFrontier`, not the incidental `ItemManagerCalc` copy. The floor is placed before retirement in early `FgFlowOpts`, not during final scheduling. Keep the exact rebased retirement/floor blocks and the motion, score and popup windows; returning the marker from retirement does not move the floor. [Rebased proof](../.analysis/replay/item-calc-post-point-retirement-layout.log) · [Placement trace](../.analysis/replay/item-calc-current-rank-placement-proof.log). |
| `laser-curve-run-ex` | Maintained **1,976 B / 29 of 31 external identities / 3 positioned**, missing the case-8 polar call and a terminal literal. The private **2,008 B / 31 identities / 16 positioned** split borrows case 8's angle/speed pair and caps its selected interval once. Both **119 B** first-interval windows match in place; the four-byte transfer before case 8's terminal store remains, and the **175 B** volley setup agrees at +5. Preserve the maintained pre-append windows; the split is not an exact replacement. [Maintained windows](../.analysis/replay/curve-ex-line-volley-byte-proof.log) · [Current split proof](../.analysis/replay/curve-ex-interval-polar-current-receiver-proof.log). |
| `gui-overlay-draw` | **1,750 B / 78 of 86 fields positioned**. A private depth-before-sample donor positions the chance numerator at `+0x415` (79 fields overall), leaving 11 ordinary differences in that row. Preserve the in-place **345 B / 21-field** window at `+0x45F..+0x5B8`. The two score rows, boss Y literal and best-time alpha schedule remain open. [Donor audit](../.analysis/replay/gui-overlay-positioned-chance-depth-owner.log). |
| `laser-line-cancel-box` | **1,773 B / 34 replayed fields / 10 ordinary bytes**. Both initial world XY adds and the three leading-cut adds now agree. Keep the paired half-step/translated axis values and the separately borrowed scaled-offset lanes. The remaining differences are stack homes, chiefly the count and shared rotation/effect scratch. [Cold comparison](../.analysis/replay/line-box-axis-pair-cold-strict.json). |
| `laser-line-commands` | **1,734 B / 23 replayed fields / 22 ordinary bytes**. Preserve the positioned volley suffix. The early turn-mode snapshot can fix the increment position and affect the distant zeroing register, but worsens the full owner. [Strict baseline](../.analysis/replay/line-ex-early-x-canonical-strict.json) · [Control results](../.analysis/replay/line-ex-local-publication-ownership.log). |
| `player-move-from-input` | **1,677/1,682 B / 96 listing positions / 27 of 38 fields positioned**. Keep the **311 B** entry, native motion-input commit and separate live focus ID. The **416 B** facing-through-focus window now misses only two vertical stack displacements. Recover stack sharing for saved Y, factory result and option countdown rather than chasing the same extent. [Cold proof](../.analysis/replay/player-movement-native-commit-cold-proof.log). |
| `player-initialize` | **1,484/1,485 B / 43 field identities / eight positioned**. The **1,358 B** post-load suffix agrees after rebasing **31** fields. Keep the primary-only square-extent helper, live preset reads and shot-clock order. The remaining cache-miss setup uses `EAX/ECX` instead of target `ECX/EDX`. [Cold suffix proof](../.analysis/replay/player-init-square-extent-cold-proof.log). |
| `player-active-system` | **1,444/1,454 B** in the canonical recipe. The live indicator resolver restores the rebased null compare without changing any of 67 emitted fields. A private real sound-menu context replays all **1,454 B / 64 fields** with **38 ordinary bytes** left in the indicator tail; do not substitute that context for acceptance. [Cold byte proof](../.analysis/replay/player-active-indicator-lookup-byte-proof.log) · [Private controls](../.analysis/replay/player-active-retirement-and-shared-gauge-owner.log). |
| `title-frame-update` | **1,176/1,180 B / 35 of 79 external fields positioned**. The real option-labels provider restores both EAX mode-1 calls; computing the nonempty cursor selection before publishing it positions both calls and ten more fields. The main-menu support copy agrees at **2,816 B / 118 fields**. Keep the provider and replay destructor. A private opposite-count-edge donor reaches **1,180 B / 56 external and 17 local fields positioned**, and its **325 B** mode-11-to-table suffix agrees in place. Use it for the idle-demo setup and the mode-1 table/fallback edges without replaying unchanged consumers. [Donor proof](../.analysis/replay/title-frame-sparse-clamp-byte-proof.log). |
| `sound-queue-update` | **1,356 B / 35 of 84 external fields positioned**. The signed SFX bank latch is now byte-identical at `+0x4FA`; its source change left all 93 bindings unchanged and passed all five exact consumers. The eight dispatch words are positioned but their destinations still differ. Work on command successor edges before revisiting the bank walk. [Latch proof](../.analysis/replay/sound-queue-signed-tail-byte-proof.log) · [Field census](../.analysis/replay/sound-queue-signed-tail-fields.log). |
| `anm-vm-view-corners-mode0-linked` | Canonical **1,209 B / three replayed fields / 30 ordinary bytes**. All four swapped x87 input pairs have their current order at `Lower` exit. The 1,107 B popup support copy lacks local realignment and is not a substitute. Fix the operand producers, not frame alignment. [Strict result](../.analysis/replay/anm-view-mode0-resume16-strict.json) · [Phase proof](../.analysis/replay/anm-view-mode0-resume16-phase-proof.log). |

Mode23 (`0x0045F610`) is **1,020 B / one field / 26 ordinary bytes**
in the maintained recipe. A private per-corner translation helper cuts that
to **10**; three operand pairs still differ at `Lower` exit. Keep the
[uniform donor](KNOWLEDGE_BASE.md#one-corner-owner-reduces-mode23-to-three-x87-pairs)
private until the remaining pairs are resolved rather than replaying the
shared ANM consumers for another partial change. The related
`laser-strip-draw` frontier replays **636 B / 32 fields**, with only the
world-Y `FLD`/`FADD` pair left at `+0x1A4` and `+0x1AA`.

`enemy-damage-shot-collect-hit` remains a **563 B / 0 of 16 fields
positioned** frontier. Use its `EnemyFrameDamage` caller context. A private
three-lane corner trial recovered the `0x24` frame and `EBP-4` result home,
but not the parameter registers or early rejects. Recover those together
before touching the VM replacement tail.
[Shot entry controls](KNOWLEDGE_BASE.md#shot-hit-world-space-corners-recover-the-frame-not-the-entry-abi).

Other hard paths are indexed by unit, symbol or address in the
[knowledge base](KNOWLEDGE_BASE.md) and the source/recipe ledgers. For
`ecl-run-call-sub`, use `EclRunMainCaller`, not the Run probe; the legacy
208 B resume suffix matches only rebased. [Curve initialization evidence](KNOWLEDGE_BASE.md#one-curve-receiver-closes-the-initializer)
is separate from the open Curve EX command arms. For `enemy-collision-box`, compare `EnemyCollisionBox`:
**644 B / seven fields / three ordinary bytes**; the 594 B `EnemyCollision`
copy does not have the target frame. `enemy-collision-circle` is already exact.

## Working loop

1. Read the selected [recipe](../config/match-units.toml), [boundary](../config/function-boundaries.csv),
   [source mapping](../config/functions.csv) and real callers/providers.
   Use `scripts/repo-python scripts/ghidra.py` for attested analyzer queries.
2. Compare the existing receipt before rebuilding. For a missing/stale
   family or changed source, build the selected unit only:

   ```bash
   scripts/repo-python scripts/build-match-unit.py --unit UNIT
   scripts/repo-python scripts/compare-linked-function.py --unit UNIT
   ```

   For normal COFF use `compare-coff-function.py --unit UNIT --json`. A
   receipt error invalidates the artifact; an extent/field error with a
   current receipt is a frontier result, not a reason to rebuild again.
   `scripts/repo-python scripts/wip/align.py UNIT` makes a diagnostic link. Use one bounded,
   low-priority build at a time; `--listing FILE` reuses an existing listing.
   `whole.py --dir DIR --diff UNIT --full` does not attest freshness.
3. For source changes, run complete-owner comparisons including all tails,
   tables and fields. Run `scripts/repo-python scripts/wip/replay-consumers.py --list src/Changed.cpp`
   to list exact linked consumers. Select those units
   only, including consumers of affected header includers; `--source`
   alone finds primary owners, not support dependencies. Only a strict
   zero-difference result can add a row to [matches.csv](../config/matches.csv).
   Update progress only for ledger changes. Docs-only work needs diff review;
   finish with `git diff --check`, a plain commit and a separate push check.

## Storage and recovery

**Never run `git clean -fdx` or follow `.tools` symlinks during a scan.**
Preserve the target, compiler payload, local Wine prefix, Ghidra project,
Factory state, and unique drafts. Keep canonical PE/MAP/PDB families with
their objects, anchors and receipts. A saved JSON or listing alone is not
a replayable family. A fresh clone needs its own private inputs and should
rebuild only the selected canonical context. Never promote a shadow build
by copying it into a canonical directory.

The [private handoff](../.analysis/HANDOFF.md) and `.analysis/` evidence stay
on this machine; they are not transferred by Git. Old knowledge-base links
may refer to intentionally pruned experiments. Remove `build/objcache/`
and named superseded trial directories only after builds stop. Keep the
best local candidates and their field reports. If a variant run is killed,
inspect `git diff`: its temporary source edits may not have been restored.
