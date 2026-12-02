# TH128 reconstruction handoff

The TextImage copy pair contributes **448B new exact**: two complete 224B
owners and all eight fields in the established `TextImageFontDraw` context.
After the adjacent blend source correction, **all six accepted
TextImageHelpers owners / 732B / 13 fields** passed a fresh affected-only
cold replay in two families. No header or profile changed. Evidence:
`.analysis/text-surface-copy/affected-exact-replay.log` and
`affected-results.json`. The two known drawing-frontier consumers were also
rebuilt and remain full 543B/284B candidates with all nine identities each.

`text-image-alpha-blend` is now a maintained **645B frontier**, not exact:
all three field positions and identities agree but **217 byte differences**
remain. Its row advance now uses actual visited columns, zero for
nonpositive width; explicit 8888 channel values reproduce that inner loop's
instruction shape. The target's 4444 behavior and unsupported-format exit
remain as observed. Focus next on 4444 expression/data lifetimes and frame
slots. Keep the existing profiles; the 669B byte-expression and 647B pitch
reordering controls failed. Useful full diagnostics:

```bash
cat .analysis/text-surface-copy/affected-results.json
cat .analysis/text-surface-copy/channels-diff.txt
```

The D3D clock/lifetime family is now **five exact owners / 534B / 51 fields**
in one five-TU cold context. The genuine **38B** constructor replaces the
manual LsInit4B4D80 claim; a **16B** in-place destruction entry and **39B**
compiler-generated deleting owner add **55B**, with 39B excluded from authored
totals. The prior 423B/18B clock pair remains zero. Evidence:
`.analysis/d3d-thread-lifetime/canonical-results.json` and
`canonical-comparisons.log`. Existing base/time source inputs did not change,
so no unchanged accepted family was replayed.

The 16B target destruction entry receives EAX; a natural free entry calling
the real destructor matches it, while the virtual member model remains two
bytes different. Its original source entry kind is provisional. The real
global instance now has construction/vtable/exit destruction. The old
StartWorker callback-type bridge remains external; prior CRT target evidence
already explains the plain RET path, so do not repeat that preflight or add
an incompatible cast. Useful current code/evidence:

```bash
cat src/D3DThreadInf.cpp
cat .analysis/d3d-thread-lifetime/lifetime-target.txt
```

Updated **2026-12-02** after exact ANM sprite-wrapper adoption:
`PixelAlignedSprite` **0x0045F5D0 / 52B** and `UnrotatedSprite`
**0x0045FA10 / 55B** add **107B**. Ordinary callee-clean corner declarations
and natural vector-value parent translation recover both complete owners.
All **179 prior affected claims** remain exact: **181 units / 45 cold
families**, all 835 fields and all ordinary bytes pass. Evidence:
`.analysis/anm-view-stdcall/canonical-results.json` and `canonical-replay.log`.
The source/header adoption is complete; do not rerun this completed scope.

The next corner model is `.analysis/anm-view-parent-getter/`: an inline
parent-position getter plus chained Y-anchor stores reaches complete
**1209B / 44 differences** and **1020B / 34 differences** in the genuine
AnmCore context. The remaining differences are x87 operand order. Keep this
private while refining it; the maintained builders still have frontier status.
Whole-corner translation factoring introduces uninlined calls under `/Ob1`
and is a rejected shape. Preserve /GL and the established per-TU profiles.

The independent XY rotation pair and quad rollback are already saved:
**0x0045FA50 / 54B**, **0x0045FA90 / 54B**, **0x0045F0F0 / 17B**,
**125B** combined. Their two small families need no replay here. Evidence:
`.analysis/anm-view-rotate-point/canonical-results.json` and
`.analysis/anm-quad-undo/canonical-result.json`.

The recent archive checkpoint recovered exact registry-slot mounting:
`Pbg::OpenArchiveSlot`, **0x00450350 / 37B**, passes the new six-TU canonical
family `pbg-open-archive-slot` with all four fields. Evidence:
`.analysis/archive-slot-natural/canonical-replay.log` and
`canonical-result.json`. No existing source/header input changed, so no
unchanged accepted family was replayed.

Resource Open remains the maintained 173B / 47-difference frontier. Nested
error-label and single-iteration break-loop controls both coalesce cleanup
and produce 155B, missing one 18B target close/return block. Those negative
models and the 37B target discovery are retained in
`.analysis/resource-nested-label/`. Parallel ANM changes remain separate.

The font lifecycle now uses real `std::string` construction/destruction.
**GdiFont::~GdiFont, 0x00451590 / 56B**, replaces the manual LsGdiFont claim
with canonical zero differences and no additional byte credit. The **72B**
recreation owner and all four affected TextImageHelpers exact claims remain
zero: **six complete owners / two cold build families**. Evidence:
`.analysis/gdi-font-construction/canonical-exact-scope.log`.

Four maintained frontiers now cover **901 target bytes**: constructor
**114/112B**, name setter **44/43B**, height/draw wrapper **284/273B**, and
HFONT drawing **543/473B**. All 23 field identities resolve; strict comparison
rejects each full size. See `canonical-frontiers.json` in that directory.
The 277B wrapper with a private provider-profile alternative is not canonical.
Next inspect target `_Grow` visibility: target 0x00452E50 calls it, while the
candidate's string assignment inlines it and uses different private registers.
The HFONT drawing candidate also adds eight-byte ESP alignment absent from
target; all rectangle expressions were verified. Useful next evidence:

```bash
cat .analysis/gdi-font-construction/assign-self-review.txt
cat .analysis/gdi-font-construction/assign-self-candidate.txt
```

Two bounded follow-ups are now rejected: explicit string class instantiation
still leaves the used inline helpers in the font TU (114B/44B unchanged),
and seven RECT member-by-member initializations produce the identical full
543B normalized drawing candidate. See `.analysis/gdi-string-instantiation/`
and `.analysis/gdi-rect-members/`; do not repeat these two source forms.

## Authoritative state

[PROGRESS.md](PROGRESS.md) records the current totals from the canonical ledgers.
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

## Accepted path family; next resource question

`src/PbgArchivePaths.cpp/.hpp` and `probes/archive-path-context.cpp` own the
new 208B / 251B / 47B family. Canonical units are `pbg-read-from-path`,
`pbg-get-path-size` and `pbg-resource-open-from-path`; output
`build/match-linked/ArchivePaths`. Full target and canonical evidence is in
the new [knowledge entry](KNOWLEDGE_BASE.md#mounted-archivedisk-path-family-recovered-506b-exact-2026-12-02).
The basename helper's positive condition settles the prior nine differences;
`baseline-*` and the rejected 273B `explicit-name-*` model are retained.

The 130B memory opener is canonical `pbg-archive-open-memory`, output
`build/match-linked/ArchiveMemory`; its complete result and all 54 retained
consumers are in `.analysis/archive-memory-natural/canonical-results.json`.
Neither completed family needs another cold replay without an input change.

`src/PbgArchiveSlots.cpp/.hpp` implements the neighboring 37B mount operation;
its real registry/Open provider family is saved under `ArchiveSlot`. The
legacy array's original capacity remains unknown. The 31B neighbor at
0x0044F5B0 is an ANM callback/script wrapper and does not settle that question.

The adjacent **ResourceFile::Open**, 0x004511D0 / **173B**, is now a maintained
**173/173B / 47-difference frontier**, unit `pbg-resource-open`, source
`src/PbgResourceFile.cpp`, output `build/match-linked/ResourceFile`. It calls FreeResource, including a null argument on LockResource
failure, and returns byte 1 on every exit. Private cleanup models in
`.analysis/resource-file-natural/` retain 47 normalized differences: the
common error block follows the copy block instead of preceding it. Member
CloseOnFailure, normal-COFF and bool-interface controls did not settle it.
The new base-interface cleanup controls also failed: nested cleanup remains
173B at the wrong field positions; early cleanup remains 172B even with eight
real caller/provider TUs. See `.analysis/resource-interface-close/` and
`.analysis/resource-open-callers/`. Do not repeat these cleanup/visibility
forms or convert existing /GL owners. Nested allocation-error labels and
single-iteration break loops also emit 155B by merging two target exits; do
not repeat them. Next inspect control-flow source shapes
that can place the shared error block before the copy block. Start with:

```bash
cat .analysis/archive-small-current/resource-open-span.txt
cat .analysis/resource-file-natural/cleanup-helper-source.cpp
```

The original slot-8/class relationship remains provisional; the reviewed
interface is RET 8, not ReadWhole.

The 47B opener's two real providers are now implemented; use their ordinary
free-function APIs and genuine /GL context rather than the old forced
fastcall declarations or opaque probe stubs. The existing Zc12DatEntry lookup
view has archive layout, not directory-entry layout; its 32-element source
bound is not new TH128 capacity evidence.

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
