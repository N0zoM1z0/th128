# TH128 reconstruction handoff

Start here for the TH128 handoff. The project is not 100% exact and does not
yet produce a verified native game. Use [PROGRESS.md](PROGRESS.md) for totals
and [matches.csv](../config/matches.csv) for exact claims. Source presence,
private comparisons and exact callers do not certify the executable.

## Recover the session

1. Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md), [Oracles](ORACLES.md),
   and [shared tools](SHARED_TOOLS.md). Check `git status --short --branch`,
   `git log -8 --oneline`, and `git rev-list --left-right --count origin/main...HEAD`.
   `origin/main` is a local remote-tracking ref, not proof of current remote state.
2. Preserve the existing modification to `probes/ecl-vm-run-context.cpp`
   and the untracked source/probe drafts. The replay-save draft and its
   caller patch are under `.analysis/owner-44e9a0/replay-select/handoff/`, not
   installed in `src/TitleFrame.cpp`.
3. Before target-dependent work, run once:

   ```bash
   scripts/repo-python scripts/verify-target.py
   scripts/repo-python scripts/validate-tracking.py --require-target
   scripts/repo-python scripts/verify-toolchain.py --check
   ```

Use only the original Japanese TH12.8 v1.00a `resources/th128.exe`, 752,640 bytes,
SHA-256 `ba515750ece845b56640fe440592fc39ebb7bdd1ed87c541b67a19b148e767d4`.
Use VC10 RTM (`cl 16.00.30319.01`, `link 10.00.30319.01`), preserve `/GL`,
and query through `scripts/ghidra.py`. Run heavy jobs serially with
`taskset -c 0 nice -n 10`; Ghidra's configured heap is 768 MiB.

## Where to resume

All sizes are candidate/target unless noted. Recent exact gains include
the Effect 10 draw callback (27 bytes, all 409 affected exact consumers
passed) and the immediate ANM triangle strip and fan (297 and 242 bytes).
Effect 10 Start and Update remain **754/764 B** and **586/561 B**.
Private source copies are tied to their experiment's baseline; reapply a
focused change to current source rather than overwriting a maintained TU
with an old copy.

| Owner | Current evidence and next useful step |
| --- | --- |
| Enemy extension ECL `0x00417FF0` | **18,672/18,784B**; frame `0x450/0x470`. The 131B `0x1B3` block recovers all five table edges and the real integer writeback shared with `0x1B2` (26 local differences, down from 38). `0x105` shares the HP-store tail and has all four call offsets; physical order and stack slot still differ. `0x204` has all five getter offsets. The live free-list provider matches its 45B body, but the restart in `0x265` still inlines. The 374B dialog retirement owner, 28B packet constructor and 11B hook pass. The adjacent box query `0x004179C0` passes **613B / 14 fields**. The retirement peer `0x00417800` is **440/440B** privately, with 11 ordinary differences. The dispatch recipe now binds 668 reviewed fields, including all spawn decodes and 11 angle-normalization calls. Opcode `0x208` recovers the two float pushes in a private wrapper trial; its 24/34 B wrapper is not exact. Use opcode and getter identity to align cases. `.analysis/enemy-extension-opcodes/dispatch-field-review/` |
| Line and infinite laser initialization `0x0042A890` / `0x0042D550` | Both real slot-3 methods now have source in `src/LaserLaunch.cpp` and reviewed fields (19 and 13). They supply the two remaining laser-side prepared-bind calls. The alignment and repeated timer-scale loads are still unresolved. See `.analysis/bullet-ex-dispatch/prepared-binder/launch-slot-attestation.txt` and `launch-scoped-cold.log`. |
| Curve laser initialization `0x0042F100` | **1,559/1,570B** in the maintained factory link, all 28 fields and seven matching positions. The default-velocity copy uses three raw words; the 38B block starts one byte early and differs locally in three address-encoding bytes. Continue the head-record/timer and sampler-call schedules. `.analysis/enemy-extension-opcodes/laser-factory/curve-owner/raw-seed-scoped-cold.log` |
| Curve frame `0x0042F7F0`, selector `0x004304F0`, EX `0x004308D0` | **1,513/1,411B**, **116/118B**, and **2,036/1,976B**. The frame now tests time before narrowing and advances one current-sample cursor. Keep the adjacent-record EX load; work on the node-setup live ranges and private sampler ABI. The slot-8 box-split draft is **953/1,065B** with the real type-2 construction path, not yet in the vtable. See `live-update/lookahead-canonical/replay.log` and `live-update/split-direct.log` under the curve owner. |
| Curve draw `0x00430570` and ANM dispatcher `0x00461B00` | The curve draw now has a maintained factory context (`laser-curve-draw`): **862/863B**, target `0x14` frame, all 39 fields present but misplaced. The strip, fan and projected/world-matrix batch entries match; the larger ANM dispatcher does not. The world matrix builder is **385/385B** privately in the larger draw root with one copy-setup difference, but **405/385B** in the batch-entry comparison root. See `.analysis/exact-near-owners/{curve-draw,anm-draw,anm-world-render}-NEXT.md`. |
| ANM interpreter `0x00459D90` | Baseline **13,768/13,604B**, **434/458** linked fields after attesting 22 global references omitted by the old recipe. The private symbolic draft emits **13,796B / 456 fields**; no interpreter exact credit. The real allocator (200B) and reuse reset (345B) remain exact. The child-spawn draft is **274/266B**; resolve the registration ABIs. See `.analysis/anm-interpreter-dispatch/effect10/NEXT.md` and `allocate-runtime/`. |
| Generic ECL runner `0x0046E100` | **7,109/7,453B**, all 180 fields but wrong layout and an unaligned `0x134` frame (target aligned `0x130`). Joining the known gameplay and Spt Test caller drafts did not fix alignment. `CallSub` is **698/677B**; protect the exact 145B async allocator. The shared scalar provider `0x0040CCF0` remains nonexact (**326/332B** in a private ANM trial). `.analysis/ecl-run-continuation/NEXT.md` |
| Bullet EX `0x00409A90`, shoot-one `0x004091F0` and frame `0x00408640` | Canonical EX **3,808/3,680B**, 84/85 fields. Shoot-one remains **2,196/2,196B**, 21/73 field positions, but now copies raw XYZ and recovers the 85B point-blank comparison apart from three ABI/spill bytes and the displaced player field. Private frame **1,812/1,804B**, 63/63. Delay edge is exact independently. Move-to has a 409B private zero-diff trial, but the genuine title-registration link emits 383B. `.analysis/bullet-ex-dispatch/NEXT.md`, `.analysis/owner-44e9a0/NEXT.md` |
| Title frame `0x00445770` and Music Room `0x0044E9A0` | **1,180/1,180B**, 97/97 fields but only 23 matching offset/type pairs; Music Room **2,356/2,480B**, 86/87. The 10B title callback is exact. Latest cold results: `.analysis/owner-44e9a0/title-entry/bgm-canonical.log`. |
| Title replay-save mode `0x0044DF00` | Private **1,400/1,480B**, 71/75 fields. Preview factory `0x004410F0` **196/177B**; existing replay destructor view `0x00440E80` **373/373B**, 37/38 fields, nonexact. Continue the genuine replay lifetime and input-read paths. `.analysis/owner-44e9a0/replay-select/NEXT.md` |
| Ending interpreter `0x00413A20` | **1,696/1,696B**, 88 fields, first field-placement difference in wait opcode 6 (+610/+609); the timer tail now agrees. The 714B state constructor still differs in the first ANM ID forwarding. Compare `.analysis/exact-near-owners/{ending-timer-canonical-diff,ending-wait-blocks}.txt` before changing either owner. |
| ANM transparent-pixel repair `0x004645F0` | **1,774/1,774B**, frame `0x50`, nine fields and both switch tables replay. Separating RGB sums/count in three cases and sharing a distinct 4444/8332 row counter leaves **68 ordinary differences**. Remaining work is mainly stack slots, plus 1555 row-address setup; see `.analysis/exact-near-owners/anm-repair-NEXT.md`. |
| ANM explicit finalization `0x00465B60` | **746/746B**, all 18 fields present but only 10 at the reviewed offsets. The owner loads one supplied entry without modifying the deferred cursor and provides the second target call to `LoadEmbeddedTexture`. See `.analysis/exact-near-owners/anm-finalize-peer-NEXT.md` for the remaining frame and x87 differences. |

To inspect a retained exact comparison without compiling, use the relevant
unit. For generic ECL or title work, respectively:

```bash
scripts/repo-python scripts/compare-linked-function.py --unit ecl-run-spawn-async
scripts/repo-python scripts/compare-linked-function.py --unit title-frame-callback
```

If a receipt or required artifact is missing, use
`scripts/repo-python scripts/replay-exact-units.py --unit NAME` for the
selected exact unit and replay other consumers only when affected.
`compare-linked-function.py --unit NAME` emits JSON by default. `replay-exact-units.py --source` selects primary exact owners,
not the support/header consumers listed by their unit recipes. The
[knowledge base](KNOWLEDGE_BASE.md) retains historical diagnostics; their
measurements are not current receipts.

## Storage and recovery

The 2026-12-04 cleanup removed **937** generated object, PE, MAP and PDB
files from superseded `build/wip/` trials, reclaiming **125.12 MiB** allocated.
It kept the useful caller-family, box-retirement, easing, curve, bullet and
title contexts. The local lists are in
`.analysis/handoff-2026-12-04/{storage-removed.tsv,retained-wip.txt}`.
No experiment sources, build recipes, textual evidence or previous archives
under `.analysis/` were deleted. If a private relink points to a pruned
object, rebuild its producer; a retained log is not a substitute for it.

This cleanup did not touch `build/match/`, `build/match-linked/`, the target,
`.tools/`, `ghidra-project/` or `.analysis/factory-runtime/`. For a missing
canonical artifact, rebuild the specific unit or look for it in the local
`.analysis/archive/`; a restored artifact still needs a matching receipt.
Never run `git clean -fdx`.

A successor in the same checkout can use the local `.analysis/.../NEXT.md`
files directly. For a different checkout, Git carries the maintained source
and ledgers but not `.analysis/`, untracked drafts or build outputs. Transfer
only the needed private notes, patches and evidence through an authorized
local handoff. Provision the pinned tools and original target separately.
Do not commit them. Prose and storage cleanup need diff review, not a cold
replay or progress refresh.
