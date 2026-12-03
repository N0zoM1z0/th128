# TH128 reconstruction handoff

Prepared **2026-12-03** for transfer to another agent. The reconstruction is
incomplete. No reconstruction/build job is running after this cleanup.

## Start here

Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md),
[Oracles](ORACLES.md) and [shared tools](SHARED_TOOLS.md). Inspect the worktree
before applying the saved experiment:

```bash
git status --short --branch
git diff --stat
```

The last source checkpoint is **`16dcc6c`**, pushed and remote-verified.
It replaces the bullet factory/startup comparison contexts with actual member
ownership. Later cleanup/documentation commits do not add exact credit.
[PROGRESS.md](PROGRESS.md) is generated from the canonical ledgers: the current
snapshot is **1605 exact functions / 130044B**. Source presence, private
candidate passes and successful commands do not add canonical exact credit.

A new agent must run these once before target-dependent work; the previous
agent's completed preflight is not a new session's preflight:

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Only target: ignored `resources/th128.exe`, **752640B**, SHA-256
`ba515750ece845b56640fe440592fc39ebb7bdd1ed87c541b67a19b148e767d4`.
Use VC10 RTM **cl 16.00.30319.01 / link 10.00.30319.01**, retain `/GL`
ownership and use attested `scripts/ghidra.py` for analysis. Keep compiler and
Ghidra serial, one CPU at nice 10; Ghidra uses a 768 MiB heap. Preserve this
game's Wine prefix, analyzer project and Java cache.

## Verified source checkpoint

`DebugPoolConstruction.cpp/.hpp` supplies the complete **197B factory** at
0x00408450 and **247B startup** at 0x004081C0. Recipe IDs
`eba-create-bullet-mgr` and `ow22-bullet-manager-init` are retained with new
source/symbols. Both use the real pool/entry model and direct ChainElem
registration; their migrated contexts do not use the old fabricated probe.

The affected **13 owners / 1758B / 138 fields**, five cold families, all
pass. This preserves existing exact credit rather than counting 444B twice.
Evidence: `.analysis/bullet-pool-construction/canonical-results.json`,
`canonical-replay.log` and `final-context-replay.log`. The latter rebuilt only
the two owners affected by the final probe lifetime correction.

Menu construction/destruction, bullet-entry lifetime, both pool destructors
and both global release entries are also exact in their respective recipes.
Older definitions remain for unchanged consumers; they are not the migrated
owners' canonical primary sources. Original TU partition and native product
closure remain unresolved.

The **19B helper at 0x00408520 is unaccepted**. Actual construction context
still emits a 31B generated deleting helper. Explicit null-check then delete
also leaves it at 31B. Those controls are recorded in the knowledge base;
do not repeat them unchanged or author a pointer-return imitation.

## Unfinished bullet-pool experiment

The interrupted experiment is preserved locally, outside the published source
state. `src/BulletFrame.hpp` was restored to the committed version; the three
new source/probe files are in a verified recovery patch and source snapshots.
No pool-update/callback recipe or mapping was added to the canonical ledgers.

| Owner | Target | Latest private result |
| --- | --- | --- |
| Pool update, 0x00408D50 | 281B, six fields | 281B, all fields pass, 14 ordinary differences |
| Calc callback, 0x004091A0 | 40B, two fields | Complete private zero-difference pass; not banked |

Read `.analysis/bullet-pool-frame/observations.json`, `build.log` and the two
`*-disassembly.txt` files first. The remaining update differences are at
+0x37..+0x42 (pointer/counter setup order) and +0xE1/+0xE3 (scaled timer FPU
operand order). The first candidate was 287B/35B. Advancing the pointer before
decrementing the loop count and exposing the real callback pointer gave
281B/40B; reversing the addition spelling did not fix the FPU operand order.

The source models 2000 active slots plus the sentinel, six head/tail lists,
+A30 next pointer, +A40 layer, +0x5C active count and the +0x1184 age timer.
It uses the real BulletFrame Update provider, which remains a separate
1804B frontier. The pool's running timer has independently read widened
0.99f / float 1.01 / double 1.0 payloads; no shared timer source was changed.

To resume the saved source after inspection:

```bash
git apply --check .analysis/handoff-2026-12-03/bullet-pool-frame-wip.patch
git apply .analysis/handoff-2026-12-03/bullet-pool-frame-wip.patch
```

The four original files are also under
`.analysis/handoff-2026-12-03/source-snapshot/`; `WIP-RECOVERY.txt` records the
base commit, patch hash and commands. After a meaningful source edit, build
only this private context:

```bash
nice -n 10 scripts/repo-python .analysis/bullet-pool-frame/build.py
```

Before accepting a shared BulletFrame header change, finish
`.analysis/bullet-pool-frame/affected-scope.json`: **six existing owners / four
families**, including three accepted owners (158B angular acceleration, 81B
bottom reflection and 347B reflection step). The pending affected replay was
not run before handoff. Restoring the committed header leaves the published
source state unchanged.

Target evidence is in `.analysis/bullet-pool-frame/`: `update-span.txt`,
`callback-spans.txt`, `owner-review.txt`, `timer-constants.txt` and
`draw-constants.txt`. Preserve the full 281B physical extent, including nine
internal alignment bytes; Ghidra's sparse body contains only 272B. The
callback database entry at 0x004091BE is only the tail of the full 40B owner.
Adjacent renderers are 416B at 0x00408E70 and 387B at 0x00409010; the draw
adapter is 29B at 0x004091D0. Their source has not been added. Drawing uses
x + 128 + 192, y + 16 and float pi/2, not an assumed adjacent-game viewport.

## Other maintained frontiers

- Debug-menu Update: **1201/1228B**, three merged zero leaves. Draw:
  **688/780B**, merged text/transform paths. Prior source-order controls failed;
  see `.analysis/menu-debug/` and `.analysis/menu-draw/` before new experiments.
- FreezeMask Add/Clear: **308/312B**, all 16 fields pass, but **60/67 ordinary
  differences** remain. Sources and failed controls are in
  `.analysis/freeze-mask-matrix/` and the knowledge base.
- FreezePulse allocating/direct Start and Update remain frontiers. Their
  complete scopes and failures are recorded in `.analysis/freeze-pulse-start/`
  and `.analysis/freeze-pulse/`.
- Shared `ZunTimer.cpp` still has the documented lower-threshold debt and
  legacy noinline/volatile controls. Private natural timer trials are not
  canonical replacements. Repair shared inputs only with their complete known
  consumer scope; do not copy those controls into new source.

The [knowledge base](KNOWLEDGE_BASE.md) retains older findings and failed
approaches as dated snapshots. Canonical recipes/ledgers define current
per-owner status. Exact functions do not establish a runnable native game or
portability. `--source` selects primary owners only; include affected support
and header consumers explicitly.

## Storage and recovery

Cleanup retained the recent menu/pool contexts and four BulletFrame-related
canonical caches. Other generated contexts, the private pool prototype binary
and all `build/wip` outputs were moved into:

`.analysis/archive/retired-builds-handoff-2026-12-03.tar.xz`

The original tar was compared in full against the files before deletion;
the XZ conversion is checked against that verified tar's complete payload.
Generated build storage fell from about 294 MiB to 40 MiB; the archive is
15.4 MiB, for about **239 MiB net reclaimed**.
The archive and private source/evidence are ignored and **not pushed**.
This recovery procedure assumes the same workspace; a fresh clone needs the
private target, tools and any desired local patch/archive transferred separately.

```bash
tar -tJf .analysis/archive/retired-builds-handoff-2026-12-03.tar.xz
tar -xJf .analysis/archive/retired-builds-handoff-2026-12-03.tar.xz \
  --keep-old-files build/match-linked/BulletPoolFrame
```

Storage accounting, archive hash and member/path lists are under
`.analysis/handoff-2026-12-03/`. Older archives remain in `.analysis/archive/`;
inspect their member lists and extract only a needed family. A historical
receipt grants no credit unless its executable inputs and comparison settings
still match. Missing caches require a selective rebuild, not a whole-game replay.

The target, `.tools/`, game-specific prefixes, Ghidra project and
`.analysis/factory-runtime/` Java state are preserved. The original dirty
`probes/ecl-vm-run-context.cpp` and **186 untracked source/probe drafts** also
remain unchanged; their hashes are in `.analysis/core-motion/preserved-work.json`.
Never `git clean -fdx` or prune useful Git history. Documentation/storage
cleanup needs diff review only; do not run compiler/analyzer/full CI for it.
