# TH128 reconstruction handoff

Updated **2026-12-02** after canonical archive-memory opener acceptance.
`Pbg::Archive::OpenMemory`, **0x0044F6A0 / 130B**, is now exact over its
complete owned extent and all six address fields. All **54 existing affected
exact claims** also pass: **55 units / 17 artifact families** cold-replayed.
The source distinction is the real zeroing `MemFile` base constructor.

Evidence: `.analysis/archive-memory-natural/canonical-replay.log`,
`canonical-results.json` and `canonical-result.json`. The FileSystem logger
fix is already remotely verified at `73d154e` (28 prior claims retained).
The next useful work is canonical adoption of the private path-reader trio,
not another replay of the completed 55-unit scope.

## Authoritative state

[PROGRESS.md](PROGRESS.md) records **1554 exact / 125295B**, including
**1519 authored / 123900B**, **1708 mappings / 153 authored frontiers**.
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

## Next: canonical path-reader trio

The private seven-TU family `.analysis/archive-path-natural/` uses ordinary
C++ free functions, the real `Zc12FindDatEntry`, Archive, File, cipher and LZSS
providers. Its three complete owners now have zero-difference linked replay:

- `Pbg::ResourceFile::OpenFromPath`, **0x00450F00 / 47B**, two REL32 fields.
- `Pbg::ReadFromPath`, **0x00450380 / 208B**, eleven fields including its
  owner-qualified compiler EH-handler address.
- `Pbg::GetPathSize`, **0x00450450 / 251B**, ten fields including its
  owner-qualified compiler EH-handler address.

These are still private, without canonical credit. Correct sources and inputs:
`ArchivePaths.cpp`, `ArchivePaths.hpp`, `probe.cpp`, `unit.json` and the three
`path-*-unit.json` files. Full results: `positive-separator-results.json`.
`compare.py` reproduces complete comparisons against the retained family.
The positive basename condition `separator != NULL ? separator + 1 : path`
settles the last nine size-owner differences while retaining both other
owners. `baseline-*` records the 251B / nine-difference form; the explicit
local-name model was rejected at **273B**.

Adopt these as new source/header/probe and three canonical units in one new
family. Their implementation adds no change to the just-accepted shared
headers, so replay only that new family unless adoption changes an actual
shared executable input. Keep the real provider bodies and per-TU profiles;
free-function ECX paths arise naturally under /GL, with no ABI annotation.
Registry capacity and the original class/overload relationship remain
provisional. The old Zc12DatEntry view returned at 0x00450270 has the archive
layout (entries/count/name/file), not the directory-entry name-at-zero layout.

The canonical memory-opener unit is `pbg-archive-open-memory`, output
`build/match-linked/ArchiveMemory`; its new resource stream declarations are
in `PbgResourceFile.hpp`. The base table has eight slots; resource table
0x004A4964 has nine. Slot 8 is the 47B / RET 8 path opener, not ReadWhole.
The resource Open body at **0x004511D0 / 173B** remains nonexact and unmapped;
its target really calls FreeResource. Do not promote its separate 47-difference
cleanup trials. The [knowledge entry](KNOWLEDGE_BASE.md#archive-resource-opener-base-initialization-recovers-the-130b-owner-2026-12-02)
links complete target reviews and the constructor controls.

## Next: OpenPath

Private trials now join genuine archive bodies and give FileSystem its distinct
`DebugLog46C320` name. ReadEntry naturally receives all three arguments on the
stack without an ABI declaration change. A directory-size helper, shared size
slot and common exits reduce OpenPath to **442/445B**, with **34 resolved address
fields / 243 normalized byte differences**. The remaining path hoist and
ESI/EDI roles are concrete gaps; no new exact credit. See the
[new knowledge entry](KNOWLEDGE_BASE.md#openpath-shared-exits-reduce-the-complete-candidate-to-442b-2026-12-02)
and `.analysis/open-path-natural/trial-summary.json`. The final source is
`external-failure.cpp`; `distinct-unit.json` selects its working copy and
`relink.py` rebuilds only the private primary against frozen support objects.
No build is pending. Preserve `shared-success.cpp` (451B) as the alternate
control-flow model. Label-only variations and separate local buffers have
already been tried.

Target **0x00469C40..0x00469DFC, 445B**. The real implementation in the accepted
loader context is **496B**, and its score constructor is **185/172B**;
neither is a new exact claim. Review the complete attested span and source:

```bash
cat .analysis/replay-loader-natural/open-path-full-span.txt
cat .analysis/open-path-natural/literals.txt
sed -n '1,110p' src/FileSystem.cpp
sed -n '1,190p' src/PbgArchive.cpp
```

The preceding handoff identified these two distinctions, now addressed in the
private model above; the logger identity is now adopted in maintained source:

- **ReadEntry visibility:** target OpenPath pushes destination, name and the
  archive pointer, then calls **0x0044F7D0** (RET 12). The accepted loader context
  still lacks the real archive body and uses ECX there. The new private
  joined model emits the target's all-stack form naturally under the
  existing archive /GL profile.
- **Distinct release loggers:** FileSystem source and seven call bindings now
  use `DebugLog46C320` for **0x0046C320**, reusing `CoreMath.hpp/.cpp`.
  Archive source retains `DebugPrint` / `DebugLog.hpp/.cpp` for **0x0044FD30**.
  `ChainDebugLog` at **0x00468130** remains a third function. The FileSystem
  fix retains all 28 affected exact claims. JoystickMerge's
  separate old `DebugPrint` binding to 0x0046C320 remains outside this change.

The original `unit.json` in `.analysis/open-path-natural/` remains an
unbuilt draft with empty linkages. The newer `distinct-unit.json` and source
trials above were built, but also remain diagnostic, without canonical
acceptance linkages. The probe includes operations 9/10 for genuine Archive
ReadEntry/Open. No build is pending.
See [the new knowledge entry](KNOWLEDGE_BASE.md#openpath-caller-visibility-and-distinct-release-loggers-2026-12-02)
for evidence and limits. Both target allocation-null branches are real;
retain them. The entry-size helper has now been tested in the private trials above.

Do not repeat the eleven-TU extra-caller model, move the loader through the
alternate interface, or reintroduce unused function pointers/clobbers to
force its frame. These are recorded failures. The initialized-image pointer
census in `.analysis/replay-openpath-visibility/` does not prove original TU
ownership or absence of computed/optimized-away address uses.

## Other frontiers and retained exact work

| Scope | Current observation and evidence |
| --- | --- |
| ASCII layer / immediate format, 0x00401970 / 0x00402610 | New complete 340B / 357B source mappings. Canonical candidates 339B / 358B, 252 / 82 differences; all 28 affected exact owners retained across three contexts after real camera/renderer binding. `.analysis/ascii-provider-join/`. DrawEntry owns 2204B code plus 92B jump tables, all within its 2296B extent. |
| ASCII glyph draw, 0x00401AD0 | New maintained 2296B owner, including both jump tables; cold candidate 2352B / 83 fields, 58 external identities resolved, 2161 full normalized differences. Two support controls / 538B have zero differences. `.analysis/ascii-entry-real/`; eight-TU family with real providers. |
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
