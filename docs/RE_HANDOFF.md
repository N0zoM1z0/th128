# TH128 reconstruction handoff

Updated **2026-12-02** for operator-requested documentation/storage cleanup
and transfer to another agent. No reconstruction source, recipe, ledger or
historical result changed in this cleanup; no compiler/analyzer/replay ran.
The next reconstruction task is **FileSystem::OpenPath**, after resolving the
private model's logger identity conflict described below.

## Authoritative state

[PROGRESS.md](PROGRESS.md) records **1553 exact / 125165B**, including
**1518 authored / 123770B**, **1704 mappings / 150 authored frontiers**.
[functions.csv](../config/functions.csv), [matches.csv](../config/matches.csv)
and [match-units.toml](../config/match-units.toml) are authoritative.
Native Windows i386 product closure and runtime validation remain open.

Recent reconstruction checkpoints, already pushed before this cleanup:

| Checkpoint | Result |
| --- | --- |
| `47ab3dc` | `RibReplayMgr::LoadReplay`, 0x00441E20: **494B exact**, seven DIR32 / eighteen REL32 fields and full 10B path format. |
| `7be6cbc` | `PrPlayerExact::SetFixedPos`, 0x004408E0: **110B exact**; all 56 prior affected exact claims retained across 12 contexts. |
| `086cc8e` | `CbbReplayMgr::AllocStageBlock`, 0x00442630: **137B exact**; all five affected owners exact. |

The loader's canonical unit is `rib-replay-load`, output
`build/match-linked/ReplayLoad`. Its six-TU context uses a plain bool header
validator and a genuine score constructor consuming the real FileSystem
implementation through the existing `RswLoadFile` alternate interface.
The loader itself calls FileSystem directly; the target's three-stack-argument
RET 12 API and 0x108 frame arise naturally. Keep the per-TU /GL profiles.
Strict acceptance: `.analysis/replay-loader-callers/canonical-result.json`.
Full owner/provider results and real same-entry ABI audit:
`.analysis/replay-loader-callers/canonical-observations/`.
Six provider diagnostics remain zero; they do not add new exact credit.
[The knowledge base](KNOWLEDGE_BASE.md#replay-loader-recovered-494b-exact-with-shared-reader-binding-2026-12-02)
retains the implementation and rejected contexts.

## Next: OpenPath

Target **0x00469C40..0x00469DFC, 445B**. The real implementation in the accepted
loader context is **496B**, and its score constructor is **185/172B**;
neither is a new exact claim. Review the complete attested span and source:

```bash
cat .analysis/replay-loader-natural/open-path-full-span.txt
cat .analysis/open-path-natural/literals.txt
sed -n '1,110p' src/FileSystem.cpp
sed -n '1,190p' src/PbgArchive.cpp
```

Two concrete distinctions must be addressed in a private model before
interpreting the remaining size/register differences:

- **ReadEntry visibility:** target OpenPath pushes destination, name and the
  archive pointer, then calls **0x0044F7D0** (RET 12). The current candidate
  emits the default member-call form with ECX; the real archive body is
  absent from that context. Join genuine archive operations under
  the existing archive /GL profile before changing any ABI declaration.
- **Distinct release loggers:** FileSystem recipes bind the C++ name
  `DebugPrint` to **0x0046C320**, while archive recipes bind that same name to
  **0x0044FD30**. These are distinct target functions. The existing
  `DebugLog46C320` declaration/body in `CoreMath.hpp/.cpp` names the former;
  `DebugLog.hpp/.cpp` names the latter. `ChainDebugLog` at **0x00468130** is a
  third function. Resolve the shared-name collision before joining bodies.
  A maintained-source fix affects existing FileSystem consumers and recipe
  bindings; replay their complete affected scope when making that change.

The interrupted setup in `.analysis/open-path-natural/` contains a FileSystem
snapshot, probe operations 9/10 for real Archive ReadEntry/Open, and an
**unbuilt seven-TU `unit.json` with empty linkages**. It is a starting draft,
not a runnable acceptance recipe or a positive experiment. No build is pending.
See [the new knowledge entry](KNOWLEDGE_BASE.md#openpath-caller-visibility-and-distinct-release-loggers-2026-12-02)
for evidence and limits. Both target allocation-null branches are real;
retain them. An entry-size helper is only an untested source hypothesis.

Do not repeat the eleven-TU extra-caller model, move the loader through the
alternate interface, or reintroduce unused function pointers/clobbers to
force its frame. These are recorded failures. The initialized-image pointer
census in `.analysis/replay-openpath-visibility/` does not prove original TU
ownership or absence of computed/optimized-away address uses.

## Other frontiers and retained exact work

| Scope | Current observation and evidence |
| --- | --- |
| `PrepareFrameReplay`, 0x00442090 | **384/384B**, 22 identities, 21 differences. Three grouping models failed; `.analysis/replay-stage-grouping/`. |
| `SaveMotherScores`, 0x00443040 | **841/839B**, all 39 identities, 437 differences. Route loop recovered; fixed-block checksum reductions remain. `.analysis/score-save-route/`; later real-codec/loader trials in the knowledge base. |
| Archive ReadEntry / ReadHeader | **328/328B**, 12 identities, 166 differences / **396/384B**, 14 identities. `.analysis/archive-entry-natural/`, `.analysis/archive-header-natural/`; six header models rejected. |
| `ShutdownGameThread`, 0x00426430 | **1233/1233B**, 125/124 fields, nonexact. Source/recipe remain `239fdb8`. Discarded-experiment cache binaries were removed in this cleanup; rebuild only this unit for a qualified new hypothesis. |
| Vector helper, 0x004065D0 | Best private typed free function: **783B**, four field positions, 26 byte differences. `.analysis/vector-free-mode17/`, `vector-free-mode17-{build.py,observations.json,diff.txt}`. Shared member remains 200 differences. |
| Bullet turn modes / path | Turn modes retain **8 / 8 / 9** differences. Path remains a frontier; typed value-return **386/409B**. Details and failed forms are in the knowledge base. |
| ECL / enemy / ANM / Ending | Source presence and exact helper subsets do not close their interpreters. Use the knowledge base and owner ledgers; preserve the ECL edit and drafts below. |

Recent codec exact results remain unchanged: compressor **762B**, decoder
**443B**, archive decryptor **274B**, score encoder **274B**. Their evidence
and failed source forms remain in the knowledge base and private analysis.
All ten pi claims / 1486B, the four OpusWave18 widened-epsilon claims / 1052B,
and the game-thread multiplier claim are restored. Two timer claims / 185B
remain withdrawn. `SaSinF` was corrected to the 21B exact `SaAtanF` compiler
helper, excluded from authored totals. Historical snapshots retain their old
measurements; later findings supersede them.

## Preserved work and storage cleanup

**Do not stage or discard** the pre-existing
`probes/ecl-vm-run-context.cpp` edit (**40 additions / five deletions**) or
**186 untracked source/probe drafts** as part of this handoff. All 187 files
were content-checked across cleanup. They remain unvalidated experiments.

This handoff cleanup removed **412 generated binary files / 28.81 MiB** from
`build/wip/` and the stale `build/match-linked/GameThreadShutdown` frontier.
No canonical unit writes to `build/wip/`; Shutdown is the only recipe using
its removed output. Sources, MAPs, logs, response files and historical receipts
remain. Receipts alone cannot replay a deleted binary; rebuild a selected
private model when needed. Current accepted canonical build caches remain.
Git compaction on one available CPU at nice 10 saved another **23.48 MiB**
without pruning objects or expiring reflogs. This pass reclaimed approximately
**52.3 MiB**. Local removal record: `.analysis/handoff-cleanup-2026-12-02.txt`.

Earlier cleanup history remains in `.analysis/cleanup-2026-12-02.txt`.
Its already-compressed archives are retained, ignored and **not pushed**:

- `.analysis/archive/build-retired-2026-12-02.tar.xz`: older build families.
- `.analysis/archive/analysis-retired-2026-12-02.tar.xz`: older logs, dumps
  and source snapshots.

Inspect an archive and extract only the needed subset to scratch space:

```bash
tar -tJf .analysis/archive/analysis-retired-2026-12-02.tar.xz
mkdir -p .analysis/restored
tar -xJf .analysis/archive/analysis-retired-2026-12-02.tar.xz -C .analysis/restored .analysis/enemy-world-id-type
```

The original target, compiler, `.tools/wineprefix-msvc1000`, runtime prefix,
Ghidra project, Java/cache state, private experiments and archives remain.
Ignored evidence requires this workspace or selective regeneration on another
machine. Never use `git clean -fdx` or another game's Wine prefix.

## Resume rules

Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md),
[Oracles](ORACLES.md), [linked Oracle](LINKED_ORACLE.md) and
[shared tools](SHARED_TOOLS.md), then inspect `git status --short --branch`.
Before new target-dependent work, run the three once-per-session checks:

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Only target: original Japanese 1.00a, **752640B**, SHA-256
`ba515750ece845b56640fe440592fc39ebb7bdd1ed87c541b67a19b148e767d4`.
Use pinned VC10 RTM **cl 16.00.30319.01 / link 10.00.30319.01** and direct
attested `scripts/ghidra.py`. Run repository Python through
`scripts/repo-python`. Keep heavy work serial on one available CPU at nice 10;
do not compete with other games' builds. Replay only affected complete owners
and known consumers. Notes/storage cleanup need diff review only. Update
progress only when ledgers change; checkpoint as
`gpt-6.1-sol: <English summary>`, push, and verify remote state separately.
