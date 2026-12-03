# TH128 reconstruction handoff

Updated **2026-12-03**. Reconstruction goal remains active: original JP
v1.00a exact codegen first. Current totals are generated in
[PROGRESS.md](PROGRESS.md); canonical ledgers and recipes are authoritative.

## Session recovery and resource limits

Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md),
[Oracles](ORACLES.md), [shared tools](SHARED_TOOLS.md), then inspect:

```bash
git status --short --branch
git diff --stat
```

Before target-dependent work, once per session:

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Only target: ignored `resources/th128.exe`, **752640B**, SHA-256
`ba515750ece845b56640fe440592fc39ebb7bdd1ed87c541b67a19b148e767d4`.
Use VC10 RTM **cl 16.00.30319.01 / link 10.00.30319.01**, `/GL`, repository
Python and attested direct `scripts/ghidra.py`. Keep Wine/compiler and Ghidra
serial, one CPU at nice 10; Ghidra uses 768 MiB and one active processor.
Keep this game's prefix/project/cache isolated. The current continuous
session already completed its preflights.

## Latest actual pool construction checkpoint

`src/DebugPoolConstruction.cpp/.hpp` now supplies the exact **197B factory**
at 0x00408450 and **247B startup** at 0x004081C0 over the real pool and entry
members. IDs `eba-create-bullet-mgr` and `ow22-bullet-manager-init` are retained;
their primary sources/symbols now name this implementation. The old definitions
remain for unchanged consumers; neither migrated recipe uses the old fake probe.

Five cold families pass **13 owners / 1758B / 138 fields**, preserving every
accepted owner. These two owners were already exact, so totals do not increase.
Evidence: `.analysis/bullet-pool-construction/canonical-results.json`,
`canonical-replay.log` and `final-context-replay.log`. The final probe calls
startup before receiver destruction; only its two owners were rebuilt after
that correction. The other 11 cold receipts remain current.

The +0x10 cursor and +0xA2A entry state are typed, with pool size/offsets
unchanged. Direct ChainElem creation/registration gives the complete startup
and naturally selects its EDI receiver. Both owners share the existing factory
TU profile; original partition remains unknown. The 19B helper remains a
31B generated candidate, including after explicit null-check then delete.
Do not repeat that control or the recorded 265B cross-TU inline context.

## Latest global-release checkpoint

`src/DebugPoolRelease.cpp/.hpp` adds exact **29B bullet release** at
0x00408540 and **29B item release** at 0x004285F0, using cached real pool
pointers and explicit destruction/deallocation. One new sixteen-TU cold
family passes **58B / six fields**; existing accepted inputs are unchanged.
Ordinary delete expressions emit 28B and remain rejected. Evidence:
`.analysis/pool-global-release/canonical-results.json` and
`canonical-replay.log`.

The nearby 19B bullet helper is still unaccepted: ordinary delete alone
emits a generic 31B flags-testing helper. Review actual factory context;
do not author a pointer-return helper to imitate generated code.

## Latest bullet-entry lifetime checkpoint

`src/BulletEntryLifecycle.cpp/.hpp` supplies exact **74B construction**
at 0x00408120 and **63B destruction** at 0x00408170. Empty special-member
bodies operate on two real GuiVmStorage members and 17 timer members;
13 timer-bearing rows have the observed 0x48 stride. Other row fields and
original type names remain unknown. The flat older BulletItemMini destructor
remains unbanked with eleven ordinary differences.

`DebugMenuOwnedPools.hpp` now uses the actual entry array. Three cold
families pass **nine owners / 1256B / 110 fields**, preserving all seven
accepted consumers and adding only the new **137B** pair. Evidence:
`.analysis/bullet-item-lifetime/canonical-results.json` and
`canonical-replay.log`. Shared normal-COFF AnmVm source/profile is unchanged.

## Latest construction/deletion checkpoint

`src/DebugMenuConstruction.cpp` now supplies the exact **155B constructor**,
**68B factory**, **18B nullable release** and naturally emitted **18B scalar
deleting destructor** on the real DebugMenuLifecycle member model. The old
DebugMenuAllocation source/header/probe and opaque destructor API are retired.
The `ow5-menu-owner-ctor`, `debug-menu-create`, `debug-menu-release` unit IDs
are retained with their new source/symbol/context. The new
`debug-menu-scalar-delete` owner is compiler-generated, not authored credit.

Two cold families pass **seven owners / 1119B / 106 fields**, preserving all
six accepted owners. This includes all three destruction owners affected by
the shared header declaration. Evidence: `.analysis/menu-construction/`
`canonical-results.json` and `canonical-replay.log`. The VM provider is normal
COFF based on its existing exact lane/ECX entry; menu owners retain `/GL`.
Original TU partition remains unknown. The unused older Ow5 definition is
kept for unchanged OpusWave05 consumers and is no longer constructor authority.

## Latest exact destruction checkpoint

`src/DebugMenuLifecycle.cpp/.hpp` and `DebugMenuOwnedPools.hpp` add complete
exact **437B menu destruction** and **220B bullet-pool destruction**, and
replace the **203B item-pool** comparison with actual entry ownership.
One new fifteen-TU cold family passes **860B / 93 fields**. New exact credit
is **657B**; the already exact item owner is not counted twice. Evidence:
`.analysis/menu-lifecycle/canonical-results.json` and `canonical-replay.log`.
The `item-manager-dtor` unit ID is retained with its new source/symbol/context.

Real ThreadInf/GuiVmStorage members generate the unwind state and final
vtable/Stop naturally. Explicit cached pointers match global destruction;
real BulletItemMini/IlItemEntry arrays generate the vector cleanup. A C
fastcall unlink boundary gives the target's omitted array-owner unwind frames;
original language linkage is a source hypothesis. All failed controls and
that distinction are recorded in the latest knowledge entry. No fake provider
bodies or register hints were added, and existing shared inputs were unchanged.

## Earlier allocation/release context

Checkpoint `8c5a4a9` matched the 68/18B pair through the old Ow5 constructor
and an opaque stack-receiver destruction interface. Those source/probe files
are now retired in favor of ordinary new/delete over the real member model
above. Historical logs remain in `.analysis/menu-allocation/`. The former
0x00411390 helper hypothesis is now reproduced by compiler emission, with no
handwritten pointer return.

## Latest drawing checkpoint

`src/DebugMenuDrawing.cpp/.hpp` adds the full **0x004118A0 / 780B**
renderer and 58-field target recipe including its owned switch table. It
emits **688B / 54 observed fields** and remains size-rejected. The registered
**0x00411BC0 / 10B** adapter passes its complete owner and REL32 binding.
Evidence: `.analysis/menu-draw/canonical-results.json` and
`canonical-replay.log`. Only this new 22-TU family was cold-built, with real
text/ANM providers; existing accepted inputs were unchanged.

The compiler merges marker/coordinate text, color/flags and vector-copy
paths that the target retains separately. Ascending cases give 808B, early
returns do not change it, target-order cases give 688B, separate vector
scopes do not change that. Keep these private snapshots; do not repeat them
or introduce padding/register constraints. Original class hierarchy and
native closure remain separate from these source views and exact entries.

## Latest exact loader checkpoint

`src/DebugMenuLoad.cpp` adds **0x004112D0 / 109B**, complete exact with
all ten address fields. One new 27-TU cold family retains actual EhBatchA,
GuiConstruction, cursor and existing menu providers; no placeholder bodies
were introduced. Evidence: `.analysis/menu-debug/canonical-load-results.json`
and `canonical-load-replay.log`. Previous accepted inputs were unchanged.
The target saved-EDI behavior emerges naturally. Text/enemy factories remain
opaque call boundaries; exact loader bytes do not establish product closure.

## Latest debug-menu checkpoint

`src/DebugMenu.cpp/.hpp` maintains the real **0x004113D0 / 1228B**
debug ECL menu update. It emits **1201B** with 77 observed fields and remains
frontier; the size check rejects it before exhaustive field acceptance.
The registered calc adapter **0x00411BB0 / 5B** and load-thread entry
**0x004112C0 / 8B** pass their complete owners and both REL32 identities.
Evidence: `.analysis/menu-debug/canonical-results.json` and
`canonical-compare.log`, using the unchanged `canonical-replay.log` cold
build. Only this new 24-TU family was cold-built, serially on one CPU;
previous accepted inputs were unchanged.

The 27-byte deficit corresponds to merged cursor zero leaves. Dynamic mode
and returned-value consumers were checked; do not repeat these controls or
add barriers/padding. Actual ThreadInf and AnmVm offsets are guarded in the
new header. The thread entry uses observed plain-RET cdecl and an explicit
cast at Start; native entry-contract closure remains open. The loader body
at **0x004112D0 / 109B** is now exact in its own family above. The
neighboring **0x00411100 / 437B** is destruction, not loading. Full target evidence and private source
controls are under `.analysis/menu-debug/`; useful findings are in the
latest [knowledge entry](KNOWLEDGE_BASE.md#debug-ecl-menu-typed-source-and-two-exact-entries-2026-12-02).

## Latest actor-control checkpoint

`src/ActorControl.cpp/.hpp` adds exact player chain-enable/rebuild entry
**0x00410F80 / 31B**, all bytes and two address fields passing. Its ten-TU
family uses real PlayerOptions/ANM providers with the existing support
profiles and dynamic legacy probe. Rebuild itself remains frontier.
Enemy clear **0x00410EA0 / 222B** is now maintained using actual resource,
VM and Chain types, but its +7 global field differs from target +8. It stays
frontier; source counter/index controls are recorded in the latest knowledge
entry. Evidence: `.analysis/actor-control/canonical-results.json` and
`canonical-replay.log`. Only these two new owners were cold-built.

The 31B entry's real caller is unmaintained **0x004113D0 / 1228B**, not the
maintained game-frame owner at 0x004269D0. Existing frame/shutdown partial
clear declarations were not changed or joined speculatively. Enemy-clear
physical extent includes seven alignment bytes omitted from the 215B sparse
body. Target reviews are under `.analysis/effect-motion/`.

## Earlier exact scope: motion adapter and point distance

`src/EffectMotionHelpers.cpp/.hpp` adds canonical exact **0x00410BF0 /
16B** motion adapter and **0x00410D50 / 32B** point squared distance.
One new three-TU family with real CoreMathHelpers passes **48B / two fields**,
zero differences; no existing executable input changed. Evidence:
`.analysis/effect-motion/canonical-results.json` and `canonical-replay.log`.
Both remain unreferenced with medium boundary confidence; original type and
retention are not settled. The step provider's codegen frontier remains
separate. **0x00410D80 / 32B** is a confirmed FSINCOS polar member, already
covered by the known natural-source limitation; do not repeat flag controls.

## Earlier exact scope: tracked-area pool and lists

Four owners in `src/FreezeTrackedArea.cpp/.hpp` are canonical exact:
Initialize **0x00410480 / 114B**, Clear **0x00410500 / 138B**, Create
**0x00410590 / 206B**, InsertIntoLists **0x00410660 / 126B**. One new
four-TU cold family passes **584B / 15 fields**, including all six Create
alignment bytes. Evidence: `.analysis/tracked-area/canonical-results.json`
and `canonical-replay.log`. Checkpoint `ed9ae4c` was pushed and remote main
was verified at that checkpoint.

The shared 0x50-byte BombTrackedObject now names its node/active/phase timer
and state. The full 0x68-byte area adds two VM IDs, counter and second node.
Pulse +0x38 is a typed area pointer. The five affected existing contexts were
cold-built: reset/emission remain exact (**486B / ten fields**), while
advance/pulse/player update remain frontiers (**447/146/2744B**).
Evidence: `.analysis/tracked-area/affected-{scope,results}.json` and
`affected-replay.log`. Later changes did not touch these accepted inputs.

## Maintained adjacent source frontiers

- `src/FreezePulseStart.cpp/.hpp`: allocating start **0x004101D0 / 273B**
  and direct start **0x004102F0 / 211B** emit those complete lengths with
  **13/nine fields**, but exhaustive field positions differ. Allocation
  copies/clears the ice gauge and scans two slots; direct initialization
  does neither. Both use radius **50.0f**, real area/animation/sound providers.
  Three affected owners in two families were compared, including unchanged
  146B/nine-field Update. Checkpoint `320f06c` was pushed and verified.
  Evidence: `.analysis/freeze-pulse-start/affected-{scope,results}.json` and
  `canonical-replay.log`.
- `src/FreezeMaskGrid.cpp/.hpp`: AddMask **0x004106E0 / 308B** and
  ClearMask **0x00410820 / 312B** now have complete source/recipes. One new
  two-TU family now emits complete **308/312B**, all **16 address fields**
  pass, but **60/67 ordinary differences** remain. Direct row/column matrix
  expressions plus float phase and unsigned row clipping supersede the old
  303/307B source. First ordinary difference +0x7E: target keeps destination
  base in EDI; candidate keeps source index there. Evidence:
  `.analysis/freeze-mask-matrix/canonical-results.json` and
  `canonical-replay.log`. No shared provider/header/profile changed.
- `src/FreezePulse.cpp`: Update **0x004103D0 / 146B**, nine fields,
  still rejected by field positions. Real motion/reset providers are present.
  Generic manager/reset-entry/live-interrupt controls did not improve it.
  `ZunTimer::Increment`'s earlier 0.99 double-literal debt remains separate;
  do not infer native product closure from these diagnostic contexts.

Useful failed controls and target reviews are in the latest sections of
[KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md). Start helper outlining gave an 8B
wrapper; explicit bodies retain full entries. Local-manager caching leaves
the allocator hash unchanged and grows direct Start to 212B. Mask unsigned
row storage, 2D/flat indexing, countdown and shared-row controls all failed;
do not repeat them unchanged or invent padding/register constraints.

## Next useful work

The current mask and start gaps need evidence for original vector/clipping
views or caller context. Actual manager **0x0040EAA0** is a complete
**4540B** owner (three alignment bytes plus five DWORD table entries beyond
Ghidra's sparse 4517B body); its calc/draw adapters at 0x004101B0/0x004101C0
are independently exact **5B/7B**. Its full body is not maintained.

The corrected older mask source has now been adapted into the current view:
all fields pass, but 60/67 ordinary differences remain. Explicit carry-row
base emits 323/327B; index-term reordering leaves both owner hashes unchanged.
Do not repeat those controls. Logs/sources are in
`.analysis/freeze-mask-existing/` and `.analysis/freeze-mask-matrix/`.

The draw frontier needs source expression or caller evidence to explain the
partial tail merge; its full target span is `.analysis/menu-debug/draw-span.txt`.
The nearby allocation/release entries are now exact. The database had no
functions at those entries; the successful explicit 130B physical review is
`.analysis/menu-draw/nearby-span.txt`. The 0x00411390 helper is now exact
and classified as compiler-generated.

Construction, destruction and their allocation/deletion consumers now agree
on the real member model, including the bullet entry lifetime and both
global releases. Factory/startup now use the same real type. Next maintain
the complete **281B pool update at 0x00408D50** and its registered **40B calc
adapter at 0x004091A0**, then inspect the adjacent 416B/387B owners and 29B
draw adapter. The full calc-adapter boundary is already attested in
`.analysis/bullet-small-callback-span.txt`; the database entry at 0x004091BE
is only its tail. The new `.analysis/bullet-pool-frame/owner-review.txt`
reviews the other four entries. Keep complete bodies and physical tails.
The constructor context alone did not settle the 19B deletion fragment.

The large Update/Draw gaps still need source/caller evidence rather than
repeating their recorded controls. The unlink C-interface hypothesis remains
scoped to the observed no-unwind contract, not original linkage recovery.

The loader has now been reconstructed with real factory providers. Its
thread callback retains the plain-RET ABI observation; native entry closure
remains separate from exact comparison.

The new enemy clear still differs in loop register allocation and one
hoisted chain load. Its countdown gives 219B, increasing loop 222B, and
array indexing is byte-identical to the iterator. Keep the untracked older
OpusWave03 draft unchanged; do not repeat these controls without fresh type
or caller evidence.

Use [functions.csv](../config/functions.csv),
[matches.csv](../config/matches.csv) and
[match-units.toml](../config/match-units.toml) for current per-owner state.
Older motion, player, option, vector, ANM, archive and TextImage frontiers
and rejected controls are recorded in the knowledge base. Their historical
sizes/counts are snapshots, not current exact authority.

Compare complete changed owners, all fields and known consumers. The
`--source` selector only finds primary owners; inspect support/header inputs
as well. No broad replay is needed for prose or unchanged accepted inputs.

## Preserved work, local evidence and checkpoints

The dirty `probes/ecl-vm-run-context.cpp` and **186 untracked source/probe
drafts** remain unchanged; hashes of all 187 original work files were checked
against `.analysis/core-motion/preserved-work.json`. Do not stage or discard
them as part of an unrelated checkpoint.

Private logs, builds, target/compiler inputs and analyzer state are ignored
and are **not pushed**. Canonical recipes allow selective regeneration on a
machine with the original private target and pinned tools. Historical caches
were archived at the operator's request; inspect only a needed subset:

```bash
tar -tzf .analysis/archive/wip-retired-handoff-2026-12-02.tar.gz
tar -xzf .analysis/archive/wip-retired-handoff-2026-12-02.tar.gz \
  --keep-old-files --wildcards 'build/wip/AnmPositionValue/*'
```

Older archives: `.analysis/archive/analysis-retired-2026-12-02.tar.xz` and
`build-retired-2026-12-02.tar.xz`; extract needed members into
`.analysis/restored/`. Cleanup records remain under `.analysis/handoff-final/`
and `.analysis/{handoff-cleanup,cleanup}-2026-12-02.txt`.
Never `git clean -fdx` or prune useful Git history. Commit as
`gpt-6.1-sol: <English summary>`, push progress and verify remote state
separately. Successful commands/source presence confer no exact credit;
exact owners do not establish a runnable native game or portability.
