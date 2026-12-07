# TH128 reconstruction handoff

Target: original Japanese TH12.8 v1.00a, `resources/th128.exe`. Start with
[AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md) and [Oracles](ORACLES.md).
[PROGRESS.md](PROGRESS.md) is generated from the ledgers. The latest
checkpoint adds the enemy integer getter and its XY-distance provider
as source frontiers, not exact units. The inventory is not proven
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
**72/155** positioned main-table destinations. Use the scoped image
`build/wip/ecl-guarded-operands-consumers/EnemyExtension`. Strict comparison
rejects exhaustive fields; equal size is not exactness. In this image
`0x145/146` keeps all nine relative fields, but the new tangent and
endpoint controls gave no safe gain.
[Live residuals and controls](KNOWLEDGE_BASE.md#the-dispatcher-already-links-the-target-steering-leaf-bodies).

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
  The current getters and setters match the complete target leaf bodies;
  the reload is removed late in the caller. Keep `0x145/146`'s nine fields
  and `0x12D/12F`'s 11/13. Per-lane copies elsewhere can lose the 362 B
  `0x101` shared decode; explicit shared labels did not preserve its layout.
  The `0x100/118` spawn still has five stack-byte residuals. See
  [leaf and publication audit](KNOWLEDGE_BASE.md#the-dispatcher-already-links-the-target-steering-leaf-bodies)
  and [stack and callback findings](KNOWLEDGE_BASE.md#dispatch-stack-colors-and-the-volley-alignment-boundary).
- Private `build/wip/enemy-dispatch-steering-result-discard-named` names
  `0x110`'s discarded `CreateVm` result. It keeps the `0x470` frame and
  recovers `0x114`'s entry, 104 B, `[EAX]` ID read and `ESP+0x6C` result.
  Investigate the new one-byte `0x112` contraction: it leaves `0x113`
  one byte early and selects ESI for the ID instead of EDX. Laser
  coordinates survive, but two X additions flip operands and only
  344/838 fields are positioned. Simple sum/order rewrites do not fix
  this; keep the baseline. [Stack and call evidence](KNOWLEDGE_BASE.md#a-direct-id-read-closes-0x114s-width-but-widens-the-dispatcher-frame).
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

The adjacent `Enemy::GetIntVar` (`0x0041C950`,
`src/EnemyGetIntVar.cpp`, `enemy-get-int-var`) now links with the owned
92-entry table: **2,020/2,020 B / 192 fields**, **165** positioned,
**82/92** table entries positioned. Start at the manager load in
`-9949` (ECX instead of EDX) in `build/match-linked/EnemyGetIntVar`;
simple local snapshots do not change the register sequence. The
joined XY distance remains **45/52 B** without local alignment.
Existing float getter and five GUI exact consumers all passed.
[Integer getter proof](KNOWLEDGE_BASE.md#enemy-integer-variables-have-a-separate-92-entry-dispatch).

## Other hard owners and usable local baselines

Sizes are candidate/target and bound to the named context, not cross-context
ABI guarantees.

| Unit | Last checked evidence | Next useful investigation |
| --- | --- | --- |
| `anm-vm-update-frame` | **13,600/13,604 B**, 460 fields; canonical extent reject (`build/match-linked/AnmVmUpdateBinding`). Scoped tree: `build/wip/anm-color-output-consumers`. | The post-script color paths read their own outputs and restore 56's **333 B** and reset; 100 stays **460 B**. Bind both color calls to the existing **exact 721 B** `IbInterp<IbInt3>::Step`, not the script-local alternate. The private real-provider trial restores EAX/EBX and all 19 helper field coordinates but has 42 ordinary helper byte differences and still uses result `ESP+0x74` instead of `+0x24`. Keep the maintained scope until the real bindings preserve the exact owner. [Proof and controls](KNOWLEDGE_BASE.md#the-color-step-already-has-an-exact-by-value-owner). |
| `ecl-run-main` | **7,141/7,453 B**, 180 fields; canonical extent reject (`build/match-linked/EclRunMainCaller`). `CallSub` **680/677 B** now keeps its byte cursor in EBX and retains the matching 105 B checked-frame suffix; general `Push` **74/74 B**, one SIB byte. | Recover the local `0x130` alignment and opcode 72's false edge without losing 54/61's push classes. Reordering/splitting the real scheduler did not change Run. Keep the exact 145 B async allocator and 116 B ctor. [Operand loop and frame proof](KNOWLEDGE_BASE.md#callsub-builds-the-root-frame-before-entering-the-operand-loop) · [Run notes](../.analysis/ecl-run-continuation/NEXT.md). |
| `enemy-frame-update` | **4,526/4,609 B**, 135 fields, 22 positioned; scoped extent reject (`build/wip/core-motion-ellipse-axis-consumers/EnemyFrame`). The raw rectangle snapshot restores the full timer suffix and retains both EAX steps and ComposePosition parity. | Reuse XYZ storage without widening the `0x54` frame. The separate normalize-input control leaves one displacement byte per interpolation branch (`+0x58` vs `+0x38`) but widens the frame to `0x5C` and shifts the polar pair. The two motion helpers now scale local X before ellipse rotation; Step is **362/398 B**, Apply **335/373 B**. Their locally aligned frame is still missing. [Frame slots](KNOWLEDGE_BASE.md#the-mesh-rectangle-uses-a-position-snapshot) · [Motion helpers](KNOWLEDGE_BASE.md#orbital-motion-scales-the-local-x-lane-before-rotation). |
| `bullet-ex-process-commands` / `bullet-shoot-single` | Primary context: **3,796/3,680 B**, 84/85 fields; **2,200/2,196 B**, 73 fields. `build/wip/enemy-dispatch-polar-publication-consumers/BulletCommands` preserves both. Shoot-one is **2,196/2,196 B** in `EnemyExtension`, a separate context. | EX still needs two distinct turn normalizations and the aligned `0x3E4` frame. Keep timer field `+0x144` and typed spawn. Shoot-one still needs its primary angle/speed slots and command-base schedule. [Bullet notes](../.analysis/bullet-ex-dispatch/NEXT.md) · [peer parity](../.analysis/enemy-extension-opcodes/dispatch-placement-next/peer-parity.txt). |
| GUI and card | Dialogue **6,164/6,204 B**; Calc **5,052/5,438 B**; card start **1,492/1,496 B**, finish **374/398 B**. | Dialogue `0x07/08` now agree over both case bodies after rebasing; manager loads, rich-text argument order and the record latch still differ. Reverify the historical Calc and card baselines before edits. [Dialogue](KNOWLEDGE_BASE.md#independent-speaker-resolution-restores-both-dialogue-case-bodies) · [Calc](../.analysis/gui-calc-owner/indicator-byte/cold-check.txt) · [Card](../.analysis/enemy-extension-opcodes/card-provider-next/position-next/binder-cold.log). |

The card-effect manager update (`0x0040EAA0`, `src/CardEffectUpdate.cpp`,
`card-effect-manager-update`) is **4,384/4,540 B** in
`build/wip/card-effect-update-sweep-kept`. It keeps the **0x3E4** frame,
18 real grid calls, 66/67 direct-call identities and five case-relative
mask arms. The **81 B** sweep miss latch now reloads the saved laser
length and differs only in eleven stack displacements. The four
binary32 bullet thresholds and all 16 checked peers retain parity.
Recover the manager spill (`+0x28` vs `+0x34`), bullet/point and sweep
scratch slots, and third cookie exit before judging whole-owner fields.
[Joined proof](KNOWLEDGE_BASE.md#freeze-manager-update-has-a-complete-linked-source-frontier-2026-12-07)
· [Target landmarks and next checks](../.analysis/freeze-manager-next/NEXT.md).

At handoff the canonical receipts for shoot-one, Bullet EX, GUI Calc,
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
