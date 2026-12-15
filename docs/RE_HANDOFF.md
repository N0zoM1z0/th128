# TH128 reconstruction handoff

Resume the original Japanese TH12.8 v1.00a with **VC10 RTM**. Read
[AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md), and [Oracles](ORACLES.md).
[Generated progress](PROGRESS.md) and [`matches.csv`](../config/matches.csv)
are authoritative. The function inventory is provisional; the reconstructed
Windows product has not been linked or runtime-validated. The sizes below
are **candidate / target** in the named primary recipe. A matching window,
support-owned copy, or private relink is not an accepted exact function.

## Resume safely

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Use only ignored `resources/th128.exe` (SHA-256 `ba515750ece845b56640fe440592fc39ebb7bdd1ed87c541b67a19b148e767d4`).
Keep the [TH128-local Wine prefix and Ghidra project](SHARED_TOOLS.md) isolated;
run heavy jobs serially. Stage explicit paths and preserve the unrelated
`probes/ecl-vm-run-context.cpp` edit and untracked `src/` and `probes/`
drafts. The maintained ECL caller is `probes/ecl-run-caller-context.cpp`.
Do not apply the old transfer patches in `.analysis/handoff-2026-12-13-transfer/`
over this worktree. Recent checkpoints are local; do not assume they were pushed.

Compare first with the current receipt; rebuild only if the selected family
is missing/stale or the executable inputs changed. To resume the current
`EclRunContext::Run` work:

```bash
scripts/repo-python scripts/compare-linked-function.py --unit ecl-run-main
# If missing or stale, build just this context and repeat the comparison:
scripts/repo-python scripts/build-match-unit.py --unit ecl-run-main
```

For source changes, compare the whole affected owner (including tables and
fields) and known exact consumers of changed inputs. Dispatch now has its
own output directory; rebuilding it does not refresh the six exact sibling
receipts in `EnemyExtension` after a source edit. On `replay-exact-units.py`,
`--source` selects primary owners only; name support/header consumers with
`--unit`. Omitting both selectors requests all exact units. An extent/field
failure after a valid receipt is a codegen diagnostic; a stale receipt is
not. The linked comparator emits JSON on completion without `--json`.

## Priority frontiers

### `AnmVm::Update` (`anm-vm-update-frame`, `0x00459D90`)

Cold owner: **13,604/13,604 B**, **354/460** positioned fields and
**87/116 + 4/4** positioned switch entries. Opcode 107 matches its
**124 B / four fields** in place. Both mirror arms match their
**49 B** bodies after rebasing. The geometry-count read in opcode 101
restores the later entry positions and the **1,868 B / 51-field** window
`+0x0F05..+0x1651`. The earlier 738 B, 3,562 B and 1,283 B windows and
late geometry retain parity. The strict field gate still rejects Update.
`ZunTimer::Add`, called by rewind and hold, is separately exact without
`volatile`; the complete Update candidate is unchanged. The opcode 98
corner dispatcher `BuildAnmVmViewCorners` is exact (**104 B / eight
fields**). Opcode 98 now matches all **103 B / five calls** in place:
using three-float input rows restores the first normalization's LEA order.
[Opcode 98 evidence](KNOWLEDGE_BASE.md#three-float-corner-rows-close-anm-opcode-98).
The dispatcher’s other direct caller, `player-shot-tick` (`0x0043E870`),
is now exact (**688 B / 25 fields**). Linking both real callers recovers
Mode0's 1,209 B extent and all three fields. Explicit per-corner
translation reduces its ordinary differences **44 → 42** in the cold
Mode0 primary owner; it does not change Update.
[Two-caller evidence](KNOWLEDGE_BASE.md#the-second-anm-view-caller-is-an-exact-player-shot-tick) ·
[Mode0 proof](KNOWLEDGE_BASE.md#explicit-corner-translation-restores-one-mode0-x87-pair).
The **827 B** numeric popup renderer called by `SoundTestPanelDraw`
remains **856 B / 22 fields** in the private link. Its real creator and
registrar are now cold exact (**118 B / seven fields** and **230 B / nine
fields**) in `src/NumericPopupLifecycle.cpp`. The creator requires the
proven normal-COFF ANM constructor's ECX ABI; its primary owner remains
`/GL`. [Popup draw and lifecycle](KNOWLEDGE_BASE.md#the-seventh-mode0-call-is-in-the-numeric-popup-draw-owner).
The shot link also recovers `StepPosition`'s aligned frame. Its private
**398 B** control has only the final **26 B** store schedule left, including
one displaced literal field. C2 tracing identifies the final scheduler as
where the two writes move ahead of the corresponding target positions.
[Motion control](KNOWLEDGE_BASE.md#the-real-shot-caller-isolates-steppositions-final-position-stores).
The 2,000-volume `player-update-state` now links the real Step and Polar
providers. Its **2,808/2,896 B** primary places the Step call with the target
EAX receiver; this caller alone does not select Step's aligned frame.
Its death handler (`0x0043CDD0`) is now separately cold exact (**737 B / 18
fields**) in the shared-shot caller context. Do not substitute that context
for Player Update: it displaces the Step call. For the Player Update extent,
local XYZ results remove the cookie; the real Dispatch caller cohort also
restores the unaligned `0x1C` frame, but regresses Dispatch and Death.
Isolate that frame and the two real circle-call argument packs without
losing the positioned motion edge.
[Death replay](KNOWLEDGE_BASE.md#player-death-matches-with-the-option-id-cursor-and-timer-reset-helper) ·
[Frame controls](KNOWLEDGE_BASE.md#player-updates-temporary-bounds-and-caller-cohort-control-its-frame).
The shared cleanup called by Player Update and Dispatch at `0x0040C9F0`
now has a `cancel-player-bullets` primary: **411/411 B**, all ten fields
replayed, one difference at `+0x05` (stack allocation `0x20` vs `0x24`).
Resolve the frame without artificial locals; preserve the resource lookup,
temporary ID and indexed callback cursor. Reconnecting all five real
call edges leaves the residual unchanged.
[Enemy-bullet sweep](KNOWLEDGE_BASE.md#player-and-dialogue-share-the-full-enemy-bullet-sweep).
[Cold Update evidence](KNOWLEDGE_BASE.md#anms-mirror-snapshot-restores-both-49-byte-arms-and-a-positioned-plateau) ·
[Timer recovery](KNOWLEDGE_BASE.md#binary32-input-references-recover-zuntimeradd-without-volatile).

Next solve rewind/hold placement: opcode 75 starts at candidate `+0x538`,
target `+0xE66`; completion `-1/2` starts at `+0x5D7/+0x5DE` instead of
`+0x538/+0x53F`. All six fields and four edges of the 159 B rewind chain
pair after rebasing, leaving four cursor-register bytes. A C2 trace puts
this displacement before lowering; an explicit rewind `continue` moves
rewind independently of hold but destroys the main table positions. The
full **2,350 B** completion-through-opcode-48 region is still 159 B late;
all 68 fields, 85 internal edges and 28 table destinations there agree
under that slide. [Two-window proof](../.analysis/anm-update-g266/rewind-rebase-proof.log).
The maintained endpoint copy and count snapshot position 113, 60, 67 and
107 without losing any positioned field. A binary64 input reference
in geometry mode 9 preserves the prior strip bytes. The 28 lost ordinary
bytes are confined to the already nonexact 113/84 arms. Direct float
stores privately close 113 but leave 67 one byte short; the newer
101-exact control regresses the mode-9 strip instead. Do not replace the
current plateau with either control.
Modes 13/14 now match the **126 B parent-center** window in place and
the **48 B local-offset** window at a `+0xA` rebase. The arc gate and
buffer register remain open: moving the buffer read nearer the count
conversion still assigns its pointer to ESI instead of EBX.
[Arc cold proof](../.analysis/anm-update-g281/cold-proof-projection.log) ·
[Cold plateau proof](../.analysis/anm-update-g257/ring-canonical-proof.log) ·
[Count-allocation controls](KNOWLEDGE_BASE.md#a-typed-count-operand-closes-anm-opcode-101-in-a-private-link) ·
[113 probe and 67 constraint](KNOWLEDGE_BASE.md#direct-view-transition-stores-free-ebx-and-close-opcode-113-privately).
[Rewind order trace](../.analysis/anm-update-g266/order-proof.log) ·
[Case widths](../.analysis/anm-update-g231/cold-cases.log) ·
[Rebased plateaus](KNOWLEDGE_BASE.md#branch-local-resource-binding-closes-the-displaced-anm-opcode-102).

### `EnemyExtensionData::Dispatch` (`enemy-extension-dispatch`, `0x00417FF0`)

**18,784/18,784 B**, **763/838** fields and **139/155** main destinations
positioned. The primary artifact is now `build/match-linked/EnemyExtensionDispatch`,
rooted in all five original direct screen-effect paths. Eight motion arms `0x130/131/134/135/138/13E/140/141` match in
place: **3,270 B / 117 fields / 31 literal references**. Lane-template
setters retain both 19 B callee bodies and restore nine caller reloads.
The **3,931 B / 162-field** volley region is now in place, with two
higher-rank stack operands left in `0x1B4`. Sharing with `0x115/116` can
fix those operands but folds `0x11B`'s destination call. The common return
and `0x104/1F5/25B/266` remain positioned and match. A fresh VM binding
in `0x111` closes that arm and `0x106` in place (**383 B / 19 fields**).
Sequential fixed-origin point construction with a widened offset Z read
also closes the curve arm `0x263` in place (**422 B / five fields**),
without changing any other ordinary bytes, fields, or table entries.
[Cold curve proof](../.analysis/enemy-dispatch-g272/curve-cold-proof.log).

Next recover the `0x1AB` gauge arguments: **80/78 B**, with gauge and
ratio staged after the column getter. Its two surplus bytes shift the
`0x190/191` hitbox arms and shorten the padding in `0x193`. Passing a
`DropGuiCell` by value keeps the 44 B setter but makes the caller 77 B
and still stages the arguments too late. The other width island is
`0x103/110` (+1/−1 B). The live screen-effect factory restores `0x1A1`'s
55 B span, but still puts the type in EDI instead of draw priority and
drops the zero stack word. `0x1A2/1A9/1A3/1A4` match in place.
Private `anim-delete-flipped-pair.state-ref` closes `0x103` in place
(**210 B / nine fields**) by returning the decoded replacement pair and
capturing `layer + 7` before the getter. Keep it private: `0x110` is now
at the right entry but is still **129/130 B**. Recover that arm's real
factory ABI and width before adopting the pair. A live factory restores
EAX position but changes `BindVmScript`'s pre-hoist frame summary,
flips the indicator ABI, and duplicates two resolver calls. Reusing the
GUI factory's profiled objects does not restore those layouts.
[Animation pair](KNOWLEDGE_BASE.md#a-decoded-replacement-record-closes-the-isolated-0x103-animation-arm) ·
[Binder ABI trace](KNOWLEDGE_BASE.md#the-general-factory-changes-the-bind-script-calling-convention-in-dispatch).
The separate world creator's cold receipt confirms only `SUB ESP`'s
immediate differs (228 B / 14
fields). [Factory and frame controls](KNOWLEDGE_BASE.md#the-live-createvm-input-control-separates-the-0x110-abi-from-push-order).
Line `0x25A` now matches **445 B / five fields** in place. The cold link
keeps `0x104/106/111/25B/263/266` and gains **134** ordinary bytes across
line and card, with no losses. [Cold line and card proof](../.analysis/enemy-dispatch-g279/cold-proof.log).
`0x1A0` still samples X too late; `0x1A1` still lacks the target factory ABI.
The strict whole-owner field gate still rejects Dispatch.
[Cold motion and volley proof](KNOWLEDGE_BASE.md#lane-templates-and-argument-lifetimes-position-the-motion-and-volley-regions) ·
[Adjacent motion pair](KNOWLEDGE_BASE.md#fresh-receivers-close-the-adjacent-motion-arms) ·
[Animation pair](KNOWLEDGE_BASE.md#a-late-vm-binding-closes-two-animation-arms) ·
[Setter scratch-mask trace](KNOWLEDGE_BASE.md#template-setters-restore-all-nine-dispatch-receiver-reloads) ·
[Line packet controls](KNOWLEDGE_BASE.md#the-line-depth-field-is-positioned-without-losing-any-laser-peer).

The complete `0x1A6` card arm at `+0x3410` matches **207 B / seven
fields**. The inline duration read starts the card with the correct
name-pointer register and retains the HP write order. The separate
`card-start` primary uses that real caller:
**1,496/1,496 B**, **62/63** positioned and all four tables exact.
Using the history copy's return value matches history, gate and first VM
setup. The nine remaining ordinary differences all surround the
`g_AnmManager` load (`+0x2CD` vs `+0x2C1`). Keep the duration, bonus and
route windows. Use `--unit card-start` for
`build/match-linked/CardInfActionsStart`; Finish and score remain in the
old family. The related `card-update` is now exact (**507 B / 16 fields**):
widened Y/Z step references restore the smoothing stores. This does not
resolve Start's manager-load order.
[Dispatch card loop](../.analysis/enemy-dispatch-g228/card-plateau-proof.log) ·
[Card Start history and remaining manager field](KNOWLEDGE_BASE.md#the-history-copys-return-value-matches-card-start-through-the-first-vm-call).

The real drop dispatch has an exact **53 B wrapper** and **32 B ellipse
leaf**. `enemy-drop-emit` differs only in the `0x20` versus `0x24` frame
(**431 B / 25 fields**); do not pad it. The mature-bullet callback is
**293 B / three fields / ten differences** in the secondary death link,
not the 319 B primary Dispatch body.
[Drop evidence](KNOWLEDGE_BASE.md#the-dispatch-caller-and-real-rng-close-the-drop-wrapper) ·
[Callback evidence](../.analysis/bullet-ex-g222/mature-drop-pair.log).

### Other large owners and dependencies

| Primary unit | Last measured | Next constraint |
| --- | --- | --- |
| `ecl-run-main` | **7,141/7,453 B**, 1/180 positioned | `Push` is exact (74 B); both `56` paths reach `42+9`. Final flow optimization folds `61` into `54`. A private split restores `61/68/70` edges but folds `54` into `42` instead. Keeping 54's ECX result separate from 42's EAX payload is the next test; the local `0x130` frame remains unresolved. [Flow proof](KNOWLEDGE_BASE.md#ecl-opcode-61-loses-its-push-tail-in-final-flow-optimization). |
| `gui-dialog-execute-script` | **6,208/6,204 B**, 142/322 positioned | `0x15` now has its single early replay call and a matching 206 B prefix seven bytes late. Fix the portrait factory ABI and earlier placement; retain the new replay edges. Separate `anm-resource-create-vm`: first 331/364 B match, unlock/pop order unresolved. Menu wrapper regresses exact replay-end. [Cold route proof](KNOWLEDGE_BASE.md#separate-result-helpers-let-final-flow-retain-the-early-replay-call). |
| `enemy-frame-update` | **4,596/4,609 B**, 68/135 positioned | Stage translation and the **162 B** direction rebind match in place. The directional factory is now exact (**162 B / eleven fields**). Fix the delayed receiver setup at `+0x086B`, the interpolation output (`+0x50` vs `+0x38`) and the rotated scratch home without losing the `0x54` frame or heading rounds. [Frame and factory proof](KNOWLEDGE_BASE.md#enemy-frame-shares-its-mesh-scratch-and-matches-the-directional-factory). |
| `bullet-ex-process-commands` | **3,680/3,680 B**, 85/85 positioned, **9 ordinary differences** | ECX alone loses the pre-aim stack reservation. Saved Y/Z have the right registers at allocation exit but the wrong load order after scheduling. Preserve the 332 B volley, 436 B move, 487 B rebind and `0x3E4` frame. [Trace and caller controls](KNOWLEDGE_BASE.md#the-saved-position-registers-are-already-right-before-scheduling). |
| `bullet-frame-update` | **1,744/1,804 B**, 61 fields, 3 positioned | Private registered calc link: **1,808 B / 18 of 63 positioned**, matching the first 207 B and the 127 B cancel-effect window. Keep the early shared removal and EDI scale call; recover state-2 collision, EX and remaining table destinations. [Frame controls](KNOWLEDGE_BASE.md#the-registered-bullet-calculation-link-restores-the-frame-and-scale-abi). |
| `laser-line-commands` | **1,743/1,734 B**, 11/23 positioned | `46db454` restores common `0x200` latch. Keep 50 B tail and cancel mask while recovering switch type lifetime, animation rebind schedule and volley packet. |
| `ending-script-run` | **1,696/1,696 B**, 50/88 positioned | Opcode 3 reloads the first VM slot after drawing. All previous entries and the fractional tick tail survive the timer update; recover the five displaced text fields without moving the wait arms. |

The player option rebuild (`0x0043D380`) is now cold exact: **2,168 B / 68
fields**, both switch tables and both `128.0` uses verified. The shared
inline option setup closes the X-before-Y residuals. The indicator creator
and 18 affected exact consumers also pass.
[Rebuild proof](KNOWLEDGE_BASE.md#inlining-the-complete-option-arm-restores-the-x-before-y-schedule).

[ECL async arm and stack ownership](KNOWLEDGE_BASE.md#selecting-the-ecl-async-id-before-spawning-restores-opcode-16) ·
[Dialogue tails](KNOWLEDGE_BASE.md#the-second-rich-text-width-controls-the-position-and-clear-tails) ·
[Factory ABI](KNOWLEDGE_BASE.md#the-dialogue-factory-abi-explains-most-of-the-positional-loss-not-exactness) ·
[Frame heading](KNOWLEDGE_BASE.md#a-by-value-heading-publisher-keeps-the-targets-two-float-rounds) ·
[EX rebind](KNOWLEDGE_BASE.md#a-wide-rebind-snapshot-closes-the-full-0x200-ex-arm) ·
[Line latch](KNOWLEDGE_BASE.md#line-laser-rebind-uses-the-common-cursor-test).

Use the [source map](ARCHITECTURE.md) and [knowledge base](KNOWLEDGE_BASE.md)
for detailed findings and rejected alternatives. The longer previous handoff
is in Git at `c667984:docs/RE_HANDOFF.md`.

## Storage and recovery

The Dec 14 local cleanup moved **2,930** generated files from retired
`build/wip/` cohorts to a checked zstd archive, reclaiming **536.2 MiB**.
It left source snapshots, MAPs, logs, named baselines, receipt families,
recent `g220`–`g230` experiments and canonical `build/match*` in place.
The target, compiler, Wine prefix, Ghidra project and drafts were not touched.
**Never use `git clean -fdx`.**

From the repo root, verify the local archive and restore only the needed path
or family. A MAP alone is not a replayable linked build. Do not overwrite
fresh files with recovered copies.

```bash
bundle=.analysis/handoff-2026-12-14
archive=.analysis/archive/retired-wip-g140-g219-2026-12-14.tar.zst
sha256sum -c "$bundle/wip.sha256"
rg 'enemy-dispatch-g209/' "$bundle/wip-members.txt"
# tar -I zstd -xf "$archive" --keep-old-files -- PATH...
```

For older archives of `g141`–`g154`, use
`.analysis/handoff-2026-12-13-transfer/{archive.sha256,archive-members.txt,tuple-members.txt}`
and `.analysis/archive/retired-dispatch-{wip,tuples}-g141-g154.tar.zst`.
Some older historical bundles are absent locally. Missing artifacts are not
failed comparisons. Git does not transfer private logs/archives, binaries,
tools, analyzer state or uncommitted work; provision or transfer those
separately through the approved private route.
