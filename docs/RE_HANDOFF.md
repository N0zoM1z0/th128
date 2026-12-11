# TH128 reconstruction handoff

The target is the original Japanese TH12.8 v1.00a, `resources/th128.exe`.
Read [AGENTS.md](../AGENTS.md), the [workflow](RE_WORKFLOW.md) and the
[Oracles](ORACLES.md) before editing. [Progress](PROGRESS.md) is generated
from the ledgers. Neither a complete inventory nor a native linked and
tested product is proven.

## Resume a private checkout

```bash
git status --short --branch
git log -6 --oneline
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

The local edit to `probes/ecl-vm-run-context.cpp` and the untracked drafts
under `src/` and `probes/` predate this handoff. Do not stage or delete them
by directory. The maintained runner probe is `probes/ecl-run-caller-context.cpp`.
Use the [shared runtimes](SHARED_TOOLS.md) and keep compiler/analyzer jobs serial.
Record exactness only after strict whole-owner comparison; a matching extent,
case-relative comparison or successful diagnostic link is not an exact match.

## Choose a frontier and replay only its scope

Widths below are candidate/target in the named image. Private `build/wip/`
images are disposable and may be gone. Rebuild a scoped image from its
unit recipe before relying on it. Check canonical receipts in
`build/match-linked/` before rebuilding.
For a canonical verdict, first compare, then cold-build **only** the selected
context if its receipt is missing/stale, and compare again:

```bash
unit=enemy-extension-dispatch
scripts/repo-python scripts/compare-linked-function.py --unit "$unit"
scripts/repo-python scripts/build-match-unit.py --unit "$unit"  # only when needed
scripts/repo-python scripts/compare-linked-function.py --unit "$unit"
```

`replay-exact-units.py --source` selects primary owners, not recursive
support/header consumers. Check those separately when changing shared inputs.

### Enemy dispatcher and variable interface

- **`enemy-extension-dispatch`**, `src/EnemyExtension.cpp`: fresh canonical
  `build/match-linked/EnemyExtension` has **18,784/18,784 B**, **407/838**
  positioned fields including the qualified EH field, **72/155** table
  destinations, and an exact 360 B selector. The saved instruction is
  now at the target `ESP+0x18`; all 729 B of `0x100/118` agree after its
  18 field replays. Camera operand lifetimes restore the fixed-X order
  of `0x266` (all 394 B after six fields) and leave one SIB byte in the
  560 B `0x10E`. Passing the line packet to its initializer restores the
  Y/Z adds in `0x13C/13D` and the three boss re-read SIBs in `0x265`.
  Preserve `0x101`, `0x25B`, `0x263` and `0x266`; the boss arm still needs
  its final ECX sub-name and the steering arms need their EAX reloads.
  Whole-owner comparison still rejects exhaustive fields.
  [Proof and controls](KNOWLEDGE_BASE.md#passing-the-line-packet-recovers-axis-and-boss-read-scheduling).
- `0x110`'s named-result control (`build/wip/enemy-dispatch-steering-result-discard-named`)
  restores `0x114`, but shifts `0x112/113` and loses positioned fields.
  Keep it diagnostic. `0x25A` still needs the copy before the indexed
  depth load; a matching suffix alone displaced its siblings. The mature
  volley is **319/293 B**; the 293 B angle-probe image is not evidence of
  an original escaped address. [Animation control](KNOWLEDGE_BASE.md#a-direct-id-read-closes-0x114s-width-but-widens-the-dispatcher-frame) ·
  [depth control](KNOWLEDGE_BASE.md#line-packet-offset-lifetime-moves-the-comparison-not-the-depth-read) ·
  [volley proof](KNOWLEDGE_BASE.md#dispatch-stack-colors-and-the-volley-alignment-boundary).
- **`enemy-get-int-var`**, `src/EnemyGetIntVar.cpp`: current canonical
  image `build/match-linked/EnemyGetIntVar`, **2,020/2,020 B**, **165/192**
  positioned fields and **82/92** table destinations; strict field reject.
  Read-only C2 trace: pick 8 falls one step behind the target in the
  EAX/ECX/EDX cycle. That explains the 59 instruction deltas in all 29
  affected cases. Investigate the requests between the boss-Y fallthrough
  and `-9949`, not the register spelling in the 29 downstream cases.
  Shared XY distance is **45/52 B**, missing local alignment.
  [Evidence](KNOWLEDGE_BASE.md#enemy-integer-variables-have-a-separate-92-entry-dispatch).

### Never-touched functions (2026-12-08/09)

The 316 authored functions that had no source mapping (122.6 KB) were worked
by callee readiness. **126 are now mapped and 190 remain (~116 KB).**
Remaining by size:

| Size | Functions | Bytes |
| --- | --- | --- |
| under 64 B | 46 | 1,346 |
| 64–255 B | 32 | 4,251 |
| 256–1023 B | 79 | 38,274 |
| 1 KB and up | 39 | 73,759 |

Every function whose direct callees are all exact or library code has been
tried, as has every draft that `src/` names by address. Two mnemonic-twin
scans over all `build/match-linked/*` images were also run. Recipes and
blockers are in the knowledge base under:
- *Unreferenced delete/destroy wrappers*;
- *LTCG receiver and stack-alignment rules*;
- *Out-of-line manager constructors*;
- *merged byte stores*;
- *Mining existing family builds*;
- *Title menu draws*.

What blocks the rest:
- **Stack alignment of the title menu draws** (`0x0044E4D0`, `0x0044DBB0`,
  `0x0044D250`). A double passed through `CreateTextF` (which forwards its
  `va_list` to `vsprintf`) makes VC10 align the caller to 64; the original
  uses only the dispatchers' 8. `as-draw-replay-menu` has the packed
  header, the duplicated state-3 format arguments and a reviewed 950 B
  owner; the candidate is 981 B. The list-only control already reaches
  the late double-alignment threshold; the filename-only control does not.
  [Evidence](KNOWLEDGE_BASE.md#title-menu-draws-the-replay-header-layout-is-packed-alignment-still-open).
- **`title-replay-detail-draw`** at `0x0044BDB0`, `src/TitleReplayDetail.cpp`:
  **1,648/1,600 B**, 79 fields by count, both seven-entry jump tables mapped.
  It reproduces the four row formats and uses the exact typed stage-header
  helper. The strict comparison still rejects the owner width. The same
  64-byte alignment appears; the selected-slot reload before the second
  stage lookup also differs. [Evidence](KNOWLEDGE_BASE.md#title-replay-detail-draws-from-typed-stage-headers).
- **fsincos polar helpers** (`0x0040CF80` and seven twins) and everything that
  calls them, e.g. `DrawRing` `0x00462ED0`, whose only difference is a color
  reload across `SetPolar`. Since 2026-12-09, `AGENTS.md` allows the original
  minimal `fsincos` `__asm`; the 32 B `SetPolar`/`SetPolarForUpdate` copies
  (`0x00463700`, `0x0045E010`) are exact that way. These helpers are not yet
  retried.
- **Receiver or register choice:**
  - sound-test panel init/Create, `.analysis/claude-wave/SoundTestPanelCtor.init-draft.*`;
  - the `CStreamingSound` pair `0x0046D6A0`/`0x0046D8B0`;
  - the replay manager destructor frontier.
- **One-slot scheduling:**
  - `CollectPoint` `0x00429120`, 2 differences, `.analysis/claude-wave/ItemWave1.collect-2diff.cpp`;
  - `EffMotionAttach` `0x004123A0`;
  - `PrReplayChunk`/`Chain::Chain`;
  - `LfaLaserMgr::OnDraw` `0x0042A2E0`;
  - frontiers `spt-registry-base-ctor` and `twin-accumulate-color-8888`.
- **Other:**
  - the x87 `s*dx + c*dy` order in the laser hit tests (`0x0042D430`,
    `0x0042ED90`, `0x00431EF0`);
  - VC10 folding the second Shift-JIS lead-byte range (`0x0046AB00`);
  - a non-CSE'd reload in `AnmVmHasLoadedTexture` and the VM-run interrupt
    (`.analysis/claude-wave/shelved/`);
  - load/or/store in `SpResetSupervisor` `0x00436210`;
  - callees without source (`PopupNotifications::Show` `0x00424B80` for
    `0x00427260`; `0x00415A20`, `0x00429360`, `0x00436EA0`, `0x00442010`).
- **Large bodies needing full reconstruction:**
  - the enemy constructor `0x00415A70` (needs real member constructors in the
    shared `EnemyExtension.hpp`; the untracked `src/EnemyCtor.cpp` uses stubs);
  - the title modes (`0x00445E50`, `0x00446950`, `0x00448A20`, `0x0044B680`,
    `0x0044C3F0`, `0x0044D560`; frontier modes 3/4/5 already show the late
    callee-save blockers);
  - the DirectInput/DirectSound setup (`0x00456330` has a far draft in
    `Win32SysWave.cpp`).

Workflow used for new units (repository scripts only):
1. `scripts/wip/wip.py NAME SRC SUPPORTS ENTRY --prof ... [--sprof FILE=PROF] 'SYM:ADDR:SIZE'`
   for a quick diagnostic link and diff.
2. `scripts/wip/mkunit.py` (same arguments plus `uid:SYM:ADDR:SIZE:NAME`),
   which pre-checks and prints a stanza to append to `config/match-units.toml`
   (fix `output_dir`).
3. `record-source.py` (map first).
4. `build-match-unit.py`, then `compare-linked-function.py` for every unit
   in the `output_dir` family.
5. `record-source.py --exact`, then `progress.py` and
   `validate-tracking.py --require-target`.
6. Replay the exact consumers of any changed shared source or header by
   explicit `--unit` names. **Never call `replay-exact-units.py` with an
   empty unit list: it replays everything.**

### Other retained baselines

`anm-vm-effect10-start` is exact (764 B, 46 fields). The latest callback
change preserves it in the cold registration context. The interpreter
context was cold-built after the callback change; the strict extent
failure and its 460-field census are unchanged. A private interpreter
link reproduces the real child-ID resolver and its manager lookup, without
fixing Update's layout. The maintained interpreter still uses its local
resolver.

| Unit | Last comparison and next useful lead |
| --- | --- |
| `anm-vm-effect10-update` | **561/561 B**, all 3 fields, 2 ordinary byte differences in the final perimeter X `FLD`/`FADD` pair. The per-vertex reference to `uvDeltaU` keeps all UV additions and the center Y pairs in target order. [Cold result](../.analysis/anm-frontier-g62/loop-ref-cold-update.json) |
| `anm-vm-update-frame` | **13,592/13,604 B**, 59/460 positioned fields (was 4). Strip-count reuse also restores the 144 B opcode-97 arm and both child-ID stack slots, leaving five ordinary register bytes after field and fetch-edge checks. All 165 exact consumers passed. Next: retain the case-75 wait/hold chain while putting the -1/1/2 return after case 39; recover the strip's ESI mode and EBX count-to-cursor handoff. Private pair-relative publication has the first two roles but not the handoff; explicit fetch/exit perturbs the whole graph. The Vec2 callee is 607/607 B but its `3.0` field and x87 schedule still differ; a real progress caller fixes the frame but breaks exact easing. [Kit](../.analysis/anm-update-ra/README.md) · [Findings](KNOWLEDGE_BASE.md#anm-updates-vm-register-is-decided-by-c2-coloring-not-by-the-extent-2026-12-09). |
| `title-route-select` / `title-refresh-route-display` | Route select is **1,104/1,116 B**, **31/78** positioned fields, with the title in EDI instead of ESI. A private full-argument factory control restores the five pushes, EDI priority and ESI title, but matches only the extent, not the fields. Recover this ABI with real callers, then tackle the cursor-limit compare and both table positions. The refresh is **exact (3,951 B, 29 fields)** in `build/match-linked/TitleRouteMenu`; replay it when changing `src/TitleRouteSelect.cpp`. [Evidence](KNOWLEDGE_BASE.md#title-route-display-refresh-owns-the-expanded-child-visibility-work). |
| `title-main-menu` / `title-create-menu-vm` | Main menu **2,820/2,816 B**, **79/118** fields positioned. Shared exits restore the conditional EBX/ESI saves; the ternary clamp restores all seven confirm destinations. The table storage is still displaced, and the final handoff rematerializes the cursor instead of keeping it in ESI. The shared VM helper is **37/39 B**; EDI title and ESI script agree, but its four-byte local reservation does not. [Evidence](KNOWLEDGE_BASE.md#the-title-main-menu-owns-three-switches-and-the-slot-0-row-refresh). |
| `title-option-labels` / `title-key-labels` | **Exact: 3,816 B / 50 fields and 1,308 B / 18 fields.** Both real menu callers in `build/match-linked/TitleOptionLabels` keep the original `SetChildFrame` ABI. Replay both after changing `src/TitleOptionLabels.cpp` or their recursive inputs. The mode-3 and mode-4 callers still fail; the joined slot-0 main menu preserves both refreshes. [Evidence](KNOWLEDGE_BASE.md#title-label-refreshes-need-both-slot-1-and-slot-2-callers). |
| `title-replay-select` | **1,820/1,840 B**, all 103 identities and four owned DWORD tables in `build/match-linked/TitleReplaySelect`. Adding the real main-menu VM factory calls restores the variable script argument; the helper still fails its 39 B extent. The real ending-image worker restores the 59 B thread-start provider and callback field. Next: recover the stack/EBX title receiver, distinct zero stores, and the screen factory's five stack arguments. [Evidence](KNOWLEDGE_BASE.md#title-replay-selection-owns-four-tables-and-starts-the-list-loader). |
| `anm-build-projected-sprite` | **945/1,171 B**, all 22 field identities, strict extent reject. Both projections now use the original translation, both `FSINCOS` sequences are restored, and the 40 B wrapper passes. Frame reservation is `0xA0`; next recover `AND ESP,-8` and the corner x87 schedule. [Evidence](KNOWLEDGE_BASE.md#projected-sprite-both-projections-use-the-translated-world-matrix). |
| `ecl-run-main` / `ecl-run-call-sub` | **7,125/7,453 B** and **680/677 B** in `build/match-linked/EclRunMainCaller`. Opcode 81 now calls the exact 32 B `FromAngle`; its remaining differences are stack addressing. Replace the inherited `0x12C` frame with the target's local alignment and `0x130` frame, and recover opcode 72's false edge; preserve 54/61 push classes and CallSub's matching 105 B checked-frame suffix. [Alignment trace](../.analysis/ecl-run-g62/align-cause.log) · [CallSub proof](KNOWLEDGE_BASE.md#callsub-builds-the-root-frame-before-entering-the-operand-loop). |
| `enemy-frame-update` | **4,581/4,609 B**, 65/135 positioned fields, 86 normalized difference lines in `build/match-linked/EnemyFrame`. The attached loop now reads motion through the saved base and starts its offset cursor at `+0x128`. Recover the reversed register roles and the sample/offset/normal slots without widening `0x54`. Both motion and scheduler calls, direction and the rebased timer suffix survive. [Attachment proof](KNOWLEDGE_BASE.md#attached-animation-uses-the-live-motion-and-a-single-child-flag-value) · [polar provider](KNOWLEDGE_BASE.md#motion-callers-use-the-real-polar-leaf). |
| `bullet-ex-process-commands` / `bullet-shoot-single` | **3,796/3,680 B** and **2,200/2,196 B** in `build/wip/enemy-dispatch-polar-publication-consumers/BulletCommands`. Shoot-one's **2,196/2,196 B** in `EnemyExtension` is a different context. EX still needs local alignment and two distinct turn normalizations. [Bullet notes](../.analysis/bullet-ex-dispatch/NEXT.md). |
| `gui-dialog-execute-script` / `gui-calc` | Dialogue **6,104/6,204 B**, 320/322 fields in `build/match-linked/GuiDialogExecute`. The 170 B pause body agrees after rebasing; its initial EBX clear is missing, and all three early returns reach the checked zero-return epilogue. The `0x09` tail, `0x0D` loop, `0x0E` countdown and `0x11` draw order survive. Recover case-local manager reads and the `0x15` shared replay call at `+0x38` (currently `+0x239`). The receipt-backed `build/wip/g62-pause-consumers/GuiCalc` owner is unchanged. [Proof](KNOWLEDGE_BASE.md#the-dialogue-pause-reads-its-duration-from-the-script-record). |
| `card-effect-manager-update` | **4,384/4,540 B** in `build/wip/card-effect-update-sweep-kept`; no canonical receipt yet. Keep the four radius checks, 18 grid calls, 81 B reload latch and all 20 switch-table bytes. Recover the manager/bullet/point and sweep slots before judging the third cookie exit. Both `freeze-manager-cell-overlap` and `freeze-bullet-vm-clone` are exact in their own canonical contexts. [Proof](KNOWLEDGE_BASE.md#freeze-manager-update-has-a-complete-linked-source-frontier-2026-12-07) · [target landmarks](../.analysis/freeze-manager-next/NEXT.md). |

At handoff, canonical receipts were current for the dispatcher, integer
getter/distance, ANM Update, ECL Run/CallSub, Enemy Frame, Dialogue and
`enemy-laser-spawn-packet`. Canonical receipts were stale for Bullet
EX/shoot-one and GUI Calc; this does not withdraw their ledger state or
replace the compared scoped results. Check receipts when using them, not
as a whole-repo refresh. The [knowledge base](KNOWLEDGE_BASE.md) and
[archived checkpoints](RE_CHECKPOINT_NOTES.md) retain historical trials.

## Storage and recovery

Retained: the target, Wine prefixes, the Ghidra project, the canonical
receipts in `build/match-linked/`, `.analysis/` evidence, and one archive,
`.analysis/archive/retired-wip-final-2026-12-07.tar.zst`. That archive holds
4,411 superseded binaries, PDBs and objects, checked against
`.analysis/handoff-2026-12-07-final/archive.sha256`. The older retired
archives (2026-12-02..07) were unreferenced and have been deleted, and
`build/wip/` was cleared (again on 2026-12-10, removing the ANM Update
experiment builds). Restore only needed members, without replacing
anything present:

```bash
a=.analysis/archive/retired-wip-final-2026-12-07.tar.zst
p=build/wip/ecl-rotating-mask-consumers/EnemyExtension
sha256sum -c .analysis/handoff-2026-12-07-final/archive.sha256
tar --zstd -tf "$a" | grep -F "$p/"
tar --zstd -xkf "$a" -- "$p/source.exe" "$p/source.pdb"
```

[Latest inventory](../.analysis/handoff-2026-12-07-final/) ·
[archive directory](../.analysis/archive/). Never run `git clean -fdx`.

Git carries maintained sources and notes, not private evidence, local
modifications, drafts or build artifacts. For a machine transfer, copy only
needed private material through an approved private route and provision the
original and pinned tools separately. The private replay-save draft is under
[`.analysis/owner-44e9a0/replay-select/handoff/`](../.analysis/owner-44e9a0/replay-select/handoff/),
not in maintained `src/TitleFrame.cpp`.
