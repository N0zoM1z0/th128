# TH128 reconstruction handoff

**Start with `AnmVm::Update`.** Sharing a single sequential advance restores
the first 17 case entries and closes the case-relative opcode 97 slice.
The 13,604-byte owner is **not exact**. [Progress](PROGRESS.md) comes from
the canonical ledgers. Neither the full function inventory nor a linked
and runtime-tested native product is proven.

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
**13,604/13,604 B**, **236/460** positioned fields, and **64/116 + 4/4**
positioned table destinations. The strict comparison rejects the field
layout, **not** the extent.

- Keep the fetch at `+0x8A`, marker scan at `+0x140`, and shared advance
  at `+0x27AF`. The 159 B rewind/hold chain still occupies the target's
  completion slot at `+0x538`. The displaced completion body already
  agrees across all 53 B after rebasing. The 59 B rewind itself needs
  ESI/EDX after `ZunTimer::Add`, not EAX/ECX. Moving rewind outside the
  switch moves it near `+0xE66`, but splits off the 100 B hold path and
  pushes completion to the end. The [C2 trace](../.analysis/anm-g26/g26-loop-members.log)
  shows the compactor moving both groups. A bottom-tested loop is
  byte-neutral; an explicit frame-failure branch regresses the layout.
  [Latest cold proof and controls](KNOWLEDGE_BASE.md#anm-loop-syntax-does-not-explain-the-displaced-rewind).
- Recover ESI for strip mode, then EBX for the count-to-vertex-cursor
  handoff. A late pair-relative cursor gives the first two roles but not
  the handoff. The pre-checkpoint trace separates this from the temporary
  cycle: opcodes 61/62 choose ECX/EDX, but both target accumulators are EAX.
- Protect opcode 97 (144 B, five fields, zero remaining case-relative
  ordinary differences), opcode 102 (238 B, ten fields, two differences),
  and the positioned add/multiply arms. Effect 10's initializer (764 B)
  and frame callback (561 B) are now both exact. The frame fix binds the
  previous vertex's X coordinate by reference before capturing the
  center. It does not change the interpreter's geometry or rewind path.

First useful command:

```bash
unit=anm-vm-update-frame
scripts/repo-python scripts/compare-linked-function.py --unit "$unit"
# Only if the selected receipt is stale or missing:
# scripts/repo-python scripts/build-match-unit.py --unit "$unit"
```

[Update findings](KNOWLEDGE_BASE.md#anm-updates-vm-register-is-decided-by-c2-coloring-not-by-the-extent-2026-12-09) ·
[Latest cold byte proof](../.analysis/anm-g38/full-cold-parity.log) ·
[C2 work kit](../.analysis/anm-update-ra/README.md) ·
[167 affected exact passes](../.analysis/anm-g25/affected-summary.log).

## Other hard frontiers

Widths are **candidate/target in the last cited comparison**, not promises
that the corresponding canonical receipt is current.

| Owner | Last evidence and next unresolved difference |
| --- | --- |
| `enemy-extension-dispatch` | **18,784/18,784 B**, **407/838** positioned including the qualified EH field, **72/155** destinations. Preserve the checked `0x100/118`, `0x101`, `0x25B`, `0x263`, and `0x266` spans. Fix the inter-setter EAX reloads, `0x265`'s final ECX sub-name, and the indexed depth read after the `0x25A` command copy. The current-support relink is unchanged. Setter return type and object order do not explain the reloads; `JumpToSub` now has a 28 B source mapping, not exact credit. [Notes](KNOWLEDGE_BASE.md#returning-the-receiver-does-not-recover-the-steering-reloads) · [Latest parity](../.analysis/enemy-g27/full-parity-windows.log). |
| `ecl-run-main` / `ecl-run-call-sub` | **7,125/7,453 B** and **680/677 B** in `EclRunMainCaller`. All six scheduler sites, rooted in one private link, still leave Run's `0x12C` frame unaligned. Keep the checked opcode-81 polar leaf, push classes, and CallSub's 105 B suffix. The sixth caller `RetireActorsInBox` is now mapped at **440 B**, eight positioned fields and 11 ordinary differences. [Rooted trace](../.analysis/ecl-g30/six-caller-c2-roots.log) · [Retirement proof](../.analysis/ecl-g30/retire-maintained.log). |
| `app-win-main` / `app-image-checksum` | WinMain **2,377/2,444 B**, **218/223** identities. Protect the 73 B aligned opening, two startup stores, 69 B clock/registration span and message/COM release slices. Recover startup-to-frame layout and the Direct3D import call. The real device provider leaves WinMain's checked slices unchanged. Checksum **249/256 B**, all ten field identities, filename still in EAX. [Notes](KNOWLEDGE_BASE.md#winmain-keeps-the-aligned-frame-and-two-clock-samples). |
| `app-device-initialize` / `app-device-viewport` | Device startup **1,287/1,284 B**, **118/119** identities; one HAL/REF flag store merged and the fatal-return block moved. Keep the 99 B opening, both CreateDevice slices and the 253 B camera/capability slice. The viewport is **exact, 99 B / 11 fields**, with the real triangle fan retaining the ESI receiver. [Notes](KNOWLEDGE_BASE.md#device-startup-retains-the-display-mode-and-viewport-receiver). |
| `gui-dialog-execute-script` / `gui-calc` | Dialogue **6,108/6,204 B**, **320/322** fields. The BGM link now keeps both arguments and restores the first 28 B of `0x13`. Preserve the checked speakers, face, pause, countdown and draws. The latch still absorbs the case-local manager loads, and the one `0x15` replay call is at `+0x239` instead of `+0x38`. [Notes](KNOWLEDGE_BASE.md#keeping-the-bgm-argument-live-recovers-the-dialogues-stage-track-call). |
| `enemy-frame-update` | **4,581/4,609 B**, **65/135** positioned; recover ESI/EDI roles and scratch slots without widening `0x54`. `Enemy::GetIntVar` is now exact (`1b74d48`), not part of this frontier. [Frame](KNOWLEDGE_BASE.md#attached-animation-uses-the-live-motion-and-a-single-child-flag-value). |
| `pause-menu-tick` | **3,476/3,572 B**, all **180** identities, two positioned fields. Now calls the real replay providers. Keep both tables and the shared cancel path while recovering the nine child-ID slots (`0x50` frame vs `0x74`). [Notes](KNOWLEDGE_BASE.md#pause-tick-owns-two-tables-and-the-replay-name-state-machine) · [Cold census](../.analysis/replay-g32/cold-pause-census.log). |
| `pause-result-game-over` | **3,328/3,324 B** at `0x004384E0`, the largest previously unmapped authored owner. Three tables (9/4/5 entries), **176/177** target field identities; duplicate sound/GS exits and one continue-count reload remain. This supplies a real zero-option replay-save caller. [Notes](KNOWLEDGE_BASE.md#the-game-over-menu-supplies-the-zero-option-replay-save-call). |
| `pause-result-stage-clear` | **2,964/2,976 B** at `0x00439270`, all **144** target field identities and one seven-entry table. Same replay/name-entry flows as game over, but distinct result transitions and a stage-label reset on return to title. [Notes](KNOWLEDGE_BASE.md#stage-clear-keeps-its-own-result-states-and-title-return). |
| `scene-script-execute` | STD interpreter **2,936/3,056 B** with all **60** external field identities and both **19/7**-entry tables. EBX now matches: three 23 B shake input slices and all four camera publication tails have zero ordinary differences. Calc absorbs the alignment decision in this link; recover the aligned `0xA0` frame and radius reload without losing the real callers. [Notes](KNOWLEDGE_BASE.md#the-std-script-state-view-restores-ebx-and-the-camera-publication-tails). |
| `pause-menu-frame-dispatch` / `pause-menu-frame-open` | Dispatcher **329/329 B**, all **19** fields positioned, with eight ordinary differences in the two slow timer sums. Opening owner **378/392 B**; recover the play-time receiver and manager reload. The new context binds all three actual state handlers and the real registration path. [Notes](KNOWLEDGE_BASE.md#the-pause-chain-now-reaches-all-three-state-handlers). |
| `replay-save-file` / `replay-load-slot` | Save **2,022/2,033 B** at `0x00441620`, all **95** identities, one positioned field. Recover its ECX name receiver and `0x120` frame. Preview **87/177 B** at `0x004410F0`: recover the inlined EH vector construction without changing the exact standalone manager ctor or reader. [Notes](KNOWLEDGE_BASE.md#replay-save-has-a-complete-provider-and-all-95-linkage-identities) · [Cold census](../.analysis/replay-g32/cold-replay-census.log). |
| Title state handlers | `title-main-menu` **2,820/2,816 B**, **79/118**; recover the final cursor and displaced tables. `title-route-select` **1,104/1,116 B**, **31/78**; recover factory and ESI title. `title-replay-select` **1,820/1,840 B** with all 103 identities; recover EBX title and five factory stack words. Protect the exact route-display and option/key-label owners. [Main](KNOWLEDGE_BASE.md#the-title-main-menu-owns-three-switches-and-the-slot-0-row-refresh) · [Route](KNOWLEDGE_BASE.md#title-route-display-refresh-owns-the-expanded-child-visibility-work) · [Replay](KNOWLEDGE_BASE.md#title-replay-selection-owns-four-tables-and-starts-the-list-loader) · [Labels](KNOWLEDGE_BASE.md#title-label-refreshes-need-both-slot-1-and-slot-2-callers). |
| `title-card-history` / `title-card-history-rows` | Mode 10 **2,760/2,812 B**, all **174** fields identified, target `0x0C` frame. Keep the 319 B key mapping, 101/102 B edge scan and 45 B publication. Restore the cursor-init and timer exits without widening the frame. Row refresh **806/851 B**, all **16** identities plus one extra ANM manager load. [Notes](KNOWLEDGE_BASE.md#title-card-history-keeps-the-returned-vm-ids-in-a-0x0c-frame). |
| Title draw dispatch / score views | The registered callback and unreferenced dispatcher are both **92 B** (targets **112/108 B**), with all four real draw calls and six correct mode roles. Recover 8-byte alignment. Player data **774/772 B**, all **35** fields; high score **869/844 B**, **39/40**. Keep the 34 B total loop and 37 B date/score slice. [Notes](KNOWLEDGE_BASE.md#title-draw-shares-the-packed-score-layout-and-real-dispatch). |
| Title replay draws | `as-draw-replay-menu` **981/950 B** and `title-replay-detail-draw` **1,648/1,600 B**; both have the wrong 64-byte stack alignment. Preserve the packed header, duplicate state-3 args, and the detail owner's two seven-entry tables. [Menu](KNOWLEDGE_BASE.md#title-menu-draws-the-replay-header-layout-is-packed-alignment-still-open) · [Detail](KNOWLEDGE_BASE.md#title-replay-detail-draws-from-typed-stage-headers). |
| `anm-build-projected-sprite` | **945/1,171 B**, 22 field identities; preserve the common translated world matrix and both original `FSINCOS` sequences. Local 8-byte alignment and corner x87 order remain. [Evidence](KNOWLEDGE_BASE.md#projected-sprite-both-projections-use-the-translated-world-matrix). |
| `anm-projected-fog-sprite` | Mode 6 at `0x00460270`: **1,872/1,868 B**, all **51** field identities, aligned `0x2C`, five `RET 8` exits. Keep the 146 B green/red and 37 B square-root spans; recover the VM register, clamp schedule and four-byte table displacement. [Evidence](KNOWLEDGE_BASE.md#projected-fog-uses-four-color-modes-and-retains-the-x87-byte-casts). |
| `bullet-ex-process-commands` / `card-effect-manager-update` | EX **3,796/3,680 B** in a private `BulletCommands` link; recover alignment and the two distinct turn normalizations. Card update **4,384/4,540 B** in a private link; no complete canonical family. Keep the four radius checks, 18 grid calls, and the 81 B reload latch. [Bullet](../.analysis/bullet-ex-dispatch/NEXT.md) · [Card](KNOWLEDGE_BASE.md#freeze-manager-update-has-a-complete-linked-source-frontier-2026-12-07). |

The Effect 10 exact cohort and the interpreter now have current cold
receipts. The interpreter retains full parity with its previous link,
but strict comparison still rejects the target field layout. Enemy GetIntVar, ECL Run,
the dialogue interpreter, pause Tick, and both title replay draws passed
receipt checks at their last handoff. Rebuild only the context you select.
`item-manager-calc` (`0x00428610`) is **2,800/2,824 B**, with
**108/113** field identities, **9** positioned, and one nine-entry pickup
table. Keep the aligned `0x5C` frame, 16 motion/bounds spill offsets and
77 B height-score arithmetic. Recover the separate popup/award pair,
rank references and final player reload. The 32 B velocity leaf stays exact.
[Notes](KNOWLEDGE_BASE.md#item-calc-recovers-the-height-score-arithmetic).
`player-initialize` (`0x0043A550`), the writer of the two item thresholds,
now has a real source provider: **1,468/1,485 B**, **39/43** identities.
Keep both registered callbacks and the checked 122 B fixed-point setup.
Recover the four character reloads and the shared error path layout.
[Notes](KNOWLEDGE_BASE.md#player-initialization-roots-the-real-shot-and-chain-providers).
`player-move-from-input` (`0x0043AF80`) is **1,582/1,682 B**, with
**37/38** identities. Keep the 60 B primary list scan and the 42/38 B
VM stores, including the reachable code after `RET`. Recover the focus
input reload and local `0x20` alignment: VC10 propagates alignment to
the real update caller, unlike the target.
[Notes](KNOWLEDGE_BASE.md#player-movement-keeps-the-eight-option-loop-and-its-post-return-tail).
`player-active-system` (`0x0043F1B0`) is **1,332/1,454 B** and **60/64**
identities. Preserve the `0x10` frame and the pan/indicator windows;
recover the sound receiver ABI and gauge reloads. Its real combined
context restores the 103 B ANM stop callee and grows movement to 1,612 B.
[Notes](KNOWLEDGE_BASE.md#the-player-active-system-binds-the-freeze-gauge-text-and-sound-paths).
`player-shared-system` (`0x0043F760`) is **1,164/1,164 B** with all **43**
identities, **24** positioned, and the complete table at `+0x47C`.
Keep the callback, motion, lookup and age spans, and the 54 B primary VM
position publication at `+0x286`. Recover the GS frame (`0x4C` instead of
`0x50`) and the late culling/secondary publication layout.
[Notes](KNOWLEDGE_BASE.md#the-player-shared-update-owns-the-shot-culling-table-and-256-slot-loop).
`player-shot-emit` (`0x0043ED60`) is **998/1,023 B**, all **42** fields
identified and **13** positioned. Keep both real callers and the **83/27 B**
RNG windows while recovering the ECX origin, initial slot scan and tail.
Cadence is **76 B**, three positioned fields, six call-setup byte differences.
Burst is **208/206 B** and its independent polar leaf is **exact, 32 B**.
[Notes](KNOWLEDGE_BASE.md#both-real-shot-emitters-supply-the-player-shot-creation-context).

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
