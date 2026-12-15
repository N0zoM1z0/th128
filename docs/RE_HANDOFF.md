# TH128 reconstruction handoff

Reconstruct only the original Japanese TH12.8 v1.00a with pinned **VC10 RTM**.
Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md),
[Oracles](ORACLES.md), and [linked acceptance](LINKED_ORACLE.md).
[Generated progress](PROGRESS.md) and [`matches.csv`](../config/matches.csv)
are authoritative. The inventory is provisional; the native Windows product
has not been linked or runtime-validated. A matching window, a private
relink, or a support-owned copy earns no exact credit.

## Resume safely

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Use ignored `resources/th128.exe` only (SHA-256
`ba515750ece845b56640fe440592fc39ebb7bdd1ed87c541b67a19b148e767d4`).
Keep the [TH128-local Wine prefix and Ghidra project](SHARED_TOOLS.md)
isolated and run heavy jobs serially. Stage explicit paths. Preserve the
pre-existing edit to `probes/ecl-vm-run-context.cpp` and untracked `src/`
and `probes/` drafts. The maintained ECL caller is
`probes/ecl-run-caller-context.cpp`. Do not apply the historical transfer
patches over this worktree.

The latest accepted owner is Bullet EX. The earlier Enemy Frame factory
checkpoint is `0dd2c87`; its later private Frame/interpolation experiments
(`.analysis/enemy-frame-g285/`) were **not** applied to source. Check the
remote separately if publication status matters.

## Latest exact: Bullet EX

The pool-rooted `bullet-ex-process-commands` at `0x00409A90` passes the
complete **3,680 B**, including the **144 B** dispatch tail and **85**
address fields. Keep the player-X snapshot in the aim provider, the
disjoint Y/Z spans in the save arm, and the shared current-position view
that preserves the move arm's relative X add. Shoot-one and immediate
cancellation remain frontiers.
[Cold exact result](../.analysis/bullet-ex-roi/save-accepted.json) ·
[Source and compiler evidence](KNOWLEDGE_BASE.md#disjoint-lanes-and-the-shared-position-view-make-bullet-ex-exact).

## Next ROI focus: Enemy Frame Update

```bash
scripts/repo-python scripts/compare-linked-function.py --unit enemy-frame-create-animation
scripts/repo-python scripts/compare-linked-function.py --unit enemy-frame-update
```

Both use `build/match-linked/EnemyFrame` and had valid receipts at handoff.
The factory at `0x0041F520` passes **162 B / eleven fields**. Update at
`0x00416160` still rejects its extent (**4,596/4,609 B**, **68/135** positioned).
Its **36 B** stage translation and **162 B** direction rebind match in place;
the two interpolation windows differ only in their sample output displacement.
Keep the `0x54` frame, both heading rounds, factory ABI, stage translation,
parent X and 248 B rebased timer suffix.

The private [`mesh-measured-yzx.word`](../.analysis/enemy-frame-roi/mesh-measured-yzx.word.cpp)
retains the first duration compare at `+0x6F`. The first **2,155 B / 68 fields**
agree except for the displacement over heading, and the rebased attachment
span (**327 B / nine fields**) differs only at the flash exit. This candidate
keeps both target vector homes (`+0x38` for sample/rectangle/mesh center and
`+0x50` for rotation/attachments), row-latch EAX, and the timer suffix.
Overall: **4,609 B / 107 of 135 positioned fields**. Keep the maintained baseline.

**Next:** use the private
[`attachment-raw-id-word.green-borrow`](../.analysis/enemy-frame-roi/attachment-raw-id-word.green-borrow.cpp)
control (**4,609 B / 126 of 135 positioned / 319 ordinary in-place byte
differences**, `0x54` frame). Borrowing the manager pointer keeps ESI live
across the two heading resolves, matching **59 B / three fields** after
rebasing. Taking the parent index by value makes the mask branch widen
(initial estimate **+128**, final **+122**). Copying the raw-loop ID word
restores its EAX load/push: **816 B / 16 fields** match in place from
`+0xA10` through the flash and rectangle. The **433 B / 16-field** suffix from
`+0x1050` matches in place as well.
[Joined windows](../.analysis/enemy-frame-roi/raw-id-green-join-proof.log) ·
[Branch relaxation](../.analysis/enemy-frame-roi/heading-parent-flash-width.log).

Keep the separate
[`heading-live-slot-result-checked.repeated`](../.analysis/enemy-frame-roi/heading-live-slot-result-checked.repeated.cpp)
control (**4,625 B / 70 positioned**). Returning the checked slot restores
the first ESI LEA and `[ESI]` null clear (**32 B / two fields**, only the
exit displacement differs). Its parent-rooted **303 B / seven-field** loop
matches when rebased from `+0x8BA` to `+0x8CA`. The later slot test/branch
and two repeated LEAs add 16 B; the raw cursor and manager then use swapped
registers. The [shared checked-VM control](../.analysis/enemy-frame-roi/heading-manager-lookup-reuse-shared-room.repeated.cpp)
restores **both** loop roles: the rebased **322 B / nine-field** parented
span has only the flash-exit displacement wrong, and both raw/flash spans
agree apart from branches crossing the mask. The six-byte difference in
its branch estimate is the raw-loop alignment cached by `EncSetOffsets`
before padding is emitted, not a no-hit HP difference. The short control
starts that loop provisionally at `+0x9C4`; recovering ten bytes in the
heading prefix would reach the 4,609 B aggregate's `+0x9BA` if the remaining
tuples hold. Use the VM control for the loops and the slot control for the
early LEA and null clear.
[Joined loops and relaxation](KNOWLEDGE_BASE.md#a-shared-checked-lookup-joins-both-attachment-loops-but-leaves-the-short-mask-branch).

For color, compare the [unbiased post-increment control](../.analysis/enemy-frame-roi/mesh-local-phase-join-post.guard-colors.cpp)
against the [in-place red-gap aggregate](../.analysis/enemy-frame-roi/mesh-color-output-borrows-r.signed.ref-gap-r.cpp)
(**317** ordinary differences). Post-increment with direct byte expressions
recovers all **64 instructions / two fields** in the rebased **236 B** color
span; only ESP displacements differ. The local color cycle is EDX/EAX/ECX
as intended. The separate `guard-mesh.guard-rectangle.guard-entry` join
keeps `0x54` and leaves only **30** stack bytes in that span, but still
spills the pending cursor. The scalar measurement control retains `0x54`
and the intended registers but loses the exact green schedule. A C2
watchpoint places the one-cursor red-byte bias in `LoptStrengthReduce`,
not physical allocation. [Cursor and frame evidence](KNOWLEDGE_BASE.md#the-guard-mesh-join-separates-cursor-bias-frame-size-and-color-order).
Preserve the [six-byte row reload](../.analysis/enemy-frame-roi/row-header-reload-proof.log).
The [rounded X-word control](../.analysis/enemy-frame-roi/mesh-joined-rounded-word-yxz.x.cpp)
gets EDX for X without moving either anchor, but swaps Y and Z relative to
target.
No private link grants exact credit.
[Cold Frame/factory proof](KNOWLEDGE_BASE.md#enemy-frame-shares-its-mesh-scratch-and-matches-the-directional-factory) ·
[Latest allocation and provider controls](KNOWLEDGE_BASE.md#enemy-frame-scratch-sharing-keeps-the-wrong-stack-home).

The real shared `InterpolateVector` at `0x004065D0` is **741/783 B** in the
Frame link. Nine direct target calls span four owners. A private **782 B**
form positions only **one of four** fields; do not adopt it or change the
shared ABI based on size. The canonical selector is
`anm-vm-transition-vector3-linked`, not the older normal-COFF experiment.

## Other major frontiers

| Unit | Last verified candidate / target | Where to continue |
| --- | --- | --- |
| `enemy-extension-dispatch` | **18,784/18,784 B**, **763/838** fields, **139/155** destinations | Preserve motion, volley, line `0x25A`, curve `0x263` and card `0x1A6`. Private `0x103` matches **210 B / nine fields**, but `0x110` remains **129/130 B**. The real factory changes the binder's frame/ABI and adds two resolver calls. Separately, `0x1AB/0x193` has a +2/−2 width imbalance; gauge and ratio enter the outgoing stack too late. [Animation pair](KNOWLEDGE_BASE.md#a-decoded-replacement-record-closes-the-isolated-0x103-animation-arm) · [Binder trace](KNOWLEDGE_BASE.md#the-general-factory-changes-the-bind-script-calling-convention-in-dispatch) · [Line/card proof](../.analysis/enemy-dispatch-g279/cold-proof.log). |
| `anm-vm-update-frame` | **13,604/13,604 B**, **354/460** fields, **87/116 + 4/4** destinations | The **159 B** rewind/hold chain and **2,350 B** completion-through-opcode-48 region are swapped. Target opcode 75 enters at `+0xE66`, candidate at `+0x538`. Moving hold/scan labels is neutral or regressive. Modes 13/14 now have a **126 B** exact parent window and matching rebased 50/148 B setup windows; preserve these while fixing the arc gate and EBX/ESI roles. [Rewind pair](../.analysis/anm-update-g266/rewind-rebase-proof.log) · [Arc proof](../.analysis/anm-update-g281/cold-proof-projection.log). |
| `ecl-run-main` | **7,141/7,453 B**, **1/180** positioned | `Push` is exact (74 B). Keep both `56` paths into `42+9`. Final flow optimization folds `61` into `54`; a private split instead folds `54` into `42`. Preserve the separate EAX/ECX push inputs and recover the native `0x130` frame. [Flow proof](KNOWLEDGE_BASE.md#ecl-opcode-61-loses-its-push-tail-in-final-flow-optimization). |
| `gui-dialog-execute-script` | **6,208/6,204 B**, **142/322** positioned | `0x15` has a single early replay call and a matching **206 B** prefix seven bytes late. Fix portrait factory placement without losing those edges. The separate factory matches its first **331/364 B**; the menu wrapper regresses exact replay-end. [Route proof](KNOWLEDGE_BASE.md#separate-result-helpers-let-final-flow-retain-the-early-replay-call). |
| `card-start` | **1,496/1,496 B**, **62/63** positioned, four exact tables | Only the ANM manager load is displaced in the maintained owner, with nine ordinary differences. All six call argument orders in private reproduce the same wrong **15 B** load permutation; directly typing the actor global is neutral. [Load ordering](KNOWLEDGE_BASE.md#the-history-copys-return-value-matches-card-start-through-the-first-vm-call) · [Current support parity](../.analysis/card-start-g282/support-parity.log). |

Secondary owners and helper evidence: [architecture map](ARCHITECTURE.md),
[knowledge base](KNOWLEDGE_BASE.md). In particular, Bullet Frame is
**1,744/1,804 B**, laser line commands **1,743/1,734 B**, and Ending Script
**1,696/1,696 B** with displaced fields. These are frontier measurements,
not a claim that the on-disk receipts are current. The longer prior handoff
is retained in Git at `0dd2c87:docs/RE_HANDOFF.md`.

## Receipts and scoped replay

Compare before rebuilding. At handoff, the Enemy Frame, ANM Update, ECL Run,
and Player Update primary receipts verified. Dispatch, Card Start, and
GUI Dialogue primary receipts are stale after `src/AnmVmScript.cpp` changed.
Bullet EX has since been accepted by a complete cold comparison.
The vector, Bullet Frame, laser, Ending, and Sweep selectors listed in the
[local receipt census](../.analysis/handoff-2026-12-15/receipt-status.log)
likewise include stale inputs. This does not revoke the last verified
measurements or establish a regression. Cold-build only the selected stale
unit when resuming it:

```bash
scripts/repo-python scripts/build-match-unit.py --unit enemy-extension-dispatch
scripts/repo-python scripts/compare-linked-function.py --unit enemy-extension-dispatch
```

For source work, cover the complete affected owner, its fields and owned
tables, and the exact consumers of changed inputs. Rebuilding Dispatch
does not refresh exact siblings in `EnemyExtension`. With
`replay-exact-units.py`, `--source` selects primary owners only; name
support/header consumers with `--unit`. Omitting both selectors requests
the whole suite. Doc-only edits need diff review, not cold replay.

## Storage and recovery

**Never use `git clean -fdx`.** This handoff moved **5,535** generated binary
artifacts from `build/wip/` cohorts `g220`–`g249` into a checked zstd archive,
reclaiming roughly **1,003 MiB** net. Private source, MAPs, logs, receipt
families, named baselines, canonical `build/match*`, and `g250+` work were
retained. The target, compiler, Wine prefix, Ghidra project and drafts were
not touched. An older archive covers selected `g140`–`g219` output.

Verify the checksum and restore only the required member or complete
artifact family. Never overwrite a newer artifact with an old one:

```bash
bundle=.analysis/handoff-2026-12-15
archive=.analysis/archive/retired-wip-g220-g249-2026-12-15.tar.zst
sha256sum -c "$bundle/wip.sha256"
rg 'enemy-dispatch-g239/' "$bundle/wip-members.txt"
# tar -I zstd -xf "$archive" --keep-old-files -- build/wip/PATH/TO/ARTIFACT
```

For `g140`–`g219`, use `.analysis/handoff-2026-12-14/{wip.sha256,wip-members.txt}`
and `.analysis/archive/retired-wip-g140-g219-2026-12-14.tar.zst`. Additional
`g141`–`g154` archives are indexed in
`.analysis/handoff-2026-12-13-transfer/archive.sha256`. Some older private
outputs are absent. A MAP alone is not replayable evidence; missing files
are not failed comparisons. Git does not transfer private outputs,
target, compiler, analyzer state, or uncommitted drafts.
