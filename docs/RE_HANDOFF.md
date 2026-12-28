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

The expected result is a **mismatch**: all **223 fields** replay in place,
with **26 ordinary differing bytes** in the half-open interval
`[+0x177, +0x196)`. For a missing or stale receipt, run
`scripts/repo-python scripts/build-match-unit.py --unit app-win-main` and
compare again. Treat `CreateGameWindow` as a separate
owner: its 566 B comparison in the WinMain link is diagnostic, not its own
normal-COFF comparison.

## Open functions

Focus on one difficult owner and the helpers it actually depends on. If a
fresh hypothesis stalls, switch owners rather than sweeping easy matches.
These are last measured candidate/target extents, not exact credit. Private
logs cited below are available only on the originating machine.

| Unit | Bytes | Next useful gap |
| --- | --- | --- |
| `app-win-main` | 2444/2444 | Only the order of the inlined Chain stores remains. The target stores the calc callbacks/priority, takes the draw address, clears calc flags, then publishes calc links. The candidate takes the draw address first and clears flags after the links. Explicit null arguments, moving the constructor inline, and setter order were neutral; record copies regressed. Keep shared Chain trials private until a promising change warrants consumer replay. [Strict result](../.analysis/replay/app-main-startup-reset-teardown.json) · [Six exact consumers](../.analysis/replay/app-main-startup-reset-teardown-scope.log). |
| `ecl-run-main` | 7453/7453 | Opcode 61's writeback belongs before 63, not after it. Track the `+0x5E2` and `+0xB6F` SIB orders separately. Generic comparison pushes duplicate a checked head or move the switch suffix. Preserve the exact standalone `Push` and `GetIntArg`. [Fields](../.analysis/replay/ecl-run-int-publish-fields.log) · [Writeback controls](../.analysis/work/focus/ecl-comparison-writebacks.log). |
| `card-effect-manager-update` | 4548/4540 | Sweep entry/sign branch, exchanged stack slots, rank VM layout, and the physical table. Inlining the sweep alone restores `JS` but still leaves a gap and regresses the pulse lookup. [Controls](../.analysis/work/focus/card-local-sweep-branches.log). |
| `player-active-system` | 1449/1454 | HUD, indicator creation and positioning agree only as rebased windows. Next: fire tick reload, charge timer and sound receiver/stop ABI; four extra sound receiver fields remain. [Windows](../.analysis/replay/player-active-indicator-scale-windows.log) · [Fields](../.analysis/replay/player-active-indicator-scale-fields.log). |
| `bullet-frame-update` | 1840/1804 | Both 36 B x87 rectangle windows agree. The active rectangle still uses an EBX-relative center instead of EDI and is late; track its position lifetime, two effect-ID slots and drift vector. Preserve the exact `StepExFlag20000` helper. [Fields and windows](../.analysis/replay/bullet-frame-scaled-hitbox-fields.log). |
| `player-initialize` | 1483/1485 | All 43 field identities and the rebased 41 B shot-cost publication agree. Error/cache block order, timer/config lifetimes and X-add order remain. [Fields](../.analysis/replay/player-init-shared-cost-owner-fields.log). |
| `laser-line-commands` | 1736/1734 | `0x400` advances the live cursor and `0x800` reuses the zero latch. Next: `0x200` resource/script order, the immediate VM word, and the volley fields. [Windows](../.analysis/replay/line-ex-cursor-latches-windows.log). |
| `laser-line-cancel-box` | 1781/1773 | Two near branches account for the eight extra bytes even though their final displacements match. The positive-count scan shortens them but regresses x87 order. Initial X and slot assignments also differ. [Displacements](../.analysis/replay/line-box-final-branch-displacements.log). |
| `laser-reflect` | 1484/1469 | Making `NormalizeAngle` visible to LTCG recovers the side-wall manager use and final `-192.0f` reload. Next: move the bottom-wall manager reload ahead of the two x87 loads. The capacity-reject edge currently duplicates those loads and jumps back from the left allocator. [Cold diff](../.analysis/laser-reflect-current/angle-visible-cold.diff). |
| `laser-beam-frame` | 1410/1410 | All 39 fields replay. The inline velocity writer and shared origin leave just six bytes in the first Z addition. Preserve the ray-distance slots and variable-ID pan caller. [Strict result](../.analysis/laser-beam-current/borrow-origin-strict.json). |

The beam's three ray helpers (`laser-beam-object-limit`,
`laser-beam-enemy-limit`, `laser-ray-circle-intersect`) have frontier
recipes with the same caller. All three still inherit its stack alignment,
where the target realigns in the helpers. The ray/circle helper also needs
its ordered rejection branches and rounded squared-distance comparison.
[Cold comparisons and controls](KNOWLEDGE_BASE.md#the-two-beam-blocker-calls-inherit-the-wrong-frame-alignment).

Other leads: `item-manager-calc` still differs at the kind-8 lower clamp,
kind-3 panning receiver and x87 pairs; `player-update-state` still needs a
solution for `StopSfx` that preserves its exact consumers. The title main menu
matches with a private value-first timer ABI, but that breaks exact ANM, pause
and dialogue contexts. Borrowing both step coordinates in the 303 B scene mesh
rectangle changes exact `scene-calc`. Consult the
[knowledge base](KNOWLEDGE_BASE.md) by owner or address for those controls and
for movement, Ending, GUI overlay and the curve lasers.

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
