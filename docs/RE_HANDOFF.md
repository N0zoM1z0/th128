# TH128 reconstruction handoff

Start with [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md) and
[oracles](ORACLES.md). The reconstruction target is the original Japanese
TH12.8 v1.00a `resources/th128.exe`, not a patched release. Exact credit comes
from [`config/matches.csv`](../config/matches.csv); use generated
[PROGRESS.md](PROGRESS.md) for counts. At this handoff the ledger has 1,735
exact functions, and the inventory is not yet proven complete. The native
Windows product is not yet linked or runtime-validated.

## Start here

```bash
git status --short --branch
git log -6 --oneline
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Run these checks once before new target-dependent work. Use the attested
local `scripts/ghidra.py` for new target queries and the pinned VC10 RTM
compiler for comparisons. Keep heavy work serial and TH128's Wine prefix,
Ghidra project, caches and target isolated. See [shared tools](SHARED_TOOLS.md).

The pre-existing dirty `probes/ecl-vm-run-context.cpp` and 184 untracked
`src/`/`probes/` drafts were left untouched. The canonical run probe is `probes/ecl-run-caller-context.cpp`.
Stage explicit paths; don't bulk-stage or infer a push from local commits.

## Active owner: enemy extension dispatcher

`EnemyExtensionData::Dispatch` (`0x00417FF0`, `src/EnemyExtension.cpp`) is
**18,784/18,784 B** with **393/838** positioned fields and **72/155** positioned
main-table entries. The current VC10 RTM `/GL` image is
`build/wip/enemy-dispatch-polar-publication-consumers/EnemyExtension`;
the older canonical receipt predates this checkpoint.
`0x145/146` recovers its 375 B extent, late relative setup and all nine
field positions. `0x12D/12F` uses the same selection and reaches 11/13
positioned fields in its 307 B slice. `0x135/137` now selects its three
receivers independently, with 7/14 case-relative fields (was 1/14).
The complete `0x25B`, `0x263`, and `0x266` laser slices are preserved.
`DropGuiMini::SetEntry` is exact; its typed callee-clean boundary brings
`0x1AB` to 80/78 B without losing positioned dispatcher fields. The full
owner still rejects exhaustive fields. The five-slot after-script table
is now defined in `src/EnemyExtension.cpp`, including three new callback
frontiers. The post-tested volley walk recovers the enemy/second-cursor
registers (EDI/EBX) and the memory countdown at **325/293 B**. Its EBP
frame and position-based cursor are still open; dispatcher layout is
unchanged. One cold context plus six private relinks preserve all five
affected exact units.
[Callback comparison](KNOWLEDGE_BASE.md#the-dispatcher-binds-a-five-entry-member-callback-table) ·
[Cold loop proof](../.analysis/enemy-extension-opcodes/line-aggregate-next/volley-loop-cold-proof.txt) ·
[Scoped replay](../.analysis/enemy-extension-opcodes/line-aggregate-next/volley-loop-cold-scope.log).
[Marker cold proof](../.analysis/enemy-extension-opcodes/line-aggregate-next/marker-cold-exact.json) ·
[dispatcher delta](../.analysis/enemy-extension-opcodes/line-aggregate-next/marker-proof.txt).
[Hermite evidence](../.analysis/enemy-extension-opcodes/line-aggregate-next/hermite-proof.txt) ·
[regular transition evidence](../.analysis/enemy-extension-opcodes/line-aggregate-next/regular-proof.txt) ·
[polar evidence](../.analysis/enemy-extension-opcodes/line-aggregate-next/orbit-proof.txt).

```bash
scripts/repo-python scripts/build-match-unit.py --unit enemy-extension-dispatch
scripts/repo-python scripts/compare-linked-function.py --unit enemy-extension-dispatch
```

Compare before rebuilding. Receiver reloads in `0x135/137`, `0x138/139`
and `0x141/143` remain open; moving the setter object in link order or
inlining the complete transition seed does not affect them. The new polar
slice is 460/464 B. `0x130/132/148/14A` now publishes speed before clearing
mode, recovering **227/227 B**, **9/9** fields and both x87 windows. Seven
scoped relinks retained all five exact peers; `0x25B`, `0x263`, and `0x266`
remain intact. Angle scratch and register choices remain different.
[Current polar comparison and replay](KNOWLEDGE_BASE.md#polar-opcodes-keep-the-x87-handoff-and-clear-the-mode-after-speed).
Default X loads in `0x12D/12F` and the indexed
depth load around `0x25A` remain unresolved. A named coordinate base
in `0x10E` fixes both payload SIB bytes but regresses complete laser
slices; retain the current shape while tracing the shared spill slot.
[Camera control](KNOWLEDGE_BASE.md#camera-coordinate-base-selection-fixes-both-payload-reads-but-perturbs-laser-siblings) ·
[Steering](../.analysis/enemy-extension-opcodes/steer-frame-next/steering-case-proof.txt) ·
[line controls](KNOWLEDGE_BASE.md#line-packet-offset-lifetime-moves-the-comparison-not-the-depth-read).

The related `ShootSingleEnemyBullet` (`src/BulletCommands.cpp`) branch and
EX-copy changes put `REP MOVSD` at `+0x73D` in the dispatcher link and
recover the target `EBP-8` speed slot there. Splitting the cursor return
brings that link to **2,196/2,196 B**, **28/73** positioned fields, and both
table locations. Adding the real `ResetForReuse` provider to the primary
`BulletCommands` recipe removes two receiver moves. Cold shoot-one is
**2,200/2,196 B** with all five stack arguments, both cursor returns and
all nine aim-mode destinations. Its final 100 B match three bytes late;
the primary angle/speed slots still sit four bytes too deep. The three
affected frontiers were compared in one cold link. The dispatcher is
unchanged in the scoped source relink; its canonical receipt predates
these `BulletCommands.cpp` edits.
[Speed and EX-copy proof](KNOWLEDGE_BASE.md#shoot-one-recovers-the-layer-speed-x87-path-and-command-copy-position) ·
[Cold reset proof](../.analysis/bullet-ex-dispatch/shoot-one-reset-cold-proof.txt) ·
[Scope](../.analysis/bullet-ex-dispatch/shoot-one-reset-cold-scope.log).

`ProcessExInstructions` (`0x00409A90`, same TU) now saves `0x800000` XYZ as
raw words while keeping heading/speed as float stores. In `0x2000`, the first
record supplies speed; the next supplies angles, layers and `+0x36C` flags.
Distance stays zero. `0x1000000` now writes the four float arguments to the
spawn packet via x87, without changing `SpawnEnemy`'s exact owner. EX stays
**3,796/3,680 B, 84/85 fields** with its timer call field at `+0x144`.
Next isolate the turn-mode argument lifetimes and `0x3E4` aligned frame.
Raw result copies retain both calls but lose the x87 write; four real
turn-step calls leave EX and the angle provider unchanged. The curve-laser
EX peer already emits its target aligned frame without a 64-bit stack
operand. Reuse verified shoot-one and dispatcher parity.
[Volley field proof](KNOWLEDGE_BASE.md#bullet-ex-0x2000-publishes-speed-angles-and-flags-to-distinct-lanes) ·
[Typed spawn proof](KNOWLEDGE_BASE.md#bullet-ex-enemy-spawn-writes-typed-float-arguments-into-the-packet) ·
[Scoped replay](../.analysis/bullet-ex-dispatch/ex-typed-spawn-scope.log).

## ANM interpreter

`AnmVm::Update` (`0x00459D90`, `src/AnmVmScript.cpp`, unit
`anm-vm-update-frame`) is **13,592/13,604 B**, **460/460 fields by count**,
with a **0xCC/0xEC** frame. Packed XYZ reads and aggregate copies in
48/56 recover 48's **335 B and all six resolver offsets**. Opcode 78's
bytewise color snapshot restores the cursor slot and its first resolver
position. Strict comparison still rejects the extent. One cold context
and 78 private relinks preserved all 149 affected linked exact units.
[Cold XYZ proof](../.analysis/anm-interpreter-dispatch/wait-layout-next/raw-position-cold-proof.txt) ·
[Cold color proof](../.analysis/anm-interpreter-dispatch/wait-layout-next/color78-cold-proof.txt) ·
[Scoped replay](../.analysis/anm-interpreter-dispatch/wait-layout-next/color78-cold-scope-rest.log).

- **Effect initializer controls the cursor allocation.** The advancing
  perimeter pointer in `StartEffect10` produces its target EBX receiver,
  the cursor snapshot at `+0x94`, both wait timer offsets and seven target
  float arithmetic widths. The switch gains 17 positioned entries. The
  VM/cursor pair is still EBX/EDI instead of EDI/ESI. The bytewise
  color snapshot in 78 puts the `+0x94` spill back at `ESP+0x18`,
  where it was before the XYZ copies.
  [Provider evidence](KNOWLEDGE_BASE.md#effect-10-callback-abi-and-particle-translation).

- **Alpha and view-angle order:** 58, 79 and 113 resolve targets before
  duration. 58 and 79 reach 79/79 B and 77/77 B with all six calls positioned;
  113 is 174/173 B with its reset positioned. With the effect provider,
  79 no longer changes the frame or loses any positioned case fields.
  [Order and setter evidence](KNOWLEDGE_BASE.md#anm-texture-transitions-resolve-the-goal-before-the-duration).
- **Effect initializer layout:** `StartEffect10` uses `draw * 2^-31 - 1`
  and a single 33-vertex fan. Its cold owner is **762/764 B**, with all
  46 call/literal identities and **43 positioned fields** by payload. The
  `_free`, one RNG address and the angle-step literal still move, and the
  polar temporary and callee-save schedule differ.
  [Cold Start proof](../.analysis/anm-interpreter-dispatch/effect10/fan-unified-cold-start.txt) ·
  [RNG and schedule evidence](KNOWLEDGE_BASE.md#effect-10-callback-abi-and-particle-translation).
- **Texture transition order:** 93/94 now resolve the target float before
  the duration. Both attain target widths and all six case-relative
  fields. 84 now joins 101/114 at 87 B with both calls in place.
  [Resolver and publication evidence](KNOWLEDGE_BASE.md#anm-texture-transitions-resolve-the-goal-before-the-duration).
- **Nine packed float setters:** 50/54/70/71/103/106/108/109/110 now
  have target case lengths and all 16 case-relative resolver fields.
  The cursor register still differs. Moving the hold and rotation labels
  beside 75 is not sufficient to change its allocation.
  [Packed setter evidence](KNOWLEDGE_BASE.md#nine-anm-setters-read-their-packed-floating-operands-directly).
- **Opcode 100 mask corrected:** both high-byte indirect tests are live.
  The old link still contained both calls behind always-taken skip
  branches. The byte test preserves the case sizes, all call identities,
  and both switch tables; word-mask controls merge the 56/100 timer tail.
  [Target and link evidence](KNOWLEDGE_BASE.md#anm-opcode-100-uses-the-high-byte-of-the-operand-mask).
- **Corner providers:** the shared parent-translation getter recovers
  mode 0's 1209 B extent in AnmCore and lowers mode 2/3's residual to 34 B.
  All four linked field positions are correct; x87 scheduling still blocks
  both. Cold Update bytes, fields and both tables are unchanged. Three
  cold linked builds and 29 private relinks preserve all 96 affected exact
  units; the three normal-COFF probes remain frontiers.
  [Cold measurements](../.analysis/anm-view-mode23-next/paired-corners-cold-result.txt) ·
  [Scoped replay](../.analysis/anm-view-mode23-next/parent-translation-relinks.log).
- **607-byte scale helper:** the typed pair member return recovers the
  extent and three of four field positions in `anm-vm-transition-vector2`;
  the `3.0` load is two bytes late and the frame is `0x2C/0x28`. Both large
  Update callers now use this member. The physical enemy pair owner at
  `0x0041EB00` is a useful identical-shape control, not a substitute.
  [Scale interpolation evidence](KNOWLEDGE_BASE.md#anm-scale-interpolation-rounds-each-vector-operation).

- **Direct calls recovered by identity and count:** 104 joins 105's writeback
  without folding either float resolver; 90 retains its own child call.
  105 is **94/94 B** with both resolver offsets recovered. Preserve these
  when working on the cursor snapshot, 40's RNG divide/reload, or 104's
  local pre-store rounding. The two table layouts still differ.
  [Scroll and child findings](KNOWLEDGE_BASE.md#anm-scroll-writeback-restores-the-complete-direct-call-census).
- **Wait scan moved into the loop:** with the effect provider, 63 is now
  **206/206 B** at `+0x123`. This no longer needs the private shared-advance
  rewrite, which regressed lvalue call offsets and did not recover the frame.
  [Wait and cursor findings](KNOWLEDGE_BASE.md#anm-wait-scan-belongs-inside-the-script-loop).
- **Frame lead:** adding the opcode-100 destination copy reaches `0xDC`
  and recovers 56's 333 B and five call offsets, but costs three positioned
  calls in 48. A typed 16-bit mask in 100 still merges the two timer resets;
  separate reference copies move the frame but not the mask schedule.
  The target shares its corner buffer between 98 and the post-script tail;
  typed-array reuse alone shrinks the frame.
  [Mask and reference controls](../.analysis/anm-interpreter-dispatch/wait-layout-next/wide-view-record-results.txt) ·
  [Frame and corner evidence](KNOWLEDGE_BASE.md#anm-view-corner-storage-and-raw-transition-copies-affect-different-parts-of-the-frame).
- **Packed arithmetic:** 7, 9, 11, 13, 15, 19 and 21 have all 16 resolver
  fields at target arm-relative offsets. Each still lacks the ESI cursor
  reload; 9/13 also exchange x87 inputs. Do not adopt the equal-length
  23/25 trial as-is: it regresses already recovered transition slices.
  [Arithmetic and wait notes](KNOWLEDGE_BASE.md#anm-floating-arithmetic-resolves-packed-operands-before-the-destination).

- **XYZ setters adopted:** packed 49/53 are **117/120 B**, with both
  first resolver offsets and the dirty-bit/Z write order recovered. The
  third resolver still uses an immediate bit test rather than the target's
  shared mask register. In 48, matching the width and call positions does
  not match the individual spill slots or store order.
  [Target and compiler evidence](KNOWLEDGE_BASE.md#anm-xyz-setters-publish-the-dirty-bit-before-the-last-component).
- **Preserve established slices:** 28–39 comparison exits; 84/101/114 separate
  allocations; 3/102 separate archive load and bind; 59/60/107 transitions
  and the live scale pairs; 56/100 resolver slices; all five 98 calls.
  Cases 59/60 are now 297/282 B and 124/136 B; their stack-resident
  targets and reuse of the flag mask are still open. Moving the cursor
  to ESI and keeping the VM in EDI remains separate from those fixes.
  [Current ANM notes](KNOWLEDGE_BASE.md#anm-view-opcodes-read-packed-records-without-the-resolver-prespills).

Compare before rebuilding. Keep any source replay scoped to its primary
unit and affected consumers; `replay-exact-units.py --source` selects only
primary owners, not recursive support/header consumers.

```bash
scripts/repo-python scripts/compare-linked-function.py --unit zun-timer-increment
scripts/repo-python scripts/compare-linked-function.py --unit anm-vm-update-frame
```

The timer command is a verified exact spot check, not a reason to claim
`ZunTimer::Add`: Add still depends on forcing volatile accesses and remains
frontier. `card-start`, `enemy-laser-spawn-packet`,
`bullet-ex-process-commands`, `gui-dialog-execute-script` and `gui-calc`
currently have **stale canonical receipts**. That is not a byte verdict.
The last ANM private scope retained their previous verdicts and normalized
bodies; it did not update their canonical receipts. If one becomes the active
owner, cold-build that selected context and compare. Do not rebuild all
contexts just to refresh dates or receipts during handoff.

## Other high-priority owners

| Owner | Last scoped candidate / target | Next unresolved shape |
| --- | --- | --- |
| `ecl-run-main` | 7,141 / 7,453 B, 180 fields; current receipt, extent reject | Recover the `0x130` aligned frame and opcode 72's false edge; preserve the opcode 54 push and EAX lvalue calls. `CallSub` is now 690/677 B with both mask rotates and a shared checked frame write; the exact async allocator is unchanged. [CallSub and frame evidence](KNOWLEDGE_BASE.md#callsub-rotates-the-operand-mask-and-shares-the-checked-frame-write) |
| `enemy-frame-update` | 4,455 / 4,609 B, 135 fields, 9 positioned; scoped link | Aligned `0x54` frame and matched motion, mesh and timer blocks survive. The 50 B direction selector and 39 B damage divisor block now agree. The two XYZ velocity writes still need their staged scratch and pre-call motion bases. [Motion evidence](KNOWLEDGE_BASE.md#enemy-frame-interpolation-reads-its-shared-stack-output) |
| `gui-dialog-execute-script` / `gui-calc` | 6,180 / 6,204 B (320 / 322 fields); 5,052 / 5,438 B (89 fields) | Case-local manager loads and record latch; seven ring result slots in Calc. The equal-size diagnostic factory link is not acceptance. [Dialogue](../.analysis/gui-script-executor/record-lifetime/factory-context-proof.txt) · [Calc](../.analysis/gui-calc-owner/indicator-byte/cold-check.txt) |
| `bullet-ex-process-commands` | 3,804 / 3,680 B, 84 / 85 fields | Two distinct turn-mode `NormalizeAngle` sites and shared cursor exit; preserve the scalar reset. [Bullet proof](../.analysis/bullet-ex-dispatch/scalar-reset-next/cold-proof.txt) |
| `card-start` / `card-finish` | 1,492 / 1,496 B (63 fields); 374 / 398 B | Prologue/epilogue, second table, position-VM manager load. Preserve the six factory result reads, three sprite bindings and proved stage spans. [Card proof](../.analysis/enemy-extension-opcodes/card-provider-next/position-next/binder-cold.log) |

For older laser, factory, view, interpolation and dispatcher findings,
search [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) by owner or opcode.
[Historical checkpoints](RE_CHECKPOINT_NOTES.md) and private `NEXT.md` files
are not current acceptance records.

## Storage and recovery

This handoff archived **3,518** regenerable artifacts: historical Dispatch
`cases.asm`, `owner.json`, and relink dumps, plus PE/PDB/primary-object files
from nine superseded private ANM replay cohorts. Every archived entry was
checked by size and SHA-256 against its original before removal. The archive
saves about **503 MiB** in logical file size. Source snapshots, logs, MAPs,
proofs, current private baselines and the open XYZ trial were kept. Nothing
under `build/match*`, `resources/`, `.tools/`, or `ghidra-project/` was removed.

From the repo root, verify and extract only what you need:

```bash
a=.analysis/archive/retired-anm-and-dispatch-agent-handoff-2026-12-06.tar.zst
sha256sum -c .analysis/handoff-2026-12-06-agent-transfer/archive.sha256
tar --zstd -tf "$a" | grep -F '/TRIAL/'
tar --zstd -xkf "$a" -- .analysis/enemy-extension-opcodes/TRIAL/cases.asm
```

The [private inventory](../.analysis/handoff-2026-12-06-agent-transfer/cleanup-plan.json)
and [result](../.analysis/handoff-2026-12-06-agent-transfer/cleanup-result.json)
list the exact paths and bytes. Earlier archives and inventories remain in
`.analysis/archive/` and `.analysis/handoff-2026-12-0*/`. Never run
`git clean -fdx`.

Git carries the maintained code and notes, not private target evidence,
builds, local changes or untracked drafts. If changing machines, transfer
only the selected private evidence and drafts through an approved private
route and provision the original executable and pinned tools separately.
The private replay-save draft is under
[`.analysis/owner-44e9a0/replay-select/handoff/`](../.analysis/owner-44e9a0/replay-select/handoff/),
not in the maintained `src/TitleFrame.cpp`.
