# TH128 reconstruction handoff

## Start here

Read [AGENTS.md](../AGENTS.md), the [working loop](RE_WORKFLOW.md), and the
[Oracle rules](ORACLES.md) for [linked owners](LINKED_ORACLE.md). Check
`git status --short --branch` and preserve any existing work. The only
reconstruction target is the original Japanese TH12.8 v1.00a at the ignored
`resources/th128.exe`, with VC10 RTM and the
[TH128-local runtime](SHARED_TOOLS.md). Before new target-dependent work,
attest once per session:

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Use [PROGRESS.md](PROGRESS.md) for ledger-derived counts, not measurements
in this handoff or historical experiment logs. The full authored denominator
is still unknown. The native Windows product has not been linked or
runtime-validated; diagnostic images are not playable builds.

## First open owner: `player-shot-emit`

**`PlayerShotEmit` · `src/PlayerShotEmit.cpp` · target `0x0043ED60`.**
The cold VC10 RTM `/GL` owner has the target's **1,023 B**, with **38 of
42** fields in place. Its **715 B** prefix and **90 B** tail agree after
checking their in-place bindings. The remaining middle has four moved
fields and **115 ordinary differences outside those field bytes**. This is
not an exact result.

Keep the indexed option gate, slot search, launch setup and raw secondary
ID publication. The private slot-owned resolver restores the primary ID
register split, but emits **1,020 B**: the zero-ID, UI and secondary VM
paths still need work. Cadence and the burst polar leaf now both pass
strict replay. The burst itself is **229/206 B**; do not change compiler
security flags to force its frame.

```bash
scripts/repo-python scripts/compare-linked-function.py --unit player-shot-emit
```

With the current receipt, the expected result is `exhaustive linked fields
differ from manifest`. That is the remaining codegen issue, not a stale
receipt. See the [finding and failed controls](KNOWLEDGE_BASE.md#the-selected-shot-slot-restores-the-emitters-opening-and-launch)
and, on the shared machine, the [cold window report](../.analysis/replay/player-shot-emit-player-first-cold-windows.log) and [cadence replay](../.analysis/replay/player-shot-cadence-player-first-cold.json).

## Other large frontiers

These are last measured checkpoints. Window matches and private donors do
not earn exact credit. Check the [recipe](../config/match-units.toml) and
[matches.csv](../config/matches.csv) before reopening any owner.

| Owner | What to keep and investigate |
| --- | --- |
| `ecl-run-main` | `EclRunMainUnalignedCaller`: **7,453 B / 180 replayed fields / seven SIB bytes**. Preserve the case-66 reader and the comparison joins. Three resume reads, two add tags and the case-59/64 tags remain. `EclRunMainCaller` is the separate CallSub context. |
| `card-effect-manager-update` | **4,540 B / 123 of 171 external fields positioned**. Keep the exact **1,251 B** prefix, the rebased hit/volley body and the HUD suffix. The inclusive-row donor positions 133 but adds a result test; splitting the latch miss duplicates fields. Work on sample admission and rejects first. |
| `item-manager-calc` | `ItemManagerCalcFrontier`, not `ItemManagerCalc`: **2,824 B / 109 of 113 fields positioned**. Keep the table and pickup windows. The rank-floor order is already selected in early `FgFlowOpts`; moving the source label across reward cases adds a binding without solving it. |
| `laser-curve-run-ex` | Maintained **1,976 B / 29 of 31 external identities / three positioned**. The private **2,004 B / 31 identities / 16 positioned** timeout donor preserves both 119 B interval entries and the rebased 175 B volley setup. Its extra case-8 transfer remains; do not promote the donor. |
| `laser-line-cancel-box` | **1,773 B / 34 replayed fields / ten stack-displacement bytes**. Keep the paired half-steps and independent scaled offsets. The remaining count and rotation/effect scratch homes are tied in the compiler's stack sort. |
| `gui-overlay-draw` | **1,750 B / 83 of 86 fields positioned**. Preserve the high-score row and the **345 B / 21-field** percentage window. The current-score digit, chance numerator and boss Y fields are displaced. |
| `title-frame-update` | `TitleFrameWithPages`: **1,180 B / 69 of 79 external and all 18 local fields positioned**. Preserve the held-input gate, source-cursor copy and exact **869 B** suffix. Work in the demo prefix. |

`bullet-frame-update`, `enemy-frame-collect-damage`, `popup-show`,
`laser-curve-initialize`, `item-collect-point`, `title-main-menu`, and
`sound-test-menu-update` already have exact rows. The damage shot-hit leaf,
Curve EX, Item Calc, title frame and sound queue are separate owners.
Search the [knowledge base](KNOWLEDGE_BASE.md) by unit or address for other
frontiers and failed approaches.

## Build only what changed

1. Identify the [reviewed extent](../config/function-boundaries.csv),
   [mapped source](../config/functions.csv), recipe and real call context.
   Compare an existing current receipt before rebuilding. Only build the
   selected unit when its inputs changed or its artifact family is missing
   or stale:

   ```bash
   scripts/repo-python scripts/build-match-unit.py --unit UNIT
   scripts/repo-python scripts/compare-linked-function.py --unit UNIT
   ```

   For normal COFF, use `compare-coff-function.py --unit UNIT --json`.
   `scripts/wip/align.py` and `whole.py --dir DIR --diff UNIT --full` are
   diagnostics, not acceptance. Reuse listings and run one bounded,
   low-priority build at a time.
2. For a source change, compare the whole owned extent and all fields.
   Find directly affected exact linked contexts with
   `scripts/repo-python scripts/wip/replay-consumers.py --list src/Changed.cpp`.
   For a header, check affected includers as well. Replay those contexts
   only. Update exact credit only after strict zero differences.
3. For a documentation-only change, review the diff; no compiler, analyzer,
   full CI, or cold replay is needed. Finish with `git diff --check`. Keep
   commits plain and without trailers; verify the push separately.

## Storage and recovery

**Never run `git clean -fdx` or follow `.tools` symlinks during a scan.**
Keep the private target, pinned tools, game-specific Wine prefix, Ghidra
project, Factory state, unique drafts, and canonical build families
(PE/MAP/PDB, objects, anchors and receipt). A saved listing alone is not a
replayable family. Never copy a diagnostic build over a canonical one.

The [private handoff](../.analysis/HANDOFF.md), `.analysis/` and `build/`
are local only. A fresh clone needs its own private inputs; rebuild only the
selected recipe. Some historical knowledge links lead to pruned experiments.
`build/objcache/` and confirmed superseded diagnostic builds are disposable
after builds stop. If an old variant runner was interrupted, inspect
`git diff` first: some edit the tracked source in place.
