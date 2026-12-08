# TH128 reconstruction handoff

The target is the original Japanese TH12.8 v1.00a, `resources/th128.exe`.
Read [AGENTS.md](../AGENTS.md), the [workflow](RE_WORKFLOW.md) and the
[Oracles](ORACLES.md) before editing. [Progress](PROGRESS.md) is generated
from the ledgers. The latest reconstruction source checkpoint is `84918d0`:
`Enemy::GetIntVar` and its distance helper are maintained **frontiers**.
Neither complete inventory nor a native linked and tested product is proven.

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

Widths below are candidate/target in the named image. `build/wip/` images
are private checkpoints, not canonical receipts or the native product.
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

- **`enemy-extension-dispatch`**, `src/EnemyExtension.cpp`: the scoped
  `build/wip/ecl-guarded-operands-consumers/EnemyExtension` has
  **18,784/18,784 B**, **405/838** positioned fields and **72/155** table
  destinations. The default `build/match-linked/EnemyExtension` receipt
  is stale; the scoped whole-owner layout still differs. Start with the
  saved instruction slot (`ESP+0x14` vs `+0x18`) and caller-side receiver
  reloads in `0x135/137`, `0x138/139` and `0x141/143`. The getter and
  setter leaves already match in the joined graph. Preserve `0x145/146`'s
  nine relative fields, `0x12D/12F`'s 11/13, the `0x131` publication and
  the shared 362 B `0x101` decode. [Residuals and controls](KNOWLEDGE_BASE.md#the-dispatcher-already-links-the-target-steering-leaf-bodies).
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
  The manager-load register sequence first diverges at `-9949`.
  A real-shaped virtual table and joining the float getter do not fix it.
  Shared XY distance is **45/52 B**, missing local alignment. The existing
  exact float getter and five exact GUI consumers replayed unchanged.
  [Evidence](KNOWLEDGE_BASE.md#enemy-integer-variables-have-a-separate-92-entry-dispatch).

### Unstarted-function wave (2026-12-08)

The 316 authored functions without a source mapping were triaged by callee
readiness and x87 content ([findings](KNOWLEDGE_BASE.md#unstarted-function-wave-title-difficulty-select-and-aliasing-context-2026-12-08-claude-opus-55)).
Exact: `title-help-page` (mode 16, 264 B). Frontiers:
`title-difficulty-select` (**756/756 B**, 29: late EDI save, id stores),
`title-options-menu` (**864/864 B**, cross-jump direction),
`title-key-config` (**880/880 B**, late EBX save) and
`player-shot-update-decelerating` (**103/103 B**, 3 bytes).
Next: apply the real input-object and runtime-`CreateVm` context to
`title-music-room-update` and the other title modes (`0x00445E50`,
`0x00446950`, `0x00448A20`, `0x00449FE0`, `0x0044B680`, `0x0044C3F0`,
`0x0044D560`), which share that caller and callee set.

Second pass (2026-12-08): the canonical exact count rose to **1,859**,
mostly from uncalled small copies and wrappers. The reusable recipes are in
the knowledge base, under *Unreferenced delete/destroy wrappers*, *LTCG
receiver and stack-alignment rules*, *Out-of-line manager constructors*,
*merged byte stores* and *Enemy manager teardown*. About 205 unmapped
authored functions (~119 KB) remain. Most are blocked by:
- fsincos polar helpers (`0x0040CF80` and seven twins);
- `push ecx` guard callbacks whose callees change alignment (`0x0040DBD0`,
  `0x004547B0`; shelved in `.analysis/claude-wave/shelved/`);
- single-slot scheduling (`0x004425F0` `PrReplayChunk`, `0x00468190`
  `Chain::Chain`, frontier `spt-registry-base-ctor`);
- objects reconstructed under several class names (`0x004366B0`);
- or callees with no source yet (`0x00415A20`, `0x00429360`, `0x00436EA0`,
  `0x00442010`).
Earlier unmapped drafts in existing sources also pay off: compare them
in their own family before rewriting. `StopBgVms` needed only the real
`AnmManager` in place of a `*Mini` stub. Near misses: `LfaLaserMgr::OnDraw`
(`0x0042A2E0`, 14 normalized differences, rect stores sunk) and the
Shift-JIS line reader (`0x0046AB00`; VC10 folds the second lead-byte range
under every spelling tried). Next: the `0x1010` font-idiom users
(`0x0042AC10`, `0x00428610`) and the other drafts listed by grepping `src/`
for unmapped addresses.

Remaining unmapped authored functions: **190 / ~116.4 KB**. By size:
- under 64 B: 46 functions, 1,346 B;
- 64–255 B: 32 functions, 4,251 B;
- 256–1023 B: 79 functions, 38,274 B;
- 1 KB and up: 39 functions, 73,759 B (mostly title modes and large
  laser/enemy bodies).
The small tiers are dominated by recorded blockers: fsincos, a single
scheduling slot, receiver-register choice, the `s*dx + c*dy` product order
and a non-CSE'd reload. Shelved near misses with drafts:
- sound-test panel init/Create (`.analysis/claude-wave/SoundTestPanelCtor.init-draft.*`, receiver);
- `AnmVmHasLoadedTexture` and the VM-run interrupt (`.analysis/claude-wave/shelved/`, one reload);
- `EffMotionAttach` (`0x004123A0`, one `add esp` slot);
- laser hit tests `0x0042D430`/`0x0042ED90`/`0x00431EF0` (product order).
Cheapest next leads: scan the existing `build/match-linked/*` images for
mnemonic twins of unmapped targets (knowledge base, *Mining existing family
builds*). That scan found `CbbReplayBlock`, the `ArchiveEntry` `??_E`,
`DrawCircleOutline`, `Ow2StampReplayStage`, `CoreTimer::Advance` and
`GetFloatArgPtr`. Its remaining near twins are `Iw1Item::CollectPoint` (3
differences), `DrawRing` (color reload across the fsincos `SetPolar`),
`AsDrawReplayMenu` and the `CStreamingSound` pair (receiver registers).
Most remaining value is in the 256 B+ tiers. Rank them by callee readiness
first (direct callees all exact or library code).

### Other retained baselines

| Unit | Last comparison and next useful lead |
| --- | --- |
| `anm-vm-update-frame` | **13,600/13,604 B**, 460 fields in `build/match-linked/AnmVmUpdateBinding`. Keep 48/56/63/78/100 as controls while binding the exact **721 B** color step (`ib1-interp-int3-step`). The separate 719 B script-local helper is not another owner. Consumer images: `build/wip/anm-color-output-consumers`. [Proof](KNOWLEDGE_BASE.md#the-color-step-already-has-an-exact-by-value-owner). |
| `ecl-run-main` / `ecl-run-call-sub` | **7,141/7,453 B** and **680/677 B** in `build/match-linked/EclRunMainCaller`; private consumers in `build/wip/ecl-guarded-operands-consumers`. Recover Run's local alignment and opcode 72's false edge; preserve 54/61 push classes and CallSub's matching 105 B checked-frame suffix. [Proof](KNOWLEDGE_BASE.md#callsub-builds-the-root-frame-before-entering-the-operand-loop). |
| `enemy-frame-update` | **4,526/4,609 B**, 22/135 positioned fields in `build/wip/core-motion-ellipse-axis-consumers/EnemyFrame`. Recover the position output scratch without widening the `0x54` frame; keep both EAX motion calls, rectangle snapshot and exact ComposePosition. [Proof](KNOWLEDGE_BASE.md#the-mesh-rectangle-uses-a-position-snapshot). |
| `bullet-ex-process-commands` / `bullet-shoot-single` | **3,796/3,680 B** and **2,200/2,196 B** in `build/wip/enemy-dispatch-polar-publication-consumers/BulletCommands`. Shoot-one's **2,196/2,196 B** in `EnemyExtension` is a different context. EX still needs local alignment and two distinct turn normalizations. [Bullet notes](../.analysis/bullet-ex-dispatch/NEXT.md). |
| `gui-dialog-execute-script` / `gui-calc` | Dialogue **6,164/6,204 B** in `build/match-linked/GuiDialogExecute`; `0x07/08` agree after rebasing. Recover the missing manager fields and `0x11` draw-argument order. Calc **5,052/5,438 B** is scoped, not a current canonical byte verdict. Consumers: `build/wip/dialogue-speaker-consumers`. [Dialogue proof](KNOWLEDGE_BASE.md#independent-speaker-resolution-restores-both-dialogue-case-bodies). |
| `card-effect-manager-update` | **4,384/4,540 B** in `build/wip/card-effect-update-sweep-kept`; no canonical receipt yet. Keep the four radius checks, 18 grid calls, 81 B reload latch and all 20 switch-table bytes. Recover the manager/bullet/point and sweep slots before judging the third cookie exit. Both `freeze-manager-cell-overlap` and `freeze-bullet-vm-clone` are exact in their own canonical contexts. [Proof](KNOWLEDGE_BASE.md#freeze-manager-update-has-a-complete-linked-source-frontier-2026-12-07) · [target landmarks](../.analysis/freeze-manager-next/NEXT.md). |

At handoff, canonical receipts were current for the integer getter/distance,
ANM Update, ECL Run/CallSub and Dialogue. In addition to Dispatch, receipts
were stale for enemy frame, Bullet EX/shoot-one, GUI Calc and
`enemy-laser-spawn-packet`; this does not withdraw their ledger state or
replace the compared scoped results. Check receipts when using them, not
as a whole-repo refresh. The [knowledge base](KNOWLEDGE_BASE.md) and
[archived checkpoints](RE_CHECKPOINT_NOTES.md) retain historical trials.

## Storage and recovery

The handoff archived **4,411** reproducible binaries, PDBs and objects from
superseded ANM/ECL comparisons and discarded switch trials. Each archive
member was verified against its original size and SHA-256 before removal;
net artifact savings were about **524 MiB**. Active baselines and donors,
canonical builds, source snapshots, logs, maps, target, Wine prefixes and
Ghidra project remain. Some older scripts may require selected members
from the archives before they can run.

From the repo root, inspect and restore only needed members without replacing
anything already present. Keep the matching PE/MAP/PDB together for comparisons;
the MAPs were not removed:

```bash
a=.analysis/archive/retired-wip-final-2026-12-07.tar.zst
p=build/wip/ecl-rotating-mask-consumers/EnemyExtension
sha256sum -c .analysis/handoff-2026-12-07-final/archive.sha256
tar --zstd -tf "$a" | grep -F "$p/"
tar --zstd -xkf "$a" -- "$p/source.exe" "$p/source.pdb"
```

[Latest inventory](../.analysis/handoff-2026-12-07-final/) ·
[previous Dec 7 cleanup](../.analysis/handoff-2026-12-07-transfer/) ·
[Dec 6 inventory](../.analysis/handoff-2026-12-06-agent-transfer/) ·
[archive directory](../.analysis/archive/). Never run `git clean -fdx`.

Git carries maintained sources and notes, not private evidence, local
modifications, drafts or build artifacts. For a machine transfer, copy only
needed private material through an approved private route and provision the
original and pinned tools separately. The private replay-save draft is under
[`.analysis/owner-44e9a0/replay-select/handoff/`](../.analysis/owner-44e9a0/replay-select/handoff/),
not in maintained `src/TitleFrame.cpp`.
