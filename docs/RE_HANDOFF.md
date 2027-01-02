# TH128 reconstruction handoff

**Resume with `player-shot-emit` in `PlayerShotEmit`.** The cold
**1,023 B / 38 of 42 fields positioned** owner has a byte-identical
**715 B** prefix and **90 B** tail. Keep the arena/launch path and work
on the primary-ID register split and secondary resource setup. Keep the
raw secondary ID publication; four field positions and 115 ordinary bytes
remain in the middle. Cadence now passes the origin in ECX; the burst
frontier has a larger frame, while the polar leaf stays exact.
[Cold windows](../.analysis/replay/player-shot-emit-gate-cold-windows.log) ·
[Cold callers](../.analysis/replay/player-shot-emit-slot-cold-callers.list).

For `item-manager-calc`, moving the floor across switch labels adds a
rank binding without moving the cold block. Keep the positioned table
and pickup windows. The 4,540 B CardEffect owner still needs its
sample/reject edges; the inclusive-row donor isn't a match.
For `ecl-run-main`, the `EclRunMainUnalignedCaller` receipt still replays
**7,453 B / 180 fields** with **seven ordinary SIB-byte differences**.
Moving the stack-member displacement does not fix the return reads;
reversing the equality operands moves conversion fields at equal extent.
Preserve the case-66 reader and existing joins. For `laser-curve-run-ex`,
keep the **2,004 B / 31 external identities / 16 positioned** donor
private; the extra case-8 transfer before the cap is still open.
[ECL strict replay](../.analysis/replay/ecl-run-resume68-strict.json) ·
[Equality field sites](../.analysis/replay/ecl-run-resume69-equality-field-sites.log) ·
[Curve donor parity](../.analysis/replay/curve-ex-resume67-archived-donor-parity.log).

[PROGRESS.md](PROGRESS.md) is the status report. The full authored
denominator is still unknown. The native Windows product has not been
linked or runtime-validated; diagnostic images are not playable builds.
The reviewed [CRT gaps](KNOWLEDGE_BASE.md#seven-neighboring-crt-gaps-contain-1199-bytes-of-library-code)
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

Start by checking the chosen owner's existing result, for example:

```bash
scripts/repo-python scripts/compare-linked-function.py --unit ecl-run-main
```

A current receipt with a nonzero diff is useful frontier evidence. Build
only if that context is missing, stale, or changed. Check
[matches.csv](../config/matches.csv) before reopening a function mentioned
in an old diagnostic. In particular `bullet-frame-update`,
`enemy-frame-collect-damage`, `popup-show`, `laser-curve-initialize`,
`item-collect-point` and `title-main-menu` are exact in their primary
recipes. Their related owners are separate: the damage shot-hit provider,
Curve EX, item Calc and title frame are still open.

## Choose the next owner

These are last measured checkpoints, not a freshness sweep. Equal size,
rebased windows and resolved symbols do not grant exact credit. “Ordinary
bytes” means bytes remaining after the strict field replay succeeds.

| Owner | Current evidence and next useful constraint |
| --- | --- |
| `ecl-run-main` | **7,453 B / 180 replayed fields / seven ordinary bytes**, all scale-one SIB base/index swaps. Use `EclRunMainUnalignedCaller`. Keep the sampled-word reader for the right `<=` input. The resume words, both integer add tags and the `59` and `64` comparison tags remain open. [Strict result](../.analysis/replay/ecl-run-ordered-word-cold-strict.json). |
| `card-effect-manager-update` | **4,540 B / 40 listing positions / 123 of 171 external fields positioned**. The **1,251 B** prefix through the first length guard already agrees in place; the **2,062 B** grid/HUD suffix before the table misses only five stack displacements. Recover the sample entry and reject edges before touching the hit body. The rebased **458 B** hit/volley block only misses its two exits to the unmoved clear. The unpadded row control with `y <= -1` positions 133 fields but disturbs the prefix and still adds a result test; keep it as a donor. [In-place windows](../.analysis/replay/card-sweep-residual-windows.log) · [Hit proof](../.analysis/replay/card-sweep-rebased-handler-proof.log) · [Split values](../.analysis/replay/card-sweep-scoped-entry-allocation-proof.log). |
| `item-manager-calc` | **2,824 B / 25 listing positions / 109 of 113 fields positioned**. Use `ItemManagerCalcFrontier`, not the incidental `ItemManagerCalc` copy. The floor is placed before retirement in early `FgFlowOpts`, not during final scheduling. Keep the exact rebased retirement/floor blocks and the motion, score and popup windows; returning the marker from retirement does not move the floor. [Rebased proof](../.analysis/replay/item-calc-post-point-retirement-layout.log) · [Placement trace](../.analysis/replay/item-calc-current-rank-placement-proof.log). |
| `laser-curve-run-ex` | Maintained **1,976 B / 29 of 31 external identities / three positioned**. The private timeout-snapshot split is **2,004 B / 31 identities / 16 positioned**. It preserves both **119 B** first-interval windows and the **175 B** volley setup rebased at +5. Its case-8 terminal literal is still four bytes late. A signed cancel snapshot gives **1,996 B / 16 positioned**, but loses the volley window (167 B). Keep the 2,004 B split as the stronger donor; fix the two cursor exits without shortening the packet. [Timeout snapshot](../.analysis/replay/curve-ex-timeout-duration-snapshot-proof.log) · [Signed control](../.analysis/replay/curve-ex-volley-signed-capture-windows.log). Related `laser-curve-draw`: **863 B / 11 of 39 fields positioned** diagnostically. Keep the UV-before-index loop progress and the exact in-place [130 B submission suffix](../.analysis/replay/curve-draw-progress-cold-tail-proof.log). |
| `gui-overlay-draw` | **1,750 B / 83 of 86 fields positioned**. The high-score row and the beginning of the current-score row agree in place. Current-score digit `+0x3A1`, chance numerator `+0x415`, and boss Y `+0x5E4` remain displaced. Preserve the **345 B / 21-field** window at `+0x45F..+0x5B8`; the older chance donor no longer composes with the improved score path. [Cold windows](../.analysis/replay/gui-overlay-score-stage-cold-windows.log). |
| `laser-line-cancel-box` | **1,773 B / 34 replayed fields / 10 ordinary bytes**. Both initial world XY adds and the three leading-cut adds now agree. Keep the paired half-step/translated axis values and the separately borrowed scaled-offset lanes. The remaining differences are stack homes, chiefly the count and shared rotation/effect scratch. [Cold comparison](../.analysis/replay/line-box-axis-pair-cold-strict.json). |
| `laser-line-commands` | **1,734 B / 23 replayed fields / 22 ordinary bytes**. Preserve the positioned volley suffix. The early turn-mode snapshot can fix the increment position and affect the distant zeroing register, but worsens the full owner. [Strict baseline](../.analysis/replay/line-ex-early-x-canonical-strict.json) · [Control results](../.analysis/replay/line-ex-local-publication-ownership.log). |
| `player-move-from-input` | **1,682 B / 46 listing positions / 35 of 38 fields positioned**. Keep the unweighted X output of the numerator constructor and the separate Y advance. The **53 B** translated-position/callback window now agrees in place with the separate position publisher. The **311 B** entry agrees and the **416 B** facing-through-focus window still misses only two stack displacements. The **277 B** rendering tail misses one stack displacement. The **38 B** retirement suffix agrees rebased by two bytes, including both stop calls and the scale literal. The dividend spills and snap/advance joins remain open. The private **1,681 B** dividend-output donor supplies the in-place **71 B** collapse/retirement witness with the right frame, but positions only 30 fields. [Cold proof](../.analysis/replay/player-movement-translation-output-cold-proof.log) · [Donor windows](../.analysis/replay/player-movement-dividend-out-parameter-windows.log). |
| `player-initialize` | **1,484/1,485 B / 43 field identities / eight positioned**. The **1,358 B** post-load suffix agrees after rebasing **31** fields. Keep the primary-only square-extent helper, live preset reads and shot-clock order. The remaining cache-miss setup uses `EAX/ECX` instead of target `ECX/EDX`. [Cold suffix proof](../.analysis/replay/player-init-square-extent-cold-proof.log). |
| `player-active-system` | **1,444/1,454 B** in the canonical recipe. The live indicator resolver restores the rebased null compare without changing any of 67 emitted fields. A private real sound-menu context replays all **1,454 B / 64 fields** with **38 ordinary bytes** left in the indicator tail; do not substitute that context for acceptance. [Cold byte proof](../.analysis/replay/player-active-indicator-lookup-byte-proof.log) · [Private controls](../.analysis/replay/player-active-retirement-and-shared-gauge-owner.log). |
| `title-frame-update` | **1,180 B / 69 of 79 external and all 18 local fields positioned**. Keep the combined idle admission and source-cursor copy, direct startup-route stores, and ordinary mode-1 continuation. Exact windows: `+0x0..+0x4E`, `+0x70..+0x99` and the full **869 B** suffix at `+0x137`. The **30 ordinary differences** outside unresolved fields are all in the demo prefix. [Cold windows](../.analysis/replay/title-frame-idle-copy-cold-windows.log) · [Scoped replay](../.analysis/replay/title-frame-idle-copy-cold-consumers.log). |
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

The [private handoff](../.analysis/HANDOFF.md), `.analysis/` evidence and
`build/` stay on this machine; they are not transferred by Git. A fresh
checkout can use the tracked recipes without them. Old knowledge-base
links may refer to intentionally pruned experiments. `build/objcache/`
is scratch and may be deleted, along with named superseded trial
directories, after builds stop. Keep the best local candidates and their
field reports. If a variant run is killed, inspect `git diff` and its
scratch source: old runners edit the tracked file in place.
