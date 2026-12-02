# TH128 reconstruction handoff

Updated **2026-12-02**. **RibReplayMgr::LoadReplay is now 494B exact**:
its complete canonical owner, all **seven DIR32 / eighteen REL32** fields,
every byte and the whole 10B path format agree. A plain header-validation
operation restores the normal-file error order. The genuine score-file reader
shares the real FileSystem API through its existing alternate interface,
retaining RET 12 and the loader's 0x108 frame without an artificial escape,
clobber, stack overlap or compiler-profile change.

Only the affected **one owner / six-TU context** is cold-built. Six real
provider diagnostics remain zero; their older canonical inputs are unchanged.
Current results and real same-entry ABI audit are under
`.analysis/replay-loader-callers/canonical-observations/`, with strict acceptance
in `.analysis/replay-loader-callers/canonical-result.json`.

PrPlayerExact::SetFixedPos remains **110B exact** (7be6cbc); its wider shared
source is unchanged. PrepareFrameReplay remains **384B / 22 identities /
21 differences**. Three grouping models under `.analysis/replay-stage-grouping/`
do not improve it. The 137B allocator remains checkpoint **086cc8e**.

The next useful target is **FileSystem::OpenPath, 0x00469C40, 445B**. Its ABI
is now correct in the loader context, but the actual body is **496/445B** and
uncredited. The score constructor is **185/172B** in this context and also
adds no credit. Review source/target behavior and full owned fields before a
new private source hypothesis; keep the existing /GL profiles and shared binding.

Save remains a complete **841/839B, 39/39-identity frontier**, with 437 full
normalized differences; its route loop is recovered. The ten-TU real-codec
and seven-TU real-loader experiments do not resolve the checksum reductions.
Their results remain private; the score encoder remains **274B exact** in
its canonical context. These unchanged score/archive contexts are not replayed
for the replay allocator change. ECL/drafts and private state remain preserved.

Archive checkpoint **3bda4e7** retains the **328/328B, 12/12-identity** entry
frontier (166 normalized differences) and all eight earlier exact claims.
Header checkpoint **3a396f7** records six rejected models. Those unchanged
contexts are not replayed. The 274B decryptor (**cc9f7a0**), 443B decoder
(**b4d1e8c**) and separate 762B compressor (**b2b9175**) remain current.

Shutdown source/recipe remain checkpoint 239fdb8: **1233/1233B,
125/124 fields**, nonexact. Its ignored canonical cache still contains the
discarded disposal experiment and is stale; rebuild that one unit only with
a qualified new source change. Canonical replay and the private real-save
experiment are complete. The codec analysis and affected replays are complete;
ECL/drafts and private state remain preserved.

## Authoritative state

[PROGRESS.md](PROGRESS.md), generated from the canonical ledgers, records
**1553 exact / 125165B**, including **1518 authored / 123770B**.
There are **1704 source mappings / 150 authored frontiers**. Native Windows
i386 product closure and runtime validation remain open.

All ten pi claims / 1486B withdrawn by the data audit are restored. The latest
five / **612B** cover the three AngleMath owners and two wall reflections.
The earlier five / 874B were restored in their four smaller contexts.
Historical results are untouched. The game-thread multiplier claim is also
restored with the correct data identity. Only the two timer claims / **185B**
remain withdrawn; the private Increment candidate does not grant credit.

| Owner | Current evidence |
| --- | --- |
| `th128::CompressScoreData`, 0x00450560 | **762B exact**, all 30 fields and full physical alignment; existing interface/profiles retained. |
| `Pbg::DecompressLzss`, 0x00450860 | **443B exact**, four fields; scalar/macro source, natural RET 16 without address escape; ten affected owners / three contexts complete. |
| `DecryptBlocks`, 0x00469A00 | **274B exact**, three CRT call fields; AL key/five stack arguments, retained block end and common RET 20; ten affected owners / three contexts complete. |
| `LsLzssDeleteNode`, 0x00450CD0 | **79B exact**, seven fields; real Contract/Find and PbgWave replacement, ordinary O2. |
| `CbbReplayMgr::AllocStageBlock`, 0x00442630 | **137B exact**, two fields; natural EBX receiver / EDI stage / EAX node result, ordinary node initialization; five affected owners exact. |
| `th128::PrepareFrameReplay`, 0x00442090 | **384/384B**, all 22 identities; 21 normalized differences at node/guard scheduling and recording epilogue. |
| `PrPlayerExact::SetFixedPos`, 0x004408E0 | **110B exact**, both DIR32 fields at +1/+30 and full binary64 scale payload; all 56 prior affected exact retained. |
| `RibReplayMgr::LoadReplay`, 0x00441E20 | **494B exact**, all 25 fields and full path format; genuine shared reader binding, original 0x108 frame; six providers retain zero diagnostics. |
| `th128::SaveMotherScores`, 0x00443040 | **841/839B**, all 39 field identities; route loop recovered, fixed-block checksum reductions differ; 437 normalized differences. |
| `th128::EncryptScoreBlocks`, 0x00469B20 | **274B exact**, three call fields; mirrored backward input cursor and retained block end, natural AL key/RET 20; both affected contexts complete. |
| `th128::ShutdownGameThread`, 0x00426430 | **1233/1233B**, 125/124 fields; full extent, nonexact; one extra LeaveCriticalSection IAT load and register/position differences. |
| `th128::CreateGameThread`, 0x00426910 | **109B exact**, eight fields; real constructor, loader and Stop in a six-TU context. |
| `GtSet1CMul100`, 0x00427710 | **27B exact**, two fields and binary64 100.0 payload checked; all five affected contexts complete. |
| AngleMath + OpusWave07 pi repair | **144 / 153 / 99 / 108 / 108B exact**; correct widened pi/two-pi data; full affected comparison complete. |
| `ow18-laser-move-step-a` / `-b` | **231B each exact**; widened 0.0001f literal checked. |
| `ow18-bullet-accel-step` / `-ex` | **317B / 273B exact**; same literal checked. |
| Shot callback family, 0x0043FFB0..0x00440633 | **11 / 35 / 11 / 5 / 68B exact**; five separate complete owners, six fields, one six-TU context. |
| `SaAtanF`, 0x0045E040 | **21B exact**, one __CIatan call; renamed from incorrect SaSinF. Compiler-generated origin remains excluded. |
| `bullet-reflect-bottom`, 0x0040B4F0 | **81B exact**, one field; binary64 448 checked. |
| `bullet-ex-reflection-step`, 0x0040B550 | **347B exact**, nine fields; all four literals checked. |
| `bullet-ex-angular-acceleration`, 0x0040ADF0 | **158B exact**, five fields; retained through epsilon repair. |
| `bullet-ex-initial-speed`, 0x0040AB10 | 119/116B, four identities; frontier. |
| `bullet-frame-update`, 0x00408640 | 1744/1804B, 61/63 fields; frontier, full jump table remains owned. |
| `player-graze-register`, 0x0043E090 | 163/163B, 11 identities; field positions differ. |

## Completed LZSS and archive decryption

`src/ScoreCompression.cpp` / `score-compress` now matches the complete
762B target and every **25 DIR32 / five REL32** field. Canonical evidence:
`.analysis/score-compression-legacy-shape/canonical-result.json` and
`canonical-build.log`; the current six-TU receipt is valid. The target's
0x28 frame, EDI input cursor, early EBX zero, stack slots and physical NOPs
are recovered naturally with scalar state/direct bit macros and ordinary
loops. No profile/ABI/entry change is used.

The existing unsigned output pointer is kept: both signed/unsigned private
variants produce complete 762B zero-difference replays, so the compiler
observation does not settle original pointee signedness. Save/encoder inputs
and their opaque-boundary contexts are unchanged. PbgWave capacity remains
8193 nodes and erase retains its 79B exact ordinary-O2 body; no replay of
those unchanged inputs is required for this checkpoint.

The old 773B source/recipe/receipt are saved as `baseline773-*` under
`.analysis/score-compression-legacy-shape/`. All earlier failed source and
real-Save observations remain untouched. The read-only TH10 source supplied
only a source hypothesis; the exact claim is the TH128/VC10 canonical result.
Details are in the Knowledge Base section “LZSS compressor recovered: 762B exact”.

`src/Lzss.cpp` now matches the adjacent decoder's complete **443B** and
all four fields: malloc at offset 28 and the history global at offsets
188/382/390. Canonical evidence is
`.analysis/archive-entry-natural/canonical-lzss-decompress.json`,
`canonical-results.json` and `canonical.log`; all three current receipts are
valid. Direct scalar bit macros replace the borrowed-state force-inline
helper. The unused `g_ProbeDecoder` pointer is removed from the archive probe.
The target's shift-only tail is retained; it must not fetch/discard bytes.

The fresh attested full-span query remains
`.analysis/lzss-decoder-current-full-span.txt`: all 443B plus five following
INT3 bytes, no registered external interior reference, four direct entry
calls (archive ReadEntry/ReadHeader, replay and score loaders), and no
registered entry data reference. The private no-escape model already gave
443B/four fields, but canonical acceptance above supplies exact credit.

`src/BlockCipher.cpp` now matches the complete **274B** decryptor and all
three REL32 fields: malloc at **+72**, memcpy at **+115**, free at **+255**.
The AL key, five stack arguments and common RET 20 arise naturally under the
unchanged archive context. Canonical evidence is
`.analysis/archive-entry-natural/canonical-decrypt-blocks.json` and the
current `build/match-linked/BlockCipherInArchive` receipt.

The source initializes the copy length before tail calculation, reuses the
output cursor for both backward passes, keeps a real block-end pointer and
shares an ordinary loop index. The block updates are `size -= block`,
`out = end`, `limit -= block`. Other update orders leave 11 or 16 differing
bytes despite matching length/fields; their complete private sources/results
remain under `.analysis/decrypt-blocks-scalar/`. No profiles, ABI declarations,
padding or compiler hints change.

Fresh target review `.analysis/decrypt-blocks-current-full-span.txt` confirms
one common return, six direct entry call sites across four caller functions,
no registered external interior reference, and 14 following INT3 bytes.
The boundary ledger's old two-return description is corrected.

The related frontier recipes were repaired in the decoder checkpoint from
complete attested spans; the two old archive recipes named unrelated
code/tables. Current full observations are
`.analysis/archive-entry-natural/remaining-frontier-fields.json` and its log:

| Frontier | Complete candidate / target | Fields |
| --- | --- | --- |
| `pbg-archive-read-header` | **396 / 384B** | All **14 / 14** identities, differing offsets/lifetimes. |
| `pbg-archive-read-entry` | **328 / 328B** | **12 / 12** identities; four early field positions and 166 bytes differ. |

ReadHeader remains **396/384B**. Its target keeps size in EBX, packed data
in EDI and offset on the stack; all six tested models fail to recover those
lifetimes. The pre-entry-update callee diagnostics are preserved in
`.analysis/archive-header-natural/callee-context-observations.json`.
Do not repeat the cleanup/early-size/direct-header/offset-assignment models
without new evidence.

ReadEntry now computes length before cursor/checksum initialization, reduces
sum in place, uses direct table-member access and separate result branches.
There are no new helpers or labels. The old eleven-field form already read
both key bytes via a computed base: the missing item was an independent
absolute +1 field, not a missing/merged byte load. Full field/extent evidence:
`.analysis/archive-entry-natural/remaining-frontier-fields.json`. Target
malloc/message/logger/error-free offsets **90/153/158/171** are currently
**130/71/76/89**; eight other field positions agree. The entry/size registers
and found/error block order remain different. Do not count this as exact.
Private helper, found-label, checksum-order, result-branch and read/decode-phase
models are retained; the final phase model repeats the maintained 328B body.
The Knowledge Base section “Archive entry frontier” lists the commands and failures.

The score encoder's mirrored TH128 cursor model is exact; its older
291/280/315B guard/counter models remain historical failures. Save's direct
array model now recovers the route traversal. Next inspect the fixed card
and status checksum reductions in
`.analysis/score-save-route/direct-array-diff.txt`, starting at target +0xFB
and +0x1A1. The diff is diagnostic; use full canonical comparison for
acceptance. Read the initial eight-model findings and follow-up checksum
ABI observations in the Knowledge Base before a new candidate. Do not repeat
the six header models or unchanged archive contexts.

The reset aliases still overlap real tree members: 0x004D0AB0 is
sentinel.right, and 0x004B8AB4/+4/+8 are node[1].parent/left/right. Correct
capacities/exact functions do not yet establish native shared data/product
closure.

## Replay block append recovered

`src/CleanBatchB.cpp` already has the correct node-returning allocator.
`CbbListNode::Initialize` in its header now groups the real data/next/prev
initialization, replacing three direct stores in the block constructor.
There are no register/ABI hints or profile changes. All five affected owners
pass in the unchanged two-TU context:
`.analysis/replay-append/final-results.json` and `final-canonical.log`.
The new complete claim is `final-cbb-replay-alloc-stage-block.json`.

Fresh `.analysis/replay-append-current-span.txt` covers all 137B, four direct
entry calls, no registered external interior reference and seven following
INT3 bytes. Both fields are REL32, width four/addend zero: **+7 operator new
-> 0x0047296C**, **+29 memset -> 0x0047BB30**. The original initialization
caller at 0x004409BE saves returned EAX at manager +0x130, confirmed in the
complete 1257B caller review
`.analysis/replay-append-initialize-caller-current-span.txt`.

Do not map the generic Pr void-returning body to this owner: its complete
161B candidate also has the wrong result interface. The correct Cbb baseline
was 137B/two fields with 17 byte differences in constructor scheduling.
Typed six-byte inputs and declaration-order cursor initialization reproduce
that baseline; an ordinary node initialization method gives the complete
canonical zero-difference result. Their immutable observations remain under
`.analysis/replay-append/`; the Knowledge Base records the scope and failures.

The caller at 0x00442090 is now the maintained stage preparation frontier
below. Its complete review establishes recording/playback preparation at the
two frame-stage entry paths, rather than a per-frame input writer.

Class names, bounds beyond accessed fields and original TU partition remain
hypotheses. Exact codegen does not establish native product/runtime closure.

## Replay player exact and remaining preparation frontier

`PrPlayerExact_SetFixedPos` is **110B exact** in its existing two-TU canonical
context. `.analysis/replay-restore-player/canonical/PrPlayerExact_SetFixedPos.json`
replays both fields at +1/+30; the full 8B binary64 1/128 payload equals the
reviewed original at 0x004A65F0. A static XY conversion operation is naturally
inlined; Z stays untouched and the eight option-reset stores retain their
existing loop. Grouping option reset as well is unnecessary. Whole-vector
copy and divide-by-128 models reproduce the old 25-difference body.

The shared source change is closed across **76 owners / 12 contexts**; all
**56 old exact** claims pass. `.analysis/replay-restore-player/affected-frontiers.json`
contains complete actual extents and every field for all 20 initial frontiers,
including physical jump-table tails and explicit unbound candidate fields.
Some old frontier artifacts were missing; available baselines outside the
setter retain their complete replayed bodies. No rejected model gains credit.

`src/ReplayStageReset.cpp` still implements the existing `PrepareFrameReplay`
interface. Its complete 384B target and 1227B caller reviews remain
`.analysis/replay-record-frame-current-span.txt` and
`.analysis/replay-stage-prepare-callers-current-span.txt`. Both original calls
ignore a result. The rebuilt five-TU context remains **384/384B, 22 identities,
21 differences**; the recording guard field is still +96 versus target +102.
Its real providers retain **110B / 93B / 137B / 151B** zero-difference
diagnostics in `.analysis/replay-restore-player/stage-context/`, without new
support-owner credit. Their source profiles remain unchanged.

Game-state capture produces a real extra call and a 277B primary owner.
Player-state capture and block reset both inline but reproduce the same full
384B normalized listing. Sources, inputs and full inventories are under
`.analysis/replay-stage-grouping/`. All four providers retain zero-difference
diagnostics; no maintained source or canonical receipt changes. Do not repeat
these models, the equivalent early return, or copy/division variants.

**RibReplayMgr::LoadReplay, 0x00441E20..0x0044200D, is 494B exact**.
`rib-replay-load` replays all 25 fields and the complete 10B format. The current
six-TU receipt and strict zero result are under
`.analysis/replay-loader-callers/canonical-result.json` and
`canonical-observations/`. Its six real providers remain zero. Source/compiler
settings are fixed; only this canonical owner consumes the changed source/probe.

The plain header-validation function inlines naturally and restores the error
block. The probe links the existing RswLoadFile interface to the same real
FileSystem::OpenPath entry, consumed by the real RswScoreFile constructor.
The loader still calls FileSystem directly, preserving body visibility and
natural size/packed lifetime reuse. `real-api-binding.json` verifies both API
names and both callers share one entry, with no data anchor and RET 12.
The public OpenPath body itself is **496/445B**, and the score constructor
**185/172B** here; no dependent credit or whole-product closure is claimed.

Rejected private models in `.analysis/replay-loader-callers/`:
separate validation gives **495B/306 differences**; validation helper alone
**495B/258**; six additional real caller sources give the initial identical
**495B/321**. Routing the loader itself through the real alternate API gives
**494B/two differences** but a 0x10C frame. Do not repeat these models, add
unreferenced function pointers or force stack overlap/ABI/profile changes.
The initialized-image literal-VA census under
`.analysis/replay-openpath-visibility/image-literal-census.txt` finds no reader
address word, with the known callback at 0x00440BCC as a positive control;
it does not settle original source address-taking or TU ownership.

The next useful reads are:

```bash
cat .analysis/replay-loader-natural/open-path-full-span.txt
cat src/FileSystem.cpp
cat .analysis/replay-loader-callers/canonical-observations/real-api-binding.json
```

Analyze the now-public real OpenPath body against its full 445B target before
editing shared FileSystem.cpp. Derive its complete affected owner/context scope
and require a private positive first. Keep /GL in existing owners and all
provider profiles. No broader replay is needed for the unchanged Pr, score,
archive or initializer inputs at this checkpoint. Product/runtime closure is open.

## Score persistence: encoder exact, Save frontier

`src/ScoreCipher.cpp` matches the complete **274B** target, all three
fields and physical alignment in `score-encrypt-blocks`. Its current proof is
`.analysis/score-save-route/canonical-score-encrypt-blocks.json`; the
private matching model does not supply acceptance credit. The natural model
retains the block end, reuses the backward input cursor and updates
`size`, `in`, `limit` at the block bottom. No declaration/profile change is
used. AL key, five stack arguments and the early RET 20 path match.

`src/ScorePersistence.cpp` gives **841/839B**, all **27 DIR32 + 12 REL32**
identities, and 437 full normalized byte differences. Current complete
comparison and literal checks are
`.analysis/score-save-route/affected-score-save.json` / `affected-scope.json`;
canonical `score-save` remains rejected. Both complete literal payloads match:
15B score filename and 38B CP932 failure format. Fresh complete target review
is `.analysis/score-save-route-current-full-span.txt`: 839B, two registered
direct entry calls, no registered external interior reference and nine following
INT3 bytes. Original transform/literal observations remain under `.analysis/`.

Save retains direct byte sums and the target's 0x20 frame. Direct route-array
fields replace the named record pointer, recovering the +0xC route-index
cursor, EAX cursor / EDX counter and route body. The initial exit displacement
still reflects the later two-byte excess. Card partial-sum slots/reduction
and status reduction remain different; this is not a two-byte-difference claim.
The next useful command is:

```bash
cat .analysis/score-save-route/direct-array-diff.txt
```

Shared loop state, signed fixed sums and direct fixed data-member reads give
the same normalized code. An advancing pointer/countdown loop changes address bias;
a fixed-block helper and record-start [8, sizeof(record)) loop both give the
same 844B/0x1C-frame code. Summing directly into checksum fields grows to
1032B/40 fields. Do not repeat these models without new evidence.
Older byte-array and typed physical views both gave 826B. Calling the existing
exact checksum member under unchanged /Ob1 leaves three calls (671B/43 fields);
a local shared checksum routine for all three block types inlines but gives
844B/39 fields and a 0x1C frame.
Do not repeat those helper/profile models without new evidence. Compression
at 0x00450560 is exact in its separate context; these score contexts still
use its reviewed three-stack-argument boundary.

A qualified source change to Save or encoder affects **both score contexts**;
compare only `score-save` and `score-encrypt-blocks`, with complete extents and
fields. Shutdown/Mother retain their reviewed opaque Save boundary. The older
ten-TU real-Save experiment used the former 773B compressor / 271B encoder;
its results remain historical, not current native closure evidence.

The new `.analysis/score-save-real-context/` ten-TU experiment uses maintained
Save, the **762B compressor / 274B encoder** and real tree providers, with
all existing per-TU profiles retained. Its complete normalized Save listing
is identical to the five-TU candidate. Compressor **762B/30 fields**, encoder
**274B/3 fields** and erase **79B/7 fields** retain zero-difference diagnostics,
including field positions. This private result grants no new canonical credit;
it excludes this real-provider context change as the remaining Save remedy.
Do not repeat it without a changed executable input.

Two further private route models also generate the same full 841B code:
`single-append-offset` removes the separately maintained destination cursor;
`fixed-block-sizeof-index` uses size_t/sizeof bounds. The original target's
derived route destination therefore does not prove a separate source cursor.
Canonical sources/recipes/receipts remain unchanged by these experiments.

Three further models are rejected: fixed-record inline template methods give
the same **841B/39-field/437-difference** code; end-pointer loops give
**763B/40 fields/756 differences**, including an extra WriteFile IAT field;
the real checksum member collocated with Save under Save's existing profile
gives **844B/39 fields/767 differences**. The latter member itself is **80/82B**
with 25 full byte differences: EAX length/plain RET replaces the original
stack length/RET 4. No exact provider, source or profile is changed.

Fresh `.analysis/score-save-checksum-current-span.txt` confirms the original
checksum's complete **82B**, no registered external interior reference,
fourteen following INT3 bytes and three registered direct calls, all in
the score loader: **0x00442F1F / 0x00442F66 / 0x00442FA8**. Next inspect these
real caller constraints before another member/TU hypothesis. Useful read:

```bash
cat .analysis/score-save-route/same-tu-real-checksum-body-diff.txt
sed -n '95,135p' src/ReplayScoreWave.cpp
```

The isolated method's changed register interface is a context observation,
not evidence for changing the exact checksum provider's profile or ABI.
Do not add a register annotation or artificial pointer escape to recover RET 4.

That caller review and a seven-TU joined experiment are now complete:
`.analysis/score-loader-checksum-current-span.txt` confirms all three pushed
lengths (0x66C / 0x947C / 0x42C), ECX receiver, both RET 4 exits and the full
442B loader. Linking its real source to a read-only checksum member still
produces an EAX-length/80B method. The loader retains **442B and all nine field
positions**, but its three PUSH opcodes become MOV EAX, exactly three byte
differences. Save is **844B/39 fields/746 differences**, identical after
normalization to the earlier fixed-block helper; encoder remains 274B/3 fields
with zero differences. All results in `.analysis/score-checksum-real-callers/`
are private, with no new exact credit or canonical source/profile changes.
The real callers alone do not settle the original ABI/TU boundary. Do not
repeat this context or the loop spellings without new executable evidence.

## Current shutdown frontier

`src/GameThreadShutdown.cpp` covers the full disposal/retry branches through
the final RET 4. All **79 absolute fields / 45 external call fields** are
reviewed; the stripped original PE relocation table alone omits the absolute
fields. A single new owner/context is affected; no old exact source/header
is changed. The 23 /GL TUs retain the existing per-provider profiles.

The current candidate is **1233B / 125 fields**, with the target's 0x10
frame and no GS cookie. All target identities remain plus a second
LeaveCriticalSection IAT field. Register/field positions and mode placement
remain different. No cropped comparison or exact credit is permitted.
All nine real/string uses match. Source now uses the observed BGM branch
calls and a signed byte view of the final flags read.

The full CbcChainCut provider permutes its private ECX/EDX arguments; an
ordinary generic direct-call operation does not prevent it. The current
23-TU link uses the independently reviewed fastcall boundary, as established
for EndingLifetime. The provider's own /GL owner and all other dependencies
are unchanged. No volatile pointer, address escape, ABI shim or flag change
is added. Native shared closure/original partition remain unproved.

Baseline evidence: `.analysis/game-shutdown-tail-types-*`, including full
fields and nine literal payload checks. Explicit destruction/deallocation
and a default-ABI member destructor remain 1233B/125 fields; their private
records use `game-shutdown-explicit-disposal-*` and
`game-shutdown-destructor-*`. The private member naturally reads this from
[EBP+8] and uses RET 4, so that physical convention alone does not justify
changing the shared Frame class. Neither model fixes register lifetimes.
Do not repeat field-reference, generic-chain, disposal-helper or simple
member-role trials without new evidence.

Next inspect actual object/type views and mode-tree lowering against the
retained full target span. The canonical cache is stale; do not mistake its
last private experiment for current-source evidence. The next canonical
comparison needs only this one affected 23-TU context:

```bash
scripts/repo-python scripts/build-match-unit.py --unit game-thread-shutdown
scripts/repo-python scripts/compare-linked-function.py --unit game-thread-shutdown
```

The 20B self-deletion wrapper remains an 18B frontier, and the shared timer
repair remains open. Keep their consumers unchanged until a qualified source
candidate exists.

## Completed game-thread creation

`src/GameThreadFactory.cpp` allocates/constructs the real 0x78B frame, clears
`g_DwwKeyRepeat[0]`, calls D3D9 EvictManagedResources, sets flags/replayMode,
publishes the frame and launches the existing startup entry. The factory
uses ordinary O2 constructor inlining; GuiLaserWave/CleanSmallWaveA retain
/Ob1, ThreadInf retains its established ordinary O2 profile, and every TU
retains /GL. No barrier, fake helper, noinline or register annotation is added.

The first private candidate is 107/109B. Real Stop recovers the target
register interface and 109B; the existing input-array view then recovers the
virtual-call load/store scheduling. Canonical evidence:
`.analysis/loader-factory-canonical.py`, its terminal log and per-owner JSON,
`loader-factory-final-scope.json`; private failed comparisons use
`game-thread-factory-{first,real-stop,array}-diff.txt`.

The full fresh attested shutdown neighborhood is
`.analysis/game-shutdown-current-span.txt`: complete 1233B shutdown, 109B
factory, 38B global deletion and 20B self-deletion wrapper. The 20B wrapper
still has only an 18B manual destroy/delete candidate; its extra PUSH/POP ECX
has no recovered source explanation. Do not add unused storage. The full
cleanup body now has the maintained frontier above; its provider interfaces
remain useful evidence for subsequent caller closure.

## Game-thread multiplier repair

The old setter incorrectly multiplied by 1000.0 and bound that real symbol
to target 0x004A6590, whose actual payload is binary64 **100.0**. Source,
header, probe, mapping and recipe now use `GtSet1CMul100` / `gt-set1c-mul100`.
The complete **49-owner / five-context** comparison gives **44 retained
passes, one restored pass, four frontier rejections**. The actual compiled
literal equals the original PE, and all five receipts verify. A bounded
553-field named-real audit now leaves only the two withdrawn timer bindings
inconsistent; this is not an audit of arbitrary named data.

Evidence: `.analysis/gt-scale-original-read.txt`, `gt-scale-repair-*`,
`all-real-literal-binding-{audit,repaired-audit}.json`. Full frontier
inventories are in `gt-scale-frontier-diagnostics.json`: frame **1221/1227B**,
scene exit **166/168B**, destruction entry **18/20B**, startup **1422/1467B**.
No whole-game replay was run. Do not rebuild this completed scope for
unrelated work.

## Completed pi repair

Target 0x004A6580 is **400921FB60000000** and 0x004A6578 is
**401921FB60000000**: binary32 pi/two-pi widened to double. Source now uses
explicit widening in all six repaired files. The unchanged negative-pi
literal is the same widened magnitude as the corrected positive kPi.
CoreMath / OpusWave05 / OpusWave16 / OpusWave17 completed 19 owners / four
contexts, with 26 literal uses checked, under `.analysis/angle-small-repair-*`.

AngleMath / OpusWave07 then completed **148 owners / 28 contexts**: **83
retained exact passes, five restored passes, 60 explicit frontier rejections**.
All **29 literal uses** across successful owners agree with original PE data,
and all 28 receipts are current. Existing per-TU /GL ownership, flags and
normal support profiles are unchanged. No whole-game replay was run.

Evidence: `.analysis/angle-remaining-{groups,results,literals}.json`,
`angle-remaining-replay.log` and per-owner JSON/error files. The three current
Bullet/Player frontier sizes and complete field inventories are unchanged
(`angle-remaining-frontier-diagnostics.json`). Initial withdrawal evidence is
`angle-constant-{identity-read.txt,compiler-audit.json,invalid-claims.json}`;
its results are historical observations, not edited into passes.

Do not rerun this completed scope for unrelated work. The next source change
needs its own recursive known-consumer scope, with overlapping contexts built
once. Use the current shutdown diagnostics above for the next source hypothesis.
Timer Add remains a private 103/97B frontier; do not repeat its large consumer scope
until a natural candidate is found.

## Shot callback family

`src/PlayerShotHitSound.cpp` now covers the five definition-table slots
0x004B1CDC..0x004B1CEC. The two reset callbacks clear shot tracked-target
pointer/ID at +0x54/+0x64; the hit callback clears height +0x6C and plays
SFX 21 at global player x +0xECC; the no-op callback returns zero; the last
callback selects an option with signed definition +0x1C, 0xE4 stride and
primaryVm offset +0xB0, then normalizes VM float variable +0x440 twice into
shot velocity.y. Names/views remain provisional; fastcall and RET 4 are
observed. The original +0x30 hit caller ABI has a complete separate review.

The first private last-callback candidate is 62/68B: one global-manager-only
caller lets LTCG specialize the receiver into GetVmById. The retained context
also exercises GetVmById on a genuinely supplied unknown manager. It restores
the caller's real EDX global-manager argument without any ABI annotation,
barrier, dummy clobber or unused address escape. All five canonical owners
then pass (**130B, six fields**) in one six-TU cold context. The original 35B
owner is included in that complete affected comparison. Its source/header
are consumed only by these five recipes.

Evidence: `.analysis/shot-callback-{neighborhood-span,small-a,small-b,small-c}.txt`,
`shot-callback-family-{initial,general}-observations.json`, and
`shot-family-canonical-*`. The family source joins actual AnmManager,
AngleMath and SoundManager bodies. The separate AngleMath
owner comparison now restores its literal identity; these caller matches still
do not prove product/runtime closure or original TU ownership.

## Completed repairs and remaining timer work

The binary64 value at **0x004A6818** is widened binary32 `0.0001f`, bits
**3F1A36E2E0000000**. `src/OpusWave18.cpp` now uses `(double)0.0001f`, and
all four recipes use `__real@3f1a36e2e0000000`. The complete affected scope
is **17 owners / seven cold contexts**: 14 exact passes, three frontier
rejections. All seven receipts verify and all **21 literal uses** agree
with the original PE; epsilon also agrees with the fresh attested Ghidra
read. Scope, producer, log, per-owner comparisons and literal checks are in
`.analysis/epsilon-repair-*`. `epsilon-repair-frontiers.json` records the
complete sizes and field diagnostics for the three rejected frontiers.

`SaAtanF` uses a real source `atan` call. The pinned `_atan_.obj` section
uniquely places __CIatan at 0x0048FBE0, agreeing with the complete attested
wrapper. All **11 owners / one cold context** pass with the corrected
source, header and probe. Evidence is `.analysis/atan-wrapper-*`.
Compiler profiles and per-TU LTCG ownership are unchanged. No whole-game
replay was run.

Shared timer code still uses binary64 0.99 instead of widened 0.99f. The
private natural Increment candidate already reaches 88B with matching fields
and ordinary bytes; the natural Add candidate is 103/97B. Do not promote
that private Increment result or retain the old Add volatile accesses as a
codegen remedy. Review `.analysis/zun-timer-natural-*` and the affected
scope lists before changing the shared source; all known consumers need
their affected comparison. The latest unannotated assignment-expression
trial also gives Increment **88B exact in private diagnostics**, Add **103/97B**;
see `.analysis/zun-timer-assignment-*`. Neither trial changes canonical credit.

## Useful private frontiers

The newest small-context typed free-function candidate for the **783B** vector
helper at 0x004065D0 has **26 ordinary byte differences**, improved from the
unchanged member's 200. All four field positions agree; binary64 3.0 is
payload-checked. It remains a private frontier, with no exact credit. Inputs:
`.analysis/vector-free-mode17/`; producer `vector-free-mode17-build.py`;
full comparison `vector-free-mode17-observations.json` and instruction diff
`vector-free-mode17-diff.txt`. Sequential operator assignments and rhs-first
operator spelling reproduce the member's same 200 differences. Reversing the
free-function's final addition leaves the 26-difference result unchanged.
Naming the mode-17 result also retains 26 differences. Implementing operator+
through a copied left value and operator+= expands the owner to 899B and is
rejected. Next inspect mode-17 Y/Z additions and output/start stores against
the full target export; preserve the 26-difference candidate before another trial:

```bash
cat .analysis/vector-free-mode17-diff.txt
cat .analysis/vector-free-mode17/source.cpp
```


Three turn modes at 0x0040AE90 / 433B, 0x0040B050 / 427B and 0x0040B200 /
453B reach their complete sizes and field sets, with **8 / 8 / 9** ordinary
byte differences. Player-angle argument is EAX versus target ECX, plus a
reversed slow-tick x87 addition. Direct timer code, compound addition and a
slow-branch speed snapshot do not fix it. A whole-tick snapshot adds 6B.
The const-point-member hypothesis does not resolve the argument register.
Do not introduce an unused address escape or register hint. Keep explicit
`::AddAngles` when including the legacy namespaced OpusWave07 declaration.

The path step at 0x0040B7D0 / 409B has a complete target review. Its current
private C-style vector-output candidate is **385/409B / five identities**
with corrected epsilon and atan2f. The 379B direct atan2/double-local forms
are earlier failures; their original epsilon binding was also wrong. The
later typed `TransitionStep<IbVec3>` value-return trial now completes at
**386/409B / five provisional identities** and is rejected on full size.
Its helper has the target's 783B size and four field positions, but the same
template in the current canonical TransitionSteps context has **200 ordinary
byte differences** after full replay. Matching size/field positions do not
prove the provider. Evidence: `bullet-path-value-{resumed-build.log,functions.json,
observations.json}` and `transition-step-vec3-initial-comparison.json`. Retain
all source hypotheses separately.
The 1038B owner at 0x0040BA40 has complete code in
`bullet-ex-flag100-full-code.txt`; the earlier 250-instruction review is
truncated. It includes a real GS cookie, D3DXVec2Normalize and two cleanup
paths. Do not remove cookie/frame work to make a candidate fit.

Original class names, TU ownership and ABI hypotheses remain provisional.
The vector interpolator at 0x004065D0 has a shared public implementation in
AnmVmScript.cpp; scalar 0x0040CCF0 remains internal. Trial any shared exposure
privately before touching accepted consumers. The fresh full helper export is
`transition-step-vec3-target-full-code.txt`: all 783B / 292 instructions
agree with the original PE. The ordinary 250-instruction review is truncated.
Before another trial, read the earlier typed free-function source and its
57-normalized-instruction diff, selectively restored from the local archive:

```bash
sed -n '623,674p' .analysis/restored/.analysis/enemy-vector-value-typed/AnmVmScript.cpp
cat .analysis/restored/.analysis/enemy-vector-value-typed-diff.txt
```

The generic member's first difference at +0xA3 is mode-7 component-load and
x87 operand scheduling. Use the earlier free-function trial as another input;
its instruction-diff metric differs from the current 200 byte offsets. Trial
changes privately before touching the shared ANM source. The polar FSINCOS leaves remain
unreconstructed. Older enemy/ANM/Ending measurements and failed approaches
belong to [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md), not this current-state guide.

## Preserved work and storage cleanup

Preserve `probes/ecl-vm-run-context.cpp` and the **186 original untracked
source/probe drafts**. Their contents were not cleaned or staged. Private
source hypotheses and current evidence stay in `.analysis/`; older material
and redundant builds are archived locally under `.analysis/archive/`.
Local cleanup record: `.analysis/cleanup-2026-12-02.txt`.
The two verified archives are:

- `.analysis/archive/build-retired-2026-12-02.tar.xz` (about 13.8 MiB):
  inactive builds, private wip output and obsolete support objects.
- `.analysis/archive/analysis-retired-2026-12-02.tar.xz` (about 2.4 MiB):
  older logs, dumps and source snapshots.

Both archives are ignored and are not pushed. Current bullet/epsilon/timer
inputs, producers and evidence remain directly available. At that cleanup, nine canonical
cache directories remained. The current pi repair has since rebuilt its 28
required contexts. Retired cache deletion does not remove accepted ledger
history; regenerate a selected context when needed. Inspect archive contents
and extract only the needed paths into a scratch directory:

```bash
tar -tJf .analysis/archive/analysis-retired-2026-12-02.tar.xz
mkdir -p .analysis/restored
tar -xJf .analysis/archive/analysis-retired-2026-12-02.tar.xz -C .analysis/restored .analysis/enemy-world-id-type
```

Build/analysis directory usage fell by about **278 MiB**; Git object packing
saved another **74 MiB** (about **79 MiB → 4.4 MiB**), for about **352 MiB**
released in total, including archive storage. Target/tool/prefix/project
sizes were unchanged. Git objects were compacted without pruning objects or
expiring reflogs. The original draft files and ECL dirty edit were
content-checked after cleanup. Treat the dirty ECL probe and untracked drafts
as unvalidated experiments; they confer no exact credit.

The target, `.tools/msvc1000`, `.tools/wineprefix-msvc1000`,
`ghidra-project/TH128*` and this game's Java/cache state remain in place.
No prefix, database, tool payload or game data should be removed to save space.

## Resume rules

Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md),
[Oracles](ORACLES.md), [linked Oracle](LINKED_ORACLE.md) and
[shared tools](SHARED_TOOLS.md). Inspect dirty work before starting. Use the
three once-per-session identity checks before new target-dependent work:

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Target: original Japanese 1.00a, 752640B, SHA-256
`ba515750ece845b56640fe440592fc39ebb7bdd1ed87c541b67a19b148e767d4`.
Use pinned VC10 RTM cl16.00.30319.01 / link10.00.30319.01, direct attested
`scripts/ghidra.py` and `scripts/repo-python`. Keep heavy work serial on CPU 1,
nice 10. Rebuild only affected complete owners and known consumers. Notes
need diff review only; Git records provenance, not prose freshness gates.
