# TH128 reconstruction handoff

Target: original Japanese TH12.8 v1.00a, `resources/th128.exe`. Start with
[AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md) and [Oracles](ORACLES.md).
[PROGRESS.md](PROGRESS.md) is generated from the ledgers. Source checkpoint
`50cb7e6` adds no exact units. The inventory is not proven
complete; the native Windows product is not linked or runtime-validated.

```bash
git status --short --branch
git log -6 --oneline
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

The modified `probes/ecl-vm-run-context.cpp` and 184 untracked `src/`/`probes/`
drafts predate this handoff and were preserved. The maintained ECL caller
probe is `probes/ecl-run-caller-context.cpp`. Stage explicit paths; these are
local checkpoints, not a claim about the remote. Use attested local Ghidra and
VC10 RTM with the [shared runtimes](SHARED_TOOLS.md). Keep heavy work serial.

## Start with the largest owner: enemy dispatcher

`EnemyExtensionData::Dispatch` (`0x00417FF0`, `src/EnemyExtension.cpp`, unit
`enemy-extension-dispatch`): **18,784/18,784 B**, **405/838** positioned fields,
**72/155** positioned main-table destinations. The latest local image is
`build/wip/enemy-dispatch-mature-type-consumers/EnemyExtension`. Its
strict scoped result rejects exhaustive fields; equal size is not exactness.

- `0x131` is **545/547 B** at `+0x155A` with **16/18** positioned fields
  (was 4/18). Keep the chosen-angle and chosen-speed spills, nested mirror,
  and rounded magnitude. The missing EAX move between setters accounts for
  the two-byte width gap; the endpoint store schedule also differs.
  [Proof and replay](KNOWLEDGE_BASE.md#polar-interpolation-stages-both-endpoint-lanes-before-the-angle-wrap).
- `0x130/132/148/14A` retains **227/227 B**, **9/9** fields and both x87
  windows. The three positioned laser slices and the `0x101` span retained
  byte/field/edge parity; `0x25A` retained its previous shape. Seven scoped
  relinks kept all five exact units and shoot-one, EX and ECL Run peer parity.
- **Next:** recover the saved instruction slot (`ESP+0x14` vs `+0x18`) and
  independent receiver reloads in `0x135/137`, `0x138/139`, `0x141/143`.
  The setters themselves are 19 B and preserve EAX; VC10 eliminates the
  reload late. Link order and inlining the seed did not recover it. Keep the
  `0x145/146` nine positioned fields and the `0x12D/12F` 11/13 case-relative
  fields. The exact-width `0x100/118` spawn has five ordinary stack-byte
  differences after field replay; the traced scalar polar control removes
  all five but degrades `0x131` and moves the shared exit.
  [Stack and callback findings](KNOWLEDGE_BASE.md#dispatch-stack-colors-and-the-volley-alignment-boundary).
- The mature volley now keeps the target's second cursor at bullet Z.
  It is **319/293 B** in the maintained context. The private existing
  angle-provider probe removes downstream alignment and yields 293 B with
  all three fields positioned; two instruction-order differences remain.
- `0x25A` still does not issue `REP MOVSD` before the indexed depth load.
  Don't adopt a matching moving-origin tail that displaces the known laser
  siblings. [Depth controls](KNOWLEDGE_BASE.md#line-packet-offset-lifetime-moves-the-comparison-not-the-depth-read).

For a **canonical** verdict, compare first. If the receipt is stale and this
is the selected context, build only that context, then compare again:

```bash
scripts/repo-python scripts/compare-linked-function.py --unit enemy-extension-dispatch
scripts/repo-python scripts/build-match-unit.py --unit enemy-extension-dispatch
scripts/repo-python scripts/compare-linked-function.py --unit enemy-extension-dispatch
```

The canonical dispatcher receipt predates `035a390`; a stale receipt is not a
byte verdict. `replay-exact-units.py --source` selects primary owners, **not**
recursive support/header consumers. Check those separately for source changes.

## Other hard owners and usable local baselines

Sizes are candidate/target and bound to the named context, not cross-context
ABI guarantees.

| Unit | Last checked evidence | Next useful investigation |
| --- | --- | --- |
| `anm-vm-update-frame` | **13,592/13,604 B**, 460 fields by count, current canonical extent reject (`build/match-linked/AnmVmUpdateBinding`). Last scoped tree: `build/wip/anm-color78-consumers`. | Resolve the `0xCC/0xEC` frame and EDI/ESI target VM/cursor. Preserve wait 63's 206 B and both timer calls, packed 48's 335 B and six calls, 78's color snapshot, 100's live Y/Z reads, and independent 56/100 resets. The raw destination-copy trial reached `0xDC` but lost three case-48 positions. [Cold proof](../.analysis/anm-interpreter-dispatch/wait-layout-next/color78-cold-proof.txt) · [scope](../.analysis/anm-interpreter-dispatch/wait-layout-next/color78-cold-scope-rest.log). |
| `ecl-run-main` | **7,141/7,453 B**, 180 fields; current canonical extent reject (`build/match-linked/EclRunMainCaller`). `CallSub` **690/677 B** with both mask rotates and checked frame write. | Recover the `0x130` aligned frame and opcode 72's false edge without sacrificing 54's push or the EAX lvalue calls. Incoming alignment was already assumed before the hoist pass. Keep the exact 145 B async allocator and 116 B ctor. [Run notes](../.analysis/ecl-run-continuation/NEXT.md) · [CallSub comparison](KNOWLEDGE_BASE.md#callsub-rotates-the-operand-mask-and-shares-the-checked-frame-write). |
| `enemy-frame-update` | **4,455/4,609 B**, 135 fields, nine positioned; `build/wip/enemy-frame-direction-consumers/EnemyFrame`. Canonical receipt is older. | Keep the aligned `0x54` frame and proved pair, clamp, direction, damage and timer slices. Recover two staged XYZ velocity writes and motion bases around `InterpolateVector`. Simple scratch reuse either did nothing or moved the frame to `0x5C`. [Local findings](../.analysis/enemy-frame-stack-results/NEXT.md). |
| `bullet-ex-process-commands` / `bullet-shoot-single` | Primary context: **3,796/3,680 B**, 84/85 fields; **2,200/2,196 B**, 73 fields. `build/wip/enemy-dispatch-polar-publication-consumers/BulletCommands` preserves both. Shoot-one is **2,196/2,196 B** in `EnemyExtension`, a separate context. | EX still needs two distinct turn normalizations and the aligned `0x3E4` frame. Keep timer field `+0x144` and typed spawn. Shoot-one still needs its primary angle/speed slots and command-base schedule. [Bullet notes](../.analysis/bullet-ex-dispatch/NEXT.md) · [peer parity](../.analysis/enemy-extension-opcodes/dispatch-placement-next/peer-parity.txt). |
| GUI and card (historical scoped frontiers) | Dialogue **6,180/6,204 B**; Calc **5,052/5,438 B**; card start **1,492/1,496 B**, finish **374/398 B**. | Reverify on resumption. Dialogue: manager loads and record latch. Calc: ring result slots. Card: prologue/epilogue, second table and position-VM manager load. [Dialogue](../.analysis/gui-script-executor/record-lifetime/factory-context-proof.txt) · [Calc](../.analysis/gui-calc-owner/indicator-byte/cold-check.txt) · [Card](../.analysis/enemy-extension-opcodes/card-provider-next/position-next/binder-cold.log). |

At handoff the canonical receipts for shoot-one, Bullet EX, GUI dialogue/Calc,
card start and `enemy-laser-spawn-packet` are stale. The last unit still passed
in the scoped dispatcher replay. Do not rebuild contexts solely to refresh
receipts. [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) and [older checkpoints](RE_CHECKPOINT_NOTES.md)
are historical findings; use the named image and replay scope for current claims.

## Storage and recovery

The latest cleanup archived **6,747** generated files from superseded
`build/wip/` replays and rejected dispatcher trials (about **788 MiB** net
logical savings). It verified each member by SHA-256 and size before removing
it. Source snapshots, logs, maps, private anchors, canonical builds, active
baselines, target, Wine prefix and Ghidra project were kept. Some older trial
scripts now need selected artifacts extracted before they can run again.

From the repo root, list or restore only what you need without overwriting:

```bash
a=.analysis/archive/retired-wip-2026-12-07.tar.zst
sha256sum -c .analysis/handoff-2026-12-07-transfer/archive.sha256
tar --zstd -tf "$a" | grep -F 'build/wip/enemy-frame-mesh-clamp-consumers/'
tar --zstd -xkf "$a" -- build/wip/enemy-frame-mesh-clamp-consumers/EnemyFrame/source.exe
```

[Latest inventory and archive result](../.analysis/handoff-2026-12-07-transfer/).
For earlier archives, see [archive directory](../.analysis/archive/) and the
[December 6 inventory](../.analysis/handoff-2026-12-06-agent-transfer/).
Never run `git clean -fdx`.

Git carries maintained sources and notes, not private evidence, builds,
local modifications or drafts. For a machine transfer, copy selected private
evidence and drafts through an approved private route and provision the
original executable and pinned tools separately. The private replay-save draft
is under [`.analysis/owner-44e9a0/replay-select/handoff/`](../.analysis/owner-44e9a0/replay-select/handoff/),
not in maintained `src/TitleFrame.cpp`.
