# TH128 reconstruction handoff

**Start with `AnmVm::Update` if continuing the latest work.** Checkpoint
`dd78537` keeps the full 13,604-byte contribution and recovers 26 ordinary
geometry/timer bytes without losing existing matches. It is **not exact**.
[Progress](PROGRESS.md) comes from the canonical ledgers. Neither the full
function inventory nor a linked and runtime-tested native product is proven.

## Resume a private checkout

This project targets only the original Japanese TH12.8 v1.00a,
`resources/th128.exe`. Read [AGENTS.md](../AGENTS.md), the
[workflow](RE_WORKFLOW.md), and the [Oracles](ORACLES.md) before editing.

```bash
git status --short --branch
git log -6 --oneline
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Preserve the pre-existing edit to `probes/ecl-vm-run-context.cpp` and the
untracked `src/` and `probes/` drafts. The maintained ECL runner probe is
`probes/ecl-run-caller-context.cpp`. Use explicit staging paths. Keep Wine
and Ghidra work serial and use this game's isolated [shared-tool setup](SHARED_TOOLS.md).

## Next reconstruction checkpoint

**`anm-vm-update-frame`**, `src/AnmVmScript.cpp`, `0x00459D90`.
The current canonical image is `build/match-linked/AnmVmUpdateBinding`:
**13,604/13,604 B**, **185/460** positioned fields, and **47/116 + 4/4**
positioned table destinations. The strict comparison rejects the field
layout, **not** the extent.

- Retain the 159 B case-75 wait/hold chain while putting the `-1/1/2`
  completion after case 39. All 95 direct fetch predecessors target the
  same entry in each image, but the candidate pads that entry to `+0x90`
  instead of the target `+0x8A`. Inspect the staged C2 loop graph before
  trying more switch orderings. Moving the taken comparison to `LoopTop`
  moves the completion but pulls the hold chain into case 81.
- Recover ESI for strip mode, then EBX for the count-to-vertex-cursor
  handoff. A late pair-relative cursor gives the first two roles but not
  the handoff. The register trace separates this from the temporary cycle:
  picks 40/41 give ECX/EDX for opcodes 61/62, whose target accumulators are
  both EAX. A single cycle rotation cannot recover both.
- Protect opcode 97 (144 B, five fields, five remaining ordinary bytes),
  opcode 102 (238 B, ten fields, five remaining ordinary bytes), and the
  positioned add/multiply arms. The Vec2 peer still has its 607 B extent
  and one unpositioned field. Effect 10 start is exact (764 B/46 fields);
  the 561 B effect update is a separate frontier with two ordinary bytes left.

First useful command:

```bash
unit=anm-vm-update-frame
scripts/repo-python scripts/compare-linked-function.py --unit "$unit"
# Only if the selected receipt is stale or missing:
# scripts/repo-python scripts/build-match-unit.py --unit "$unit"
```

[Update findings](KNOWLEDGE_BASE.md#anm-updates-vm-register-is-decided-by-c2-coloring-not-by-the-extent-2026-12-09) ·
[Latest cold byte proof](../.analysis/anm-frontier-g62/g24-snapshot-proof.log) ·
[C2 work kit](../.analysis/anm-update-ra/README.md) ·
[167 affected exact passes](../.analysis/anm-frontier-g62/g24-snapshots-affected.log).

## Other hard frontiers

Widths are **candidate/target in the last cited comparison**, not promises
that the corresponding canonical receipt is current.

| Owner | Last evidence and next unresolved difference |
| --- | --- |
| `enemy-extension-dispatch` | **18,784/18,784 B**, **407/838** positioned including the qualified EH field, **72/155** destinations. Preserve the checked `0x100/118`, `0x101`, `0x25B`, `0x263`, and `0x266` spans. Fix the inter-setter EAX reloads, `0x265`'s final ECX sub-name, and the indexed depth read after the `0x25A` command copy. The latest scoped ANM link leaves the entire dispatcher unchanged. [Notes](KNOWLEDGE_BASE.md#passing-the-line-packet-recovers-axis-and-boss-read-scheduling) · [Latest parity](../.analysis/anm-frontier-g62/g24-snapshots-dispatch-parity.log). |
| `ecl-run-main` / `ecl-run-call-sub` | **7,125/7,453 B** and **680/677 B** in `EclRunMainCaller`. Preserve the exact opcode-81 polar leaf, push classes of 54/61, and CallSub's 105 B frame suffix. Recover the aligned `0x130` frame and opcode 72's false edge. [Run trace](../.analysis/ecl-run-g62/align-cause.log) · [CallSub](KNOWLEDGE_BASE.md#callsub-builds-the-root-frame-before-entering-the-operand-loop). |
| `gui-dialog-execute-script` / `gui-calc` | Dialogue **6,104/6,204 B**, **320/322** fields. Keep the checked speakers, face, countdown, pause and draw order. Case-local manager loads and the shared replay call (`0x15+0x38`, candidate `+0x239`) remain open. [Notes](KNOWLEDGE_BASE.md#the-dialogue-pause-reads-its-duration-from-the-script-record). |
| `enemy-frame-update` / `enemy-get-int-var` | Frame **4,581/4,609 B**, **65/135** positioned; recover ESI/EDI roles and scratch slots without widening `0x54`. Getter **2,020/2,020 B**, **165/192**, **82/92** destinations; the phase error begins at pick 8 around `-9949`, not in all 29 affected cases independently. [Frame](KNOWLEDGE_BASE.md#attached-animation-uses-the-live-motion-and-a-single-child-flag-value) · [Getter](KNOWLEDGE_BASE.md#enemy-integer-variables-have-a-separate-92-entry-dispatch). |
| Title state handlers | `title-main-menu` **2,820/2,816 B**, **79/118**; recover the final cursor and displaced tables. `title-route-select` **1,104/1,116 B**, **31/78**; recover factory and ESI title. `title-replay-select` **1,820/1,840 B** with all 103 identities; recover EBX title and five factory stack words. Protect the exact route-display and option/key-label owners. [Main](KNOWLEDGE_BASE.md#the-title-main-menu-owns-three-switches-and-the-slot-0-row-refresh) · [Route](KNOWLEDGE_BASE.md#title-route-display-refresh-owns-the-expanded-child-visibility-work) · [Replay](KNOWLEDGE_BASE.md#title-replay-selection-owns-four-tables-and-starts-the-list-loader) · [Labels](KNOWLEDGE_BASE.md#title-label-refreshes-need-both-slot-1-and-slot-2-callers). |
| Title replay draws | `as-draw-replay-menu` **981/950 B** and `title-replay-detail-draw` **1,648/1,600 B**; both have the wrong 64-byte stack alignment. Preserve the packed header, duplicate state-3 args, and the detail owner's two seven-entry tables. [Menu](KNOWLEDGE_BASE.md#title-menu-draws-the-replay-header-layout-is-packed-alignment-still-open) · [Detail](KNOWLEDGE_BASE.md#title-replay-detail-draws-from-typed-stage-headers). |
| `anm-build-projected-sprite` | **945/1,171 B**, 22 field identities; preserve the common translated world matrix and both original `FSINCOS` sequences. Local 8-byte alignment and corner x87 order remain. [Evidence](KNOWLEDGE_BASE.md#projected-sprite-both-projections-use-the-translated-world-matrix). |
| `bullet-ex-process-commands` / `card-effect-manager-update` | EX **3,796/3,680 B** in a private `BulletCommands` link; recover alignment and the two distinct turn normalizations. Card update **4,384/4,540 B** in a private link; no complete canonical family. Keep the four radius checks, 18 grid calls, and the 81 B reload latch. [Bullet](../.analysis/bullet-ex-dispatch/NEXT.md) · [Card](KNOWLEDGE_BASE.md#freeze-manager-update-has-a-complete-linked-source-frontier-2026-12-07). |

At this handoff, receipt checks passed for ANM Update, Enemy GetIntVar,
ECL Run, and both title replay draws. Receipts for the dispatcher, Enemy
Frame, GUI interpreter/Calc, title state handlers, Effect 10, projected
sprite, and Bullet EX were stale. That does not withdraw ledger entries
or negate a scoped peer comparison. Rebuild only the context you select.
The former unstarted-function census and smaller leads are historical:
use the ledgers, [knowledge base](KNOWLEDGE_BASE.md), and
[checkpoint notes](RE_CHECKPOINT_NOTES.md), not the old handoff totals.

## Scope and evidence

A frontier stays a frontier until the strict Oracle checks its complete
owned extent and exhaustive fields with no differences. A matching case,
size, or receipt-pinned peer comparison does not grant exact credit.
`replay-exact-units.py --source` selects primary owners only; derive other
exact consumers from `config/matches.csv` and the recursive
`linked_receipt.contract(unit)['inputs']`. Pass explicit `--unit` values;
**an empty selection replays everything**. Useful reproducers and rejected
variants belong in `.analysis/`, not in production source.

## Storage and recovery

The cleanup removed **356.6 MiB** of regenerable PE/PDB/COFF files from
flat scratch links under `build/wip/`. It retained their maps and logs,
receipt-bearing families, named handoff baselines, and `.analysis/` evidence.
An old WIP directory may contain a map but no PE/PDB: rebuild the named
control instead of interpreting that as a regression. The private removal
list is `.analysis/handoff-cleanup-local/flat-generated-plan.tsv`.

The target, `.tools/` (including the TH128 Wine prefix), `ghidra-project/`,
and canonical `build/match*` families were not touched. **Never run
`git clean -fdx`.** The retained historical archive is
`.analysis/archive/retired-wip-final-2026-12-07.tar.zst`; check it before
extracting and restore only needed members, without replacing files:

```bash
sha256sum -c .analysis/handoff-2026-12-07-final/archive.sha256
a=.analysis/archive/retired-wip-final-2026-12-07.tar.zst
tar --zstd -tf "$a" | grep -F 'build/wip/ecl-rotating-mask-consumers/EnemyExtension/'
```

Git carries maintained source, recipes and notes, not private evidence or
local drafts. For a machine transfer, use an approved private route for
only the evidence needed, and provision the target and pinned tools
separately. The separate replay-save draft is in
[`.analysis/owner-44e9a0/replay-select/handoff/`](../.analysis/owner-44e9a0/replay-select/handoff/),
not in maintained `src/TitleFrame.cpp`.
