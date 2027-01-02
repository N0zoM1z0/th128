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

## Pick up the next large owner

Continue `DebugMenuDrawing::Draw`: sharing only the final sprite call
restored **780 B / 58 field identities**, including an exact **504 B**
prefix. The enemy-count case uses EAX instead of EDX for the first
absolute load, making it one byte short and moving 13 external fields
and the state-3 destination. Keep the separated preparations and exact
**10 B** registered draw entry.

```bash
scripts/repo-python scripts/compare-linked-function.py --unit debug-menu-draw
```

`LaserLineInf::Slot01` remains **1,734 B / 23 replayed fields / 22 ordinary
differences**. Early bounce mask capture still uses ESI and adds byte
differences; keep the current publication order. The turn mode load and
volley X input order remain independent leads.

`TitleCardHistory::RefreshRows` remains **851 B / eight of 16 fields
positioned**, with both counters read from the displayed record. The
name-buffer, counter and VM-head controls reproduce the current owner;
the split byte-base views shrink it. Preserve the latch and the exact
**2,812 B** `UpdateTitleMode10` caller.

CardEffect's normal-hit entry is still open. Keep the **1,251 B** prefix
and the rebased hit and UI windows in the **4,540 B** candidate. A real
aim provider changes only Volley, not the five-byte hit shift.

`ShootEnemyVolley` remains **140/147 B** with the correct ESI shooter and
ECX aim. Grouping it with `ShootSingleEnemyBullet` restores local
alignment (**152 B**) but passes the shooter on the stack. Grouping it with
EX alone is neutral. The [frame comparison](KNOWLEDGE_BASE.md#the-live-volley-provider-restores-the-sweeps-shooter-packet-layout)
pairs all other instructions and fields. Keep both conclusions distinct
from the exact single-shot, EX and Dispatch receipts.

`laser-curve-count-in-box` still replays **741 B / 28 fields**, with 28
ordinary bytes due to one EBX/EDI exchange. The boss-lookup and loop
controls did not resolve it. Both exact siblings passed in the last
`LaserFreezeCount` build. Do not reopen the aligned field positions.

The adjacent `laser-curve-cancel-box` is still **1,057/1,065 B**. Keep
the real rectangle-segment caller and 0x380 frame. The returned-count
scan saves only the center pointer and expands the frame.

Curve EX's two target timed arms are **247 B** each, with identical
relative bindings and cap paths. Member-pointer outputs in the split
recover the case-8 speed address form but lose another positioned field;
branch-local caps merge six fields. No maintained EX source changed.

`item-manager-calc` still has **109/113** positioned fields. Replacing the
probe callback with `CbdCb429360` while keeping the rank getter edge
preserves all 2,372 non-field bytes and 113 bindings of the candidate.
The floor placement is not explained by that callback.

`player-active-system` remains **1,444/1,454 B / 67 emitted fields** in its
maintained recipe. The separate real-menu control has **38 ordinary bytes**
left; defining the sound singleton with stock `PlaySfx` or using a blend
bit field did not improve it. The ECL saved-slot and CardEffect list-phase
controls did not change either maintained owner.

`player-shot-emit` (**1,023 B / 42 fields**), `player-shot-cadence`
(**76 B / three fields**) and `player-shot-burst-polar` (**32 B**) now
pass in `PlayerShotEmit`. Their separate burst body is still open; don't
reopen the matched emitter or change compiler security flags to force
its frame. See the [emitter finding](KNOWLEDGE_BASE.md#the-ui-node-selection-and-secondary-id-owner-close-the-player-shot-emitter)
and [cold replay](../.analysis/replay/player-shot-emit-ui-node-cold.json).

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
