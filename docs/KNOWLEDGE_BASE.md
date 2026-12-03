# TH128 working knowledge

Verified findings, blockers and failed approaches worth avoiding.
Facts here are TH128-local unless marked as a hypothesis. Sections are
chronological snapshots: old counts, source-presence statements, candidate
sizes and affected scopes describe their checkpoint. Use the current
[handoff](RE_HANDOFF.md), [progress](PROGRESS.md) and canonical ledgers for
present status; later findings supersede earlier hypotheses.

Historical private artifacts were pruned at the operator's request on
2026-11-26. Further cleanup on 2026-12-02 and 2026-12-03 archives older
experiments and redundant builds under the ignored local `.analysis/archive/` directory.
Use [storage and recovery](RE_HANDOFF.md#storage-and-recovery)
for retained inputs and restoration instructions. Historical private paths
may require selective extraction; a fresh clone needs regeneration from the
canonical recipe and its private original target. Historical measurements
below remain snapshots, not current acceptance authority.

## Pool update experiment saved for handoff (2026-12-03)

Original JP TH128 v1.00a / VC10 RTM `/GL`: the latest private pool update
**0x00408D50 / 281B** passes all **six fields** but retains **14 ordinary
differences**, at +0x37..+0x42 and +0xE1/+0xE3. Its full 281B includes nine
alignment bytes absent from the sparse Ghidra body. The registered calc
adapter **0x004091A0 / 40B**, including both fields, privately reproduces all
bytes after exposing its actual callback pointer through the probe API.
Neither owner is registered or banked in the canonical ledgers.
[Private full comparisons](../.analysis/bullet-pool-frame/observations.json),
[target physical span](../.analysis/bullet-pool-frame/update-span.txt).

The first candidate was 287B/35B. Pointer advancement before loop-count
decrement fixes the counter code shape; callback address escape retains the
standard fastcall entry. Reversing the scaled-time addition spelling does
not fix the remaining FPU operand order. Target data independently confirms
double widened from 0.99f, float 1.01 and double 1.0. Adjacent drawing uses
x + 128 + 192, y + 16 and float pi/2; do not infer a 32-pixel X inset.
[Timer payloads](../.analysis/bullet-pool-frame/timer-constants.txt),
[drawing payloads](../.analysis/bullet-pool-frame/draw-constants.txt).

At the operator's handoff request, all four edited/new source files were
saved as a cleanly applicable patch and byte-checked snapshots under
`.analysis/handoff-2026-12-03/`. Published source was restored; no pending
shared-header changes or new exact claims remain. Resuming the proposed
BulletFrame links/layer fields requires the six-owner/four-family affected
scope, including three accepted owners. The [handoff](RE_HANDOFF.md) has the
recovery commands and local archive locations.

## Bullet pool factory and startup use actual ownership (2026-12-03)

Original JP TH128 v1.00a / VC10 RTM: **0x00408450 / 197B** factory and
**0x004081C0 / 247B** startup now reproduce **444B / 22 fields** through
`DebugPoolConstruction.cpp`, actual BulletEntryLifecycle members and actual
ChainElem creation/registration. The complete affected scope passes **13
owners / 1758B / 138 fields**, five cold families. All 13 were already exact;
this replaces their old contexts and adds no duplicate function/byte credit.
[Canonical comparisons](../.analysis/bullet-pool-construction/canonical-results.json),
[affected replay](../.analysis/bullet-pool-construction/canonical-replay.log),
[final probe replay](../.analysis/bullet-pool-construction/final-context-replay.log).

The pool's +0x10 is now a typed entry cursor. Startup sets the last entry's
+0xA2A state to six, giving outer +0x8A780E, then registers calc/draw at
priorities 0x18/0x20. Factory construction invokes all 2001 entry constructors
before clearing the complete 0x8A7FA0-byte pool and assigning its global.
Ordinary new/delete and the actual startup produce the target's EDI startup
receiver and EAX destruction receiver without authored ABI adapters.
[Factory physical review](../.analysis/bullet-item-lifetime/pool-consumers-review.txt),
[startup physical review](../.analysis/bullet-pool-construction/startup-review.txt).

Factory and startup now share one `/GL` TU under the existing factory
`/Ob1 /Oy- /EHsc` profile. Original TU partition remains unknown. Direct
ChainElem allocation, inline SetCallback and RegisterCalc/RegisterDraw express
the full observed initialization. The probe calls real resource/log/register
APIs with dynamic arguments to retain their observed interfaces. It invokes
startup before destroying its receiver; only the two owners in this new
context needed another cold build for that final probe correction. The other
11 cold receipts remain current.

The `eba-create-bullet-mgr` and `ow22-bullet-manager-init` IDs are retained,
with new primary source/symbols. Older EhBatchA/Ow22 definitions remain for
unchanged consumers; neither migrated recipe uses the fabricated EhBatchA
probe. The normal-COFF AnmVm provider and established support profiles remain
in the new 25-TU context. Runtime/product closure is separate from these
complete codegen comparisons.

Useful rejected controls are retained privately: cross-TU startup inlining
gave factory **265B / 17 fields**; moving startup into the factory TU but
retaining short registration helpers gave **192B / 76B** factory/startup.
Direct registration plus generic API callers gives **197B / 247B**. The
generated deletion helper remains **31B**, versus the target's 19B. Explicit
null-check then delete in global release preserves 29B there but does not
specialize this helper; that control was reverted. Keep the 19B fragment
unaccepted and do not repeat these unchanged controls.
[Private observations](../.analysis/bullet-pool-construction/observations.json),
[conditional-delete control](../.analysis/bullet-pool-construction/conditional-delete-observations.json).

## Global pool release: two real 29B owners exact (2026-12-03)

Original JP TH128 v1.00a / VC10 RTM `/GL /EHsc`: bullet release
**0x00408540 / 29B** and item release **0x004285F0 / 29B** reproduce their
complete primary contributions and all **six DIR32/REL32 fields**. New
`DebugPoolRelease.cpp` caches each real pool pointer, checks it, explicitly
destroys it and calls operator delete. The actual pool destructors retain
the target EAX receiver. One new sixteen-TU cold family supplies the real
providers; no accepted executable inputs changed.
[Strict full comparisons](../.analysis/pool-global-release/canonical-results.json),
[cold build and comparison log](../.analysis/pool-global-release/canonical-replay.log).

Ordinary `delete g_pool` emits 28B: load EAX first, save/copy ESI and call
the destructor directly. Caching and explicit destruction generate the
target's 29B sequence: save ESI, load/test ESI, move it into EAX, destroy
and deallocate. Both targets have one call from DebugMenu Update, no external
interior references and three following INT3 bytes.
[Bullet release review](../.analysis/bullet-item-lifetime/pool-consumers-review.txt),
[item release review](../.analysis/bullet-item-lifetime/item-release-review.txt),
[rejected delete-expression owner inventory](../.analysis/pool-global-release/delete-expression-results.json).

The nearby 19B helper at 0x00408520 remains a generated-deletion hypothesis,
not an authored pointer-return body or accepted owner. An ordinary delete
context emits a generic 31B helper with a flags test; the target omits that
test. Actual factory/deletion context is the next useful evidence.
[Target helper span](../.analysis/pool-global-release/bullet-helper-span.txt).

## Bullet entry lifetime from actual members: 137B exact (2026-12-03)

Original JP TH128 v1.00a / VC10 RTM `/GL`: constructor **0x00408120 /
74B** and destructor **0x00408170 / 63B** reproduce their complete owners
and all **four REL32 fields**. Both special-member bodies are empty: actual
VM and timer members generate the target instructions. The changed pool
header requires seven accepted consumers; three cold families compare
**nine owners / 1256B / 110 fields**, preserving those seven matches.
[Canonical comparisons](../.analysis/bullet-item-lifetime/canonical-results.json),
[cold replay](../.analysis/bullet-item-lifetime/canonical-replay.log).

The attested constructor calls AnmVm construction at +8 and +0x4F0, then
initializes 13 timer flags at 0x48 stride and four further flags at +0x1148,
+0x1174, +0x1194 and +0x11A8. `BulletEntryLifecycle` models two real
GuiVmStorage members, 13 timer-bearing rows and those four ZunTimers.
The row's other fields and original type names remain unknown; its reserved
bytes express observed layout, not inserted code padding.
[Constructor and array-callback reference](../.analysis/bullet-item-lifetime/ctor-review.txt).

Reverse member destruction frees/clears +0x99C before +0x4B4, matching all
63 bytes. The older flat BulletItemMini pointer-cleanup body binds both
free calls but has eleven ordinary byte differences: the compiler loads
the second pointer before clearing the first. Actual member ownership fixes
that scheduling without added statements or compiler controls. The flat
definition remains unchanged and is not accepted as this owner's source.
[Flat comparison](../.analysis/bullet-item-lifetime/flat-observations.json),
[member comparison](../.analysis/bullet-item-lifetime/members-build.log),
[destructor physical review](../.analysis/menu-lifecycle/owned-managers-review.txt).

`DebugMenuOwnedPools.hpp` now uses this actual entry type for its 2001-entry
array; size and offsets remain unchanged. Existing construction/deletion
contexts replace the flat provider with this source. AnmVm remains the same
normal-COFF provider and all owner profiles are retained. Only the new
74/63B pair adds exact credit; the seven replayed owners do not.

## Menu construction and ordinary deletion reconciled (2026-12-03)

Original JP TH128 v1.00a / VC10 RTM: real-member construction **0x00410FA0 /
155B**, allocation **0x00411340 / 68B**, nullable release **0x004113B0 / 18B**
and generated scalar deletion **0x00411390 / 18B** reproduce **259B / 13
fields**. Affected destruction retains **860B / 93 fields**. The complete
changed scope is **seven owners / 1119B / 106 fields**, two cold families;
six accepted owners are preserved. Only the 18B generated helper adds exact
credit. Its origin is compiler-generated, excluded from authored totals.
[Canonical results](../.analysis/menu-construction/canonical-results.json),
[cold replay](../.analysis/menu-construction/canonical-replay.log).

`DebugMenuLifecycle` now declares its real constructor and supplies the
allocation/release API. `DebugMenuConstruction.cpp` uses ordinary new/delete;
the destructor and pool owners remain in their prior `/GL /EHsc` TU. The old
DebugMenuAllocation source/header/probe and opaque destruction API are retired.
The existing `ow5-menu-owner-ctor` recipe ID is retained with the new primary
source/symbol. The unused legacy Ow5 constructor definition remains in
OpusWave05 so its other unchanged accepted inputs do not require rebuilding;
it is no longer constructor authority.

The real ThreadInf, three MenuCursors and GuiVmStorage generate the complete
155B constructor, including the ThreadInf vtable and the call to the real
116B AnmVm constructor. The VM TU is explicitly normal COFF, guided by its
existing complete normal-COFF match and observed ECX entry; the owner retains
`/GL`. Source inputs are shared with the real 437B destructor. The generic
caller still exposes the actual registration pointer to retain its stack ABI.
Original TU partition and profiles are not settled by these exact contexts.
[Constructor physical review](../.analysis/menu-lifecycle/ctor-span.txt),
[VM constructor and references](../.analysis/menu-lifecycle/ctor-review.txt).

The private link emits MSVC public `??_GDebugMenuLifecycle@th128@@QAEPAXI@Z`
as one complete 18B primary contribution. Ordinary C++ delete specializes
its flags to one: call the real destructor, deallocate, return the former
object pointer. This exactly reproduces both target REL32 identities and
all ordinary bytes; there is no authored helper body or pointer return.
The fragment previously left as a deleting-helper hypothesis is now backed
by actual compiler emission. It remains unreferenced with medium boundary
confidence; its retention and original class identifiers are not recovered.
[Private complete comparison](../.analysis/menu-construction/complete-compare.log),
[generated owner inventory](../.analysis/menu-construction/primary-owners.json),
[target neighborhood](../.analysis/menu-draw/nearby-span.txt).

Adding the constructor declaration changes the shared header input, so all
three existing destruction owners were cold-replayed as a separate family.
No unrelated OpusWave05 or other accepted contexts were replayed. Normal-COFF
AnmVm constructor credit is unchanged. Runtime/product closure and the
1201/1228B Update and 688/780B Draw frontiers remain separate work.

## Real menu/global-pool destruction: 860B exact (2026-12-03)

Original JP TH128 v1.00a / VC10 RTM `/GL /EHsc`: complete menu destructor
**0x00411100 / 437B**, bullet-pool destructor **0x00408370 / 220B** and
item-pool destructor **0x00428430 / 203B** reproduce all **860B / 93 address
fields**, including the menu's authenticated owner-qualified EH-handler field.
The first two are new exact owners (**657B**); the item owner replaces the
older ItemWave1 placeholder-probe context without additional exact credit.
[Canonical full comparisons](../.analysis/menu-lifecycle/canonical-results.json),
[cold replay](../.analysis/menu-lifecycle/canonical-replay.log).

`DebugMenuLifecycle` uses real ThreadInf at +0x10 and GuiVmStorage at +0x2C8.
Their implicit destruction produces the two-member unwind state, VM extra-data
free/clear at outer +0x774, real ThreadInf vtable store and Stop. Explicit
cached object pointers reproduce GUI/player/bullet/enemy/item/sound destruction
and deallocation. Existing real GUI, player, enemy and sound providers remain
in the context; their own unresolved exactness is not inferred from this owner.
[Menu instructions](../.analysis/menu-debug/loader-review.txt).

The pool views use actual BulletItemMini and IlItemEntry arrays, with the
observed 2001/716 counts and 0x11B8/0xA40 strides. Bullet cleanup calls real
AnmManager resource marking before entry destruction. Item size 0x1CAB24
includes the known counter tail. The target calls the EH vector-destructor
iterator, rather than a hand-written or padded cleanup loop.
[Pool and bullet-entry instructions](../.analysis/menu-lifecycle/owned-managers-review.txt).

The unlink interface must be visible to these array-owning callers as not
introducing C++ unwind cleanup under the selected VC10 `/EHsc` model. A
C-linkage fastcall declaration gives the observed ECX-chain/EDX-entry call
and complete target code. Original language linkage and identifiers remain
hypotheses; absence of owner unwind frames alone does not recover their exact
source spelling. This is an observed out-of-line interface, with no invented
body, register clobber, noinline/nothrow attribute or changed compiler profile.

Bounded private controls isolate that decision:

- Ordinary delete expressions with legacy real-provider views: 440B/45 fields.
- Cached destruction/deallocation: 434B/45 fields; the remaining three bytes
  track bullet/item receiver conventions, not missing member cleanup.
- Real entry-array models with a C++-visible unlink path: menu 435B, pools
  285/268B. Both pools acquire 65B of unwind frame absent from the target.
- The observed C interface with the same real members/providers: complete
  437/220/203B and all 45/25/23 fields pass. The negative controls remain in
  `initial-*`, `cached-*`, `real-pools-*`; final private evidence is
  `complete-pools-compare.log` under `.analysis/menu-lifecycle/`.

Only the new fifteen-TU canonical family was cold-built. No existing source,
shared header or support profile changed; the item recipe moved to this real
primary owner. Old ItemWave1 source and historical results remain untouched.
The earlier allocation/release recipes still use their observed opaque
437B interface and were not silently joined across source-type views. A next
useful exact task is to reconcile the real constructor and consumers, and
let normal C++ deletion test the uncredited 0x00411390 helper hypothesis.

## Debug-menu allocation/release: 86B exact and registration ABI (2026-12-02)

Original JP TH128 v1.00a / VC10 RTM `/GL`: allocation **0x00411340 /
68B** and nullable release **0x004113B0 / 18B** reproduce complete primary
PDB owners and all **seven REL32 fields**, zero differences. Their physical
extents are delimited by RET and twelve/fourteen INT3 bytes. Both remain
unreferenced with medium boundary confidence; exact codegen does not settle
original retention or class hierarchy.
[Canonical full comparisons](../.analysis/menu-allocation/canonical-results.json),
[cold replay](../.analysis/menu-allocation/canonical-replay.log),
[attested instructions and padding](../.analysis/menu-draw/nearby-span.txt).

The factory allocates 0x7C4 bytes, invokes the existing constructor and
registration providers, and destroys/frees the owner when registration
fails. The release wrapper checks null, calls the destruction boundary at
0x00411100, then operator delete. Its stack receiver and RET 4 are observed;
`DestroyDebugMenuOwner` is an API declaration for that boundary, not a new
implementation or a claim about the original member declaration.

A first real-provider context emitted 69B: LTCG moved registration's receiver
into EBX, removed its stack argument, and inserted an ESI save around the
constructor. The generic probe now exposes the actual registration function
pointer through a caller output. This preserves its observed stdcall API,
gives the factory's target ESI allocation, and yields exact 68B. No provider
was replaced with a clobber stub; no profile or register hint changed.
`initial-*` and `registration-abi-build.log` retain the two private results.

Only the new seven-TU family was cold-built. Existing constructor and
registration recipes/headers were unchanged. The 18B fragment at
**0x00411390** destroys/frees an ESI receiver and returns its former address;
a compiler-generated deleting helper is a hypothesis. It is not maintained
or credited: do not invent a pointer return merely to force its bytes.
The next useful dependency is the real **437B destruction body at 0x00411100**.

## Debug-menu draw source and exact callback (2026-12-02)

Original JP TH128 v1.00a / VC10 RTM `/GL`: the registered draw entry
**0x00411BC0 / 10B** matches its entire primary PDB owner and sole REL32
binding to the real drawing source. Its EBX receiver transfer emerges from
actual AsciiAlignedText and AnmDraw providers. The original authored wrapper
versus compiler-generated adapter distinction remains provisional.
[Canonical comparison](../.analysis/menu-draw/canonical-results.json),
[cold replay](../.analysis/menu-draw/canonical-replay.log),
[attested callback](../.analysis/menu-debug/draw-entry-span.txt).

`src/DebugMenuDrawing.cpp/.hpp` now maintains the full **0x004118A0 /
780B** renderer and exhaustive **58-field** target recipe, including all
four local table destinations. The candidate is **688B / 54 observed fields**
and fails the complete-size check; these fields are not a passing target
comparison. The derived source view adds no state to the existing DebugMenu
layout; the original class hierarchy is not established. Target constants
and ten strings were read through attested Ghidra before writing source.
[Strings and constants](../.analysis/menu-debug/draw-data.txt).

The source draws selection/loading/coordinate/enemy-count screens, copies
the center vector into `vm.secondaryPosition` (+0x458), then submits the
pixel-aligned sprite when flags +0x7C0 contain bit 1. The enemy count is read
at manager +0xC0. No shared accepted source/header/profile changed; only the
new 22-TU drawing family required a cold build.

Bounded controls under `.analysis/menu-draw/` explain the remaining debt:

- Ascending case order emits 808B/60 fields and duplicates the sprite call.
  Explicit early returns for loading/count screens leave the owner unchanged.
- Ordering cases by the target's physical blocks (2,1,4,3) produces 688B/54
  fields. It recovers the loading/selection prefix, but merges the selection
  marker and coordinate text calls, color reset, flag test and sprite path
  that the target preserves separately. The target only shares the final
  sprite submission. This is the maintained natural source frontier.
- Giving the title and each case separate vector scopes leaves 688B unchanged.
  Do not repeat these controls or add padding, clobbers or register constraints.

The four snapshots are `initial-*`, `early-return-*`, `physical-order-*` and
`scoped-vector-*`. The actual same-game AlignedTextDraw debug owners supplied
return/control-flow hypotheses only; their different addresses and layouts
were not substituted for this target. Further progress needs evidence for
source expression/context differences that explain the partial tail merge.

## Debug-menu draw: complete owned table and next providers (2026-12-02)

Original JP TH128 v1.00a, target-only review: **0x004118A0..0x00411BAB**
is a **780B** draw owner: 763 instruction bytes through RET at 0x00411B9A,
one NOP at 0x00411B9B, and four DWORD switch destinations at
0x00411B9C. The indirect jump at 0x004118DA indexes states 1..4 to
**0x00411944 / 0x004118E1 / 0x00411AE1 / 0x00411A98**. Pseudo-disassembly
prints the table as instructions; those lines are data, not additional
control flow. There is no external interior reference, four following INT3
bytes, and the sole incoming call is from the draw adapter at 0x00411BC3.
[Attested full span](../.analysis/menu-debug/draw-span.txt),
[successful query](../.analysis/menu-debug/draw-span-corrected-query.log).

The body reads its menu receiver from EBX and returns one. Its text calls
at 0x00401900 already map to maintained `AsciiAlignedText::CreateAlignedTextF`
(108B); the EDI pointer to a four-byte local is the returned AsciiTextId
storage. The other rendering call at 0x0045F5D0 maps to maintained
`AnmDrawLeaf::PixelAlignedSprite` (52B). Use these real providers when
reconstructing the draw body and its 10B registered adapter; do not invent
register-constrained declarations. No source, compiler comparison or exact
credit was added for drawing in this review. The query syntax is
`review_span START END`, with an inclusive ending address.

## Debug-menu loader: complete 109B match (2026-12-02)

Original JP TH128 v1.00a / VC10 RTM `/GL`: **0x004112D0 / 109B**
now reproduces its full physical owner and all **ten DIR32/REL32 fields**.
The natural source in `src/DebugMenuLoad.cpp` joins actual player/bullet/item
factory implementations from EhBatchA, actual GuiConstruction, and the real
MenuCursor provider. The target's otherwise unexplained saved EDI emerges
from this compiled context without register hints or dummy clobbers.
[Canonical full comparison](../.analysis/menu-debug/canonical-load-results.json),
[cold replay](../.analysis/menu-debug/canonical-load-replay.log),
[target instructions and references](../.analysis/menu-debug/loader-review.txt).

The body snapshots the menu pointer, creates player, bullet, item and text
managers, loads the selected ECL filename into the enemy manager, creates
GUI state, copies the script subroutine count into the third cursor, moves
it +1 then -1, restores menu state 1 and returns zero. The text/enemy create
calls remain opaque reviewed boundaries; this exact owner does not establish
their bodies or native product closure. The historical EhBatchA name
`LaserMgr` at 0x00428500 describes this item-pool-sized allocation; it is
retained as a source symbol, not new evidence of its gameplay identity.

Only this new 27-TU canonical family was cold-built. Existing DebugMenu
recipes do not include the new loader TU and their executable inputs were
unchanged. Neither the legacy EhBatchA probe's placeholder constructors nor
the enemy-spawn placeholder probe was included. The earlier 1201/1228B
Update frontier and its cursor-branch deficit remain unchanged. The draw
owner at 0x004118A0 / 780B, including its table, is the next independent
scope; its callback is at 0x00411BC0 / 10B.

## Debug ECL menu: typed source and two exact entries (2026-12-02)

Original JP TH128 v1.00a / VC10 RTM `/GL`: the menu calc adapter
**0x00411BB0 / 5B** and load-thread entry **0x004112C0 / 8B** reproduce
complete PDB owners and their sole REL32 identities. The real menu update
**0x004113D0 / 1228B** now has maintained source, but emits **1201B** and
is rejected by the complete-owner size check. Its 77 observed address fields
are not an exhaustive passing comparison. No exact credit belongs to Update
or to the opaque load body at 0x004112D0.
[Canonical comparisons](../.analysis/menu-debug/canonical-results.json),
[cold build](../.analysis/menu-debug/canonical-replay.log),
[post-registration comparison](../.analysis/menu-debug/canonical-compare.log).

The update enumerates `../../data/*.ecl`, manages three cursors, destroys
and reloads managers through a worker, starts a selected enemy subroutine,
and handles gameplay escape back to selection. Target observations establish
ThreadInf at +0x10, state +0x30, cursors +0x3C/+0x114/+0x1EC, actual AnmVm
at +0x2C8 and a separate 20-byte tail at +0x7B0. The older constructor's
raw VM-sized range does not establish an alternative AnmVm size. Existing
constructor inputs and accepted contexts were left unchanged.
[Full 1228B physical review](../.analysis/menu-debug/owner-span.txt),
[constant reads](../.analysis/menu-debug/constants.txt).

The thread entry calls the 109B loader, returns zero, and ends in plain
RET. The maintained declaration therefore uses cdecl with no arguments;
its explicit cast at the generic ThreadInf API records the observed ABI
boundary. Native thread-entry contract closure remains open. The calc
adapter is the registered fastcall callback whose sole body is a jump to
Update. Both have no external interior entry; the following eight/eleven
INT3 bytes are outside their owners.
[Thread entry](../.analysis/menu-debug/thread-entry-span.txt),
[calc entry](../.analysis/menu-debug/calc-entry-span.txt).

Bounded source controls, all retaining the existing per-provider profiles:

- Initial full source emits 1217B. The constant mode argument specializes
  its setter; a generic caller with dynamic mode restores the target call.
- Forwarding the real cursor setter's result and moving the file counter
  initialization before FindFirstFile produces 1201B. The remaining 27-byte
  size deficit corresponds to three merged zero-result cursor leaves
  (7/10/10B). The target preserves distinct positive-count and zero-count
  stores. This does not prove those are the only ordinary differences.
- Consuming actual generic API results and exposing the input's first
  DWORD through a typed overlapping view leaves 1201B. These controls do
  not justify compiler barriers, clobber stand-ins or padding.

Snapshots and complete observations are under `.analysis/menu-debug/`:
`initial-*`, `generic-return-*`, `observable-api-*`. The new 24-TU family
uses real ActorControl, PlayerOptions, ANM, cursor, thread, input, spawn and
mode providers. It excludes the older enemy-spawn probe's placeholder bodies.
No existing executable input changed; only the three new owners needed a
cold build. The neighboring **0x00411100 / 437B is destruction**, whereas
**0x004112D0 / 109B is loading**; do not conflate them. Draw at 0x004118A0
owns tables separately from this update.

## Target

- `resources/th128.exe` is the original Japanese v1.00a: 752,640 bytes,
  SHA-256 `ba515750…767d4`, PE timestamp 2010-08-03T04:56:54Z, image base
  `0x00400000`, entry `0x0047460E`, relocations stripped, four sections
  (`.text`, `.rdata`, `.data`, `.rsrc`). The pinned thcrap database lists this
  digest as `th128 v1.00a (original)`.
- The same installation's `th128_CN.exe` (SHA-256 `f51af65e…`) is the
  Chinese patch and `custom.exe` is the separate configuration tool
  (`th128_custom`). Neither is a target.
- Imports: `d3d9`, `d3dx9_42` (17 functions), `DINPUT8`, `DSOUND`, `WINMM`,
  `KERNEL32`, `USER32`, `GDI32`, `ole32`. There is no CRT DLL import, so the
  CRT is linked statically (`/MT`, `libcmt.lib`). `d3dx9_42` is the D3DX runtime
  of the August 2009 DirectX SDK; the exact SDK import libraries are open
  until product closure.

## Toolchain

- PE linker 10.0. Decoded Rich records (product id / build / count):

  | Product | Build | Count | Reading |
  | --- | --- | --- | --- |
  | 170 | 30319 | 134 | VC10 C (largely static CRT) |
  | 171 | 30319 | 48 | VC10 normal C++ |
  | 175 | 30319 | 56 | VC10 LTCG C++ (`/GL`) |
  | 158 | 30319 | 43 | VC10 MASM (CRT assembly) |
  | 154 | 30319 | 1 | VC10 cvtres |
  | 157 | 30319 | 1 | VC10 linker |
  | 1 | 0 | 181 | imported symbols |
  | 147 | 30729 | 12 | VC9 SP1 import-library records |
  | 131 | 30729 | 4 | VC9 SP1 C objects from a linked library |
  | 110, 123 | 50727 | 1, 2 | VC8 library records |
  | 93, 95 | 4035 | 5, 2 | older library records |
  | 152 | 20115 | 1 | unidentified |

  The product-id readings are the conventional mapping and are a hypothesis;
  the build numbers are direct observations. Which library supplies the
  30729/50727/4035 records (most likely the DirectX SDK) is open.
- `archaic-msvc/msvc1000` at `f8977e2c` reports cl `16.00.30319.01`, link
  `10.00.30319.01`, cvtres `10.00.30319.01` and RC `6.1.7600.16385`, matching
  the build-30319 records. SP1 (build 40219) does not match.
- VC10 `/GL` objects start with `00 00 FF FF 01 00 4C 01`; normal objects
  start with the i386 COFF machine `4C 01`.
- **cvtres needs `MSVCR100_CLR0400.dll`.** The payload omits it and the linker
  reports `LNK1123: failure during conversion to COFF` for every `.res` input.
  Copying the prefix's own `msvcr100.dll` to that name fixes it;
  `verify-toolchain.py --execute` does this inside the TH128 prefix.
- The full headless smoke (normal C and C++, `/GL` C++, RC, cvtres, `/LTCG`
  PE link with MAP and PDB, Capstone-decoded linked extent) passes on Wine 9.0
  with the TH11 Oracle scripts ported to VC10.

## AnmVm effect callbacks

A function table in `.data` around `0x004B1E9C` holds AnmVm effect start
and update callbacks with fixed `__fastcall (AnmVm *vm, const float *position)`
signatures, so LTCG cannot change them. `StartAnmVmEffect06` (`0x00412C80`)
is exact as normal COFF. It allocates 0x2C bytes into `vm->extraData`
(+0x4AC, which `~AnmVm` frees) and copies the screen position into
`vm->position` (+0x464) by **vector struct assignment**: per-component float
copies compile to `FLD`/`FSTP`, the original's integer `MOV`s need a struct
copy. `ZunTimer::Initialize` remains inline in the header; this callback
uses the local `ResetEffectTimer` helper because the shared `Reset()` is
now an out-of-line owner.

## Laser classes

`LaserDataInf` (vtable `0x004A2BB4`) is the base of `LaserLineInf`
(`0x004A2C1C`), `LaserCurveInf` (`0x004A2C84`), `LaserInfiniteInf`
(`0x004A2CEC`) and `LaserBeamInf` (`0x004A2D54`). It has 24 virtual slots
and no virtual destructor. Its defaults are exact as normal COFF; their
`RET n` sizes fix every slot's stack argument count (slot 8 takes five
arguments, slot 9 four, slot 10 six, slot 11 four). Slot 6 unlinks the laser
from a doubly linked list (prev +4, next +8). The defaults are laid out in a
different order from the slots (9, 10, 8, 11, 7 after slot 6), so the
original defines them in another order. Derived kinds override most slots with 60–2,400-byte methods; slot 0 of each
kind computes a point along the laser through a polar helper at 0x00432E20.
The target helper uses x87 FSINCOS, which VC10 does not naturally emit from
C. A previous source version used inline assembly to reproduce the 32-byte
target body, but that violated the project's natural C/C++ requirement. The
inline assembly has been removed: ZunVec3::SetPolarXY now uses ordinary C++
cos/sin calls. Its exact ledger claim was withdrawn and the owner is again a
codegen frontier. Do not reintroduce inline assembly just to recover the old
match percentage. The four slot-0 methods remain frontiers too; the original
loads the point before adding position, while the current compiler variants
load position first.

`LaserInfiniteInf::Slot01` (`0x0042EEB0`) runs the laser's timed commands:
an 18-entry table of 0x2C-byte records at +0x61C indexed by +0x594 (type
+0x20, value +0x10, an `immediate` word +0x24 that bypasses the busy flag at
+0x598). The source reproduces every operation and the layout, but VC10
keeps the index in `ESI` across the mode-bitfield store, while the original
re-reads it (`INC [ecx+0x594]` in the bitfield arms, loop test from memory).
Per-case increments and `continue` arms compile to the same code as one
increment after the switch.

## Script resource registry

`SptResourceInf` (vtable `0x004A26DC`) is the base of `EclResourceInf`
(`0x004A2720`): slot 0 `Load` (`0x004703F0`, 538 bytes) is shared, slot 1
`LoadIncludes` is overridden. `Load` validates a SCPT (`0x54504353`)
version-1 file, records it in `files[32]` (+0x0C), and merges its subs into
a name-sorted `{name, code}` table at +0x8C (realloc by `malloc`/`memcpy`/
`free`, insertion with inline `strcmp`). The source reproduces its size,
flow and block layout; two separate `if` checks are needed for the failure
block to sit inline after the magic test. Register assignment still differs.

## Window procedure

`WindowProc` (`0x00454420`, 420 bytes) is exact as normal COFF. Fixed
Windows callbacks are good large targets because LTCG cannot change their
convention. Two source shapes mattered: `WM_SIZE` tests `wParam` with a
nested `switch` (`MOV EAX, EDI; SUB EAX, 2; JNE`), not `==`, and the
`WM_SETCURSOR` branch tests `!g_CursorAlwaysVisible` first. Globals touched:
`0x004D33F8` (game flags: bit 7 quit), `0x004D59A8` (window flags),
`0x004D397C`/`0x004D3980` (activation), `0x004D2F7C` (cursor always shown);
names are provisional.

`CreateGameWindow` (`0x00455320`, 566 bytes) reproduces every instruction
when `WNDCLASSA` is cleared with `memset` (a `{0}` initializer schedules
`XOR ESI, ESI` before `PUSH 4`). Two differences remain: the original frame
is `0x30` with the class at `[ebp-0x2C]` (ours `0x28`/`[ebp-0x28]`, so two
4-byte slots are unaccounted for) and `EBX`/`EDI` hold the instance and the
frame-size constants the other way round. Declaring `width`/`height`/
`window` at the top in any order did not change either. The window mode is
a 2-bit field at bits 2–3 of `0x004D59A8`; mode 0 is the 640×480
`WS_POPUP` fullscreen window, modes 1–3 are framed 640/960/1280 windows.

## Archive reader chain

Historical compiler trials below predate the 2026-12-02 decoder and decryptor
recoveries. The later sections “LZSS decoder recovered without address escape”
and “Archive block decryptor recovered” contain their canonical exact results;
the failed models below remain useful history, not current blockers.

`ReadHeader` (`0x0044F9A0`), `ReadEntry` (`0x0044F7D0`) and `DecryptBlocks`
(`0x00469A00`) are now real source in one archive link context, so their
LTCG conventions come from real callers. Open, Close, `~Archive`, the entry
constructor/destructor and the directory parser stay exact there. The LZSS
decoder (`src/Lzss.cpp`) is real too, so the probe no longer holds any
placeholder code; it only adds caller shapes from the replay and score
loaders and the cipher key table.

- **LZSS convention.** The original decoder is a plain `__stdcall` with all
  four arguments on the stack. In every context tried, VC10 `/GL` instead
  moves `size` into `EAX` (`RET 0xC`, exactly TH11's observed convention)
  unless the function's address escapes; with `g_ProbeDecoder =
  DecompressLzss` it keeps the original convention. Whether the original
  really takes the address somewhere is unverified. `int cached` (not
  `unsigned char`), the `>= packedSize` fetch test and a nested allocation
  check are required; what remains is stack-slot assignment for the history
  position and the 13/4-bit accumulators (435 vs 443 bytes).

- **Cipher convention.** VC10 passes the key in `AL` like the original only
  when `size` is modified in place (`size -= (size & 1) + tail;` and the
  loop counts `size` down). With a separate `remaining` variable LTCG also
  moved `size` into `ECX`; putting the key first moved `size` into `EAX`.
  The remaining difference is stack-slot assignment: the original keeps
  `length` in `[ebp-4]` and the tail in the `size` slot (54 differing
  instructions, 273 vs 274 bytes).
- **ReadHeader.** Header magic `THA1`; the three header words are unmasked
  by `-123456789`, `-987654321` and `-135792468`. Every call site matches,
  including both cipher calls and the LZSS call; VC10 still prefers the
  listing offset over the packed size for `EDI`/`EBX` (396 vs 384 bytes).
  Top-of-function C89 declarations and `int` types did not change that.
- **ReadEntry.** `this` is passed on the stack (`RET 0xC`), as in the
  original. The cipher parameters are `g_ArchiveCipherKeys[sum % 8]` at
  `0x004B1200` (12-byte records: key, step, block, limit), where `sum` is the
  byte sum of the entry name. The original lays the found block directly
  after the search loop; `continue`/nested-`if` forms both put it after the
  error path, and an indexed `entries[i]` loop changed the convention.

## Historical AnmVm reconstruction notes (2026-11-24, superseded totals)

> [!NOTE]
> The counts in this section (`95 exact overall`, `16 exact ANM owners`, and the
> `ResolveAnmVmId` 23-byte frontier) are from the 2026-11-24 snapshot prior to
> Phases 0–2. Current totals (`303 exact overall`, `17,121 exact bytes`, and
> exact 21-byte `ResolveAnmVmId` via `struct AnmId`) are tracked in
> `docs/PROGRESS.md`, `docs/RE_HANDOFF.md`, and the 2026-11-25 VC10 `/GL`
> section below. The `AnmVm::Update` opcode and geometry findings below remain
> valid reference notes.

### Main update owner

AnmVm::Update starts at 0x00459D90 and owns 13,604 target bytes
(through 0x0045D2B3). It has a source mapping to src/AnmVmScript.cpp,
but no accepted exact replay. The current C++ covers the early exits,
game-speed save/restore, script update gate, continuous angle/scale/texture
motion, view texture-rectangle refresh, render-state synchronization,
transitions, custom geometry, callback and timer advancement. It is still a
partial reconstruction of the large target function; branch ordering,
missing paths and side effects require further target comparison. The latest
selected VC10 `/GL` candidate owns 13,764 bytes versus the 13,604-byte target
contribution (160 bytes larger), with 284 direct calls versus the target's
286. This is a useful frontier measurement, not an exact replay.

Opcode 40 now selects the UI/world RNG in separate branches and keeps integer
operand resolution inside each branch, matching the target's two resolver
call sites. Opcode 41 uses the exact `Rng::GetFloat(float scale)` leaf at
`0x0040D130` with the same UI/world selection. Opcodes 17 and 27 share the
same float-result store as opcodes 42..46, reproducing the target's single
destination-resolution block; opcode 47 uses `AddAngles(angle, 0)` as the
target does. The opcode-113 view transition preserves the target's three
`NormalizeAngle` calls, including the normalized zero terms, and the mode-13
and mode-14 geometry paths retain their separate normalization call sites.
The Update transition-reset call at `0x00406F80` is not a direct
`ZunTimer::Reset`: it receives the transition/view owner and resets the timer
embedded at owner `+0x30`. `ResetTransitionTimer(void *)` now reproduces that
52-byte helper exactly, including lazy initialization, the `g_TimeScale`
pointer relocation, and the final `previous = -1` store. Opcodes 56, 100 and
59 share this owner-relative helper; the standalone timer reset remains a
distinct operation. Texture-offset opcodes 107 and 108 use a second exact
52-byte helper, `ResetScalarTransitionTimer(void *)` at `0x0040CEA0`, which
resets the timer at owner `+0x10`; the target and candidate both retain its two
call edges for the X/Y scalar transitions. Opcode 113 has a third, byte-identical
52-byte owner-relative helper copy, `ResetViewTransitionTimer(void *)` at
`0x0045DAD0`, also using owner `+0x10`; it remains a separate function and
preserves the view-transition call edge. The four Update-owned timer-frame
writes also use a separate exact 61-byte `SetUpdateTimerCurrent` copy at
`0x00403280`, distinct from `ZunTimer::SetCurrent` at `0x00403240`; all four
call edges now match the target. The historical VM-id lookup experiment used
an unused-ECX fastcall shim and left a 23-byte wrapper. That shim has been
removed; the native `AnmId`
member and its canonical replay are described in
[the current ID/child finding](#anm-child-creation-and-native-id-lookup-2026-11-26).
Opcode 45 is `acos`, confirmed by the target's `__CIacos` call; the source now
uses `acos` rather than `asin`. The latest targeted `AnmVm::Update` linked
build is 13,628 bytes against the 13,604-byte target (3,721 vs 3,769 decoded
instructions; 286 vs 289 calls, with 283 vs 286 direct). Opcode 40 now keeps
both target `Rng::GetU32` callsites, and opcode 102 keeps both target
`BindAnmFile` callsites; each count is exact. The remaining three direct-call
difference is the target's five `SpawnChildVm` callsites versus two candidate
calls: LTCG folds the four list-mode-only opcodes (88, 91, 90 and 92) into one
shared natural-C++ call. `SpawnChildVmAtPosition` remains two calls on both
sides. The candidate also has one fewer `ResolveFloatOperandAddress` call and
one extra `ResolveIntegerOperandAddress` call. Its random-float call resolves
to the exact 52-byte `Rng::GetFloat(float scale)` leaf at `0x0040D130` (the
target inventory names this overload `Rng::GetFloatScaled`), so that call is
not an outstanding mismatch. `Rng::GetU32` is also an exact 149-byte natural-C++
leaf with all eight reviewed relocation fields matching; its canonical unit
is `rng-get-u32`. The `SpawnChildVm` helper itself is currently
252 bytes versus the 263-byte target; its EAX resource/stack-owner ABI remains
a separate natural-C++ frontier.
The view-corner helpers now preserve the target's anchor-3 no-write behavior
for modes 0 and 2/3. Their parent translations also retain per-corner x87
operand order and intermediate float stores; the non-rotated paths perform
the target's transient parent-Z additions before restoring the child center Z.
LTCG measurement frontiers remain larger in the target because its helper
call sites use a private register convention that the natural C++ probe does
not reproduce: mode 0 is 834/1209 bytes, mode 2/3 is 799/1020 bytes, and mode
1 is 537/623 bytes. These are measurements, not exact replays.
The effect-10 geometry path now keeps the signed particle count and the
mode-specific evaluation order. Mode 9 loads the raw start angle before the
count-minus-one conversion, computes the double-constant 2π step, initializes
V, then computes the integer V step. Modes 13/14 normalize their initial angle
before the count-minus-one conversion and compute their angle/V steps before
center accumulation; mode 14 then replaces the angle after local-center
composition but before parent-center composition. The ring and strip loops
advance a natural vertex cursor; the ring closes by copying the first pair to
the cursor left by the loop. Zero and negative counts still execute the
target's divisor operations before the loop test. No assembly or padding is
used. The Update-specific
`SetPolarForUpdate` leaf at `0x0045E010` remains a natural-C++ codegen frontier:
the target uses x87 `FSINCOS`, while the source uses ordinary `cos`/`sin` calls.
Do not introduce inline assembly to force that leaf. The four operand resolver
call counts now match the target: 93 float source,
82 integer source, 12 float destination and 13 integer destination calls.
The per-frame `stateFlags & 0x20` view refresh performs coordinate normalization
inline; only opcode 98 calls the separate `NormalizeAnmCoordinates` helper
four times. The boss remains unclassified until its complete owner and
linkage set replay with zero differences.

The color-vector cubic path is tracked separately by
`anm-vm-interpolate-color-vector-linked`. Its mode-8 source now rounds the
normalized time through a float and materializes the twelve individually
converted Hermite terms in basis-major order (h11, h10, h01, h00), matching
the target's conversion call order. The selected owner is currently 719 bytes versus the 721-byte target; its
remaining differences include x87 coefficient scheduling, stack layout,
register allocation and the target's internal register ABI. This is source
progress, not an exact helper.

The easing dispatcher `EaseTransition` at `0x0046B190` is tracked separately
by `anm-vm-transition-easing-linked`. Its LTCG candidate owns the complete
728-byte contribution and all 35 absolute fields (the jump-table pointer,
16 handler entries and floating-point constants) are mapped. The natural C++
mutation order for cubic and quartic easing now reproduces the target x87
operand forms. The selected linked-function replay reports `exact` with zero
normalized byte differences. The normal-COFF view has a different extent and
calling convention; the linked caller context is the relevant replay.

Useful evidence:
- .analysis/anm-vm-update-target.txt — target Ghidra decompilation
- .analysis/anm-vm-update-full.asm and
  .analysis/anm-vm-update-boss.asm — target instruction evidence
- .analysis/anm-vm-update-helpers.txt and
  .analysis/anm-vm-update-leaves.txt — related helper decompilations

### Operand resolution

All four `AnmVm::Resolve*Operand*` owners now have complete pinned VC10
`/GL` linked-PE replays. `ResolveFloatOperand` uses the target conversion
helper for the encoded float operand and calls the scaled signed-random leaf
for operand 10010. The integer resolver uses the same runtime conversion
helper for float-backed integer slots and selects the VM's world/UI RNG for
operand 10022. The two address resolvers preserve their target pointer-return
semantics and local switch tables.

`ResolveIntegerOperand` owns a 211-byte contribution containing a 12-entry
DIR32 jump table at +0x8C and a 23-byte byte dispatch table at +0xBC. The
latter is explicitly declared as an inline data span in the linked Oracle;
those bytes are excluded from instruction decoding but remain in the complete
owner and are compared raw. All 19 relocation fields and all remaining bytes
replay with zero differences. This is a compiler-generated table in natural
C++ output, not embedded assembly or padding.

### Coordinate normalization helper

`NormalizeAnmCoordinates` at `0x00459D50` is now exact as a 52-byte
linked-PE owner. Its standalone normal-COFF ABI did not match the target, so
the accepted replay includes the real `AnmVm::Update` caller in the VC10 LTCG
context. The target uses ECX for the output pointer and EAX for the input
pointer; the two DIR32 constants resolve to the 640- and 480-pixel scale
constants at `0x004A65C8` and `0x004A65C0`. Both relocation fields and all
remaining bytes replay with zero differences. The function divides X by 640
and Y by 480, then clamps negative results to zero without an upper clamp.

### Related source files

- src/AnmVmScript.cpp: wait handling, a large opcode switch, instruction
  advancement, view-corner construction and texture-rectangle updates. Check
  opcode operands, frame gates, script-address advancement and side effects
  against the target; presence of a case is not proof of parity.
- src/AnmVmTransitions.cpp: transition setup and interpolation for
  position, scale, colors, effect state and scalar/vector modes. Modes 7/17
  were corrected to use raw additive accumulation where the target does.
  This file has not been accepted as an exact owner.
- src/AnmVmEffects.cpp: render-state synchronization, world-matrix
  generation, sprite batching, projected/world fog, primitive modes and
  effect 10. UpdateWorldMatrix(..., true) models the anchor-adjusted
  path at 0x00460DD0; false models the matrix-copy/translation-add
  path at 0x004609C0. Keep those paths distinct and verify both before
  making exactness claims.
- src/AnmVmOperands.cpp: the four operand resolver owners above are exact;
  keep any adjacent helper or future edits separate and replay affected owners.
- src/AnmVmResource.cpp: `NormalizeAnmCoordinates` at 0x00459D50 is exact
  only in the recorded `AnmVm::Update` LTCG caller context; adjacent resource
  helpers remain separate frontiers.
- src/AnmManager.cpp contains manager support. Check its ledger rows individually.

The renderer's draw dispatcher is separate from the per-VM update routine.
Do not infer that an implemented render mode, a successful per-file compile,
or a source mapping means the full VM owner is exact. Use the canonical
ledger and accepted replay receipts as the authority.

## Origin review

All 1,378 candidates left after the archive scan were reviewed from TH128
bytes, call graph, globals, strings and vtables (`.analysis/origin-review/`
holds the private evidence). Results:

| Evidence id | Rows | Reading |
| --- | ---: | --- |
| `game-band-origin-sweep` | 1,177 | Authored game code. High with game callers/callees, globals, strings or a game vtable slot; medium for unreferenced copies |
| `crt-tail-archive-multihit` | 63 | CRT code whose masked bytes match several archive placements or have too few fixed bytes for the strict scan |
| `vc10-eh-funclet-review` | 57 | Unwind funclets after the CRT |
| `vc10-stl-header-instantiation` | 16 | `std::string` and allocator code from VC10 headers (`library`) |
| `vc10-special-member-review` | 14 | Scalar deleting destructors (`compiler_generated`) |
| `vc10-math-wrapper-review` | 12 | Out-of-line float `math.h` wrappers (`cosf`, `sinf`, `sqrtf`, ...) |
| `crt-tail-archive-extent-review` | 3 | Archive matches whose Ghidra extent overruns (`_floor`, `__CIatan2`, inside `__cos_default`) |
| `vc10-import-thunk-review`, `vc10-dynamic-init-tail-review` | 2 | `RtlUnwind` stub; one atexit-registering initializer |
| `d3dx-header-candidate-review` | 21 | **Open:** bodies identical to `d3dx9math.inl` vector helpers; a game vector type would compile the same |
| `ltcg-entry-adapter-review` | 12 | **Open:** 10-byte `PUSH r; MOV r, ECX; CALL body; RET` callback entries; authored static callbacks or linker-made adapters |
| `boundary-review-new-function` | 16 | **Open:** later-added candidate rows whose origin has not yet been settled |

Six tiny game vtable slots (`0x004144A0`, `0x004144B0`, `0x004144D0`,
`0x00414680`, `0x00429A00`, `0x00450FD0`) also match tiny library bodies by
chance and stay authored. The historical origin sweep left 34 rows open at that time. The current
canonical origin ledger has 49 pending rows: 21 D3DX candidates, 12 adapter
candidates and 16 later-added boundary-review candidates. Use
config/function-origins.csv as the current authority; the private
.analysis/origin-review/NOTES.md records the earlier snapshot.

## Pbg archive directory

The THA1 directory is a `new[]` array of 16-byte entries (name, offset,
size, reserved). A cold `/GL` probe with `new Entry[n]`/`delete[]`
reproduces the out-of-line entry constructor (`0x0044FD20`, `mov eax, ecx;
mov [eax], 0; ret`) and destructor (`0x0044FCB0`) byte for byte, because the
vector iterators take their addresses; both are exact.

The same probe explains the 10-byte `PUSH r; MOV r, ECX; CALL body; RET`
entries the origin review left open: `0x0044F5E0` is a `thiscall`
destructor whose whole body is a call to the archive `Close` (`0x0044F730`,
private `ESI` receiver), with its address passed to an array destructor
iterator. These look like authored one-line wrappers around private-
convention bodies rather than linker artifacts; `~Archive` reproduces
exactly that way.

`Archive::Close` (`0x0044F730`) is exact with two source facts worth reusing:

- **Include `<new>`.** Without a declaration of `operator delete[]`, VC10
  lowers `delete[]` to scalar `operator delete` (`??3`); the original calls
  `??_V` (`0x00473A61`). The same applies to `new[]` (`??_U`, `0x004725A4`).
- **The release logger is not LTCG.** `DebugPrint` (`0x0044FD30`) is an empty
  varargs function; under `/GL` the compiler drops the constant format
  argument at call sites, while the original still pushes it. Building the
  logger as normal COFF reproduces the calls.
- `Archive::Open` (`0x0044F5F0`) is exact with `this` in `EAX` and the name
  in `EBX`, chosen by LTCG. It depends on its callee `ReadHeader` having the
  original's private `ESI` receiver and stack filename, which the real
  reader now provides; early placeholder readers moved the call to
  `EDX`/stack-`this` and even changed Open's own convention.
- `ParseArchiveDirectory` (`0x0044FB20`) is a `__stdcall` free function with
  a C++ EH frame (`/EHsc`). Its `__ehhandler$` DIR32 binds through the MAP
  `Static symbols` section with `eh_static = true`; the target handler is
  `0x0049910B` and its unwind funclet `0x00499100` frees the half-built
  array with `operator delete[]`.
- The original source file is `src\\pack\\_ArcMngr.cpp` (a trace string at
  `0x004A472C` names line 113, `ResFile`).
- Null stores follow the original statement order: `name` is cleared both
  inside and after its free, `entries = NULL` after the `delete[]` block, and
  `file = NULL; count = 0;` last.

## Boundary review and inventory closure

A second pass reviewed every remaining boundary and every uninventoried
`.text` span from TH128 bytes (Capstone recursive descent plus raw scans of
every call, jump and dword for references; private evidence in
`.analysis/boundary-review/`). The inventory grew from 2,221 to 3,516 rows:

- **Existing rows.** 1,409 reviewed as exact extents (`bdesc-exact`, or
  `bdesc-exact-weak` when unreferenced); 116 extents corrected
  (`bdesc-extent-correction`), mostly trailing jump/index tables, plus four
  missing code blocks (`0x0046B190` +718 bytes, `0x00424B80` +1,057 bytes,
  `0x004653F0`, `0x00453050`) and three CRT shrinks (`_floor` at
  `0x0048FDF0` now ends at `0x0048FF10`); 40 rows that start inside another
  function (switch arms, SEH blocks, catch blocks) were removed; the rest
  stay provisional (`bdesc-open`, all CRT).
- **New rows.** 1,335 functions: 1,038 in the game band (113 referenced,
  mostly callbacks passed as address immediates; 925 unreferenced but cleanly
  delimited dead copies), 182 import stubs, and CRT/EH-tail code. A raw scan
  found only chance hits for the unreferenced ones.
- **Origin of new rows.** The library scan placed 51 more rows in libcmt/
  libcpmt; game-band rows are `authored_game` (medium,
  `game-band-origin-sweep-new-rows`); 50 rows after `0x00499000` are EH
  handler stubs, dynamic initializers and atexit destructors
  (`compiler_generated`, `vc10-eh-tail-new-rows`); import stubs are
  `import_thunk`. 16 CRT-band rows remain open.
- Every game-band byte is now accounted for: the leftover gap spans are
  switch arms, alignment fillers, jump tables, the DirectInput data block and
  padding.

## Ported infrastructure

The Oracle, receipt, LTCG-link and Ghidra scripts come from the TH11
reconstruction (VC9 RTM, also LTCG-heavy) with VC10 paths and names. The
synthetic Oracle suites (8 normal-COFF and 27 linked-PE cases) pass
unchanged. The TH11 EH-static negative test was dropped because it is bound to
real TH11 units; recreate an equivalent once TH128 has an owner with a
compiler-generated EH handler.

## First exact unit

`SetTimeScale` (`0x00407310`, 16 bytes) stores its float argument in the
global at `0x004B6F58`, which about 40 sites read; the name is provisional
and no direct caller reference was found. A cold `/TP /O2 /Oy- /Gy /MT /GL`
linked context reproduces it with its single DIR32 field and zero byte
differences. Without `/Oy-` VC10 omits the `PUSH EBP; MOV EBP, ESP` frame and
the contribution no longer has the target size, so the Oracle rejects it.
Most small game leaves near it keep the frame pointer too, which makes `/Oy-`
the working default hypothesis for game code.

## LTCG private conventions

`ZunTimerModulo` (`0x00402B20`, 16 bytes) returns the count at +4 modulo a
stack divisor, with the object in `EAX` and `RET 4`. Declared plain
(`__cdecl`), VC10 `/GL` already moved the object into `EAX` but left the
divisor caller-popped (`RET`, `ADD ESP, 8`). Declared `__stdcall`, the same
link moves the first pointer argument into `EAX` and keeps callee cleanup,
reproducing the target exactly. The probe in `probes/zun-timer-context.cpp`
calls it twice with independent inputs so the convention is not anchored to
one caller. Expect the same `__stdcall` reading for the many small
`EAX`-receiver `RET n` leaves. The five `ECX`-receiver timer comparisons (`<` `0x00402C40`, `<=`
`0x00407130`, `>=` `0x004073B0`, `==` `0x00407E70`, `>` `0x00410CD0`) are
ordinary out-of-line `bool` `__thiscall` members: VC10 keeps `ECX`, emits
`XOR EAX, EAX; CMP; SETcc AL` and `RET 4`. They are separate functions rather
than one folded body, consistent with distinct operators.

The AnmVm float-pair setters (`0x00402B60`, `0x00402C00`, `0x00402C20`,
`0x00407020`, `0x00407040`) follow the same `__stdcall` + `EAX` rule. Source
order `flags |= 8` before the stores reproduces VC10's schedule, which loads
the first float, ORs the dirty bit at +0x4B0, then stores.

The ZunTimer field names beyond +4 come from adjacent games and remain a
hypothesis.

## Angle helpers

`NormalizeAngle` (`0x0046A700`, 133 call sites) and `AddAngles`
(`0x0046A660`) are exact as normal COFF `__stdcall` functions with TH11's
source shape: float-rounded pi and two pi stored as doubles (`0x004A6580`,
`0x004A6578`), `-pi` folded to `0x004A65B8`, and one 33-correction budget
shared by both loops. The lower bound is the float-rounded negative-pi literal
widened to double, not the exact negation of `kPi`; `AddAngles` keeps its
initial sum in the x87 register and rounds through the float slot only when a
wrap adjustment is needed. Both owners replay with zero byte differences.

`ZunTimer::Increment` (`0x00402AC0`, 39 call sites) is exact as an 88-byte
out-of-line linked-PE member. It uses three DIR32 constant relocations and one
REL32 `__ftol2_sse` call. Inside the speed window it does `current++;
currentF += 1.0;`; otherwise `currentF += *gameSpeed; current = (int)currentF;`.
The body was moved from the header-inline definition to `src/ZunTimer.cpp`
with `__declspec(noinline)` so the real transition helpers retain their
original call boundary.

`ZunTimer::Add` (`0x0046AA20`) now replays as an exact 97-byte LTCG
contribution. Its four reviewed DIR32/REL32 fields bind the two floating-point
constants and both `_ftol2_sse` calls; the complete PDB-owned function has
zero byte differences. The natural C++ implementation preserves the
target's game-speed tolerance: use an unscaled increment inside `(0.99, 1.01)`,
otherwise scale by `*gameSpeed`; both branches store the accumulated
`currentF` before converting it to `current`. The explicit volatile access
also preserves the aliasing case where `gameSpeed` points at another timer's
`currentF`. Canonical unit `zun-timer-add`.

`MenuCursor::Move` (`0x0046A970`, 99 call sites) is exact on the first
try as a plain member: LTCG gives it the original's `EAX` receiver from a
three-call probe. The retry when a disabled entry is hit is a `goto` back to
the `value += delta` step, which reproduces the original loop shape.

## Random number generator and global aliasing

`Rng` (`src/Rng.cpp`) is exact for `GetU16` (`0x0046A3F0`), `GetU32`
(`0x0046A460`, 44 call sites) and the three float forms `GetFloat` [0, 1),
`GetFloatSigned` [-1, 1) and `GetAngle` [-pi, pi) (`0x0046A5D0..0x0046A65E`).
Every method takes an optional critical section when bit 15 of the game
flags (`0x004D33F8`) is set (lock `0x004D3768`, depth byte `0x004D37A2`).

- **Escaping globals change LTCG scheduling.** In a small probe VC10 LTCG
  proves that `g_GameFlags` is never address-taken, so it moves the flag
  reload ahead of the seed store and the counter update ahead of the seed
  read. The original whole program does take that address. Adding
  `unsigned int *g_ProbeFlagsAddress = &g_GameFlags;` to the probe restores
  the original order and both methods become exact. Expect the same effect
  wherever a frontier differs only by a store/load order or a reload.
- The float forms convert with `(float)GetU32()` first (float `2^32` bias
  constant), then scale by double constants (`2^-32`, `2^-31` then `- 1.0`,
  `/ 683565248.0` then `- pi`).
- The scaled overload `Rng::GetFloatSigned(float scale)` at `0x00412E90`
  is exact as a 58-byte normal-COFF leaf with four reviewed relocations. It
  rounds the signed unit-range intermediate to float before multiplying by
  `scale`; `AnmVm::ResolveFloatOperand` uses it for the random-angle slot.
- The unsigned scaled overload `Rng::GetFloat(float scale)` at `0x0040D130`
  is exact as a 52-byte linked-PE leaf with three reviewed relocations. It
  converts `GetU32()` to the unsigned unit interval, rounds that intermediate
  to float, then multiplies by `scale`; `AnmVm::Update` opcode 41 calls it on
  the VM-selected world/UI RNG.

`AnmManager::GetVmById` (`0x00467420`, 277 call sites) searches two VM
lists (`+0x8B9704`, `+0x8B970C`, nodes `{vm, next}`) for `vm->id` (AnmVm
+0). It is a frontier on convention alone. With only global-pointer callers
LTCG folds `this` into a load of `g_AnmManager` inside the callee; one call
through another manager pointer restores the original `EDX` receiver, but
VC10 then also passes the id in `ECX` while the original pushes it. Calls
with field-loaded ids did not change that.

## Timer game speed

`0x004B6F58` is the game-speed float that every `ZunTimer` points at. The
inline timer initialization in the Ascii append routine (`0x004015F0`) sets
`previous = -999999` (`0xFFF0BDC1`), `current = 0`, `currentF = 0.0`,
`gameSpeed = &g_TimeScale` and the init bit, then resets to
`previous = -1`. This confirms the `ZunTimer` layout (+0 previous, +4 current,
+8 currentF, +0xC gameSpeed, +0x10 flags) and the `SetTimeScale` reading.

Out-of-line `ZunTimer::SetCurrent(int)` (`0x00403240`) and
`SetCurrentF(float)` (`0x00432C40`) are ordinary members: VC10 `/GL` moves
`this` to `EAX` and `ESI` respectively by itself. The lazy initializer must
store the init bit last, and `SetCurrentF` converts before storing
`currentF`. Byte-identical copies at `0x00403280` and `0x00432C80` were not
folded, so they are distinct functions (other names or types).

## AsciiInf strings

`AsciiInf` (0x1C8A8 bytes) keeps 0x164-byte strings from +0x9E4: text at +0,
an id at +0x100, position +0x104, colors +0x110..+0x118, scale +0x11C/+0x120,
a `ZunTimer` at +0x150. The append routine refuses a new string when the
count at +0x1C848 reaches 0x140, but the constructor's timer loop runs 0x141
times (last bit at +0x1C884), which no single 0x140-element array explains.
The per-call settings it copies live at +0x1C84C..+0x1C884.

## AnmVm construction

`AnmVm` is 0x4E8 bytes. Its constructor (`0x004031A0`) is the plain C++
shape `memset(this, 0, sizeof(AnmVm)); anmFileIndex = -1;` after member
construction: thirteen embedded `ZunTimer`s at +0x70, +0xD4, +0x120, +0x14C,
+0x198, +0x1C4, +0x200, +0x23C, +0x288, +0x2B4, +0x2E0, +0x30C and +0x3FC
each clear bit 0 of their +0x10 flag word (`ZunTimer() { initialized = 0; }`),
which VC10 emits as thirteen `AND [ESI+off], EAX` with `EAX = ~1`. The
timers sit inside `AnmInterp<T>` interpolator members (`start, goal, vel1,
vel2, ZunTimer timer, int duration, unsigned int mode`; verified in
`src/AnmInterp.hpp`/`src/AnmInterp.cpp`).
`AsciiInf` embeds two AnmVms at +0x14 and +0x4FC.

## Pbg file streams

`Pbg::IFile` (vtable `0x004A4850`: seven `_purecall` slots, then the virtual
destructor) and `Pbg::File` (vtable `0x004A4828`: Open, Close, Read, Write,
Tell, GetSize, Seek, deleting destructor, ReadWhole) are real C++ classes; the
RTTI names come from the target. A plain virtual class hierarchy compiled as
normal COFF with `/TP /O2 /Oy- /Gy /MT` reproduces nine owners exactly,
including the compiler-generated scalar deleting destructors.

- `/Ob1` is wrong here: `~File` inlines `Close` in the target (46 bytes), so
  the default `/O2` inlining is required.
- `/Oy-` gives `Read`, `Write` and `Seek` their `PUSH EBP` frames, while
  frameless leaves such as `Close`, `Tell` and `GetSize` stay frameless.
- Whether these objects were `/GL` in the original is unknown; normal COFF
  reproduces them.
- `File::Open` (`0x0044FE00`) resolves relative names inline: `strcpy` when
  the name contains `:`, otherwise `GetModuleFileNameA` + `strrchr('\\')` +
  `strcat`. The original writes `slash[1]` even when `strrchr` returned NULL;
  keeping that literal reproduces the 419 bytes. Default `/GS` is on (cookie
  `0x004B01F4`, initial value `0xBB40E64E`). TH11's Pbg open called a
  separate path resolver, so the shape changed between the games.
- `ReadWhole` (`0x004500E0`) seeks to the current position with
  `FILE_BEGIN` before and after reading.
- `Pbg::MemFile` (vtable `0x004A491C`) keeps `_purecall` in the Open slot
  and adds a slot-8 virtual (`0x00450F00`) that loads its buffer through
  `0x00450380`/`0x00450450`. Layout: size +4, cursor +8, data +0xC. Seven
  owners are exact.
- `MemFile::Seek` (`0x00450FE0`) is a frontier. Computing a base pointer in
  the CURRENT and END cases and storing `cursor = base + offset` after the
  switch reproduces the original's shared tail and every instruction except
  one: the original pushes ESI before the dispatch, while VC10 shrink-wraps
  it past the FILE_BEGIN branch. Tried without success: per-case returns,
  `abs`/ternary/in-place negation, if/else chain, success-only returns with a
  shared `return 0`.

## VC10 whole-binary codegen profile and subsystem map (2026-11-25)

A Capstone sweep across all 2,214 confirmed authored game functions (`0x00401000..0x004708BC`) combined with VC10 RTM (`cl 16.00.30319.01`) probe builds (`.analysis/compiler-debug/`) establishes the global compiler flags:

- **`/Oy-` is globally enabled.** Across all authored functions with a local stack frame (`sub esp`), 356 use `push ebp; mov ebp, esp` (including aligned frames `and esp, -8`), while the remaining 6 only use `sub esp, 8` to stage float call arguments. Functions with stack parameters (`ret N`) keep EBP frames (438/440). Frame-less functions (`AnmVm::AnmVm`, `Chain` leaves) simply have no stack parameters or local frame.
- **`/fp:precise` (default x87, zero SSE) is globally enabled.** Game code contains zero scalar SSE instructions (`movss`/`addss`/`mulss`/`cvttss2si`/`ucomiss`), zero raw `fsin`/`fcos`, 43 inline `fabs`, and float-rounding `fstp/fld` spills before `ret` (`0x004070E0`, `0x00407260`, math wrappers). Under `/fp:fast`, VC10 emits raw `fsin`/`fcos` and drops the return rounding spill, falsifying `/fp:fast`.
- **`fsincos` is original inline assembly, not a compiler flag.** All 22 `fsincos` instructions in TH128 (14 identical 32-byte `SetPolar` copies that spill `this` to `[ebp-4]` and reload `eax`, plus 6 ANM geometry functions with `fstp [ebp-8]; fld [ebp-8]; fsincos`) cannot be generated by VC10 from pure C++ under `/fp:precise`, `/fp:fast`, or `/Oi`. Keep natural C++ `cos`/`sin` as honest frontiers.
- **`/GS`, `/EHsc`, `/GL`, `/OPT:NOICF`:** 146 functions carry the `/GS` cookie (`0x004B01F4`), 39 install `fs:[0]` C++ EH frames (57 unwind funclets in `.text$x`), Rich records 56 LTCG C++ objects, and identical bodies (`0x00403240`/`0x00403280`, `0x00406F80`/`0x0040CEA0`/`0x0045DAD0`) are not folded by ICF.
- **LTCG entry adapters and CRT pending origins:** All 16 `boundary-review-new-function` pending rows (`0x004725F6..0x004917E3`) lie in the static CRT/STL band and are now excluded (`crt-band-library-review`). All 12 `ltcg-entry-adapter-review` rows (`0x00404AC0..0x00445C80`) are 10-byte `push ebx/esi; mov r, ecx; call body; pop r; ret` address-taken `Chain` callback entries (identical to exact `Pbg::Archive::~Archive` at `0x0044F5E0`) and are now classified as authored (`ltcg-entry-adapter-resolved`). Only the 21 unreferenced `d3dx9math.inl` candidates remain open (`review`). All 64 provisional boundaries lie inside the CRT band (`>= 0x004725A4`); zero game-band boundaries are provisional.

### Coarse engine vs gameplay address map

- **Gameplay & UI (`0x00401000..0x0044F500`, ~305 KB):** `AsciiInf` (`0x401000..0x403FFF`), `Bullet` (`0x404000..0x40BFFF`), `Ice`/`Card` (`0x40C000..0x40FFFF`), `SprtView`/`SptInf`/`EclResourceInf` (`0x410000..0x415000`), `EnemyInf`/ECL VM (`0x415000..0x41FFFF`, incl. 18.8 KB `0x417FF0`), `Gui`/`Help` (`0x420000..0x427FFF`), `Laser*Inf` & `Player`/`Stage` (`0x428000..0x433FFF`), `Mother`/`GameManager`/`Pause` (`0x434000..0x43FFFF`), `Replay`/`Title`/`Score` (`0x440000..0x44F500`).
- **Engine & Platform (`0x0044F500..0x004708BC`, ~128 KB):** `Pbg` archive/file/LZSS (`0x44F500..0x451300`), D3D9/Window/App/Snapshot (`0x451300..0x458000`), Sound/BGM manager (`0x458000..0x4593B0`), **ANM engine** (`0x4593B0..0x468100`), `Chain` (`0x468100..0x468900`), Input/File/Cipher/Rng/AngleMath/MenuCursor/ZunTimer/ThreadInf/Easing (`0x468900..0x46C800`), DirectSound `CSound`/`CStreamingSound` (`0x46C800..0x46E100`), tail engine/SPT (`0x46E100..0x4708BC`).

## VC10 `/GL` compiler debug findings from Phases 1–2 (2026-11-25)

Verified against TH128 (`resources/th128.exe`, VC10 RTM `16.00.30319.01`, link `10.00.30319.01`) across +201 newly accepted exact functions (`102 -> 303` exact, `6,620 -> 17,121` exact bytes):

- **`struct AnmId` by-value solves the `GetVmById` (`0x00467420`) / `ResolveAnmVmId` (`0x00467780`) LTCG stack-arg mystery.** In the tested ANM contexts, VC10 `/GL` promotes scalar and pointer parameters (`this`, `AnmId *`, `ZunVec3 *`) into registers while the by-value `AnmId` (`struct AnmId { unsigned int id; };`) stays on the stack. Declaring `AnmVm *AnmManager::GetVmById(AnmId id)` naturally keeps `this` in `EDX` and `id` on the stack (`push eax; call 0x467420`) with zero unused-`ECX` workaround, reproducing both the 89-byte `GetVmById` body and 30+ `AnmHelpers` / `ResolveAnmVmId` callers exactly.
- **`/Ob1` (inline only `__inline`/in-class) is required for ANM `/GL` units.** Under default `/O2` (`/Ob2`), VC10 `/GL` aggressively inlines out-of-line `.cpp` helpers (`GetVmById`, `EaseTransition`, `DrawAnmVmWithManager`, `Supervisor::EnterCriticalSection`/`LeaveCriticalSection`), inflating callers by 24–70 bytes. Adding `/Ob1` (`/TP /O2 /Ob1 /Oy- /Gy /MT /Isrc /GL`) keeps out-of-line `.cpp` calls intact while still inlining header-defined `inline` methods (`ZunTimer::Initialize`, `ResolveVmIdPtrInline`). Note: `Pbg::File` (`~File` inlining `Close`) still uses `/O2` without `/Ob1`, confirming per-TU/per-project inline settings differ between Pbg and ANM. **Correction (2026-11-28):** this is an ANM-engine rule, not a whole-game rule. Several gameplay owners contain LTCG cross-module inlines of exact out-of-line helpers (`Chain::CreateAndRegister*` in `0x0041F800`/`0x00436470`/`0x004081C0`, `AnmManager::ReleaseAnm` in `0x00420380`/`0x00432EE0`, `ScreenEffect::Start` in `0x00406450`, `ThreadInf::Start` in `0x00433110`); those reproduce only with the caller TU at default `/Ob2` **and** the callee's support module also compiled `/Ob2` (a `/Ob1` callee module is never inlined). Keep other support modules at their exact profile with `support_profiles`.
- **Interprocedural stack-alignment (`and esp, -8`) hoisting under `/GL`.** When a function has an 8-byte aligned local (`double`, `LARGE_INTEGER`) or calls a callee that does (`AnmVm::Update`), VC10 `/GL` hoists `and esp, -8` out of non-escaping callees into their callers. Taking the function's address in the probe (matching real `Chain` callback registration) restores `and esp, -8` inside the function (`SupervisorTime::GetElapsedSeconds` `0x00455160`, 266B exact; `UpdateWorldVms`/`UpdateUiVms` `0x00466AF0`/`0x00466BE0`).
- **Singleton `this` constant propagation unlocks IV strength reduction.** Calling `SoundManager` methods on `&g_SoundManager` lets `/GL` constant-propagate `this`, emitting the exact pointer+index induction variable (`cmp ecx, &queuedIds[12]`) and matching all 17 `SoundManager` functions (`0x00458410..0x0045921F`).
- **Nested signed range check vs unsigned range fold.** `if (x < 60 && x >= 0)` folds to `(unsigned)x <= 59` (`cmp/ja`, 5B). Writing `if (arr[slot] < 60) { int c = arr[slot]; if (c >= 0) { ... } }` preserves the separate `cmp ecx, 0x3c; jge; test ecx, ecx; js` (9B) observed in `SoundManager::PlaySfx` / `PlaySfxWithPan`.
- **x87 comparison operand order and `/fp:precise` ternary rounding merge.** Writing `if (g_TimeOrigin > elapsed)` emits `fcom qword ptr [g_TimeOrigin]; fnstsw ax; test ah, 5; jp` (-2B vs `fld; fcomp`). In `AnmInterp<T>::EvalProgress` (`0x0045DD90`/`C0`/`F0`/`0x0045DE30`), returning via ternary `(m <= 0xFu) ? EaseTransition(m, progress) : progress` causes `/fp:precise` to merge both arms at the `fstp [ebp-4]; fld [ebp-4]` float-rounding spill (`ja +9` instead of `ja +0xf`), matching all four 44-byte template instantiations.
- **Struct assignment (`mov`) unlocks `fldz` hoisting across `ZunTimer::Initialize`.** In `AnmVm::SetScaleTransition` (`0x0045E190`, 140B) and `SetSecondaryScaleTransition` (`0x0045E080`, 140B), copying the 2-float scale pair as a struct emits integer `mov`s instead of `fld`/`fstp`, freeing the x87 stack so VC10 hoists `fldz` to the prologue and shares `st(0) = 0.0f` across `Initialize()` (`fst`) and the post-init zeroing (`fstp`).
- **DLL import calls (`call dword ptr [__imp__...]`).** Win32/DirectX APIs such as `DirectSoundCreate8` must be declared `__declspec(dllimport)` so VC10 emits indirect 6-byte IAT calls instead of 5-byte direct `call rel32`.
- **`AnmInterp<T>` template layout (`src/AnmInterp.hpp`/`.cpp`).** `0x0045D3D0..0x0045E6B3` is a single C++ template `AnmInterp<T>` (`start, goal, vel1, vel2, ZunTimer timer, int duration, unsigned int mode`) instantiated for `AnmColor3`, `float`, `int`, and `ZunVec2`. Explicitly instantiating `template struct AnmInterp<T>;` in `src/AnmInterp.cpp` guarantees primary-TU PDB ownership under `compare-linked-function.py`.
- **Remaining natural-C++ frontiers from Phases 1–2:**
  - `Chain::CutImpl` (`0x004686D0`) and its 4 callers (`RunCalcChain`, `RunDrawChain`, `CutList`, `Cut`): exact-size natural C++, differing only in VC10 `/GL` `ECX`/`EDX` private tie-breaker.
  - `ClearD3DTexture` (`0x00467BD0`, 133B) / `ClearD3DTextureBlack` (`0x00467C60`, 272B): exact-size natural C++, currently reserving an extra 4B slot above `__security_cookie` (`[ebp-8]` vs `[ebp-4]`).
  - `AnmVm::Update` (`0x00459D90`, 13,604B), `SetEffectState` (`0x0045E6C0`, 133B), `UpdateWorldVms` (`0x00466AF0`), `UpdateUiVms` (`0x00466BE0`), `CreateVm` (`0x004670B0`, 365 vs 364B), `PreloadAnm` (`0x00465600`, 124B), `StopVmById` (`0x00467480`, 103B).

## ANM color snapshot and parameter order (2026-11-26)

Natural color snapshots plus a `(current, target, duration, mode)` API reproduce
both complete **227-byte** TH128 Japanese v1.00a color setters with VC10 RTM
`cl 16.00.30319.01`, `link 10.00.30319.01`, `/O2 /Ob1 /Oy- /GL`:
`AnmVm::SetColorTransition` at `0x0045E4D0` and
`SetSecondaryColorTransition` at `0x0045E2C0`. The canonical
[units](../config/match-units.toml) and [exact rows](../config/matches.csv)
cover each entire primary-TU PDB contribution and its only relocation,
`DIR32 g_TimeScale` at owner `+185` -> `0x004B6F58`, with zero differences.

Hash-attested Ghidra review (`.analysis/anm-transitions-20261126-review.txt`)
shows contiguous bodies ending at `0x0045E5B2` / `0x0045E3A2`, `RET 8`, no
external interior references or inline tables, and following INT3 padding.
Both are called only by Update. The observed private ABI is VM in EAX,
current bytes in EDX, target bytes in ECX, duration/mode on the stack.

In [AnmVmTransitions.cpp](../src/AnmVmTransitions.cpp), a three-int color
constructor reads byte components in 2/1/0 order. Constructing both endpoint
snapshots before either assignment preserves the target's complete input
loads before endpoint stores, including possible input aliases. Copying one
zero color into both velocity triples also reproduces the three separate
zero registers and the early x87 `fldz`. Construct current before target,
then copy current before target; the recovered API order lets LTCG choose
the target registers naturally. Update and probe calls were changed together
to preserve which endpoint is current and which is the goal.

The former scalar interleaving compiled to 197 bytes. Snapshot variants with
the former `(target, current)` API reached 227 bytes but differed in pointer
register allocation and endpoint store scheduling; reversing the constructor
or copy order alone did not close them. These are compiler observations, not
proof of the original C++ spelling. Separately, casting primary-effect mode
to a byte and moving its zero-velocity stores preserved 133 bytes but did not
match its prologue; those changes were reverted.
A subsequent byte-formal probe was rejected: VC10 promotes mode to DL,
producing a 132-byte owner ending in `RET 8`, whereas the target has three
stack slots and `RET 12`. The maintained `unsigned int` formal and low-byte
mask were restored. See the byte-formal diagnostic (`.analysis/anm-effect-byte-formal-diff.txt`).
The inventory signature and frontier symbol now agree with the maintained
`unsigned int` declaration; low-byte consumption alone does not prove the
original formal type.

Validation scope is the two new owners and the 81 existing exact units whose
build contexts compile the changed transition source, Update caller or probe
(selected units (`.analysis/anm-transitions-20261126-affected-units.json`),
cold replay (`.analysis/anm-transitions-20261126-affected-replay.log`)).
All 83 cold replays passed with zero differences.
The header changes only parameter names, retaining the same C++ function
types and layout. In the shared normalization build, the Update support-TU
contribution is 13,688 bytes versus the 13,604-byte target
(diagnostic (`.analysis/anm-transitions-20261126-update-consumer.json`));
this is a different context from `AnmVmUpdateBinding`. Update remains a
frontier; these matches do not establish a runnable product.

## ANM tick callbacks and internal update ABI (2026-11-26)

The target takes the addresses of the Chain callbacks at `0x00466690`
(46 bytes) and `0x004666C0` (7 bytes), which adapt ECX to the internal
EAX manager argument and tail-call `UpdateWorldVms` (`0x00466AF0`) and
`UpdateUiVms` (`0x00466BE0`). Directly taking the internal updates' addresses
in the diagnostic probe prevented VC10 RTM `/O2 /Ob1 /Oy- /GL` from choosing
that private ABI. Keeping the actual callbacks in the probe restores it
without ABI annotations or unused arguments. Both callbacks now have exact
linked-PE owner replays: the world owner has a DIR32 global-state field at
`+3` -> `0x004B8954` and a REL32 tail jump at `+42` -> `0x00466AF0`;
the UI owner has a REL32 tail jump at `+3` -> `0x00466BE0`. All 74 affected
units passed cold replay (`.analysis/anm-tick-callbacks-affected-replay.log`)
(selected units (`.analysis/anm-tick-callbacks-affected-units.json`)).

The hash-attested span review (`.analysis/anm-tick-callbacks-20261126-span.txt`)
includes both callbacks and their intervening INT3 gap. The two external data
references land exactly at the entries (`0x004638FD` -> `0x00466690`,
`0x00463943` -> `0x004666C0`); neither callback has an external interior
reference. The world callback reads the global pointer slot `0x004B8954`
and flags at object `+0x60`. With a non-null state, it returns 1 without updating when
`((flags | (flags >> 2)) & 1) && (flags & 2)`; otherwise it tail-calls world
update. The UI callback always tail-calls UI update. `AnmPauseStateView` is
only a view of these observed fields, not a recovered full game class.

The update-owner review (`.analysis/anm-manager-update-20261126-review.txt`)
shows contiguous 229/246-byte bodies, no tables or external interior entries,
and INT3 following both. World update uses an extra-data callback's nonzero
return to delete the VM; UI update ignores that return and still calls the
VM update. UI resets the shared update count; world increments it.

Clearing `tails[i]->drawListNext` after assigning `tails[i]` reproduces world
initialization's base-pointer induction and shared zero register. The world
candidate shrank from 243 to 229 bytes. Its remaining raw difference is the
stack allocation (`0x84` candidate vs `0x8C` target), so it stays a frontier.
No unused array slots or padding were added. The 246-byte UI candidate still
schedules initial list-head clears and local tail stores differently. Aggregate
array initialization and caching the initial list node did not help; clearing
heads indirectly produced 240 bytes. Those UI experiments were reverted.
At that checkpoint both frontier units declared every reviewed address field for full owner replay:
the world result (`.analysis/anm-manager-update-world-frontier.json`) replays
12 fields and differs only at `+8`; the
UI result (`.analysis/anm-manager-update-ui-frontier.json`) replays 11 fields
and had 31 raw differences in `+43..+75`. Those historical mismatch records
are unchanged; UI update was subsequently closed by the loop below.

## UI update initialization and value-returned ANM IDs (2026-11-26)

A two-iteration head-initialization loop reproduces the entire 246-byte
`UpdateUiVms` owner at `0x00466BE0` under VC10 RTM `/O2 /Ob1 /Oy- /GL`,
including all 11 reviewed address fields. Unlike the previous scalar and
aggregate-initializer attempts, VC10 unrolls this loop into the target's
head clears, tail addresses and local stores in the original order.
Initial complete replay (`.analysis/anm-ui-two-head-loop-final.json`). All
75 affected exact units also passed the current
cold replay (`.analysis/anm-id-return-affected-replay.log`)
(selected units (`.analysis/anm-id-return-affected-units.json`)).

The factory/register/child review (`.analysis/anm-id-return-review.txt`)
exposes an incorrect source interpretation of stack reuse. In the target
`SpawnChildVm` at `0x00467220`, the parent is cached in EDI at `0x0046729D`
before its old argument slot at `[ebp+0x10]` is reused for registration
results. EDI still supplies the parent child-list head at `0x004672E5`.
The old source explicitly passed `reinterpret_cast<unsigned int *>(&parent)`
to registration, then dereferenced `parent` afterwards. The reconstructed
source now receives an independent `AnmId` value, preserving the parent
through child-list insertion. The positioned child path likewise receives
its registration result as a local value.

A pinned compiler ABI probe (`.analysis/anm-id-return-type-probe.cpp`)
(normal-COFF output (`.analysis/anm-id-return-member-type.asm`)) distinguishes
free functions from members: a free function returns a four-byte POD in EAX,
but a member returning that same POD uses a hidden stack result pointer and
`RET 4`. No constructor is needed. The four registration methods and
`AnmResource::CreateVm` therefore use ordinary `AnmId` returns. This supplies
a natural source API, not an exact private LTCG calling convention: some
hidden pointers are still promoted differently in candidate linked contexts.
An experimental ID constructor did not resolve that and added unnecessary
initialization; it was reverted.

The registration methods use the typed `g_AnmManager` slot and an inline
ordinary-pointer insertion helper. Forced volatile node reads, the child
helper's register hint and its volatile mode formal were removed. The
compiler now eliminates the empty-node insertion branch in head registration;
the target retains physical dead-branch instructions. Whole registration
owners remain frontiers (118 vs 124 bytes for tails, 93 vs 119 for heads in
the linked script context). Aggregate node-reset probes did not close them
and were reverted. At that checkpoint the child helper owners were
264 vs 266 bytes and 250 vs 230 bytes, without exact credit. The subsequent member-return
reconstruction below supersedes these measurements.
Earlier observations (`.analysis/anm-id-return-frontier-observations.txt`).
`CreateVm` remains 359 vs 364 bytes in its primary resource context. The
small child-owner size gap still hides many control/ABI differences
(complete diagnostic (`.analysis/anm-child-after-id-return-diff.txt`)).
The world update remains a one-byte frontier after these changes
(current replay (`.analysis/anm-world-after-id-return.json`)).
Seven affected factory/registration/child units now retain `/GL` as linked
frontiers with the maintained symbols instead of stale normal-COFF prototypes.

## ANM child creation and native ID lookup (2026-11-26)

For the original Japanese TH128 v1.00a and pinned VC10 RTM
`/O2 /Ob1 /Oy- /GL`, two more complete owners now replay exactly:
`AnmResource::SpawnChildVmAtPosition` at `0x00467330` (230 bytes,
11 address fields) and `AnmManager::StopVmById` at `0x00467480`
(103 bytes, two fields). The native `AnmManager::GetVmById(AnmId)`
replaces the old shim's canonical 89-byte row without adding byte credit.
Positioned-child replay (`.analysis/anm-child-position-final.json`),
stop replay (`.analysis/anm-stop-final.json`),
native lookup replay (`.analysis/anm-lookup-native-final.json`).

Both child creators are resource members returning the four-byte POD `AnmId`.
This naturally supplies the hidden stack result pointer; the resource is
promoted into EAX. An explicit caller-owned output pointer retained unwanted
aliasing with `Supervisor.flags`: even at 230 bytes it left 13 ordinary-byte
differences in the positioned creator. The member-return form permits the
target's flags load before the result store and closes the complete owner.
The creators now call the existing typed Supervisor section-9 lock methods;
their old absolute-address volatile lock implementation is removed.
Complete target review (`.analysis/anm-id-return-review.txt`),
rejected output-pointer diagnostic (`.analysis/anm-child-value-position-diff.txt`).

The parent main position is copied **before** `BindVmScript`; the three
script-variable words and the alternate position are copied afterwards.
`ResetForReuse` preserves the main position and binding executes an initial
VM update, so moving the main copy after binding changes script input and
can overwrite its output. Ordinary `ZunVec3` copies and `memcpy` for the three
adjacent script words reproduce the target's integer moves. The normal child
path also uses the reviewed list-insertion helper: it updates the new node's
next pointer only when the parent's existing next pointer is nonnull.

The core probe includes dynamic-manager lookup calls, following
`GetVmPosById` at `0x004676F0`, whose target forwards the receiver without
reloading the singleton. With only singleton callers LTCG specializes away
the manager and removes `StopVmById`'s required global load. Retaining the
actual dynamic-receiver use restores the complete 103-byte caller. Its
second argument is a signed 16-bit interrupt in BX: it calls the optional
callback and writes the interrupt to `currentFrame` on the VM and children;
it does not clear callbacks. The unused-ECX shim, scalar lookup overload and
probe pointer keeping that shim alive are all removed.
Consumer/interrupt review (`.analysis/anm-native-id-consumers-review.txt`),
stop target review (`.analysis/anm-vm-factory-review.txt`).

Remaining measured frontiers: normal child creation is 293 vs 266 bytes,
with registration return-pointer promotion and control-flow differences;
`SetInterruptAndUpdate` is 127 vs 128 bytes with a stack-alignment difference.
The latter now has a source mapping and linked frontier unit.
`BindVmScript` and `BindVmAtPosition` units now point to their actual
`AnmVmScript.cpp` definitions and retain `/GL`; both remain frontiers.
Normal-child diagnostic (`.analysis/anm-child-member-flat-diff.txt`).
The same current script link has a 262-byte `BindVmScript` with three
ordinary register-byte differences (DL vs CL), a 294-byte positioned binder
vs 295 target, and a 13,604-byte `Update` with extensive byte differences.
Equal owner sizes supply no exact credit.
Bounded observations (`.analysis/anm-member-current-frontier-observations.txt`),
binder diagnostic (`.analysis/anm-bind-script-current-diff.txt`).

The binders' shared callee at `0x00407080` is a complete 20-byte wrapper:
align ESP to eight bytes, load the stack VM into ECX, call `Update`, return
with `RET 4`. It has exactly those two binder callers. A natural manager
member taking only the VM could explain the binders' ECX singleton load;
this remains a hypothesis to compile before replacing their legacy volatile
singleton read and flag cast. The existing unimplemented `UpdateVm`
declaration's extra `stateFlags` parameter has no supporting evidence here.
Wrapper review (`.analysis/anm-binding-update-boundary-review.txt`).

The initial affected cold replay exposed five missing effect callbacks:
`14aee6d` had replaced their source while expanding effect-10, leaving their
canonical rows behind. The other 121 comparisons passed in a bounded audit.
Failed replay (`.analysis/anm-member-affected-replay.log`),
failure audit (`.analysis/anm-member-comparison-audit.json`).
The five callbacks are restored from their earlier natural source. Calling
the now-out-of-line shared `ZunTimer::Reset` produced 139 vs 187 bytes;
flattening the reset into the callback reached 187 bytes but moved the scale
constant field from target `+120` to `+115`. A local inline reset helper
restores the original nested inline operation: all 187 bytes and seven
relocations now match, as do the four complete three-byte empty callbacks.
This recovers existing claims and adds no exact credit.
Recovered COFF replay (`.analysis/anm-effect-callbacks-reset-helper-replay.log`),
target review (`.analysis/anm-effect-callbacks-recovery-review.txt`),
explicit callback span (`.analysis/anm-effect-callbacks-recovery-span.txt`).
The four script timer-helper contexts had identical executable contracts to
`AnmVmColorInterpolation`; only their output directories differed. Their four
`output_dir` entries now share that existing cold-link family. All six owners
still undergo separate complete comparisons. This reduces the affected family
from 12 compilation contexts to eight, without changing source, compiler or
link settings and without adding build machinery. After callback recovery,
the 45 linked consumers are covered by four cold-linked contexts; the five
COFF callbacks are freshly rebuilt and the other contexts' inputs are unchanged.
The final current-input comparison passed all 126 affected exact units.
Final replay (`.analysis/anm-member-consolidated-final-replay.log`),
selected units (`.analysis/anm-member-affected-units.json`).
The current world owner still has only the frame-size byte difference at `+8`:
complete frontier replay (`.analysis/anm-world-after-callback-recovery.json`).

## Natural ANM binding calls and inline timer resets (2026-11-26)

For the original Japanese TH128 v1.00a and pinned VC10 RTM
`/O2 /Ob1 /Oy- /GL`, `AnmResource::BindVmScript` at `0x004593B0`
(262 bytes) and `BindVmAtPosition` at `0x004594C0` (295 bytes) now
replay exactly as complete primary-script contributions. Each has six
reviewed address fields: VM reset, `g_TimeScale`, two singleton loads,
manager update and the failure-path `memset`.
Script replay (`.analysis/anm-bind-script-natural-exact.json`),
positioned replay (`.analysis/anm-bind-position-natural-exact.json`),
complete target review (`.analysis/anm-binding-natural-target-review.txt`).

The binders call the ordinary `AnmManager::UpdateVm(AnmVm *)` member.
This explains the target singleton load into ECX as a real receiver input;
the old free stdcall function needed an unrelated volatile global read.
The unsupported `stateFlags` formal is removed from the manager declaration.
The source now uses typed singleton and game-speed symbols and ordinary flag
accesses throughout both binders. This also closes the earlier DL/CL register
allocation differences without register hints.

A flat timer reset reached both full lengths but left 20 ordinary-byte
differences in each owner: the flag clear and argument push moved before the
two integer timer stores. The local inline `ResetBindingTimer` helper
preserves the reset operation as an inline call, reproducing all six fields
and every remaining byte. No additional timer state, stack slots or volatile
accesses were needed.
Rejected flat reset (`.analysis/anm-bind-natural-member-diff.txt`),
helper diagnostic (`.analysis/anm-bind-reset-helper-diff.txt`).

The target update wrapper at `0x00407080` remains a separate 20-byte frontier.
The earlier free stdcall body produces 15 bytes as normal COFF; the natural
member in the full `/GL` wrapper context produces only a five-byte tail jump.
The normal body keeps the stack VM input and `RET 4`, while omitting the
target's alignment and ESP restoration. The GL tail jump also loses that
stack-argument boundary. The source mapping and explicit linked frontier now cover that full
20-byte owner; its TU/ABI context remains open. The binder matches use the
reviewed symbolic wrapper binding in the existing diagnostic link family;
they do not establish closure with the real wrapper body or a native product.
Normal-COFF observation (`.analysis/anm-binding-wrapper-normal-diff.txt`),
complete COFF extents (`.analysis/anm-binding-wrapper-complete-extents.txt`),
wrapper target review (`.analysis/anm-binding-update-boundary-review.txt`),
GL build (`.analysis/anm-binding-wrapper-native-gl-build.log`),
extent rejection (`.analysis/anm-binding-wrapper-gl-frontier.err`).

The mixed COFF/GL consumer also builds with the natural member symbol; its
normal member wrapper is 15 bytes and its 13,604-byte `Update` remains a
codegen frontier.
Mixed build (`.analysis/anm-binding-mixed-wrapper-build.log`),
bounded observations (`.analysis/anm-binding-mixed-wrapper-observations.txt`).

The affected scope is 128 exact units across the existing eight compilation
contexts. The script family was already freshly cold-built for this source
and supplies eight of those owners; only the seven other contexts need
another cold build. All 128 current-input exact comparisons passed.
Affected replay (`.analysis/anm-binding-affected-replay.log`),
selected units (`.analysis/anm-binding-affected-units.json`).

## ANM first-stage loading, release logging and preload wait (2026-11-26)

For the original Japanese TH128 v1.00a and pinned VC10 RTM
`/O2 /Ob1 /Oy- /GL`, `AnmManager::PreloadAnm` at `0x00465600` now
replays its complete 124-byte owner and all eight address fields exactly.
The physical owner includes six internal alignment bytes omitted from the
sparse Ghidra body. It holds a manager snapshot across the cache-hit log,
calls the real `LoadAnm` member on a miss, sets resource `+0x124`, and waits
with `Sleep(1)` until that flag clears or Supervisor flags `0x180` are set.
Exact preload replay (`.analysis/anm-preload-final-exact.json`),
target boundary and references (`.analysis/anm-load-slot-review.txt`),
snapshot diagnostic (`.analysis/anm-preload-manager-snapshot-diff.txt`).

The loader at `0x004653F0` owns all 515 bytes through `0x004655F2`.
Ghidra's initial 96-byte function and apparent entry at `0x00465450` are
parts of this single owner; the complete span has no external interior
references. The source now implements the actual first loading stage:
check the slot upper bound of 38, read the ANM blob, allocate and cache a
zeroed resource, count linked archive entries/sprites/scripts, allocate
their tables, and cache external texture data. It does not yet populate
the sprite/script tables or create GPU textures; the later stage at
`0x00465770` remains unimplemented. Allocation and cache assignment precede
the null-blob test in the target, and the slot check has no lower-bound test.
Complete loader span (`.analysis/anm-load-slot-complete-span.txt`),
loading-family hypotheses (`.analysis/anm-load-family-decomp.txt`).

The target settles several resource fields: a **32-bit** file ID at `+0`,
a 260-byte filename at `+4`, the archive pointer at `+0x108`, texture count
at `+0x10C`, script count at `+0x110` and sprite count at `+0x114`.
The existing binding callers still narrow the file ID to the VM's 16-bit
field. Each texture entry is 20 bytes; raw data size is `+8`, and its pointer
is `+4`. The observed archive prefix has version `+0`, 16-bit sprite/script
counts at `+4/+6`, name offset `+0x10`, a byte flag at `+0x20` and relative
next-entry offset at `+0x24`. Advance by that offset, never by the prefix's
`sizeof`. The `hasEmbeddedTexture` field name is provisional: the reviewed
behavior is that a nonzero byte skips the external read.

`AnmResource::CacheExternalTexture` at `0x00465680` is a complete 231-byte
owner with one loader caller. It requires version 7; names beginning with
`@` also skip external reads. Otherwise it calls `OpenPath(path, &size, 1)`,
stores size then raw pointer, and returns 1. Version/read failures call the
193-byte `GameErrorContext::Fatal` at `0x0046A320` and return -1, rather than
the separate log method at `0x0046A250`.
Complete cache review (`.analysis/anm-load-entry-review.txt`).

The release logger at `0x00468130` is a one-byte `RET`. Its natural
ellipsis-only declaration `void __cdecl ChainDebugLog(...)` preserves the
format and payload pushes in the callers even though its body is empty.
With a fixed named format parameter, LTCG removed that parameter and
shortened the preload caller. The old probe's artificial volatile character
read is removed along with its fake load-slot implementation. This is a
source-shape explanation supported by compiler output, not recovery of an
original C++ declaration.
Logger target review (`.analysis/anm-debug-log-review.txt`),
logger exact replay (`.analysis/anm-release-logger-final-exact.json`),
named-format failure (`.analysis/anm-preload-first-diff.txt`).

The resource constructor is now inline in the class so the real loader can
inline its 312-byte zero initialization under `/Ob1`. Its separately emitted
19-byte constructor is still exact, including the `memset` call at `+9`.
The public contribution moved to the primary `AnmLoading` TU; the Oracle
correctly rejected the old resource-primary context where the constructor
belonged to a support object. The canonical constructor unit now follows
the actual primary contribution, without additional exact credit.
Constructor replay (`.analysis/anm-inline-ctor-final-exact.json`).

Two loading owners remain frontiers. `LoadAnm` is 511 vs 515 bytes: the
compiler rotates the target's loop-top null test into its backedge check.
Initializing `textureIndex` before allocation and inlining the constructor
fixed the earlier local lifetime and call differences. Rewriting the traversal as an explicit
infinite loop did not retain the missing physical test.
Current loader diagnostic (`.analysis/anm-load-slot-explicit-loop-diff.txt`).
The strict unit also rejects its short primary contribution before comparing
fields (extent rejection (`.analysis/anm-load-slot-final-frontier.stderr`)).
A controlled cold build using a pointer-width integer address sum in
`NextAnmEntry` still emits the same 511-byte candidate; pointer arithmetic
versus integer wraparound does not explain this loop shape.
Integer-address probe (`.analysis/anm-load-integer-address-probe.py`),
observations (`.analysis/anm-load-integer-address-final-observations.txt`).
The texture cache has the full 231-byte extent and all 13 address fields
replay, but raw SIB bytes at `+0xC4/+0xCE` are `0x0A` instead of target
`0x11`: `[edx+ecx+disp]` vs `[ecx+edx+disp]`. Equivalent addresses still
fail exact comparison. Typed/index-first and byte-offset accessors did not
change those bytes and were removed. The source retains direct typed stores;
no address normalization or padding was added.
Strict cache frontier (`.analysis/anm-cache-texture-final-frontier.json`),
cache diagnostic (`.analysis/anm-cache-texture-conditional-diff.txt`),
rejected byte-offset accessor (`.analysis/anm-cache-texture-byte-offset-diff.txt`).

The affected scope is 161 exact units in 12 compilation contexts, including
the Chain, ThreadInf and CoreMath consumers of the logging declaration.
The current preload, loader-primary constructor and Chain families already
had fresh cold builds; the other nine contexts were rebuilt for the changed
inputs. See the final replay (`.analysis/anm-loading-final-replay.log`) and
selected units (`.analysis/anm-loading-final-affected-units.json`): all
161 current-input comparisons passed. The current world-update frontier
also retains only its frame-size byte difference at `+8`
(strict replay (`.analysis/anm-world-after-loading.json`)).

The next-stage target review also settles that resource `+0x124`, currently
named `isInvalid`, is a **one-based finalization cursor**, not a boolean.
The 1,000-byte owner at `0x00465770` walks the archive chain, accumulating
the earlier entries' sprite/script counts, and processes only the entry
whose zero-based index equals `cursor - 1`. It creates/selects that entry's
texture, fills its sprite records through `0x00466090`, and installs script
pointers from the eight-byte script table. If another entry follows it
increments the cursor and returns; reaching the final entry clears it to
zero. The reviewed fatal tails also clear it. The `+0x20` archive flag selects
the embedded-data helper with `entry + *(entry+0x1C)`; `@` names take separate
texture-creation paths. This is target behavior for the next reconstruction,
not new source or exact credit. The source field name is retained for this
checkpoint; rename it when implementing that stage and replay its consumers.
Full finalization span (`.analysis/anm-finalize-textures-complete-span.txt`),
entry/caller review (`.analysis/anm-finalize-textures-review.txt`).

The 140-byte scheduler at `0x00465E50` scans the 38 resource slots and
returns immediately after finalizing the first resource with a nonzero
cursor. Thus this path advances only one archive entry across the manager
per invocation. Resource `+0x128`, currently named `loadPending`, selects
the release path before finalization. The existing `ReleaseAnm` source
releases immediately; it does not set this flag. Preserve the scheduler's
target ordering when reconstructing it:
the ordinary in-range release branch clears the manager slot and then
reloads that slot before the `+0x128` clear. Do not silently repair this
apparent null dereference from a decompiler interpretation.
Scheduler disassembly and caller (`.analysis/anm-load-scheduler-review.txt`).

The bounded Ghidra `read_bytes` query was added to recover undefined CP932
diagnostics through the attested local route; see its
[usage](SHARED_TOOLS.md). Eight 96-byte data reads and the one-byte logger
read agree with the original target. Zero/oversized counts, unmapped starts
and a mapped range crossing its memory block are rejected. A short read
inside mapped section padding is allowed, so this operation supplies no
owner-boundary evidence.
Target-byte smoke (`.analysis/anm-read-bytes-target-smoke.txt`),
zero (`.analysis/anm-read-bytes-zero.log`),
oversized (`.analysis/anm-read-bytes-oversized.log`),
unmapped (`.analysis/anm-read-bytes-unmapped.log`),
crossing (`.analysis/anm-read-bytes-section-crossing.log`).

## ANM resolved sprites and finalization array bounds (2026-11-26)

For Japanese TH128 v1.00a and pinned VC10 RTM `/O2 /Ob1 /Oy- /GL`,
`AnmResource::SetSprite` at `0x00466090` now reproduces all 145 bytes of
its complete primary-TU contribution, with no address fields. A fixed-size
72-byte `memcpy` followed by six float assignments naturally gives the
target's index in EAX, resource in EDX and input record in EBX. Its source
return type is void: EAX retaining the byte stride is an incidental result,
not evidence for the decompiler's integer return hypothesis.
Current exact replay (`.analysis/anm-set-sprite-memcpy-final-exact.json`),
target/helper review (`.analysis/anm-sprite-and-texture-helpers-review.txt`).

The finalization caller settles the resolved sprite layout:

| Offset | Observed role |
| --- | --- |
| `+0/+4` | file ID / texture index |
| `+8` | address of the texture slot |
| `+0x0C..+0x18` | pixel left, top, right, bottom |
| `+0x1C/+0x20` | actual texture height / width, as floats |
| `+0x24..+0x30` | normalized left, top, right, bottom |
| `+0x34/+0x38` | logical sprite height / width |
| `+0x3C/+0x40` | actual/archive width and height scale ratios |

The helper normalizes horizontal bounds by texture width and vertical
bounds by texture height. Logical width is `(right-left)/input.scaleX`;
height is `(bottom-top)/input.scaleY`. The caller first multiplies archive
coordinates by those scale ratios, so the resulting logical sizes recover
the archive sprite dimensions subject to float rounding. It initializes
the source record's input fields, copies the complete record, then
overwrites the six derived fields; zero-initializing the whole local would
add behavior absent from the target. The unrelated `+0x44` field remains
unknown. Existing VM binding uses the newly named fields at the same offsets.

The archive header's sprite-offset table starts at `+0x40`. Width, height
and format are unsigned 16-bit fields at `+0x0A/+0x0C/+0x0E`, texture origin
offsets are signed 16-bit fields at `+0x14/+0x16`, and embedded texture data
is at the relative offset `+0x1C`. The sprite record has an unused first
word followed by four floats; the maintained `id` label is provisional.
This path uses contiguous resolved indices. Eight-byte script descriptors
follow the sprite offsets; only
their second word is installed, as an absolute address. The script-address
array is therefore mutable. The legacy `isInvalid`/`loadPending` names are
now `finalizeCursor`/`releaseRequested`; `+0x12C` accumulates texture byte
counts as `textureMemoryBytes`.
Complete finalization span (`.analysis/anm-finalize-textures-complete-span.txt`).

`ProcessPendingAnms` initially compiled to 136 vs 140 bytes because
`slot >= 0 && slot < 38` folded into one unsigned range comparison.
Comparing the signed slot against the actual array's unsigned `sizeof`
count retains the target's separate negative and upper-bound checks. The
result is the complete 140-byte owner and all four fields replay. Its one
remaining ordinary-byte difference is `+0x73`: the source forwards the
resource in ESI, while the target uses ECX. This is a calling-context
frontier, not an address-field difference. The target's apparent null
reload on release remains in the source.
Strict scheduler frontier (`.analysis/anm-process-pending-memcpy-frontier.json`),
array-count diagnostic (`.analysis/anm-process-pending-array-count-diff.txt`).

`FinalizeNextEntry` now has maintained source, but its complete candidate
is 831 vs the 1,000-byte target. The source's integer-only release-log call
is eliminated, the eight-byte stack alignment is absent, the resource input
is ESI instead of ECX, and its remaining codegen differs. The earlier
ellipsis-only logger finding closes the preload caller, not this caller.
The four texture operations below remain declarations with reviewed target
identities; the diagnostic link anchors do not implement their behavior or
settle the caller's original private ABI. Do not tune register hints or
claim product closure from this build.
Complete candidate diagnostic (`.analysis/anm-finalize-next-flat-diff.txt`),
extent rejection (`.analysis/anm-finalize-next-flat-frontier.stderr`).

| Declared texture operation | Target | Full size |
| --- | --- | ---: |
| `LoadExternalTexture` | `0x00464FD0` | 511 |
| `LoadEmbeddedTexture` | `0x004651D0` | 296 |
| `CreateEmptyTexture` | `0x00465300` | 70 |
| `CreateRenderTarget` | `0x00465350` | 69 |

The first two use D3DX to decode/copy texture data; empty textures use
`D3DXCreateTexture`, and render targets use device slot `+0x5C`. Their
format and bytes-per-pixel tables begin at `0x004A4884/+0x24`; Supervisor
addresses `0x004D2F5C/60/64` provide render dimensions/format, and bit 0 at
`0x004D3068` selects a format fallback. Reconstruct those callees before
drawing conclusions about the finalizer's linked context. The separate
746-byte entry finalizer at `0x00465B60` is still unimplemented; it shares
the sprite and texture operations but returns 1/-1 instead of advancing
the one-based cursor.
Texture hypotheses (`.analysis/anm-finalize-and-texture-hypotheses.txt`),
entry-finalizer target review (`.analysis/anm-finalize-entry-review.txt`).

The nine observed format-table entries are `(0,21,25,23,20,26,29,28,27)`;
their byte counts are `(4,4,2,2,3,2,2,1,1)`. With the fallback bit set,
format values 0/21 select index 5, and value 20 selects index 3. These are
target data observations, not imported from an adjacent game's headers.
Attested table reads (`.analysis/anm-texture-format-tables.txt`),
decoded values (`.analysis/anm-texture-format-table-values.txt`).

The shared layout and caller changes affect 130 canonical exact units in
ten compilation contexts. The nine existing contexts were cold-built, and
the finalization family was rebuilt after selecting explicit byte copying.
An interim comparison reached that family while its artifacts were being
rebuilt; that incomplete-family rejection is retained. The final current-input
comparison passes all 130 units, including both resource binders, preload,
constructor, helpers and effect callbacks.
Cold builds/interim replay (`.analysis/anm-finalization-affected-replay.log`),
finalization build (`.analysis/anm-finalization-memcpy-build.log`),
final comparison (`.analysis/anm-finalization-current-input-final.log`),
selected units (`.analysis/anm-finalization-affected-units.json`).

## ANM GPU texture loading and shared graphics state (2026-11-26)

For Japanese TH128 v1.00a and pinned VC10 RTM `/O2 /Ob1 /Oy- /GL`,
`AnmTextureLoading.cpp` now implements the four reviewed texture operations.
Empty-texture and render-target creation now replay exactly as complete
70/69-byte primary-TU owners, each with five reviewed address fields.
Empty-texture replay (`.analysis/anm-texture-create-empty-final-exact.json`),
render-target replay (`.analysis/anm-texture-create-render-target-final-exact.json`).
Initial observations (`.analysis/anm-gpu-textures-first-observations.txt`),
complete creation/target review (`.analysis/anm-texture-creation-and-cpu-release-review.txt`).

Empty texture creation clears flag bit 0, requests one managed mip level
through `D3DXCreateTexture`, ignores HRESULT, stores the format byte count,
and returns requested width times height times bytes per pixel. Render-target
creation sets bit 0 and calls device slot `+0x5C` using the current back-buffer
dimensions and format. It also ignores HRESULT and returns zero; its stored
byte count is four only for format 22, otherwise two. These unusual failure
and accounting paths are retained.

The external-file loader selects the 16-bit fallback, decodes the cached
raw file, and adopts the decoded texture when requested and actual
dimensions agree. That branch ignores the origin offsets. Otherwise it
creates a destination texture with mip count zero, clips a signed source
rectangle to the decoded dimensions, and copies the surface. Initial decode
failure returns -1; destination creation status is ignored, and copy failure
only logs. Temporary surfaces and the temporary source texture are released
in target order. CPU file data stays owned by the texture entry.

The embedded path uses a 16-byte payload header: signed format, width and
height at `+6/+8/+0xA`, followed by pixels at `+0x10`. The pitch uses payload
width and payload format's byte count, while the destination format can
use the configured fallback. The same rectangle is supplied as source and
destination bounds. Only texture-creation failure returns -1; the upload
HRESULT is ignored. The texture fields at `+0x0C/+0x10` are now named
`bytesPerPixel` and `flags`.
Complete loader review (`.analysis/anm-sprite-and-texture-helpers-review.txt`).

The Windows 7.0A SDK already present in the pinned toolchain supplies the
actual D3D9 interfaces. Four D3DX declarations are maintained separately;
their standard ABI was checked against Microsoft's
[creation](https://learn.microsoft.com/en-us/windows/win32/direct3d9/d3dxcreatetexture),
[file decoder](https://learn.microsoft.com/en-us/windows/win32/direct3d9/d3dxcreatetexturefromfileinmemoryex),
[surface copy](https://learn.microsoft.com/en-us/windows/win32/direct3d9/d3dxloadsurfacefromsurface)
and [memory upload](https://learn.microsoft.com/en-us/windows/win32/direct3d9/d3dxloadsurfacefrommemory)
documentation. TH128 parameters and behavior come from the local target,
including its literal filter/mip settings and nonzero HRESULT tests.

The source's separate `g_D3DDevice` storage and 90-slot placeholder interface
are removed. Sprite batching and texture creation now use
`g_Supervisor.d3dDevice` at physical `+0x10` (`0x004D2E70`) and actual SDK
interfaces. Existing batching bindings point to the same target address
through `g_Supervisor + 16`. Back-buffer dimensions/format occupy physical
`+0xFC/+0x100/+0x104`, and the fallback flag byte is `+0x208`.
This extends the maintained physical view without proving original C++
class or TU ownership.

The target passes `0x004D2F5C` directly to device slot `+0x40` at
`0x00454B60` and `0x00453E7A`. With the SDK's `IDirect3DDevice9::Reset`
signature this identifies a `D3DPRESENT_PARAMETERS` block there. Its
`Windowed` field is at `+0x20`, or `0x004D2F7C`, matching the maintained
Supervisor field formerly described as cursor visibility/windowed mode.
Recover the whole parameter block when continuing Supervisor work.
Exact call-site review (`.analysis/anm-presentation-parameters-exact-call-review.txt`),
field references (`.analysis/anm-graphics-presentation-field-xrefs.txt`).

Two loader owners remain frontiers. The external decoder is 477 vs 511
bytes. The embedded uploader has all 296 bytes and 13 address fields, but
16 ordinary bytes differ: failure-tail OR/POP scheduling and the order of
the final multiplications. Signed versus unsigned dimension formals,
expanding the release helper and spelling out the size accumulator all
generated the same remaining differences. The API-facing dimensions are
maintained as unsigned; this does not recover the original source types.
The final source keeps the concise release helper and product expression.
Signed baseline (`.analysis/anm-gpu-textures-first-observations.txt`),
unsigned control (`.analysis/anm-gpu-unsigned-dimensions-observations.txt`),
flat-release control (`.analysis/anm-gpu-flat-release-observations.txt`),
accumulator control (`.analysis/anm-gpu-size-accumulator-observations.txt`),
embedded diagnostic (`.analysis/anm-texture-load-embedded-first-diff.txt`).

The external candidate also promotes the X origin into ECX and returns
with `RET 12`, while the target leaves both origins on the stack and uses
`RET 16`. Its extra format local initially looked relevant: the target keeps
the effective format in EBX, where the candidate keeps the promoted origin.
A separate cold probe that mutates the format formal directly still emits
477 bytes, the same promotion and `RET 12`. The verified source is retained.
In-place-format probe (`.analysis/anm-gpu-inplace-format-probe.py`),
observations (`.analysis/anm-gpu-inplace-format-observations.txt`).

The external decoder calls `0x004645F0` after GPU creation. This is a
1,774-byte transparent-pixel RGB repair operation, not CPU buffer release:
it locks texture level zero and fills transparent pixels' color channels
from nontransparent orthogonal neighbors in several packed formats, then
unlocks and releases the surface. The embedded path does not call it.
`FillTransparentTextureColors` now has maintained source and a complete
frontier unit; see the transparent-pixel finding below for its current status.
Postprocess hypothesis (`.analysis/anm-texture-postprocess-hypothesis.txt`),
entry/callers (`.analysis/anm-texture-creation-and-cpu-release-review.txt`).

With the four real texture definitions in the link, `FinalizeNextEntry`
is now 887 vs 1,000 bytes and its resource input is naturally ECX.
`ProcessPendingAnms` consequently closes all 140 bytes and four fields,
including the previously differing receiver-forwarding byte at `+0x73`.
This adds a third exact owner (+140 bytes) without a register hint or ABI
shim. The exact sprite installer stays unchanged. The finalizer still has
extensive differences; the postprocess implementation is tracked below.
Scheduler replay (`.analysis/anm-scheduler-with-real-gpu-frontier.json`),
owner observations (`.analysis/anm-finalization-with-real-gpu-observations.txt`).

The Supervisor header, device-use changes and real texture definitions
affect 186 existing exact units. They and the two creation candidates all
passed in 19 cold compilation contexts. The newly closed scheduler is
included in the final canonical comparison: all 189 units passed. No further
cold build is needed for unchanged executable inputs.
Cold comparison (`.analysis/anm-gpu-final-replay.log`),
canonical comparison (`.analysis/anm-gpu-canonical-final-compare.log`),
selected units (`.analysis/anm-gpu-canonical-affected-units.json`).

## ANM transparent-pixel repair and inline neighbor helpers (2026-11-26)

For Japanese TH128 v1.00a and pinned VC10 RTM `/O2 /Ob1 /Oy- /GL`,
`0x004645F0` fills transparent texels' RGB from nontransparent cardinal
neighbors. The complete 1,774-byte owner now has natural C++ source in
`AnmTextureLoading.cpp`, including all four packed-format paths. This closes
the missing source dependency of the external-file texture loader without
claiming exactness for the larger repair function.
Executable-body review (`.analysis/anm-transparent-colors-body-review.txt`),
physical tables (`.analysis/anm-transparent-colors-tables.txt`),
table references (`.analysis/anm-transparent-colors-tail-refs.txt`).

| D3D format | Alpha bits | Red / green / blue bits |
| --- | ---: | --- |
| 0 or 21, UNKNOWN / A8R8G8B8 | 8 | 8 / 8 / 8 |
| 25, A1R5G5B5 | 1 | 5 / 5 / 5 |
| 26, A4R4G4B4 | 4 | 4 / 4 / 4 |
| 29, A8R3G3B2 | 8 | 3 / 3 / 2 |

Only alpha-zero pixels are changed. Neighbors are considered in left,
right, up, down order and counted when alpha is nonzero, including partial
alpha. Red, green and blue are summed separately and divided with unsigned
integer truncation only when the count exceeds one. No qualifying neighbors
means zero RGB; one means its unmodified color. Writes retain the original
alpha. Consequently a repaired transparent pixel cannot become a contributing
neighbor later in the pass. Rows use the locked byte pitch; vertical pixel
offsets use signed division by four or two, rather than the image width.

The helper obtains texture level zero, gets the surface description, locks
with null rectangle and zero flags, then unlocks and releases unconditionally.
None of those HRESULTs is checked. Unsupported formats still take this
lock/unlock/release path. It does not free `rawData`, change the texture
entry's accounting, or run on the embedded-texture upload path.

The target retains four unreferenced helper copies immediately before the
repair owner: `0x00464540` (30 bytes), `0x00464560` (42), `0x00464590`
(42), and `0x004645C0` (41). They accumulate the same formats' RGB into
three four-byte sums and increment a four-byte count. The packed 16-bit
values are snapshotted before any sum writes. Their bodies explain the
repeated instruction sequences in the repair owner; explicit small inline
functions naturally retain complete out-of-line copies under VC10.
TH128 helper review (`.analysis/anm-color-neighbor-complete-review.txt`),
initial whole-owner diagnostics (`.analysis/anm-colors-chained-family.txt`).
TH10 and TH11 sources were consulted only for possible source shapes; their
addresses, compilers and exact claims are not used as TH128 evidence.

`0x00464510` is a separate 40-byte format normalizer. Supervisor byte
`+0x208` bit 0 enables UNKNOWN/A8R8G8B8 to index 5 and R8G8B8 to index 3;
otherwise it returns the input index. Both maintained texture-loading paths
now use its real inline definition instead of duplicating the branch.
Complete TH128 review (`.analysis/anm-texture-normalize-format-review.txt`),
initial 40-byte/two-field diagnostic (`.analysis/anm-colors-normalize-format-observation.json`).

The repair's physical tail belongs to its complete owner: executable code
ends at `0x00464CA9`, compiler alignment occupies two bytes, five absolute
jump-table entries start at `0x00464CAC`, and a 30-byte format dispatch map
occupies `0x00464CC0..0x00464CDD`. The manifest declares the map as inline
data; every byte still participates in comparison, and all seven local
address fields plus cookie/cookie-check fields remain explicit. The
instruction-only `review_span` command cannot decode the complete byte map
as instructions; the successful body review and raw table read cover the
owner separately. No analyzer database or Oracle code was changed.

Useful rejected approaches:

- A shared inline template containing the entire pixel loop was not inlined
  by `/Ob1`: the selected repair owner became 250 bytes with four separate
  loop owners. Observation (`.analysis/anm-colors-template-observations.txt`).
- Expanding four loops with independent scalar sums gave 1,790 bytes and a
  `0x40` frame. An array aggregate initializer changed the frame to `0x48`
  without closing the extent. Scalar observation (`.analysis/anm-colors-expanded-observations.txt`),
  array observation (`.analysis/anm-colors-array-observations.txt`).
- Real small neighbor accumulators and chained initialization of the three
  sums restored the complete 1,774-byte extent. That alone did not restore
  the target's `0x50` frame, register-save placement or every branch target.
  A shared array outside the switch retained the same remaining scope.
  Chained-initialization observation (`.analysis/anm-colors-chained-observations.txt`),
  shared-array observation (`.analysis/anm-colors-shared-sums-format-observations.txt`).

Five complete owners are now canonical exact matches (+195 bytes): the
40-byte normalizer with both reviewed `DIR32` fields and the four neighbor
accumulators totaling 155 bytes without address fields. Their original entry
references remain absent, so boundary confidence stays medium. All nine
affected exact comparisons passed after two cold builds: these five owners,
both creation methods, `SetSprite`, and `ProcessPendingAnms`. No shared header,
tool, profile or other compilation context changed.
Cold construction (`.analysis/anm-colors-final-build.log`),
strict comparison (`.analysis/anm-colors-final-compare.log`),
selected owners (`.analysis/anm-colors-final-selected-units.json`).

The large repair remains a frontier despite equal 1,774-byte extents. Its
frame is `0x4C` instead of `0x50`; the cookie and description are four bytes
higher, register saves move across COM calls, and local handler destinations
differ. Its byte-map address field is at `+87` instead of target `+89`, so
the exhaustive-field check rejects it before raw-byte acceptance. Original
source lifetimes and the relevant linked context remain unresolved; equal
size and matching small helpers do not settle this owner.
Final owner/fields (`.analysis/anm-colors-final-observations.txt`),
strict rejection (`.analysis/anm-colors-final-repair-frontier.json`).

The real repair and its neighbor helpers also change the external loader's
private ABI naturally. Before format normalization was factored, the owner
had 511 bytes and `RET 16`, but 57 ordinary differences concentrated in
cropping and register scheduling. The final real-normalizer context gives
515 vs 511 bytes and 18 fields; it promotes the format input to ECX and
returns with `RET 12`, leaving three stack arguments instead of the target's
four. Embedded upload remains 296 bytes with the same 16 raw differences
and 13 fields. `FinalizeNextEntry` is now 903 vs 1,000 bytes;
the scheduler and sprite installer remain exact. These observations update
the earlier GPU snapshot without adding credit to any larger frontier.
Interim loader diagnostics (`.analysis/anm-colors-inline-neighbors-family.txt`),
final loader diagnostics (`.analysis/anm-colors-final-family.txt`),
current finalization owners (`.analysis/anm-colors-final-finalization-owners.json`).

## ANM file-backed creation and existing-texture uploads (2026-11-26)

For Japanese TH128 v1.00a and pinned VC10 RTM `/O2 /Ob1 /Oy- /GL`,
the three other direct callers of transparent RGB repair now have maintained
source: file-backed creation at `0x00464CE0` (245 bytes), image upload at
`0x00464DE0` (156), and region upload at `0x00464E80` (330). Together with
the existing decoder at `0x00464FD0`, all four direct caller definitions are
present in the texture-loading linked context. All three new owners remain
frontiers; source presence grants no new exact credit.
Complete target owners/references (`.analysis/anm-additional-texture-creation-review.txt`),
final owner diagnostics (`.analysis/anm-additional-final-observations.txt`).

`LoadTextureFile` normalizes the destination format, copies the path through
`sprintf(path, "%s", filename)`, and opens external file bytes. Failure to
read returns -1. The byte count is stored before D3DX decoding; decode failure
frees the new buffer and returns -1. Successful creation clears render-target
bit 0, repairs transparent RGB, stores byte accounting and retains the new
CPU buffer in `rawData`, returning zero. The extra caller-supplied argument
is the 32-bit color key, not an image-info pointer: its push is the fourth
argument from the end of `D3DXCreateTextureFromFileInMemoryEx`.
Path-format bytes (`.analysis/anm-additional-texture-path-format.txt`),
complete 245-byte/14-field comparison (`.analysis/anm-additional-final-load-file-replay.json`).

`UploadTextureImage` operates on an existing texture's level zero. It records
the supplied size, clears flag bit 0, loads the in-memory image with filter
1 and no color key, releases the surface unconditionally, repairs transparent
RGB and records format-index 1/5 byte accounting. Upload HRESULT is ignored
and the return value is zero. It does not store the input pointer. The
caller at `0x00427F09` selects `resource->textures[1]` and frees its image
buffer after this call, confirming that input ownership stays with the caller.
Call-site review (`.analysis/anm-upload-texture-image-caller-review.txt`).

`UploadTextureRegion` also changes existing level zero and records the input
size without taking CPU ownership. The external-image path gets actual
texture dimensions and uses destination `(0, destinationY, width, height)`:
the bottom is the absolute texture height. The embedded path follows the
archive header's `textureOffset`, uses signed payload dimensions, and uploads
the raw pixels with source `(0, 0, width, height)` and destination
`(0, destinationY, width, height + destinationY)`. Its source pitch and format
come from the embedded header, while byte accounting uses the normalized
requested format. Both paths ignore the upload result, unconditionally
release the surface, run transparent RGB repair and return zero.

`AnmD3DX.hpp` now declares the nine-argument surface-file upload import.
Its standard ABI was checked against
[Microsoft's function declaration](https://learn.microsoft.com/en-us/windows/win32/direct3d9/d3dxloadsurfacefromfileinmemory);
the TH128 rectangles, filters, cleanup and ignored HRESULTs come from the
local target, not that documentation.

The final file loader has the complete 245-byte owner and all 14 reviewed
fields, but eight ordinary bytes differ because filename and format use
different incoming registers/stack roles. Reordering the first two formals
and then normalizing the format formal in place produced the same eight
differences. The maintained API puts format first, consistent with the
existing format-led loader. Do not treat API ordering as the resolved cause
of this remaining private ABI difference.
Initial observation (`.analysis/anm-additional-first-observations.txt`),
format-first control (`.analysis/anm-additional-format-first-observations.txt`),
final comparison (`.analysis/anm-additional-final-load-file-replay.json`).

Image upload is 116 vs 156 bytes: the target's eight-byte stack alignment,
GS setup and size register are not reproduced. Region upload is 329 vs 330
bytes with ten fields and different format/data promotion, frame and return
stack count. Each has a full linked frontier unit with the target's six/ten
reviewed fields; no shortened comparison or ABI shim is used.
Image rejection (`.analysis/anm-additional-final-upload-image-replay.json`),
region rejection (`.analysis/anm-additional-final-upload-region-replay.json`).

Two bounded source-shape controls did not settle the larger repair either.
Sharing the loop indices and neighbor count changed a few spills but left
the 1,774-byte extent and `0x4C` frame. A common union for the three 16-bit
pixel views produced the identical complete owner hash
`ae0ac9d04cb5b5fe562b039ff3a9b502d8141279cf0ea26134e3c248633d3ad3`.
Both controls are retained privately; the simpler prior loop/view declarations
remain. Adding the three real caller definitions also leaves the repair's
frame unresolved, so absent caller bodies alone were not the explanation
in this measured context.
Shared-counter control (`.analysis/anm-colors-shared-counters-observations.txt`),
union control (`.analysis/anm-colors-union-view-observations.txt`),
complete-caller context (`.analysis/anm-colors-complete-callers-final-observations.txt`).

The shared entry declarations and local D3DX header change affect 138
existing canonical exact owners across 11 compilation contexts, selected
through their executable input contracts. All 138 passed complete cold
comparison; the three new frontiers were compared separately and rejected
honestly. `SetSprite` remains 145 bytes, the pending scheduler 140, and the
full finalizer stays at 903 vs 1,000. No compiler profile or comparison tool
changed. Tracking now records 375 mappings and 322 exact functions; the
three new source mappings do not increase the exact count.
Cold build/comparison (`.analysis/anm-additional-final-replay.log`),
selected owners (`.analysis/anm-additional-final-selected-units.json`),
finalization observations (`.analysis/anm-additional-final-finalization-owners.json`).

## HelpInf viewer, returned ANM IDs and page ownership (2026-11-26)

For Japanese TH128 v1.00a and pinned VC10 RTM `/O2 /Ob1 /Oy- /GL`,
the caller at `0x00427CD0` is the nine-page help viewer. The target contains
`help.anm`, `help_%.2d.png`, and `src\game\help.cpp:92 HelpInf`; creation
allocates `0x1C0` bytes and publishes the object at `0x004B8A58`.
`HelpInf.hpp/.cpp` now maintain its physical layout, complete update flow,
page/resource worker bodies, VM creation, Chain callbacks and lifecycle.
Target strings (`.analysis/manual-asset-strings.txt`),
viewer dispatch disassembly (`.analysis/anm-upload-image-caller-complete.txt`),
local creation/helper review (`.analysis/manual-local-helpers-review.txt`).

| Physical field | TH128 offset |
| --- | --- |
| Calc/draw Chain elements | `+0x008/+0x00C` |
| Outer state / embedded timer | `+0x010/+0x014` |
| MenuCursor, size `0xD8` | `+0x028..+0x0FF` |
| Nine directory IDs and one page ID | `+0x100..+0x127` |
| Exit request / X origin | `+0x128/+0x12C` |
| ANM resource / pending CPU image | `+0x130/+0x134` |
| Page state / 128-byte filename / image size | `+0x138/+0x13C/+0x1BC` |

The initial outer state advances to browsing on its first tick. Page state
0 creates nine UI VMs, gives the selected label interrupt 2 and the others
3, clears texture slot 1, and falls through to directory input. Directory
input waits for timer 20 and uses trigger/repeat masks `0x10/0x20`.
Confirmation selects the image filename, resets the timer, queues a read and
stops all directory VMs. Cancel requests the outer exit state; it sets the
exit field after timer 30. These timer gates and the two fallthroughs are
preserved, including the upload-to-view fallthrough in page states 3/4.

The page worker reads through `FileSystem::OpenPath(..., 0)`, writes page
state 3 even if reading failed, then clears the shared thread's running flag
and sets its stop request. The next UI tick uploads into `textures[1]`, frees
the CPU image if nonnull, clears that pointer again, calls texture
`PreLoad()`, creates script 9, and enters page state 4. The viewing gate is
again timer 20. Up/down step only within pages 0..8; returning to the
directory recreates its nine VMs. No extra null/failure behavior was added.
Worker bodies (`.analysis/manual-worker-callback-spans.txt`),
caller upload/free (`.analysis/anm-upload-texture-image-caller-review.txt`).

The post-upload virtual call at `0x00427F44` uses slot `+0x24`, which the
pinned Windows SDK identifies as `IDirect3DResource9::PreLoad`. It is not
`GenerateMipSubLevels` at slot `+0x40`. The initial source used the latter;
the SDK review corrected this before final comparison.

The resource UI helper at `0x004281D0` creates a VM under Supervisor lock 9,
copies or zeros its position, binds the script, registers at the UI tail,
clears state flags `0xC0`, and returns an `AnmId`. The initial free-function
implementation returned this four-byte POD in EAX and emitted 184/20-byte
helper/caller owners at that stage. A resource member return supplies the
target's hidden result pointer and `RET 8` contract. Keeping the script index
dynamic in the callback probe
also preserves the generic `HelpInf::CreateVm` instead of specializing its
only visible direct call to script 9. The complete 35-byte caller now has
zero differences and its one call field binds to this actual resource member.
Free-function observation (`.analysis/help-first-observations.txt`),
member observation (`.analysis/help-member-observations.txt`),
canonical caller replay (`.analysis/help-final-help-create-vm-replay.json`).

The helper remains 202 vs 204 bytes. Fixed-size position `memcpy` preserves
the target's integer word copies; individual float assignments instead emit
x87 loads/stores. Snapshotting the registered ID's integer before constructing
the returned wrapper retains a separate registration temporary. The remaining
binder register input/result-lifetime differences are linked-context questions,
not grounds for register hints or a different ABI declaration.
Measured final context (`.analysis/help-core-context-observations.txt`).

The full update is now 1,104 vs 1,184 bytes (initially 1,092). Its complete
target extent includes seven bytes of internal alignment, a final alignment
byte, and five absolute dispatch entries at `0x0042815C..0x0042816F`; sparse analyzer ranges
alone omit these bytes. Source still differs in stack alignment/register
allocation, directory cursor clamping and the opaque task-launch calls.
The initial implementation's two public `ZunTimer::SetCurrent` edges are
now repaired through the maintained separate `0x00403280` copy; this fixes
call identity without closing the update owner.
Body review (`.analysis/manual-update-body-and-tail-review.txt`),
owned table read (`.analysis/manual-dispatch-table.txt`).

The shared task launcher at `0x00434CB0` starts a CRT thread; both HelpInf
worker bodies have plain RET tails and no consumed stack arguments.
The direct CRT path and source callback type boundary are reviewed in the
[lifecycle finding below](#helpinf-lifecycle-and-shared-update-setter-2026-11-26).

The initial HelpInf checkpoint matched five complete primary-TU owners,
adding 122 bytes and seven reviewed relocation fields:

| Target | Owner | Bytes | Fields |
| --- | --- | ---: | ---: |
| `0x00427880` | `HelpInf::CreateVm` | 35 | 1 |
| `0x004279C0` | `HelpInf::LoadPageWorker` | 68 | 5 |
| `0x00428170` | `HelpInf::Draw` | 6 | 0 |
| `0x00428180` | `HelpInf::OnTick` | 7 | 1 |
| `0x00428190` | `HelpInf::OnDraw` | 6 | 0 |

The unreferenced Draw copy retains a medium-confidence target boundary;
its six-byte extent and adjacent bytes were reviewed separately from the
callback. The resource worker remains 92 vs 90 bytes: its candidate private
`Fatal` receiver uses EDI rather than target ECX, adding an EDI save/restore.
The update and UI helper above also remain frontiers. Strict comparisons
reject all three owners at the complete-contribution size check.
Page worker replay (`.analysis/help-final-help-load-page-worker-replay.json`),
Draw replay (`.analysis/help-final-help-draw-replay.json`),
tick callback replay (`.analysis/help-final-help-on-tick-replay.json`),
draw callback replay (`.analysis/help-final-help-on-draw-replay.json`).

For that initial checkpoint, all 138 previously exact consumers of the changed
resource header were cold-built in 11 contexts; the new HelpInf context had
already been cold-built and receipt-verified. The final current-input comparison passed all 143
affected/new exact owners across these 12 contexts, including full owned
extents and relocation/call identities. That checkpoint did not implement
initialization or close launcher adaptation or runtime behavior.
Final comparison (`.analysis/help-final-replay.log`),
selected owners (`.analysis/help-final-affected-units.json`).

The existing texture context now includes the real HelpInf caller, MenuCursor,
sound operations and its callback probe. It still gives 116 vs 156 bytes for
image upload and 1,774 bytes with the same unresolved frame for RGB repair.
Adding the real caller alone did not explain those remaining GS/alignment
differences in this measured context.
Texture consumer (`.analysis/help-texture-consumer-observations.txt`),
upload observations (`.analysis/help-upload-consumer-observations.txt`).

## HelpInf lifecycle and shared update setter (2026-11-26)

For the same Japanese TH128 target and VC10 RTM `/GL /Ob1 /Oy-` context,
`HelpInf::Destroy` at `0x00427CB0` now reproduces its complete 29-byte
primary-TU owner and three reviewed fields: global pointer `+3`, Shutdown
call `+14` and operator delete call `+20`. It snapshots `g_HelpInf`, calls
Shutdown when nonnull, then deletes the cached pointer after Shutdown has
cleared the global. The larger Shutdown owner remains a frontier.
Target review (`.analysis/help-shared-timer-and-shutdown-callback-review.txt`),
canonical replay (`.analysis/help-lifecycle-closure-help-destroy.json`).

The setter at `0x00403280` is shared far beyond ANM: the analyzer's reviewed
xrefs identify 20 caller functions, including four ANM Update calls and the
two HelpInf calls at `0x00427F65/0x00428094`. `UpdateTimer.hpp` exposes the
existing natural implementation, still owned by `AnmVmScript.cpp`, without
aliasing the separate byte-identical public setter at `0x00403240`. Its
complete 61-byte canonical replay and `g_TimeScale` field at `+38` remain
exact after changing the anonymous symbol to a shared one. The original TU
partition is not established by this API.
Setter replay (`.analysis/help-shared-timer-canonical-first.json`),
HelpInf call observation (`.analysis/help-shared-timer-first-Update.json`).

Creation, initialization and shutdown now have maintained source and full
linked frontier units. Creation's target initializes the embedded timer bit
and MenuCursor defaults before clearing all `0x1C0` bytes and publishing the
object. The inline MenuCursor constructor preserves those ordinary defaults:
stack depth/value/disabled count zero, wrapping one and count 999.
Initialization allocates two Chain elements, installs callbacks, registers
priorities 10/64 with execution disabled, queues resource loading, resets
the timer and returns zero. Making the existing default ChainElem constructor
inline enables its actual body under `/Ob1`; its separate 27-byte canonical
owner still replays exactly.
Lifecycle target review (`.analysis/manual-local-helpers-review.txt`),
constructor replay (`.analysis/help-lifecycle-chain-ctor-first.json`).

Shutdown snapshots each element and Chain pointer before entering Supervisor
lock 0, cuts the elements, releases/deletes ANM slot 31 and clears the slot
and global. The first implementation reread each element after locking;
review corrected that ordering. The target does not free pending `pageData`
or stop the shared worker in this function.

The latest complete candidates remain 138/135 bytes for Create, 265/267 for
Initialize and 229/222 for Shutdown. Initialize's candidate promotes its
HelpInf argument into EDI and has a plain RET, while the target consumes a
stack pointer and returns with `RET 4`; Create consequently saves/restores
EDI around that call. Shutdown still has the known private CutImpl receiver
differences and a split zero-store epilogue. Resetting the timer in the usual
float/current/previous order did not close those differences. No artificial
function-pointer escape or ABI shim was added to force the target frame.
Initial observations (`.analysis/help-lifecycle-first-observations.txt`),
current observations (`.analysis/help-lifecycle-closure-observations.txt`).
The current-input strict comparisons reject all six HelpInf frontiers at
the complete-owner size check; none receives exact credit.
Frontier rejections (`.analysis/help-lifecycle-closure-frontier-rejections.json`).

The launcher's third caller, `0x00426910`, supplies entry `0x00426420`.
That five-byte entry jumps to `0x00425E60`; its complete 1,467-byte body
consumes no stack argument and both return paths have plain RET tails.
Thus this other call does not supply a conventional `RET 4` adapter either.
Third caller (`.analysis/shared-task-launcher-third-caller-review.txt`),
entry jump (`.analysis/shared-task-launcher-third-entry-span.txt`),
complete worker (`.analysis/shared-task-launcher-third-worker-complete.txt`).

The pinned target CRT stores the unmodified entry and argument in per-thread
fields `+0x54/+0x58`. It has no normal-path adapter: `__callthreadstartex`
pushes its stored argument at `0x004742CD`, calls the stored entry directly
at `0x004742D0`, then immediately pushes EAX and calls `_endthreadex`.
That function calls `ExitThread`. This explains why a plain-RET worker can
leave the unused argument on the stack without a subsequent normal return
depending on ESP; that is an inference from these instructions, not a runtime
validation or a recovered C++ callback declaration. The binary path is now
understood; the source type bridge remains external rather than inventing an
adapter or using an incompatible callback cast to obtain an exact launcher.
CRT start review (`.analysis/shared-task-launcher-crt-start-review.txt`),
CRT call/exit review (`.analysis/shared-task-launcher-crt-entry-review.txt`).

The final current-input comparison passed **174/174** affected/new exact
owners across 15 cold-built contexts. After placing the inline HelpInf
constructor definition in its header, only its two consuming contexts needed
another cold build; the other 13 current contexts were reused. The shared
setter and ChainElem constructor retain their existing credit. Only Destroy
adds credit here: one function and 29 bytes, bringing the canonical totals
to 328 functions and 19,658 bytes. Product and runtime closure remain later work.
Final comparison (`.analysis/help-lifecycle-closure-replay.log`),
selected owners (`.analysis/help-lifecycle-closure-selected.json`),
current setter replay (`.analysis/help-lifecycle-closure-anm-vm-update-timer-set-current.json`).

## Natural ANM draw dispatch and probe callee cleanup (2026-11-26)

For Japanese TH128 v1.00a and pinned VC10 RTM `/O2 /Ob1 /Oy- /GL`,
the renderer at `0x00461B00` now has a maintained `AnmVm::Draw(manager)`
implementation in `AnmDraw.cpp`. Its complete target owner is 1,392 bytes:
1,276 bytes of instructions followed by 22-entry and 7-entry absolute jump
tables at `0x00461FFC/0x00462054`. All 29 apparent outside-body references
come from those owned tables. The frontier declares all 58 target fields:
26 calls, two table pointers, 29 entries and the graphics-state view.
Target review (`.analysis/anm-render-dispatch-review.txt`),
complete instructions (`.analysis/anm-render-dispatch-complete.txt`),
owned tables (`.analysis/anm-render-dispatch-tables.txt`).

Both `anm-core-context.cpp` and `anm-helpers-context.cpp` previously defined
a synthetic `DrawAnmVmWithManager` returning `flags ^ nextVmId` through a
volatile pointer. The helpers probe also fabricated BindAnmFile results by
summing arguments. Those bodies are removed. The real dispatcher is now in
every linked context containing its manager/helper consumers; unreconstructed
bind dependencies use the Oracle's explicit unresolved-symbol boundary.
The old unused one-argument draw approximation is removed from
`AnmVmEffects.cpp`, and the three `register` specifiers in the script source
are removed. None of these spelling or source-presence changes grants credit.

The dispatcher retains independent visibility tests for bits 0/1 and the
delete flag `0x20000000`. Modes 0..8 and 18 reject only when both colors'
alpha bytes are zero. Modes 1/3 call different rotated paths; modes
9/12/13/14 share triangle strips and 11 uses a fan, each with twice the VM
integer count. Mode 18 brackets world-matrix drawing with fog enable/disable
and returns zero. The primitive families compose parent X/Y position, scale
and angle only when state bit `0x100` is clear. They reread the mode after
applying render state rather than dispatching from a cached pre-call value.
Sprite/primitive leaf declarations remain source/API hypotheses; their
private conventions and implementations are not closed by this dispatcher.

`AnmFogState` is a partial view rooted at Supervisor `+8` (`0x004D2E68`),
with the device at `+8` and cached fog state at `+0x990`. Enable/Disable at
`0x00434A70/0x00434AB0` flush sprites before changing the cache and invoking
the SDK `SetRenderState(D3DRS_FOGENABLE, value)`. They return its HRESULT,
or zero when the cache already has the requested state. Both complete
54-byte primary-TU owners reproduce with two fields each: `g_AnmManager`
at `+12` and the real `FlushSpriteBatch` edge at `+17`.
Leaf target review (`.analysis/anm-render-leaves-review.txt`),
enable replay (`.analysis/anm-fog-enable-current-canonical.json`),
disable replay (`.analysis/anm-fog-disable-current-canonical.json`).

The draw-position helper at `0x004630F0` first rounds secondary + position
to three floats, then adds alternate position. A flat aggregate emitted
90 bytes and wrote directly to the result; nested value-returning vector
addition restores the target's two temporaries and 108-byte owner. Eight
ordinary bytes still differ at `+52..+59`: the X addition's memory-operand
order. Reversing the outer vector operands instead introduced a GS cookie,
a stack result argument, `RET 4` and a 133-byte owner; that hypothesis is
rejected without disabling GS. The retained helper remains a frontier.
First observation (`.analysis/anm-draw-first-observations.txt`),
nested-vector observation (`.analysis/anm-draw-direct-gates-observations.txt`),
rejected reverse (`.analysis/anm-draw-member-observations.txt`).

The free-function draw hypothesis emitted 1,324 bytes; the natural VM member
retains that size after restoring the position helper. Its 58 fields are
present, but its frame and private VM/manager registers differ from the
target. The former transparency helper stayed out of line under `/Ob1`,
adding ten calls; direct per-case source checks remove those unsupported
boundaries. No function-pointer escape, register hint or inert frame storage
was introduced to force the target ABI.
Current observations (`.analysis/anm-draw-current-observations.txt`),
direct caller review (`.analysis/anm-render-direct-callers-review.txt`).

The next relevant real callees include the small sprite wrappers at
`0x0045F5D0/0x0045FA10/0x0045FD40/0x0045FD70/0x00460240/0x00460B50`.
Their review distinguishes stack-manager paths from the two-stack-pointer
paths; the latter pass manager before VM in the physical call frame.
Their real definitions, rather than a synthetic callee, are needed to settle
the dispatcher/caller private ABI.
Sprite wrapper review (`.analysis/anm-render-sprite-wrappers-review.txt`).

The complete affected comparison cold-built 16 contexts and checked all
154 formerly exact owners plus four new candidates. Of the old rows, 129
still match. The 23 DrawLayer wrappers, DrawVmGroup and DrawSingleVm fail
the complete-contribution size check after the real draw replaces the
synthetic callee. Those **25 rows / 489 bytes** are withdrawn from the
canonical ledger, preserving their source mappings and reviewed boundaries.
For example, the layer-0 wrapper becomes 7 vs 12 bytes; DrawVmGroup becomes
127 vs 126 in its primary context. The previous probe took the manager
argument's address through a volatile pointer; its resulting private ABI
cannot be treated as the real renderer's ABI. Recover these callers through
real leaf definitions rather than restoring the probe body.
Full current-input results (`.analysis/anm-draw-current-input-results.json`),
withdrawn rows (`.analysis/anm-draw-withdrawn-conditional-rows.json`),
core extents (`.analysis/anm-draw-core-current-owner-sizes.json`).

The two fog owners add 108 bytes. All **131 currently accepted affected
owners** (129 retained and two new) have zero-difference comparisons in the
same full run; the dispatcher and position helper remain rejected frontiers.
The canonical totals are now **305 functions / 19,277 bytes**. Historical
logs retain the former conditional results; they were not rewritten into
passes. This is exact per-owner evidence, not native rendering closure.
Comparison log (`.analysis/anm-draw-current-input-replay.log`),
final scope (`.analysis/anm-draw-final-scope.json`).

## ANM sprite state, quad append and real corner wrappers (2026-11-26)

The original Japanese TH12.8 v1.00a renderer's state function at `0x0045E770`
now reproduces exactly under pinned VC10 RTM `/O2 /Ob1 /Oy- /GL`.
`AnmDrawLeaf::ApplyState` uses the **passed manager**, with the VM in
private `EDI` and manager in `EAX`. It reads the blend selector from VM flags
bits 5–7, flushes before changing a cache, and rereads the VM selector
after the call. Cache byte manager `+0x4E9692` controls **point/linear
sampler filtering**: the target calls device vtable `+0x114`,
`SetSamplerState(0, MAGFILTER/MINFILTER, value)`, with linear for bit 2
clear and point for bit 2 set. The former one-VM approximation incorrectly
called `SetTextureStageState` at `+0x10C`; it now delegates to the real
explicit-manager implementation.
Target helper review (`.analysis/anm-sprite-batch-helpers-review.txt`).

The state owner's full extent is 416 bytes: 387 code bytes, one alignment
byte and seven DIR32 dispatch entries through `0x0045E90F`. Its 21 fields
are two real FlushSpriteBatch calls, eleven Supervisor device references,
one local table pointer and seven local entries. An ascending source case
order emitted 392 bytes and shared the source-blend call across cases
0/4/6. Target layout instead places case 6 before case 5. That natural
switch order produces the target's duplicated first calls and shared case
3/5 tail; no compiler flag or ABI hint is needed.
Owned table read (`.analysis/anm-state-and-batch-owned-tables.txt`),
ascending-order observation (`.analysis/anm-sprite-delegated-state-state.json`),
target-order observation (`.analysis/anm-sprite-case-order-state.json`).

The append owner at `0x0045F040` copies six 28-byte transformed vertices
in TL/TR/BL, TR/BL/BR order. Six ordinary struct assignments, each using
the manager's current `+0x8696F0` cursor, naturally emit the target's six
REP MOVSD sequences and cursor reloads. It then advances the cursor by
168, increments `+0x4E96EC` and returns zero. The complete 138-byte owner
has no address fields. Caching a destination pointer would assert a
stronger alias relationship than the observed reloads.
Complete append review (`.analysis/anm-sprite-batch-helpers-review.txt`),
initial compiler observation (`.analysis/anm-sprite-first-append.json`).

Both owners pass the canonical complete-primary-TU comparison: 416 bytes / 21 fields and 138 bytes / no
fields, including physical tails and all local table destinations.
State canonical replay (`.analysis/anm-sprite-state-canonical.json`),
append canonical replay (`.analysis/anm-sprite-append-canonical.json`). The separate
five-byte entry at `0x0045E910` jumps to the state **entry**, so it does
not create an unowned interior entry. It has no reviewed callers and
receives no source or exact credit in this checkpoint.
Following jump review (`.analysis/anm-state-following-jump-review.txt`).

Four small sprite wrappers now call the maintained mode-0, mode-2/3 or
mode-1 corner builder and the external real submission boundary at
`0x0045E920`. `0x0045FA10` receives manager before VM on the stack and
returns with `RET 8`; its logical source signature and dispatcher edge
now follow that order. The shared TL/TR/BL/BR quad at `0x004DAF28` has
four 28-byte elements; the attested target data is initially all zero.
The two rotated entries remain separate natural functions. None of these
four wrappers has exact credit while its corner/submission private ABI
still differs.
Wrapper review (`.analysis/anm-render-sprite-wrappers-review.txt`),
quad data (`.analysis/anm-sprite-quad-data-and-state-table.txt`).

The complete submission extent is 1,532 bytes through `0x0045EF1B`,
including three alignment bytes and four table entries. It adds the passed
manager's XY view offset, optionally snaps the four axis-aligned edges,
caches all four XYZ vectors into the VM, computes UVs, rejects quads outside
the unsigned viewport, updates texture/vertex-format state, then calls
the real state and append owners. Its table selects uniform
primary/secondary colors for modes 0/1 and horizontal/vertical gradients
for modes 2/3. Submission flag 2 skips **all** color selection and
modulation, preserving the shared quad's existing color words. Otherwise,
when manager color modulation is enabled, it uses the existing 25-byte
`AnmInterpHelpers::BlendColorChannel` owner (`0x0045E750`) for all four
channels: multiply, shift right by 7, saturate to 255. The viewport pointer
at `0x004D33B4` is read unconditionally.
Complete submission disassembly (`.analysis/anm-sprite-batch-complete.txt`),
boundary and xrefs (`.analysis/anm-sprite-batch-owner-review.txt`),
table and constants (`.analysis/anm-batch-table-and-round-constants.txt`).

The submission's FRNDINT operations follow the ambient x87 rounding mode
before subtracting `0.5f`. The pinned VC10 headers do not declare
`rint`/`nearbyint`; ordinary floor or a fixed nearest-even helper does not
settle that contract. Submission stays external pending a natural source
solution and a complete-owner comparison. The old Effects approximations
are not evidence for this owner.

The complete current-input replay cold-built **11 affected contexts** and
compared **87 owners**. All 77 existing exact owners remain exact; the two
new owners add 554 bytes. The four wrappers, Draw, draw-position helper,
DrawVmGroup and DrawSingleVm remain rejected frontiers. The four wrapper
candidates are 55/52, 51/55, 51/48 and 51/48 bytes (candidate/target);
Draw is 1,348/1,392 bytes. Draw-position retains its eight X-addition
operand-order differences. No former caller credit was restored. Canonical
totals are **307 functions / 19,831 bytes**, including 299 authored exact
functions / 19,502 bytes. Native rendering closure remains separate.
Complete results (`.analysis/anm-sprite-deps-current-results.json`),
replay log (`.analysis/anm-sprite-deps-current-replay.log`),
final scope (`.analysis/anm-sprite-deps-final-scope.json`),
current owner observations (`.analysis/anm-sprite-canonical-draw.json`).


## Maintained sprite submission and ambient rounding (2026-11-26)

`AnmDrawLeaf::SubmitSprite` now supplies the complete natural source for
original Japanese TH12.8 v1.00a `0x0045E920`, including offsets, snapping,
XYZ cache, UVs, viewport rejection, texture/vertex-format caches, all four
color layouts and the real state/append calls. Under pinned VC10 RTM
`/O2 /Ob1 /Oy- /GL`, the candidate is **1,660 / 1,532 bytes** and remains
a complete-owner frontier. Its private VM `EAX`, manager `ECX`, flags on
the stack and `RET 4` now agree with the observed target entry.
Current candidate (`.analysis/anm-submit-direct-colors-submit.json`),
target review (`.analysis/anm-sprite-batch-complete.txt`).

The viewport slot at `0x004D33B4` has a named external data declaration,
with a partial D3DVIEWPORT9 view at pointee `+0xCC`. Texture slot cache
`+0x4E9688` is assigned **before** flushing and reread for SetTexture;
vertex-format cache `+0x4E968E` is set **after** flushing. Culling occurs
after XYZ and UV writes but before any rendering-state or color updates.
Flag 2 preserves all four existing quad colors. Color selection is read
after the state-changing calls. No null-pointer fallback was added to
these unconditional target accesses.
Target paths (`.analysis/anm-sprite-batch-complete.txt`),
[maintained source](../src/AnmDraw.cpp).

A first inline `ModulateSpriteColor` helper stayed out of line under
`/Ob1`, replacing the target's twelve channel calls with three helper
calls. That 1,484-byte candidate had the manager in private EBX and
unsupported boundaries. Direct channel statements restore all twelve
calls to the existing 25-byte `AnmInterpHelpers::BlendColorChannel` and
the target manager/VM register assignment. All linked draw contexts now
include its real `AnmInterp.cpp` definition. The helper's complete 25-byte
code also agrees in this new support context; this diagnostic observation
adds no separate exact credit.
Rejected helper observation (`.analysis/anm-submit-first-submit.json`),
direct-color observation (`.analysis/anm-submit-direct-colors-submit.json`),
blend support observation (`.analysis/anm-submit-direct-colors-blend-support.json`).

The target owner declares **100 exhaustive address fields**: 69 shared
quad references, four half-pixel constants, one viewport slot, four
unsigned-conversion constants, one Supervisor device reference, sixteen
real calls, and five local table fields. The original PE has no relocation
directory; its absolute instruction operands and four owned table entries
must be reviewed explicitly. The candidate's PE HIGHLOW fields are still
fully enumerated by the Oracle. The early relocation-directory-only draft
found just sixteen calls and was incomplete; it was replaced before any
comparison by the attested-instruction/table inventory.
Complete target fields (`.analysis/anm-submit-target-fields-complete.json`),
reviewed table/constants (`.analysis/anm-batch-table-and-round-constants.txt`).

The compiler rejects `rint`, `nearbyint` and `_frnd` as intrinsics (C4163).
It accepts `floor` in the pragma but still emits a 22-byte function with a
real floor call in this fixed profile. None of those declarations yields
FRNDINT. The probe kept `/GL` and the existing optimization/FP profile;
no alternative profile or forced ABI was used.
Compiler diagnostics (`.analysis/anm-round-intrinsic-probe.log`),
linked observations (`.analysis/anm-round-intrinsic-owner-observations.txt`).
The separate mode-0 corner builder still calls the actual CRT floor at
`0x0048FDF0`; its floor operation must remain distinct from submission's
ambient FRNDINT. Attested mode-0 callee (`.analysis/anm-submit-mode0-floor-edge.txt`).


`AnmSpriteRounding.hpp` now expresses the mathematical edge result for
all four x87 rounding modes: floor, ceil, truncation, or nearest with ties
to even, then subtract one half. Submit reads the current mode once via
`_control87(0, 0)` and never changes it. A bounded VC10 `/GL` executable
linked against the selected real static CRT passed 24 mode/value checks
and a value above the signed-int range; it also checked that rounding
control was preserved. This does **not** establish floating-point
exception equivalence or whole-game runtime behavior.
Bounded rounding smoke (`.analysis/anm-sprite-rounding-smoke-linked.log`),
smoke source (`.analysis/anm-sprite-rounding-smoke.cpp`).

The remaining physical differences are explicit: the candidate adds a
control-mode query and four real rounding-helper calls instead of the
target's four FRNDINT instructions and half-pixel references. Those math
calls also introduce eight-byte stack alignment. It has 21 REL32 and
81 DIR32 fields (102 total), versus target 16 and 84; its 70 quad references
include one extra load when copying the last snapped edge. No barriers,
register hints, fake callees or alignment escapes were introduced to erase
these differences. Exact acceptance still requires the entire 1,532-byte
owner and all 100 fields.
Candidate assembly (`.analysis/anm-submit-direct-colors-submit.asm`),
canonical rejection (`.analysis/anm-submit-current-results.json`).

The final current-input replay cold-built **10 affected linked contexts**
and compared **106 owners**. All **74 existing exact owners** remain
exact, including state and append. All 32 frontiers remain rejected,
including all 23 maintained DrawLayer callers; no caller credit was
restored. This checkpoint adds one authored source mapping and no exact
rows: **397 mappings / 307 exact functions / 19,831 exact bytes**.
Full results (`.analysis/anm-submit-current-results.json`),
replay log (`.analysis/anm-submit-current-replay.log`),
selected exact owners (`.analysis/anm-submit-current-selected.json`),
cold contexts (`.analysis/anm-submit-current-contexts.json`).


## Rectangle drawing and paired vertex buffers (2026-11-26)

The original Japanese TH12.8 v1.00a solid/gradient rectangles and their
two border wrappers now have maintained natural source in `AnmDraw.cpp`,
under pinned VC10 RTM `/O2 /Ob1 /Oy- /GL`. These are the real mode
15/19/20/21 callees. Their logical return type is int: every target ends
with zero in EAX. Draw's four call bindings now name those int-returning
definitions. All five new owners, including buffer reset, remain frontiers.
Rectangle target review (`.analysis/anm-rectangle-family-review.txt`),
border/reset review (`.analysis/anm-outline-and-primitive-submit-review.txt`).

| Owner | Target bytes | Current candidate bytes | Target fields |
| --- | ---: | ---: | ---: |
| ResetBuffers `0x0045EF20` | 56 | 56 | 1 |
| Rectangle `0x004620E0` | 533 | 517 | 12 |
| GradientRectangle `0x004626B0` | 535 | 520 | 12 |
| OutlinedRectangle `0x004628D0` | 139 | 141 | 2 |
| OutlinedGradientRectangle `0x00462960` | 160 | 163 | 2 |

The rectangle functions halve width and height using the target's double
`0.5` at `0x004A65A8`, then form four rotated XYZRHW/color vertices.
Products are combined before adding the center; preserving those
parentheses matters for floating-point results. Gradient colors are left
on vertices 0/2 and right on 1/3. The functions flush the **global** sprite
manager and disable Z writes. Texture-stage mode is cached globally;
vertex-format mode, vertex cursor and draw count belong to the **passed**
manager. They select diffuse color, set FVF `0x44`, draw two triangle-strip
primitives, reread/advance the cursor by 80 bytes and increment draw count.
Half constant (`.analysis/anm-rectangle-half-constant.txt`),
[maintained functions](../src/AnmDraw.cpp).

Borders draw an expanded rectangle first: width + 1, height + 1, RGB
unchanged and each alpha channel shifted right once. They then draw the
original rectangle and color(s). Both
real calls are declared as REL32 identities in each complete owner.
The target rectangle uses FSINCOS, while the current natural source emits
real sin/cos calls. Those calls add two fields and change private color
registers and stack alignment in the callers; trigonometric/range/exception
equivalence is unverified. The candidates retain those differences.
Current rectangle observations (`.analysis/anm-rectangle-common-view-solid.json`),
border candidate (`.analysis/anm-rectangle-common-view-outlined.json`).

ResetBuffers has three reviewed render-pass callers. Its
stores establish two fixed vertex regions in the manager:

| Region/field | Manager offset | Extent or role |
| --- | --- | --- |
| Sprite counter | `+0x4E96EC` | cleared on reset |
| Sprite storage | `+0x4E96F0` | `0x380000` bytes = 131,072 × 28-byte vertices |
| Sprite cursor/start | `+0x8696F0/+0x8696F4` | both point to sprite storage |
| Primitive counter | `+0x8696F8` | cleared on reset |
| Primitive storage | `+0x8696FC` | `0x50000` bytes = 16,384 × 20-byte vertices |
| Primitive cursor/start | `+0x8B96FC/+0x8B9700` | both point to primitive storage |

A partial `AnmDrawBuffers` view now expresses that region as one object.
The reset candidate has the target offsets and 56-byte extent but 23
ordinary differences: it materializes zero in ECX after the sprite-pointer
stores; the target prepares EDX earlier. Separate arena views, earlier
primitive-head values and chained count assignments changed scheduling or
registers without matching. The complete Oracle grants no credit for the
same size or field offsets.
Target reset (`.analysis/anm-outline-and-primitive-submit-review.txt`),
current reset observation (`.analysis/anm-rectangle-common-view-reset.json`),
head-lifetime observation (`.analysis/anm-rectangle-reset-lifetime-reset.json`).
The three callers reset after BeginScene and before the draw chain. A
separate diagnostic probe invoking the real reset body before DrawVmGroup
retained the same 23 differences, so that probe change was not adopted.
Render-pass callers (`.analysis/anm-buffer-reset-graphics-callers-review.txt`),
modeled frame-caller observation (`.analysis/anm-rectangle-frame-caller-reset.json`).
A separate zero-argument default-calling-convention probe emitted the same
56 bytes and 23 differences; the maintained declaration remains stdcall.
Default-convention observation (`.analysis/anm-rectangle-default-reset-reset.json`).

Five bounded vector-source probes also leave the position helper open:
copy-plus-`+=` emits 144/108 bytes; a free operator+, named intermediate,
component assignments and a value-construction helper each reproduce the
108-byte size but retain the same eight differences at +52..+59. The
original source is retained. These observations give no exact credit and
avoid repeating equivalent spellings as new hypotheses.
Copy/add probe (`.analysis/anm-draw-position-copy-add-position.json`),
operator probe (`.analysis/anm-draw-position-operator-plus-position.json`),
value-construction probe (`.analysis/anm-draw-position-value-construction-position.json`).

The reviewed mode-17 entry `0x00462D60` generates count + 1 polar vertices
at `2*pi/count` angular steps and draws a D3DPT_LINESTRIP. Its capacity
check also supports the primitive-store end at `+0x8B96FC`; the polar
helper at `0x004630A0` is another FSINCOS frontier to reconstruct later.
Line-strip target (`.analysis/anm-outline-and-primitive-submit-review.txt`).

The real rectangle/border bodies also recover the target private caller
ABI for **23 unchanged DrawLayer wrappers**: Layer0 is 12 bytes and the
other 22 are 15 bytes each, restoring **342 exact bytes**. Each complete
owner has one REL32 field to the real DrawVmGroup at `0x00466CE0` (offset
6 for Layer0, 9 for the others). DrawVmGroup and DrawSingleVm themselves
remain complete-owner frontiers. No synthetic renderer or probe was
restored; the earlier withdrawal was valid for that earlier input context.

The final current-input replay cold-built 11 contexts and compared all
116 selected owners. All 79 affected existing exact owners and all 23
recovered callbacks pass the full linked Oracle; 14 frontiers are rejected.
The current draw dispatcher is 1,452/1,392 bytes. Canonical totals are
**402 source mappings / 330 exact functions / 20,173 exact bytes**.
Full results (`.analysis/anm-rectangle-current-results.json`),
replay log (`.analysis/anm-rectangle-current-replay.log`),
existing exact selection (`.analysis/anm-rectangle-current-selected.json`),
cold contexts (`.analysis/anm-rectangle-current-contexts.json`).

## Frame entry points and the 2D viewport (2026-11-26)

Original Japanese TH12.8 v1.00a has three reviewed frame entry points at
`0x004547D0`, `0x00454BD0` and `0x00454E50`. They now have maintained natural
source in `SupervisorFrame.cpp` under pinned VC10 RTM `/O2 /Ob1 /Oy- /GL`.
They receive a stack pointer to the main-window/frame-clock view rooted at
`0x004D3970`, which is Supervisor `+0xB10`. This is distinct from the camera
view rooted at `0x004D3184`. The primary loop passes that exact frame base.
Complete frame bodies (`.analysis/anm-buffer-reset-graphics-callers-review.txt`),
primary-loop call sites (`.analysis/frame-root-instructions.txt`).

The common path flushes sprites, selects the default camera, updates its
matrices and D3D viewport, sets the mode at `0x004D33B8` to 1 and runs the
calc chain.
Calc result zero stops the Supervisor thread and returns 1; result -1 stops
it and returns 2. The frame counter is **signed byte** `+0x14`; it increments
before comparison with unsigned config byte `0x004D304E` plus one. When due,
the path calls BeginScene, ResetBuffers, DisableFog, the draw chain, sprite
flush, SetTexture(0, NULL), EndScene and the mode's presentation boundary.
It resets the counter before presenting and finally stores elapsed work
time at `0x004D3820`.

The write of `0xFF` to `0x004D37F8` is **fog-cache invalidation**, immediately
before DisableFog; it aliases Supervisor `+0x998`, or AnmFogState `+0x990`.
It forces the real fog path to flush and issue SetRenderState even if fog
was previously off. It is not a draw-color field. The first source probe
had that partial-view field four bytes too high; it was corrected before
the maintained-source replay.
[Fog implementation](../src/AnmDraw.cpp),
[frame source](../src/SupervisorFrame.cpp).

| Frame-clock field | Offset from `0x004D3970` | Absolute address |
| --- | --- | --- |
| Frames since draw | `+0x14` | `0x004D3984` |
| Current / previous sample | `+0x2040/+0x2048` | `0x004D59B0/0x004D59B8` |
| Next tick deadline | `+0x2050` | `0x004D59C0` |
| Existing GetElapsedSeconds time origin | `+0x2058` | `0x004D59C8` |
| Last present / raster sample | `+0x2060/+0x2068` | `0x004D59D0/0x004D59D8` |

Window flag `0x10` selects the adaptive entry, which advances the deadline
while current time is greater, using the attested double `1/60`. Without
that flag, presentation interval 1 and config byte `0x004D304E == 0` select
the vsync entry; the other cases select the timed entry. Timed entry samples
the clock, resets its deadline on rollback, sleeps once when at least 1.5ms
early, and performs no frame work until current time is greater than the
deadline. It then catches up the deadline in 1/60 steps. The source retains
the ordered `>` guard, including its unordered no-work case.
Clock constants (`.analysis/frame-timing-constants.txt`),
primary-loop decompiler hypothesis (`.analysis/frame-root-and-present-hypotheses.txt`).

The float tangent boundary at `0x00435EC0` reproduces all 31 bytes and its
one REL32 identity to CRT `__CItan` at `0x0048FD00`, including the float
round-trip and stack cleanup. Its existing `vc10-math-wrapper-review`
compiler/header exclusion is preserved: the pinned `math.h` has the same
float-rounded tan expression. This is no new authored exact credit.
Complete linked comparison (`.analysis/frame-tangent-cached-manager-canonical.json`),
existing origin review (`.analysis/origin-review/NOTES.md`).

`AnmSpriteViewport::Set2DView` (`0x00435090`, 343B / 17 target fields) now
has source in `AnmViewport.cpp`. The shared view names its matrices at
`+0x4C/+0x8C`, SDK viewport at `+0xCC`, and view offsets at `+0xE8/+0xEC`.
It flushes a nonnull manager, converts unsigned width/height to float,
builds a centered camera with Z = half-height / tan(pi/20), target Z = 0,
and up = (0, -1, 0). Projection uses FoV pi/10, width/height aspect, near 1
and far 10000. The two D3DX9_42 imports and D3D SetTransform slots are
reviewed. After those calls it snapshots the manager and copies both view
offsets, retaining that pointer across the two stores.
Complete camera and presentation review (`.analysis/frame-present-and-viewport-review.txt`),
[camera source](../src/AnmViewport.cpp).

The maintained camera remains 339/343 bytes with all 17 fields. Component
assignments instead of vector aggregates produce the same candidate. A
separate dimensions-vector probe emits 343 bytes but still has ordinary
differences; that variant was not adopted. Float temporary lifetimes,
aspect division scheduling, local vectors and the GS frame remain open.
The real frame context also leaves ResetBuffers at 56 bytes / 23 ordinary
differences; adding real callers alone did not close it.
Maintained camera (`.analysis/frame-cached-manager-anm-viewport-set-2d.json`),
component probe (`.analysis/frame-components-anm-viewport-set-2d.json`),
dimensions probe (`.analysis/frame-dimensions-anm-viewport-set-2d.json`),
reset in real frame context (`.analysis/frame-cached-manager-anm-draw-reset-buffers.json`).

The three presentation functions at `0x00454940`, `0x00454D90` and
`0x00454F70` are reviewed real external boundaries, not fabricated bodies.
They handle adaptive raster/sleep waits, Present and device-loss recovery;
`0x004550B0` is screenshot handling, not a timing-statistics update. Their
private receivers and the full pacing bodies are the next useful source
context. The 653-byte adaptive present owner includes a three-byte physical
alignment hole inside the reviewed extent; a future comparison must retain it.
Presentation and screenshot reviews (`.analysis/frame-timing-data-review.txt`),
full adaptive present (`.analysis/frame-present-and-viewport-review.txt`).

The next device-loss dependencies are bounded. `0x004536A0` (124B) walks
all 38 loaded ANM slots, releases nonnull texture pointers whose entry
flags contain bit 0, and clears each released pointer. `0x00453720` (165B)
walks the same slots and recreates those entries from the Supervisor
back-buffer dimensions/format, recording four bytes per pixel for format
22 and two otherwise. The latter contains the same work as the existing
exact CreateRenderTarget owner, with no call to that owner in the target.
`0x00435D20` (217B) reacquires level-zero surfaces and binds three real VM
scripts through the exact BindVmScript boundary. The conditional
post-Present hooks at `0x0041F990/0x0040DA50` sample the clock and update
counters; they are separate from these reset helpers.
Dependency target review (`.analysis/presentation-loss-leaf-review.txt`).
The 802-byte D3D state setup at `0x00455A70` finishes by invalidating the
manager's texture/format caches; this is separate from per-frame buffer
reset. Its first 250 instructions are in that review and its complete
remaining tail is reviewed separately (`.analysis/presentation-state-reset-tail.txt`).

The final current-input comparison covers 116 owners: all 97 affected
existing exact owners pass, the excluded tangent wrapper adds one pass,
and 18 frontiers are rejected. Eleven affected contexts were cold-built;
the final-input AnmViewport cold context was reused without source changes
and its current receipt passed the Oracle again. Canonical totals are
**407 source mappings / 331 exact functions / 20,204 exact bytes**. The four
new authored mappings remain frontiers; authored exact totals are unchanged
at **322 owners / 19,844 bytes**.
Full results (`.analysis/frame-current-results.json`),
replay log (`.analysis/frame-current-replay.log`),
existing exact selection (`.analysis/frame-current-selected.json`),
affected contexts (`.analysis/frame-current-contexts.json`).

## Render-target release and recreation (2026-11-26)

The original Japanese TH12.8 v1.00a device-loss ANM passes now reproduce
both complete VC10 RTM `/O2 /Ob1 /Oy- /GL` owners: ReleaseAnmRenderTargets
at `0x004536A0` (124B) and RecreateAnmRenderTargets at `0x00453720` (165B).
They add **two authored exact functions / 289 bytes** in
`SupervisorDevice.cpp`. Each has four reviewed main-loop/presentation
callers, no interior references or owned tail table. The complete comparison
includes loop alignment and all 1/6 DIR32 fields.
Target review (`.analysis/presentation-loss-leaf-review.txt`),
complete comparisons (`.analysis/device-target-final-results.json`),
[source](../src/SupervisorDevice.cpp).

Both walk exactly 38 loaded ANM slots and use signed texture counts.
Release skips null resources and unflagged/null texture pointers. After
the COM Release call it rereads the resource slot and texture array before
clearing the pointer; caching an entry across that call would change the
observed access contract. Recreate processes every entry with flag bit 0,
sets that bit again, and calls SDK CreateTexture with current back-buffer
width/height/format, one level, render-target usage and default pool. It
ignores HRESULT and rereads format after the call: format 22 records four
bytes per pixel, all others record two. It does not clear the render-target
flag during release or test the existing texture pointer during recreation.

In this pinned context, the first natural source emitted 130/179 bytes.
Advancing the slot **before** decrementing the remaining count recovers the
target's memory-decrement loop tail. Direct slot/array expressions also
recover the release owner's COM input and post-call reloads. Recreation
with a cached entry remained 173 bytes even after factoring the real texture
creation into an inline helper. Testing the slot expression directly and
passing its entry address to that helper recovers the separate byte test,
DWORD flag update, private registers and complete 165-byte owner. The
compiler profile stayed fixed throughout these source probes.
First candidates (`.analysis/device-target-first-supervisor-recreate-anm-render-targets.json`),
cached-entry candidate (`.analysis/device-target-inline-supervisor-recreate-anm-render-targets.json`),
final recreation (`.analysis/device-target-direct-access-supervisor-recreate-anm-render-targets.json`).

The existing standalone CreateRenderTarget owner and all shared headers
are unchanged. The new device TU, header and probe do not change any
existing exact unit's inputs, so no existing exact unit needs rebuilding. Both new owners
pass from the final cold context. Canonical totals are **409 source mappings /
333 exact functions / 20,493 exact bytes**, including **324 authored exact
functions / 20,133 authored bytes**.
Affected scope (`.analysis/device-target-final-scope.json`),
cold build (`.analysis/device-target-direct-access-link.log`).

## Surface restoration and maintained Present paths (2026-11-26)

Original Japanese TH12.8 v1.00a `RestoreSupervisorSurfaces` at `0x00435D20`
now reproduces its complete **217-byte** pinned VC10 RTM `/O2 /Ob1 /Oy- /GL`
owner and three real BindVmScript REL32 fields, adding one authored exact
function. The first natural source matched, including the `0x118`-byte
runtime state copy and RET 4. Its linked context contains the maintained
BindVmScript body; the source does not simulate its register effects.
Complete target (`.analysis/presentation-loss-leaf-review.txt`),
complete linked results (`.analysis/surfaces-present-preserved-timer-final-results.json`),
[source](../src/SupervisorSurfaces.cpp).

The receiver is the graphics view rooted at Supervisor `+8`. If its first
surface is nonnull, the entire function returns. Otherwise it gets texture
entry 2's level-zero surface and binds the first VM to script `0x52`.
**After that binding**, it tests the first surface pointer again; only when
still null does it copy the viewport-state block. It then gets texture
entry 3's level-zero surface, binds the other VMs to `0x55` and `0x52`, and
calls SDK **GetBackBuffer(0, 0, MONO, ...)**. HRESULTs are ignored. There is
no independent retry/validation of each output surface.

| Graphics-view field | Offset from Supervisor `+8` |
| --- | --- |
| Device | `+0x008` |
| Texture surfaces / back buffer | `+0x1AC/+0x1B0/+0x1B4` |
| Three VM pointers | `+0x1BC/+0x1C0/+0x1C4` |
| Viewport copy source / fallback destination | `+0x204/+0x434`, each `0x118` bytes |
| Resource | `+0x588` |

The middle range at `+0x31C` begins at the default 2D camera's
`0x004D3184` root. Only the copied extent is settled here; the complete
viewport class remains opaque beyond its reviewed fields. The fifth
caller at `0x004334B0` is flag-controlled and also reenables four callback
records after restoring surfaces.
Wrapper review (`.analysis/surface-restore-wrapper-review.txt`),
[partial view](../src/SupervisorSurfaces.hpp).

`SupervisorPresent.cpp` now maintains Immediate and WithSleep at
`0x00454D90` (190B / 21 target fields) and `0x00454F70` (314B / 30 fields).
Both perform screenshot handling and Present; negative HRESULT releases
three held surfaces, clears the first slot again, releases ANM render
targets, calls Reset with the current presentation parameters, recreates
targets, restores surfaces/VMs, initializes render state and writes mode 2.
The two optional timing/replay hooks remain reviewed external boundaries.
WithSleep additionally samples the clock, conditionally sleeps a positive
integer budget `(lastPresent + 1/60 - now)*1000 - 3.5`, and records the two
presentation timestamps. The branch requires config byte `0x004D3053 == 1`
and elapsed time strictly between zero and 1/60.
Present target review (`.analysis/frame-present-and-viewport-review.txt`),
[maintained source](../src/SupervisorPresent.cpp).

Render-state setup at `0x00455A70` has no live incoming argument: its
initial PUSH ECX reserves a local slot, overwritten by a float before its
first read. Screenshot handling at `0x004550B0` receives the frame in ECX
and is now declared as a frame member. Neither boundary has a fabricated
body. All existing frame-entry candidate contexts still omit the new
Present definitions; integrate the real bodies before revisiting their
private caller ABI.

The maintained Present owners remain frontiers at **189/190** and
**323/314** bytes. Immediate shares a popped register across the last
conditional branch where the target has branch-specific pops. Explicit
void-tail returns and an early null guard emit the same layout. WithSleep
has an extra caller alignment/frame setup. Its timer support owner initially
shrank to 259 bytes; the timer's address-taken probe and canonical profiles
restore 266 bytes but leave Present at 323. Removing the named double local
also leaves the output unchanged, so neither the named local nor the
timer's own missing alignment alone explains the caller frame.

A bounded mixed-boundary diagnostic kept the Present owner `/GL` and
compiled only SupervisorTime support as normal COFF. That removed the
extra caller frame and produced 313 bytes, but the timer itself was then
259 bytes and lost the target's independent alignment. **That hypothesis
was rejected and removed from the maintained context.** A closer caller
alone does not settle the callee ABI or original TU boundary. The final
context preserves the timer's canonical profiles and all-LTCG ownership;
neither Present receives exact credit. No Present owner flags were varied.
First timer frame (`.analysis/present-first-time-frame.txt`),
all-LTCG timer frame (`.analysis/present-known-timer-time-frame.txt`),
rejected mixed timer frame (`.analysis/present-mixed-current-time-frame.txt`),
final retained timer frame (`.analysis/present-preserved-timer-final-time-frame.txt`),
canonical timer settings reused (`.analysis/present-canonical-timer-profile-inputs.json`),
direct-condition negative (`.analysis/present-direct-time-supervisor-present-with-sleep.json`),
mixed-boundary settings (`.analysis/present-mixed-timer-context.json`),
rejected mixed Present observations (`.analysis/present-mixed-current-supervisor-present-with-sleep.json`).

Final comparison covers the three new owners and the one existing exact
unit affected by the frame header, AnmViewportTan. Surface restoration and
the existing wrapper pass; both Present owners fail the complete-size gate.
Only those three contexts were cold-built, with current receipts reused
when inputs remained unchanged. Canonical totals are **412 source mappings /
334 exact functions / 20,710 exact bytes**, including **325 authored exact
functions / 20,350 authored bytes**.
Affected scope (`.analysis/surfaces-present-preserved-timer-final-scope.json`),
final results (`.analysis/surfaces-present-preserved-timer-final-results.json`).

## Initial D3D9 state and ANM cache reset (2026-11-26)

Original Japanese TH12.8 v1.00a `InitializeSupervisorRenderState` at
`0x00455A70` now matches its complete **802-byte** VC10 RTM
`/O2 /Ob1 /Oy- /GL` owner and **37 DIR32 fields**. The first natural C++
implementation passed without changing the owner profile. It contains 20
SetRenderState calls, eight stage-zero SetTextureStageState calls, six
sampler-zero SetSamplerState calls and a conditional ANM cache reset.
HRESULTs are ignored. There are five direct callers, no interior references,
no owned tables, and the return is at `0x00455D91`.
Target review (`.analysis/presentation-loss-leaf-review.txt`),
complete final tail (`.analysis/presentation-state-reset-tail.txt`),
complete exact comparison (`.analysis/state-reset-first-canonical.json`),
[source](../src/SupervisorRenderState.cpp).

The setup enables Z buffering, alpha blending/testing and vertex fog,
disables lighting, culling and multisample antialiasing, uses Gouraud
shading, SRCALPHA/INVSRCALPHA additive blending, ALWAYS Z comparison and
GREATEREQUAL alpha comparison with reference 1. Fog is linear, colored
`0xFFA0A0A0`, with density 1, start 1000 and end 5000. Both texture color
and alpha modulate TEXTURE by TFACTOR. The texture transform uses COUNT2
and coordinate set zero. Magnification/minification use LINEAR, mip
filtering is NONE, U/V wrap and W clamps.

The initial PUSH ECX reserves one local DWORD; it does not preserve a live
input argument. `FloatState(float)` naturally generates the observed
FLD/FSTP bit reinterpretation through that slot for the three fog values,
including FLD1 for density. The binary32 start/end constants at
`0x004A66CC/0x004A66C8` are 1000/5000. The helper is inlined under the fixed
owner profile, so no fake parameter or conversion body is necessary.
Attested constant bytes (`.analysis/state-reset-fog-bytes.txt`),
first complete disassembly comparison (`.analysis/state-reset-first-diff.txt`).

When the global manager exists, the function sets byte `+0x4E968C` to 7,
bytes `+0x4E968D/+0x4E968E/+0x4E9690` to `0xFF`, and pointer `+0x4E9688`
to null. Separate adjacent byte assignments naturally combine into the
target's word store `0xFF07`. Only the blend/vertex-format/texture cache
roles are currently named; the other two byte meanings remain unknown.
The source uses a partial view instead of expanding the shared manager
layout. No existing exact context consumes the changed inputs.
Affected scope (`.analysis/state-reset-final-scope.json`).

Both Present contexts now link this real initializer. They still produce
189/190 and 323/314 bytes, so completing this callee does not close their
branch/pop and alignment differences. Their strict comparisons reject
both complete extents. The support initializer remains 802 bytes and the
timer 266 bytes; the surface/texture recovery support owners retain their
observed complete lengths and ordinary bytes. These support observations
grant no additional exact credit. Only two affected contexts were built.
Canonical totals are **413 source mappings / 335 exact functions / 21,512
exact bytes**, including **326 authored exact functions / 21,152 bytes**.
Final three-owner comparisons (`.analysis/state-reset-final-results.json`),
Present observations (`.analysis/present-state-reset-final-supervisor-present-with-sleep.json`),
support ownership (`.analysis/state-reset-present-support-owners.json`),
Present cold build (`.analysis/state-reset-present-link.log`).

## Screenshot capture, writer and pending surface copies (2026-11-26)

Original Japanese TH12.8 v1.00a now has complete VC10 RTM
`/O2 /Ob1 /Oy- /GL` matches for **CaptureSupervisorScreenshot** at
`0x004343D0` (**520B / 39 fields**) and **WriteSupervisorScreenshot** at
`0x00434270` (**352B / 34 fields**). Both are primary-TU owners in the
maintained screenshot context; all bytes and absolute/relative identities
pass the canonical comparator. The capture's source cdecl filename
parameter naturally becomes the target's private EAX receiver. The writer
uses the legal cdecl CRT thread-callback signature with an unused pointer;
the target does not read an incoming argument.
Capture comparison (`.analysis/screenshot-capture-final-canonical.json`),
writer comparison (`.analysis/screenshot-writer-final-canonical.json`),
[source](../src/SupervisorScreenshot.cpp),
complete target leaves (`.analysis/screenshot-leaves-review.txt`),
complete writer target (`.analysis/screenshot-worker-review.txt`).

Screenshot state begins at Supervisor `+0x6D8`: worker handle `+0`, packed
14-byte BITMAPFILEHEADER `+4`, BITMAPINFO pointer `+0x14`, pixel pointer
`+0x18`, filename `+0x1C`. Capture waits in Sleep(10) while the worker slot
is nonzero, obtains the mono back buffer, prepares the BMP file header,
and copies the filename. Format 22 (X8R8G8B8) allocates a 44-byte BITMAPINFO
and 921,600 pixel bytes. It writes a 640x480, 24-bit BI_RGB header, locks
the surface and copies BGR triples from rows 479 down to 0, using the
source pitch and a 1,920-byte destination row stride. It unlocks, starts
the actual writer via `_beginthread`, stores its return and releases the
surface. The separate empty logger at `0x004360F0` remains a reviewed
varargs boundary, without a fabricated body or new exact credit.
Logger target (`.analysis/screenshot-logger-review.txt`),
attested capture strings (`.analysis/screenshot-capture-data.txt`),
remaining error text (`.analysis/screenshot-error-data.txt`).

The R5G6B5 path logs refusal, releases the surface and returns zero; other
unsupported formats log and return one before surface release. A failed
pixel allocation leaves the info block allocated. Back-buffer and
LockRect HRESULTs are ignored. The writer ignores all stream results,
writes 14 header bytes, 40 info-header bytes and the pixels, conditionally
frees/clears both allocations and clears the worker slot. The maintained
FileSystem bodies naturally inline to the writer's complete 352-byte
target, including the original stream error paths. These retained failure
behaviors are reconstruction findings, not repairs or runtime validation.

The first capture was 517B. Moving row decrement before destination-offset
increment and using the observed `y > -1` bound restored the target's
520B loop. Its last four ordinary differences were the order of two
pointer additions; initializing the destination pointer first closed them.
Only these natural source expressions changed; owner profiles stayed fixed.
The private relink predicted the result, then a canonical cold build
accepted the full owner and all 39 fields.
First capture (`.analysis/screenshot-first-supervisor-capture-screenshot.json`),
full-size four-byte mismatch (`.analysis/screenshot-capture-real-fs-canonical.json`),
isolated pointer-order diagnostic (`.analysis/screenshot-destination-first-supervisor-capture-screenshot.json`).

The 168-byte screenshot handler now has source. It always flushes pending
surface copies, then tests InputState zero's trigger mask bit `0x40000`.
It changes to the global directory at `0x004D3999`, creates `snapshot`,
formats `"%ssnapshot\\th%.3d.bmp"` using the receiver's string at `+0x29`,
and scans indices 000..999 through FileExists. It captures only when a name
is free and restores the global directory at `0x004D4999`, including when
all names exist. Global directory pointers and the dynamic receiver string
are distinct source accesses.
Handler target (`.analysis/frame-timing-data-review.txt`),
literal strings (`.analysis/screenshot-text-data.txt`).

`FlushAnmSurfaceCopies` at `0x004537D0` is a four-entry copy queue, not input
polling. The manager's first `0xA0` bytes are four `0x28`-byte records:
ANM slot, texture index, **source** x/y/width/height, then **destination**
x/y/width/height. The D3DX call's argument order establishes the rectangle
roles; an initial source draft had them reversed and was corrected.
Negative slots are skipped. Active slots with a texture flush sprites,
obtain the mono back buffer and destination level-zero surface, copy with
filter 2, dirty the texture only on D3D_OK, release acquired surfaces and
consume the slot by writing -1, including failed attempts. The queue
assumes that active resource slots are valid.
[Copy source](../src/SupervisorSurfaceCopies.cpp),
complete copy target (`.analysis/screenshot-leaves-review.txt`).

The handler and copy owners remain frontiers at **301/168** and **369/371**
bytes. FileExists is inlined into the handler, which also has an extra
aligned frame. Reusing the canonical FileSystem/GameErrorContext profiles
and existing FsErrUtil call probe did not close it. Original TU ownership
is not established by these builds; preserve the fixed owner profiles
and inspect real call/ABI evidence before changing a boundary. The copy
owner differs in its initial signed-slot load/test and local/control-flow
layout. Neither owner is cropped or granted exact credit.
Final copy-context observations (`.analysis/screenshot-final-copies-supervisor-flush-surface-copies.json`),
unchanged handler after Fs context reuse (`.analysis/screenshot-real-fs-supervisor-screenshot-handler.json`).

Both Present contexts now link the actual screenshot/copy/FileSystem
bodies and still produce 189/190 and 323/314 bytes. Their timer and state
initializer support owners remain 266B and 802B. Final strict comparison
covers all four new owners, both Present consumers and the existing
AnmViewportTan exact affected by the header comment. Only capture, writer
and that existing compiler/header wrapper pass. The affected scope spans
four contexts; unchanged current receipts were reused after their cold
builds. Totals are **417 source mappings / 337 exact functions / 22,384
bytes**, including **328 authored exact functions / 22,024 authored bytes**.
Seven-owner results (`.analysis/screenshot-final-results.json`),
affected scope (`.analysis/screenshot-final-scope.json`),
Present support ownership (`.analysis/screenshot-final-present-support-owners.json`),
final cold build (`.analysis/screenshot-final-link.log`).

## Real frame/Present closure and adaptive pacing (2026-11-26)

Original Japanese TH12.8 v1.00a **PresentImmediate** (`0x00454D90`,
**190B / 21 fields**) and **PresentWithSleep** (`0x00454F70`,
**314B / 30 fields**) now pass complete pinned VC10 RTM
`/O2 /Ob1 /Oy- /GL` primary-TU comparisons. The maintained frame entries,
camera, screenshots, ANM surface/texture recovery and state initialization
are all present in the linked family. This closes the former 189/190 and
323/314 frontiers with genuine callees and callers, preserving GetElapsedSeconds'
independent 266-byte body. No Present owner flags or ABI declarations changed.
Twelve-owner final comparison (`.analysis/adaptive-family-final-results.json`),
retained source family/profiles (`.analysis/adaptive-present-family.json`),
[source](../src/SupervisorPresent.cpp).

Frame, viewport and Present contexts now use the same 35 maintained source
inputs, with their own primary TU and entry. Duplicate probe-owned globals
were removed from the configured source lists. The existing frame probe
supplies the QPC globals/time origin and exposes the real timer's address;
the ANM/load probes retain the Supervisor/manager/error-context definitions.
Timer, FileSystem and GameErrorContext support keep their canonical profiles;
the release logger stays normal COFF. The prior timer normal-COFF diagnostic
was not reused.

`PresentAdaptive` (`0x00454940`) now has natural source for the complete
**653-byte** owner. It estimates `(lastPresent + 1/60 - current)*1000 - 2.5`,
lowers a profile's sleep immediately when the estimate falls, and otherwise
increments its stable-frame counter. After 15 stable frames, sleep can rise
by one up to the profile maximum; the counter resets. Negative estimates
are clamped to zero. Clock rollback resets the raster timestamp. An interval
below **1/59 seconds** enters Sleep(1) polling until 13ms, then GetRasterStatus
polling until scan-line wrap, line zero, vertical blank or nonzero HRESULT.
A longer/unordered interval lowers a positive profile sleep by one. The
function records the raster time, performs real screenshot/Present/recovery,
runs optional hooks, takes the target's discarded clock sample, sleeps the
positive profile budget and records last-present time.
Complete physical span (`.analysis/adaptive-present-complete-span.txt`),
attested constants (`.analysis/frame-timing-constants.txt`).

The frame's estimate/index are `+0x2074/+0x2078`. Four 12-byte profile
records begin at `+0x207C`, each maximum/current milliseconds/stable count.
CreateGameWindow initializes them to `(15,15,0)`, `(12,12,0)`, `(12,12,0)`,
`(8,8,0)`, then selects index zero. This identifies the old opaque WindowState
fields at `+0x44..+0x70`; it does not assign scene names to the profiles.
Initialization (`.analysis/adaptive-profile-window-create.txt`),
index references (`.analysis/adaptive-profiles-xrefs.txt`),
[partial frame layout](../src/SupervisorFrame.hpp).

The first adaptive source was 655B. Placing GetRasterStatus in the loop
condition reproduces the target's rotation and its three-byte LEA alignment
at `+333`, yielding 653B. All 39 address fields replay, but ordinary bytes
**+90/+92** still differ: the saturation result stays in EAX instead of EDX.
Both normal Windows max argument orders were tested in isolated links;
`max(0, estimate)` leaves those two differences, and the other order adds
one. Neither was adopted. Reversing the equivalent frame deadline comparison
operands also emits unchanged code. Adaptive receives no exact credit.
Complete two-byte rejection (`.analysis/adaptive-current-canonical.json`),
max-zero negative (`.analysis/adaptive-max-zero-supervisor-present-adaptive.json`),
max-value negative (`.analysis/adaptive-max-value-supervisor-present-adaptive.json`),
frame-expression negative (`.analysis/adaptive-frame-order-observations.txt`).

Primary-object placement still changes LTCG observations despite the same
source family and fixed profiles. The Present-primary image has WithSleep
314B and tangent support 21B; Frame/viewport-primary images have WithSleep
support 323B and tangent 31B. The existing tangent's own 31B canonical owner
passes. Frame owners remain 360/453/288B versus 360/443/288B targets; the
adaptive entry fails exhaustive field layout and vsync has 12 ordinary-byte
differences in its two early-return epilogues. Camera remains 339/343B.
These results establish per-unit matches, not a single closed native image;
original TU/link order remains a concrete reconstruction question.
Present-primary observations (`.analysis/adaptive-present-final-observations.txt`),
Frame-primary observations (`.analysis/adaptive-frame-current-observations.txt`),
viewport-primary observations (`.analysis/adaptive-viewport-current-observations.txt`).

The changed frame header affects three existing exact owners: capture,
writer and tangent. All pass their complete current-input canonical replay;
the screenshot handler and copy consumer remain frontiers. The bounded
affected scope covers twelve owners in five contexts. Totals are **418
source mappings / 339 exact functions / 22,888 exact bytes**, including
**330 authored exact functions / 22,528 authored bytes**.
Affected scope (`.analysis/adaptive-family-final-scope.json`),
cold family build (`.analysis/adaptive-family-current-link.log`),
copy consumer build (`.analysis/adaptive-copy-consumer-link.log`).

## Post-Present frame accounting and replay pause timing (2026-11-26)

This section records checkpoint `59848a9`. The later CardInf finding below
supersedes the `ReplayPauseState` type hypothesis and the 389B frontier;
the historical compiler results are retained unchanged.

Original Japanese TH12.8 v1.00a `UpdatePostPresentTiming` (`0x0041F990`,
**256B / 8 address fields**) and `ReplayPauseState::HasInvalidDurationCode`
(`0x0040D340`, **81B / no address fields**) pass complete pinned VC10 RTM
`/O2 /Ob1 /Oy- /GL` primary-TU comparisons. The real replay callback at
`0x0040DA50` also has maintained source, but remains a frontier at
**389/382B**. No owner flags or ABI shims were introduced.
Timing comparison (`.analysis/post-present-timing-final-canonical.json`),
checksum comparison (`.analysis/post-present-code-final-canonical.json`),
[source](../src/PostPresentUpdates.cpp),
[partial layouts](../src/PostPresentUpdates.hpp).

All three Present owners call both callbacks conditionally through the
globals `0x004B894C` (frame accounting) and `0x004B8934` (replay). The
callbacks read those globals themselves and take no stack arguments.
The complete timing/replay spans have no external interior entries or owned
tables; the checksum's only caller is the replay callback.
Attested complete owners and references (`.analysis/post-present-hooks-review.txt`),
checksum boundary and body (`.analysis/post-present-hook-related-review.txt`).

The frame-accounting object's doubles are aligned to four-byte member
boundaries: window start `+0x14`, consecutive over-65 windows `+0x1C`,
unsigned frame count `+0x20`, effective/nominal frame totals `+0x24/+0x2C`,
and float FPS `+0x34`. Clock rollback resets the window start. After at
least one second, the callback advances that start by the measured interval,
converts the **unsigned** count to float FPS, and increments or resets the
over-65 counter. If the gameplay object at `0x004B8954` exists and its
`+0x60` flags lack `0x14`, nominal frames increase by 60 and effective
frames increase by 60 for rates strictly above 57, otherwise by the
float-rounded rate. The gameplay flag `0x80` is cleared whenever that
object exists at window completion. The count resets and then increases by
`g_Supervisor.configFlag304E + 1`; it includes configured frame skips and
is not simply the number of physical Presents. The callback returns 1.
Constants, including 2^32 for the unsigned conversion (`.analysis/post-present-hook-constants.txt`).

The replay object's observed fields are flags `+0x7C`, sample index
`+0x8C`, current/previous markers `+0x90/+0x94`, pause start `+0x98`,
temporary duration `+0xA0` and encoded duration `+0xA8`. Flag bit 0 starts
pause timing once, guarded by bit `0x80`. On resume, the callback copies
the marker, subtracts the saved clock and quantizes to the target's decimal
**0.0167-second** period using `fmod`. A remainder **greater than or equal
to 0.00835** rounds upward; the assembly's `TEST AH,0x41` establishes the
tie case. These constants are not exact 1/60 and 1/120. Whole seconds come
from `floor`, capped at 999 only on the upper side; hundredths come from
the remaining fraction times 100, truncated to int. The temporary duration
is cleared and bit `0x80` is reset before record/playback.

For seconds `s` and hundredths `h`, the code is:

```cpp
((s + h + 22) * 1000 + (s + 66) % 1000) * 100 + (h + 33) % 100
```

The integer checksum rejects a code `c` when
`c/100000 - 22 != ((c/100)%1000 + 934)%1000 + (c%100 + 67)%100`.
All divisions and remainders are signed. Natural C++ emits the target's
IDIVs and optimized `/100000`; no handwritten reciprocal multiply is
needed. The body zeroes EAX before `SETNZ AL`, and its caller tests all
of EAX. A first `bool` declaration reproduced the leaf but incorrectly
made the caller test AL. The accepted interface returns `int`; LTCG
naturally passes its receiver in EAX.

The gameplay object's `+0x74 == 0` selects recording. The storage global
at `0x004B8A84` contains record stream pointers at `+0x20 + stage*4`, and
playback stream pointers at `+0x148 + stage*36`; stage is the int at
`0x004B4D14`. Samples are ints at stream `+0x30 + index*4`. Playback
replaces a failed checksum with **0x06AD1584**, the encoded **999.99-second**
fallback. Both paths advance the sample index once. Source preserves the
target's pointer assumptions and CRT call identities (`_CIfmod`, `floor`,
`__ftol2_sse`); this is not runtime validation.

The first replay source was 402B. Direct branch-local table accesses yielded
395B and duplicated a global address field. Sharing the storage pointer
before the mode branch yields 389B / 16 fields. Its arithmetic register
assignment now agrees with the target, but the table/index load scheduling
and index caching across the checksum call still differ. A version caching
the index, encoded value and storage together happened to be 382B while
failing exhaustive field placement and ordinary bytes; equal size was not
accepted. Do not add clobbers or pretend that the pure checksum mutates the
index to force a reload.
Direct-table observation (`.analysis/post-present-direct-tables-post-present-replay-update.json`),
common-storage observation (`.analysis/post-present-common-storage-post-present-replay-update.json`),
389B rejection (`.analysis/post-present-replay-common-storage-canonical.err`),
382B rejection (`.analysis/post-present-replay-caller-types-canonical.err`).

The new primary context uses the existing real timer and timer probe, with
their canonical no-`/Ob1` support profile. Its small entry calls the two
real callbacks. Undefined external state uses the existing Oracle's distinct
normal-COFF data anchors in a non-runnable diagnostic image. The actual
callback source is also added to the three frame/viewport/Present contexts,
which now share 36 source inputs. These remain per-unit comparisons and
do not establish a runnable native product or the original TU partition.

The final bounded replay covers **eleven owners in four cold contexts**:
the two new exact owners plus the existing immediate/sleep Present and
viewport tangent all pass. The other six owners remain rejected frontiers;
adaptive Present still differs only at ordinary bytes +90/+92. No shared
frame header changed, so screenshot capture/writer contexts are unaffected.
The ledgers now contain **421 source mappings / 341 exact functions /
23,225 exact bytes**, including **332 authored exact functions / 22,865
authored bytes**. The net exact gain is two functions / 337 bytes.
Complete final results (`.analysis/post-present-final-results.json`),
affected scope (`.analysis/post-present-final-scope.json`),
three-context cold build (`.analysis/post-present-integrated-link.log`).

## CardInf identity and exact active-duration update (2026-11-26)

This section records checkpoint `9bae018`. The lifecycle finding below
supersedes the remaining legacy field names and source-presence status.

The singleton at **0x004B8934 is CardInf** in original Japanese TH12.8
v1.00a. The loader at `0x0040D540` requests `card.anm` (`0x004A216C`),
and nearby target strings name `shutdown CardInf` (`0x004A21A8`) and
`src\game\card.cpp` (`0x004A21BC`). Its factory at `0x0040D7B0`
allocates **0xC0 bytes** and stores the singleton. The earlier generic
`ReplayPauseState` name described only the pause/replay fields and is
superseded; it did not identify the owning game module.
Attested literal bytes (`.analysis/replay-pause-resource-strings.txt`),
singleton references (`.analysis/replay-pause-stage-storage-xrefs.txt`),
lifecycle owners (`.analysis/replay-pause-lifecycle-review.txt`),
[current layout](../src/CardInf.hpp).

The earlier **pause** interpretation is also superseded. The card-start
path `0x0040DD70` copies the card name and sets flag `+0x7C & 1`;
`0x0040E350` clears that bit and stops the card VMs. Update `0x0040D850`
runs while it is set, advances `+0x90`, updates the timer and recalculates
the displayed bonus. The measured interval is CardInf activity. Legacy
`pause*` member names and the old flag comment remain working labels in
this checkpoint; rename them with the next lifecycle source edit. They
are not evidence of a game-pause state. The unimplemented update also
exposes a VM ID at `+0x20` and three floats at `+0xAC/+0xB0/+0xB4`.
Card start/end paths (`.analysis/replay-pause-lifecycle-review.txt`),
complete 507B active update (`.analysis/card-update-active-interval-review.txt`).

The post-Present active-duration callback `UpdatePostPresentReplay`
(`0x0040DA50`) now passes its complete **382-byte owner and all 16 address
fields** under the unchanged pinned VC10 RTM `/O2 /Ob1 /Oy- /GL` primary
profile. `CardInf::EnableChains` (`0x0040D680`) is newly reconstructed and
exact at **35B / one global field**. It ORs flag 2 into each existing
calc/draw ChainElem, with no additional singleton guard. Both callsites
in `0x004269D0` overwrite EAX without consuming a result, supporting the
void declaration. Callsite ABI evidence (`.analysis/card-enable-call-sites.txt`).
The prior FPS
256B/8-field and renamed integer-checksum 81B/0-field owners also replay.
Pause update (`.analysis/card-pause-update-first-canonical.json`),
chain activation (`.analysis/card-enable-first-canonical.json`),
renamed checksum (`.analysis/card-code-first-canonical.json`),
FPS (`.analysis/card-fps-first-canonical.json`).

The duration update closes through ordinary C++ control flow: read the sample
index once, use direct record/playback table accesses in the two branches,
and increment the object's index once after their join. No clobbers,
volatile accesses, register hints or owner profile changes are needed.
The compiler naturally shares the storage-global load after the mode test,
keeps the common index in ECX only while needed, and emits an in-memory
increment after the checksum call. All CRT and checksum call identities
remain intact.
[Source](../src/PostPresentUpdates.cpp),
matching isolated observation (`.analysis/post-present-shared-index-direct-post-present-replay-update.json`).

The bounded intermediate probes explain why isolated edits did not close
the old source. Unifying the increment alone yields **388B** and fixes
the increment instruction. Adding a shared index while retaining the
pre-branch storage local yields **382B**, but hoists the gameplay-global
load before the integer divisions and fails ordinary bytes and field
placement. Removing that storage local lets the branch accesses be shared
naturally and closes the complete target. These are different observations
from the earlier 382B version that cached the encoded value as well; equal
length alone was never accepted. Private candidate links reused attested
support objects for diagnostics; acceptance used fresh canonical cold builds.
Unified increment (`.analysis/post-present-unified-advance-post-present-replay-update.json`),
shared-index negative (`.analysis/post-present-shared-index-post-present-replay-update.json`),
cold build (`.analysis/card-pause-first-canonical-link.log`).

Lifecycle evidence extends the layout without claiming those functions as
reconstructed source. Calc/draw elements are at `+0x08/+0x0C`, three VM
IDs at `+0x14/+0x18/+0x1C`, a ZunTimer at `+0x24`, pause fields remain
at `+0x7C..+0xA8`, and the ANM resource pointer is at `+0xB8`.
The constructor path first clears the timer initialization bit, then
zeroes all 0xC0 bytes, sets lifecycle flag 2 and publishes the singleton.
Initialization loads ANM slot **37**, creates initially disabled calc/draw
elements at priorities **26 / 10**, and resets the timer to current 0,
previous -1. It installs callback wrappers `0x0040DD50/0x0040DD60`, which
bridge the real Chain callback receiver in ECX to the update/draw bodies'
private EDI/EBX receivers.
Initialization (`.analysis/replay-pause-registration-review.txt`),
wrapper spans (`.analysis/card-lifecycle-and-callback-spans.txt`).

The 249B shutdown owner `0x0040D6B0` releases/deletes ANM slot 37,
deletes the three VMs, cuts both ChainElems under Supervisor critical
section 0 and clears the singleton. The 94B factory calls initialization
and invokes shutdown/delete on a nonzero result. The 29B global destroy
wrapper at `0x0040D830` guards the singleton before shutdown/delete.
These three and the 285B initializer are the next source scopes. The
unreferenced 19B delete-and-return-pointer body at `0x0040D810` remains
unclassified at source level; do not assume its compiler-generated origin
from its shape alone.
Shutdown and factory (`.analysis/replay-pause-lifecycle-review.txt`),
complete undeclared wrapper bytes (`.analysis/replay-pause-delete-wrapper-span.txt`).

Final replay covers **twelve owners in five cold contexts**: all seven
exact owners pass, including five retained matches and the two new ones.
The five other owners remain rejected frontiers; adaptive Present retains
its ordinary-byte differences at +90/+92. The ledgers now contain **422
source mappings / 343 exact functions / 23,642 exact bytes**, including
**334 authored exact functions / 23,282 authored bytes**. The net exact
gain is two functions / 417 bytes. Native product and runtime closure
remain unproved.
Complete results (`.analysis/card-pause-final-results.json`),
affected sources, owners and profiles (`.analysis/card-pause-final-scope.json`),
family cold build (`.analysis/card-pause-family-cold-link.log`).

## CardInf lifecycle and ordinary error logging (2026-11-26)

Original Japanese TH12.8 v1.00a **CardInf::Initialize** (`0x0040D540`,
**285B / 12 address fields**), **Create** (`0x0040D7B0`, **94B / 6 fields**)
and **Destroy** (`0x0040D830`, **29B / 3 fields**) now pass complete pinned
VC10 RTM `/O2 /Ob1 /Oy- /GL` primary-TU comparisons. The current cold
CardInf context has 39 sources and uses real maintained ANM, Chain and
error-log bodies. The existing 35-byte EnableChains also passes there.
Complete primary comparisons (`.analysis/card-lifecycle-primary-results.json`),
[source](../src/CardInf.cpp), [layout and constructor](../src/CardInf.hpp).

The ordinary **Log** call at **0x0046A250** is decisive. The independent
exact logger is 200B; **Fatal** is the separate 193B owner at
**0x0046A320**, which sets the context's fatal flag. The first lifecycle
source incorrectly used Fatal on a missing `card.anm`. It produced a 290B
initializer with an EAX receiver and a 92B factory. Correcting that call
to Log, with the member interface and all compiler flags unchanged,
naturally selects the target's private EDI receiver for Initialize and
restores the factory's EDI save/restore around the call. Both complete
owners then match. No source calling-convention change or register hint
was needed.
Initial observation (`.analysis/card-lifecycle-first-initialize.json`),
corrected diagnostic (`.analysis/card-lifecycle-log-initialize.json`),
factory diagnostic (`.analysis/card-lifecycle-log-create.json`),
[ordinary logger source](../src/GameErrorContext.cpp).

Diagnostic relinking checked the retained support objects against their
prior receipt hashes and changed only the primary source's logging call;
the header differed only in whitespace. Those diagnostics did not grant
credit. The accepted results came from a new complete cold construction.
The `card.anm` and CP932 error literals were read through attested Ghidra
and their candidate bytes and public literal symbols checked before
declaring the target bindings. The error string includes CR/LF.
Literal evidence (`.analysis/replay-pause-resource-strings.txt`),
diagnostic recipe (`.analysis/card-lifecycle-log-relink.py`),
cold recipe output (`.analysis/card-lifecycle-final-cold-link.log`).

The natural inline constructor lets the embedded ZunTimer clear its
initialization bit first, then zeroes all 0xC0 bytes, sets lifecycle flag
2 and publishes `g_CardInf`. These instructions belong to the factory's
complete 94-byte contribution; no separate constructor extent is claimed.
Create invokes Initialize, and on a nonzero result performs Shutdown and
delete when the allocated pointer exists. Destroy guards the singleton,
then performs Shutdown/delete. Target ordering and failure behavior are
retained without an added allocation-failure policy.
Factory and shutdown target (`.analysis/replay-pause-lifecycle-review.txt`),
bounded global-destroy span (`.analysis/replay-pause-delete-wrapper-span.txt`).

Initialization preloads ANM slot 37 and returns -1 after ordinary logging
if the resource is absent. Otherwise it constructs two ChainElems, clears
their enabled bit, sets their heap-owned bit, assigns `this` and installs
the reviewed calc/draw callback identities. Calc priority is 26 and draw
priority 10. It then initializes the embedded timer and writes currentF 0,
current 0 and previous -1. The callback wrappers `0x0040DD50/0x0040DD60`
still have only reviewed declarations in this source context; their actual
update/draw bodies remain future reconstruction work. Undefined boundaries
use the Oracle's existing data anchors in a non-runnable diagnostic image.
Complete initialization target (`.analysis/replay-pause-registration-review.txt`),
callback ABI evidence (`.analysis/card-lifecycle-and-callback-spans.txt`).

Shutdown now has maintained source for all **249 bytes / 27 fields**.
It reads the current manager's slot 37, releases and deletes that entry,
clears the slot, deletes the three VM IDs, cuts both chain elements under
Supervisor critical section 0 and clears `g_CardInf`. The destructor work
uses the manager's slot, rather than the stored resource member, as in the
target. It remains a frontier: only ordinary bytes **+118/+120/+202/+204**
differ. At both CutImpl calls, the target passes element/chain in EDX/ECX;
the compiled real Chain body currently receives them in EAX/EDX. All 27
fields replay, but the four register-transfer bytes reject the whole owner.
Original Chain linked ownership/call context remains unsettled; no ABI
shim or altered compiler profile was introduced.
Complete rejection (`.analysis/card-lifecycle-primary-results.json`),
corrected-source disassembly (`.analysis/card-lifecycle-log-shutdown.asm`).

The CardInf header now uses typed AnmIds, the observed name buffer and
tracked position, and replaces `pause*` fields with active-interval names.
The active flag and clock-started flag are documented separately. Existing
post-Present source uses the renamed members with unchanged control flow.
CardInf and its direct VM-ID helper source are added to the three real
frame/viewport/Present contexts, which now share 38 inputs. This extends
the affected scope to sixteen owners in five contexts; it does not close
the native product or settle the original TU partition.

Final comparisons cover **sixteen complete owners in five cold contexts**:
ten exact passes (seven retained and three new) and six rejected frontiers.
All existing affected exact owners survive the actual lifecycle/VM-helper
integration. The ledgers now contain **426 source mappings / 346 exact
functions / 24,050 exact bytes**, including **337 authored exact functions /
23,690 authored bytes**. The net exact gain is three functions / 408 bytes;
Shutdown receives no partial byte credit.
Complete affected results (`.analysis/card-lifecycle-final-results.json`),
sources and profiles (`.analysis/card-lifecycle-final-scope.json`).

## CardInf drawing and AsciiInf text queue (2026-11-26)

Original Japanese TH12.8 v1.00a has five new complete exact owners:
CardInf::Draw (322B), OnTick/OnDraw (10B each), AsciiInf::CreateText (407B)
and CreateTextF (85B), a gain of 834B. Each passes pinned VC10 RTM
`/O2 /Ob1 /Oy- /GL` in its own primary TU's 40-source cold context, with
complete PDB ownership and every address field replayed. CardInf::Update
has complete source but remains a 507B frontier.
Target field declarations (`.analysis/card-callbacks-target-fields.json`),
complete affected results (`.analysis/card-callbacks-final-results.json`),
scope and profiles (`.analysis/card-callbacks-final-scope.json`).

CardInf::Draw (`0x0040DBF0`, 322B / 13 fields) resolves `vmIds[2]`, clearing
that ID if lookup fails. It searches the root's child list for script 3 and
uses that VM's alpha. With flag 2 it submits the eight-column decimal bonus
at (365, 61, 0); otherwise it submits `$` at (387, 61, 0). Flag 0x100 selects
red for the bonus, followed by white restoration when the flag remains set
after the call. It resets the current AsciiInf singleton's alignments and
alpha, then clears 0x100 even on an inactive or invalid-VM path. The target
assumes child script 3 exists after a successful root lookup; no extra null
check was added. The singleton is reloaded after text submission, as in the
target, rather than resetting an earlier cached pointer.
Complete Draw review (`.analysis/card-draw-complete-review.txt`),
positions and literals (`.analysis/card-draw-data.txt`),
[source](../src/CardInf.cpp).

The first Draw body was 338B: it cached flags and duplicated early cleanup,
which also moved the compiler's automatic loop alignment. One shared cleanup
restored the 322B extent but left the invalid-ID store after the flag clear.
Separating ID resolution into a natural inline helper, before the shared
cleanup, reproduces the target's ID-store/flag-clear order. A structured
positive-root branch instead produced 328B. Equal length alone was not
accepted, and no manual padding or register hints were introduced.
Initial diagnostic (`.analysis/card-callbacks-first-draw.json`),
shared cleanup diagnostic (`.analysis/card-callbacks-refined-draw.json`),
structured branch diagnostic (`.analysis/card-callbacks-structured-draw.json`),
resolved-ID diagnostic (`.analysis/card-callbacks-value-draw.json`).

AsciiInf::CreateText (`0x004015F0`, 407B / 1 field) has a signed capacity
check at 320. Each queued entry is 0x164 bytes, beginning at manager +0x9E4;
text count is +0x1C848 and next ID is +0x1C888. The extra 0x164-byte region
between the declared 320 entries and count remains unclassified, rather
than being treated as proof of a 321-entry array. The header is a partial
manager view, not a recovered complete object size. The method copies the
text, position, colors, scale, style, alignment and other observed current
state in target order; it does not clear the whole entry or initialize the
untouched +0x124 field. It resets the embedded timer, increments a distinct
text-ID counter, changes a wrapped zero to 1, stores the new ID and returns
it. Ordinary `strcpy` under the fixed owner flags naturally emits the target
copy loop and its alignment.
Complete core review (`.analysis/ascii-text-core-review.txt`),
[partial queue layout](../src/AsciiInf.hpp), [source](../src/AsciiInf.cpp).

Both text methods return a small `AsciiTextId` structure by value, rather
than an integer or an AnmId. This naturally explains their hidden result
buffers. CreateText uses a private EDX receiver, EAX position, ECX string
and stack result pointer, ending in RET 4. The variadic CreateTextF wrapper
(`0x00401790`, 85B / 4 fields) uses private EDI/ESI for receiver/result and
retains the ordinary vsprintf call and security-cookie edges. A direct
`return CreateText(...)` emitted only 75B because it forwarded the outer
result buffer. Assigning the real returned ID to a local result, then
returning that value, restores the target's distinct temporary and copy in
85B. No ABI misdeclaration or support profile change was used. The bounded
AsciiInf probe consumes both returned IDs through the real methods.
Wrapper review (`.analysis/card-text-create-review.txt`),
direct-return diagnostic (`.analysis/card-callbacks-first-text-format.json`),
local-assignment diagnostic (`.analysis/card-callbacks-refined-text-format.json`),
[probe](../probes/ascii-inf-context.cpp).

The two callback extents are individually 10B, at 0x0040DD50 and 0x0040DD60,
with one call field each. They receive the Chain argument in ECX and call
the real Update/Draw bodies, whose private receivers are EDI/EBX. Their
existing medium-confidence authored classifications are retained: matching
explicit C++ callbacks does not settle whether the original source wrote
these bridges or LTCG emitted convention adapters. The padding between
the two entries belongs to neither accepted extent.
Independent entry/span review (`.analysis/card-lifecycle-and-callback-spans.txt`).

CardInf::Update (`0x0040D850`) now has a complete 507B / 16-field frontier.
It advances active frames, clears an auxiliary flag at pre-increment
frame 60 or later, decays the bonus from frame 300 unless flag 0x10 is set,
and rounds the result toward a multiple of ten using signed remainder. The
120-frame visibility logic runs after the timer increment: crossing below
96 sends interrupt 3 to three VMs and sets flag 8; crossing above 128 sends
interrupt 2 and clears it. The target uses ordered comparisons. The tracked
actor position is smoothed through separate rounded delta and step vectors,
using float 0.05 widened to double (`3FA99999A0000000`). A successful position
VM lookup receives the game-to-screen offsets; the observed gate state can
clear flag 0x40.
Complete Update review (`.analysis/card-update-active-interval-review.txt`),
constant reads (`.analysis/card-update-constants.txt`).

Capturing the ANM manager before vector arithmetic restores its target load
position. The remaining ordinary differences are +375..+382 and +390..+397:
the Y/Z adds load tracked coordinates before the temporary, whereas the
target loads the temporary first. All 16 fields replay; no exact credit is
given. Expanding scalar assignments produced 511B and retained an x87 value
across VM lookup. A vector-by-value sum produced 525B; a pointer-output vector
helper returned to 507B with the same 16-byte mismatch. These natural source
shapes did not resolve the operand-order frontier. The four accessed global
roots are represented only as observed partial views; their original class
identities remain unresolved.
Scalar diagnostic (`.analysis/card-callbacks-structured-update.json`),
value diagnostic (`.analysis/card-callbacks-value-update.json`),
pointer diagnostic (`.analysis/card-callbacks-pointer-update.json`),
global writer review (`.analysis/card-global-writers-review.txt`).

Final replay covers **22 complete owners in six cold contexts**: all ten
retained exact owners and the five new ones pass, while seven frontiers are
rejected. CardInf/AsciiInf primary contexts have 40 inputs, the three
frame/viewport/Present contexts have 39, and post-Present retains four.
Adaptive Present remains a two-byte +90/+92 frontier; the frame and camera
frontiers retain their previous rejection modes. The ledgers now contain
**432 source mappings / 351 exact functions / 24,884 exact bytes**, including
**342 authored exact functions / 24,524 authored bytes**. Update receives no
partial credit, so authored source-present backlog grows by one to 81. Native
product and runtime closure remain unproved. No compiler profiles or Oracle
tools changed; only the affected contexts were cold-built.
Cold construction (`.analysis/card-callbacks-final-build.log`),
complete current comparisons (`.analysis/card-callbacks-final-results.json`).

The next referenced activation and termination entries are 0x0040DD70 and
0x0040E350, called at 0x0041B4AE / 0x0041B4E1 inside the same large script
owner. Their ledger extents are 1496B / 398B. Activation's Ghidra body lists
only 1417 instruction bytes: the complete 1496B owner hypothesis also covers
filler and four physical tables at 0x0040E300/310/324/338. These data references
into switch handlers are owned tables, not unrelated external entries.
Review the whole physical extent before implementing or accepting that unit.
The nearby 54B helper at 0x0040E4E0 adds signed amount / 10 to global
0x004B4CC4 and caps it at 999999999; termination contains the same arithmetic
inline. These are target observations only, with no new source or exact credit.
Entry, callers and termination review (`.analysis/card-start-stop-next-review.txt`),
complete activation instruction listing (`.analysis/card-start-complete-code-next.txt`),
table reads (`.analysis/card-start-owned-tables-next.txt`).

## Card activation, notification dispatch and VM text (2026-11-26)

Original Japanese TH12.8 v1.00a now has complete maintained source for the
CardInf activation/termination entries, the shared score increment, the
notification dispatcher and all four directly related VM-text routines.
These eight target owners total 3,751 bytes. The shared AddScore helper now
passes its complete 54B / three-field pinned VC10 RTM `/O2 /Ob1 /Oy- /GL`
primary-TU comparison. The other seven owners remain source frontiers; their
bytes receive no exact credit.
[Actions](../src/CardInfActions.cpp), [notification source](../src/PopupNotifications.cpp),
[text source](../src/AnmText.cpp),
complete target fields (`.analysis/card-activity-target-fields.json`).

| Target owner | Address | Complete extent / address fields |
| --- | --- | --- |
| CardInfActions::Start | 0x0040DD70 | 1496B / 63 |
| CardInfActions::Finish | 0x0040E350 | 398B / 20 |
| AddScore | 0x0040E4E0 | 54B / 3 |
| PopupNotifications::Show | 0x00424B80 | 1072B / 56 |
| RenderAnmSpriteText | 0x00466130 | 210B / 9 |
| AnmTextVmView::DrawTextAt | 0x00466210 | 132B / 4 |
| AnmTextVmView::DrawCenteredText | 0x004662A0 | 196B / 6 |
| AnmTextVmView::DrawTextAtHalfCenter | 0x00466370 | 193B / 5 |

Activation's 1496B owner includes 1417 Ghidra instruction bytes, 69 table
bytes and ten physical filler bytes. Its two byte-dispatch tables are 17B
at +1440 and 16B at +1480; those are raw-compared data spans. Four-entry and five-entry
absolute tables and both byte-table address operands remain explicit
local relocations. The dispatcher at 0x00424B80 is only 15B in Ghidra's
function body, but independent span review covers 1032B of code/alignment
and its 40B table through 0x00424FAF. The ten table references stay inside
the complete owner. Neither sparse auto-analysis body may crop a comparison.
Activation bytes (`.analysis/card-start-owned-extent.txt`),
activation instructions (`.analysis/card-start-complete-code-next.txt`),
dispatcher code (`.analysis/card-message-code-complete.txt`),
dispatcher table (`.analysis/card-message-owned-table.txt`).

Start resets the timer, stores card index at +0x78, copies the name, writes
`(flags & ~0x30) | 7`, captures the observed gate flag, clears the clock bit
and sets active frames to one. It creates scripts 1/2 from AsciiInf's resource
at +0x1C894 and script 0x4A from Supervisor +0x590. Resource views at global
0x004B8930 +0x8A7F9C and actor-manager +0x8C supply the other effects.
It tracks the actor position, writes the duration into child scripts 0x9C/0x9D,
and installs the stage-dependent bonus. Only initialBonus is capped at
99999999; the simultaneously assigned current bonus is not reclamped.

The history root is 0x004B8A88, records begin at +0x37A0, and stride is 0x98.
The name begins at record +0; its capacity is unresolved. The four observed
counters are +0x80/+0x84/+0x88/+0x8C and stop incrementing at 99999. Start
updates +0x8C when replay-storage +0x10 is not 1. Finish always updates +0x88
on an active exit, updates +0x80 on flag 2 when mode is not 1, and updates
+0x84 on the flag-2/flag-4 path. These are distinct operations. The partial
views do not establish complete owning classes or a record-array capacity.
[Views](../src/CardActivityViews.hpp),
activation/termination review (`.analysis/card-start-stop-next-review.txt`).

The first Start source cached a particular history record and emitted 1500B.
The target instead caches the storage root and reloads card index after each
child binding. Correcting that real data flow emitted 1516B in the private
candidate; the shorter first body was not accepted. Position-VM resolution
likewise reuses the captured ANM manager for its last two lookups. Both fixes
are retained; the final primary Start contribution is 1504B vs target 1496B. The first
field inventory missed the two indexed byte-table address operands; both
were added before acceptance. A cold build was stopped to apply these
corrections, leaving no receipt for that interrupted construction.
First source observation (`.analysis/card-activity-first-start.json`),
history-root observation (`.analysis/card-activity-history-root-start.json`),
interrupted build (`.analysis/card-activity-before-manager-cache-aborted-build.log`).

Finish sends interrupt 1 to the three UI VMs, clears active state, deletes
auxiliary/position IDs and clears the gate flag. The flag-2 paths play sound
0x30, show kind 7 or 8 and add bonus / 10 to score. The other path shows kind
9 without adding score. The separate AddScore helper takes a signed amount,
adds amount / 10 to global 0x004B4CC4 and caps it at 999999999, with no lower
clamp. Other gameplay callers use this helper too; the source namespace
is a grouping, not proof of original class ownership.

The notification view at 0x004B8950 has digits at +0x5860, separators at
+0x5880/+0x5884, primary/secondary labels at +0x5888/+0x588C, a marker at
+0x58D4, its active flag at +0x58D8 and resource at +0x5A34. Kinds 0/1 use
scripts 0x2D/0x2E; kinds 2/3/4 use secondary scripts 0x2F/0x30/0x31; 5 is
empty; 6 uses 0x32; 7/8 use 0xAA/0xAB; 9 uses 0xAC. Kinds 0/7/8 build eight
digits with scripts 9..16 and bind files 0xF3 + digit. Leading zero VMs are
hidden until a nonzero digit. Separators use scripts 17/18 at values >= one
million/one thousand and bind file 0xFD. Kinds 0/1/7/8/9 also create marker
script 0x50. The target dispatch has no bounds check. Four reviewed non-card
call sites encode kinds 3/4/4/2, without source credit. The 278B score-display
caller physically retains a Show(3, 0) edge after OR 4 / TEST AL,4; the branch
appears unreachable and must not disappear from a claimed complete extent.
Real callers (`.analysis/card-popup-real-callers-review.txt`).

A probe using only the global notification pointer let LTCG eliminate the
receiver; Finish became 347B and Show 1024B. A generic receiver preserved
the object interface but produced 374B/1020B, still differing from target
EDI receiver/EAX kind plus kind/value stack slots and RET 8. Keep the ordinary
member interface rather than inventing a custom register declaration. The
probe now uses the observed constant notification kinds and both other text
interfaces. Those changes did not close the private candidate.
Global-only observation (`.analysis/card-activity-first-popup.json`),
generic observation (`.analysis/card-activity-generic-popup.json`).

The text routines use VM font byte +0x4D0 and set VM flag 1 after rendering.
The sprite helper converts four rectangle floats to integers, defaults
nonpositive font widths to 17, skips widths 1..8 and selects the two observed
fastcall texture-text boundaries at 0x00452840/0x00452B00. Those backend bodies
remain external declarations, with ECX/EDX texture/text and seven/six stack
arguments respectively; no substitute implementations were added.
Sprite helper and conversion (`.analysis/card-text-raster-dependency-review.txt`),
backend ABI review (`.analysis/card-text-backend-abi-review.txt`),
first backend return (`.analysis/card-text-first-backend-return.txt`).

DrawTextAt forwards the caller X. Centered text converts
` spriteWidth - unsignedGlyphSpan / 2 ` to int; half-center first converts
spriteWidth to signed int and divides by two, then subtracts unsignedGlyphSpan
/ 4. The rounding order is distinct. All wrappers use vsprintf and preserve
cookie calls. A 132-byte decompiler buffer hypothesis and the 128-byte source
both emitted a 215B centered wrapper; frame displacement alone does not prove
capacity. The maintained 128-byte capacity remains a source hypothesis. The
sprite helper emits 194B vs 210B: target ESP alignment/cookie accesses differ
from source EBP accesses. Scalar vs aggregate RECT initialization did not
resolve it. Do not insert alignment hints or padding to close these gaps.
Other wrapper review (`.analysis/anm-text-three-wrapper-review.txt`),
text-family observations (`.analysis/card-activity-text-family-center-text.json`),
sprite observation (`.analysis/card-activity-text-family-sprite-text.json`).

A private scoped-lock version of AnmResource::CreateVm did not fix caller
codegen. Both the maintained and scoped-lock bodies already write the return
ID before unlock through return-value optimization; both emit 363B with the same ordinary bytes and 18-field layout
in this context. The hypothesis that lexical unlock-before-return caused
the mismatch was falsified. The shared factory source and its 81 previously exact dependent
units were left unchanged. This experiment grants no exact credit.
Scoped-lock observation (`.analysis/card-activity-lock-vm-create.json`),
factory target (`.analysis/card-create-vm-return-review.txt`),
private recipe (`.analysis/card-activity-lock-relink.py`).



Final comparisons cover **eight complete target owners in three cold
44-source primary contexts**: AddScore is exact (54B / three fields), and
seven other owners are rejected. Candidate/target extents are Start
1504/1496, Finish 374/398, Show 1020/1072, sprite text 194/210, explicit-X text
142/132, centered text 215/196 and half-center text 201/193. These size gaps
are not ordinary-byte difference counts, and no cropped comparison is used.
Only new source/context inputs changed; existing shared sources, headers,
profiles and their canonical units were left intact. No broad replay or
Oracle infrastructure tests were needed. The ledgers now contain **440
source mappings / 352 exact functions / 24,938 exact bytes**, including
**343 authored exact functions / 24,578 authored bytes**. Native product and
runtime closure remain unproved.
Cold construction (`.analysis/card-activity-final-build.log`),
complete results (`.analysis/card-activity-final-results.json`),
sources and profiles (`.analysis/card-activity-final-scope.json`).


## Open questions

- Per-unit flags, the TU partition, which objects were `/GL`, the library set
  and the link order. Both lanes in the handoff reproduce exact owners, so
  the split between normal and LTCG objects is still a hypothesis per file.
- Remaining LTCG register-allocation and stack-layout frontiers: why VC10
  leaves 4 unused bytes above `__security_cookie` in `ClearD3DTexture`
  (`0x00467BD0`), two extra 4-byte slots in `CreateGameWindow` (`0x00455320`),
  keeps values in memory across stores (`ZunTimer::Add`, `LaserInfiniteInf::Slot01`),
  and swaps `ECX`/`EDX` in `Chain::CutImpl` (`0x004686D0`).

## Texture-text rendering and scratch-image alpha passes (2026-11-26)

The Japanese v1.00a target's two texture-text backends share one scratch
image for the GDI work. Four complete owners
now have natural source in [TextTexture.cpp](../src/TextTexture.cpp), compiled
with pinned VC10 RTM `/O2 /Ob1 /Oy- /GL`. Source presence does not grant exact
credit. The full target scopes are:

| Owner | Target extent | Address fields |
| --- | --- | ---: |
| FillTransparentTextColors | 0x004519C0..0x00451CF0, 817B | 14 |
| InvertTextImageAlpha | 0x00451D00..0x00451DA5, 166B | 3 |
| DrawTextToTexture | 0x00452840..0x00452AF7, 696B | 42 |
| DrawAlternateTextToTexture | 0x00452B00..0x00452D47, 584B | 37 |

The two draw owners include seven absolute switch-table entries each. The
alternate owner additionally owns two alignment bytes before its table; its
554 instruction bytes are not the complete 584B owner. The field ledger comes
from complete attested instruction/raw-byte queries, including every table
entry. The target has no PE base-relocation entries to use as a substitute
for reviewing those fields. [Complete draw instructions](../.analysis/texture-text-backends-code.txt),
[primary raw owner](../.analysis/texture-text-first-owned.txt),
[alternate raw owner](../.analysis/texture-text-remaining-owned.txt),
[helper instructions](../.analysis/texture-text-helper-complete.txt),
[helper references and alpha inversion](../.analysis/texture-text-helper-review.txt),
field inventory (`.analysis/texture-text-target-fields.json`).

`0x00451D00` is alpha inversion, rather than a font/DIB allocation helper.
It processes signed `pitch * rows` bytes: complements each A8R8G8B8 alpha
byte, toggles the A4R4G4B4 alpha nibble, or flips the one-bit A1R5G5B5 alpha
and clears RGB when the result is transparent. Other formats return false.
The natural typed 1555 pixel iterator plus logical alpha negation reproduces
the target's unusual NOT/XOR/AND bitfield sequence; byte-offset iteration and
bitwise field complement initially emitted 182B, then 169B with the typed
iterator. The final diagnostic owner has the full 166B but still differs in
register allocation/load order. No register hints or profile changes were used.

`0x004519C0` fills zero-alpha pixels from the left, right, previous-row and
next-row neighbors whose alpha is nonzero. It averages each RGB sum only
when more than one neighbor contributes. A8R8G8B8 writes those averages;
A4R4G4B4 halves them before assigning the bitfields. The scan pointer advances
continuously by pixel size across `width * rows`, while vertical neighbor
addresses use signed pitch / pixel size. Bottom-neighbor eligibility uses
full scratch-image height, not the requested row count. Unsupported formats
still return true. The maintained source retains these distinctions.

The partial [TextImageState view](../src/TextTexture.hpp) starts at
`0x004B4ED0`: format +0, width +4, height +8, byte count +0xC, signed pitch
+0x10, HDC +0x14, unknown eight bytes +0x18, and pixel pointer +0x20. The
initialization/destruction writes support this contiguous view; original
object identity and initialization ownership remain open. Font selection
uses default `0x004D2ACC`, IDs 1..5 at `0x004D2AC8/C4/C0/BC/B8`, ID 6 at
`0x004D0AB4`, and ID 7 at `0x004B8AA4`.
State references (`.analysis/texture-text-global-refs.txt`),
destructor review (`.analysis/texture-text-initialization-review.txt`).

Both draw functions receive texture in ECX and text in EDX, with seven/six
stack arguments and `RET 28/24`. They select a font, clamp font width to at
least 17, invert alpha for `fontWidth * 2 + 6` rows, draw with transparent GDI
background mode, invert alpha again and fill transparent RGB. The ordinary
backend first clears the scratch image and draws four outline offsets plus
foreground; the alternate fills 16-bit pixels from the observed COLORREF
nibbles and draws foreground alone. Nonzero spacing draws two-byte pairs,
advancing X by spacing; zero spacing sends the whole string to TextOutA.
The last two parameters throughout AnmText are therefore **font, spacing**;
prior `option, font` parameter names were wrong, although argument order and
types were unchanged.

After drawing, the target selects the old font a second time and reuses the
same API temporary for `GetSurfaceLevel(0, &object)`. It uploads source
`{0, 0, min((rect.right - rect.left) * 2 + 22, 1024), fontWidth * 2 + 2}`
through D3DXLoadSurfaceFromMemory with filter 4 and color key 0, then releases
a nonnull surface. The code does not test GetSurfaceLevel's HRESULT or invent
a fallback surface. Separate font/surface locals emitted the correct 696B
but 16 ordinary stack-slot differences. Giving the GDI phase a separate
scope did not change the bytes. Reusing the observed temporary reduced the
diagnostic ordinary differences to two, both associated with a private
LTCG exchange of texture/RECT argument locations. Taking both backend
addresses in a temporary probe instead emitted 700B and did not close the
owner; that probe experiment was removed. The alternate remains affected
by compiler recognition of its fill loop as REP STOS and by register/stack
allocation. Do not add volatile stores, dummy calls or padding to suppress it.
First diagnostic (`.analysis/texture-text-first-observations.json`),
scope experiment (`.analysis/texture-text-scopes-observations.json`),
typed pixels (`.analysis/texture-text-pixels-observations.json`),
reused state/temporary (`.analysis/texture-text-state-observations.json`),
rejected address-taking probe (`.analysis/texture-text-abi-observations.json`).

The canonical TextTexture cold comparison confirms the ordinary draw owner is
**696B with all 42 fields replayed**, but ordinary bytes **+533/+580** still
differ; it remains a frontier. Alpha inversion has the target's full 166B,
but its three-field offset set differs and is rejected before byte comparison.
Fill is 823/817B and alternate drawing 592/584B. The alternate target has
**37** fields (including a repeated byte-count load), whereas the candidate
has 36. None of these four receives an exact row.
Canonical backend results (`.analysis/texture-text-backend-results.json`),
cold owner/field diagnostics (`.analysis/texture-text-cold-observations.json`).

The next real dependencies are already reviewed at `0x00451740` (413B,
scratch-image creation) and `0x004525D0` (516B, image/font/noise setup).
Creation uses a 108B BITMAPV4HEADER, width 1024, physical DIB height **-129**,
logical stored height 128, and byte count `pitch * 128`. Keep that one-row
difference. Setup tries format 26, then 21 only if the first attempt fails.
It fills a 256-byte noise table from the existing protected RNG path and
creates the eight observed fonts. GDI old bitmap / owned bitmap are at
scratch-state +0x18/+0x1C; the current rendering view leaves them unknown
because their source owners are not yet implemented. The format-mask table
at `0x004B1960` has 24-byte records, resolved by the data query below.
[Next dependency review](../.analysis/text-image-init-font-next-review.txt).

The attested format query resolves the complete table: six 24-byte records,
then one all-zero record with format -1, ending at `0x004B1A07`. Record fields
are format, bits per pixel, alpha mask, red mask, green mask, blue mask.
The format order is **22, 21, 24, 23, 25, 26, -1**; bit depths are 32, 32,
16, 16, 16, 16. Format 26 uses masks F000/F00/F0/F; format 21 uses
FF000000/FF0000/FF00/FF. The extra 24 bytes in the 192-byte query belong
to following data, not this table. [Format records](../.analysis/text-image-format-records.txt).

The caller contexts now include the real texture-text and alpha/color bodies
as a 45th source. Scoped cold comparisons retain AddScore's exact 54B / three
DIR32 fields. Start and Finish remain 1504/1496B and 374/398B. The sprite-text
helper changes from the former external-backend context's 194B to 214B
against 210B; the explicit-X, centered and half-center wrappers remain
142/132B, 215/196B and 201/193B. These are full owner sizes, not byte-difference
counts. Card and score replay (`.analysis/texture-text-card-results.json`),
VM-text replay (`.analysis/texture-text-vm-results.json`).

The typed-texture hypothesis was subsequently tested and falsified: using
IDirect3DTexture9* still emits the same ordinary +533/+580 differences.
See the lifetime checkpoint below for the retained result; do not repeat it.

All four 45-source contexts cold-built successfully. The twelve affected
owners have complete strict results: AddScore remains exact, and the eleven
frontiers are rejected. Popup Show remains 1020/1072B. No previous result was
rewritten, and none of the four new source mappings entered matches.csv.
[Final comparison set](../.analysis/texture-text-final-results.json),
affected source graph (`.analysis/texture-text-affected-scope.json`),
cold build log (`.analysis/texture-text-cold-build.log`).

## Scratch-image lifetime and font setup (2026-11-26)

Five Japanese v1.00a owners in [TextImageLifetime.cpp](../src/TextImageLifetime.cpp)
are newly exact under pinned VC10 RTM: scratch-image destruction 105B,
default-format initialization 22B, creation 413B, font setup 516B and font
cleanup 83B. Their complete primary PDB contributions total **1,139B**, with
all **80 address fields** replayed at the correct offsets, types, targets,
addends and call identities, and zero remaining byte differences. The final
three-source context was cold-built after adding cleanup, then all five
owners were compared again. Totals are **357 exact / 26,077B**; authored exact
bytes are **25,717B**. Native product/runtime closure remains unproved.
[Final cold results](../.analysis/text-image-lifetime-final-results.json),
[scope](../.analysis/text-image-lifetime-final-scope.json),
[cold build](../.analysis/text-image-lifetime-final-cold-build.log),
[target fields](../.analysis/text-image-lifetime-target-fields.json).

This context keeps the primary `/O2 /Ob1 /Oy- /GL` profile. Its real Rng.cpp
support uses `/O2 /Oy- /GL` without `/Ob1`: the target's font setup physically
contains the complete GetU16 operation, both critical-section gates and the
256-iteration noise fill. With `/Ob1` on that support, the candidate instead
calls GetU16 and owns only 405B. Allowing ordinary inlining on the RNG support
reproduces the target's 516B and all 32 address fields. The established RNG
primary context and source were not changed. This proves a reproducible
linked context, not the original TU partition or compiler settings.
Initial out-of-line RNG candidate (`.analysis/text-image-lifetime-first-observations.json`),
inlined support candidate (`.analysis/text-image-lifetime-inline-observations.json`).

Creation first calls destruction, clears a 108-byte BITMAPV4HEADER and
searches the mutable 24-byte format records. The lookup returns null only
for requested format -1; reaching the sentinel for another unsupported
format still returns its address. Preserve that observed behavior instead
of adding an unsupported-format rejection. Pitch uses signed divisions:
`((1024 * bitsPerPixel / 8 + 3) / 4) * 4`. The DIB has width 1024 and height
**-129**, while logical stored height and byte count are **128** rows.
CreateDIBSection failure returns false; success clears the image bytes,
creates/selects a memory DC and publishes the handles and dimensions.
No new CreateCompatibleDC/SelectObject failure branch is added.
[Complete creation review](../.analysis/text-image-init-font-next-review.txt),
[format records](../.analysis/text-image-format-records.txt).

Destruction returns false for a null DC. Otherwise it restores the previous
bitmap, deletes DC and bitmap, clears width/height/DC/bitmap/previous/pixels,
sets format -1 and returns true; pitch and byte count remain unchanged.
A nonnull-DC block followed by return false reproduces the target's 105B
branch layout. The earlier early-return spelling had the same full size
but the opposite branch layout and field positions. In creation, assigning
byte count before format produces the observed EDX size / EAX format
writeback and closes the initial ordinary +328/+351 and field-binding gap.
Destructor review (`.analysis/texture-text-initialization-review.txt`).

The unreferenced 22B wrapper tries A4R4G4B4, returns true on success and
otherwise returns the A8R8G8B8 result. Its boundary remains reviewed at
medium confidence despite exact codegen. Font setup also tries formats
26 then 21, but continues into noise/font creation even if both fail.
Noise bytes are GetU16 >> 9 at 0x004B4DD0; the RNG state is 0x004D2AE0 with
counter +4. The eight CreateFontA calls use CP932 full-width-MS Gothic and
Mincho face names, Shift-JIS charset, quality 4 and pitch/family 17:

| Stored handle | Height | Weight | Face |
| --- | ---: | ---: | --- |
| Default / 0x004D2ACC | 32 | 400 | Gothic |
| Font 4 / 0x004D2ABC | 40 | 400 | Gothic |
| Font 1 / 0x004D2AC8 | 32 | 600 | Mincho |
| Font 5 / 0x004D2AB8 | 40 | 600 | Mincho |
| Font 2 / 0x004D2AC4 | 15 | 700 | Gothic |
| Font 3 / 0x004D2AC0 | 15 | 700 | Mincho |
| Font 6 / 0x004D0AB4 | 15 | 700 | Gothic |
| Font 7 / 0x004B8AA4 | 15 | 700 | Mincho |

The duplicate font-parameter calls still create separate handles.
The 83B cleanup calls image destruction, then DeleteObject for default,
2, 4, 6, 1, 3, 5, 7, without null checks or clearing the font globals.
It has no incoming/interior references and keeps medium boundary confidence.
[Default wrapper](../.analysis/text-image-default-init-span.txt),
[font names](../.analysis/text-image-font-names.txt),
[font cleanup](../.analysis/text-fonts-destroy-owned-span.txt),
real startup/shutdown callers (`.analysis/text-image-lifetime-callers.txt`).

The proposed typed-texture experiment was falsified: using
IDirect3DTexture9* for the two drawing parameters still emits 696B with the
same ordinary +533/+580 differences; other observed owner sizes and field
layouts are unchanged. Only decorated symbols differ. The experiment stayed
private, so TextTexture/AnmText source, their four canonical contexts and
AddScore's evidence remain unchanged. Do not retry this type hypothesis.
Typed-texture result (`.analysis/texture-text-typed-observations.json`).

## VC10 LTCG batch-reconstruction findings (2026-11-28)

Observed across `CleanBatchF..N`, `EhBatchA..F`, and `StlStringBatch` under
pinned VC10 RTM (`cl 16.00.30319.01`, `link 10.00.30319.01`) with
`/O2 /Ob1 /Oy- /GL` (and `/EHsc` for EH owners):

- **Non-virtual destructor on a polymorphic class (`CbnEnemy::~CbnEnemy`,
  `0x00415EC0`, 344B):** When a base class has a virtual method other than the
  destructor and `~Derived()` is non-virtual, VC10 still emits the derived/base
  vtable stores (`mov [edi], vtbl`) while allowing LTCG to pass `this` in `eax`
  instead of forcing `ecx`.
- **Member call vs free-function register choice (`CbkGui::Draw`, `0x004225F0`,
  138B):** Calling `g_AnmMgr->DrawVm(vm)` loads `g_AnmMgr` into `ecx` (6B
  `8B 0D`) before `lea eax, [ebx+0x5378]; push ecx`, whereas a free function
  `DrawVm(vm, g_AnmMgr)` loads `g_AnmMgr` into `eax` (5B `A1`) and pushes it
  first (`-1B`).
- **Dead-`this` elimination and `edx` tail calls (`CblSwapKey`, `0x004496F0`,
  199B):** Calling a member function `g_SeMgr.PlaySe(7)` whose body does not
  reference `this` lets LTCG eliminate `this` (`ecx`) and pass the integer
  argument in `edx`, enabling the tail call `mov edx, 7; pop edi; jmp`.
- **Intra-function jump tables (`CblScoreTable::GetStageValue`, `0x0044F430`,
  156B):** Switch jump-table `DIR32` relocations targeting addresses inside the
  function's own `[va, va + size)` extent are declared with `local = true` in
  `config/match-units.toml` (no `symbol` key).
- **VC10 `<string>` STL instantiations (`StlStringBatch`, 10 exact units /
  324B, plus `CleanBatchM` `std::string::erase` 112B):** Exercising standard
  `std::string` methods under `/Ob1 /Oy- /EHsc` reproduces exact VC10 STL
  helpers (`_Inside`, `char_traits<char>::copy`, `max_size`, `bad_alloc`
  ctors/dtors/scalar-deleting-dtor, `_Allocate<char>`, `allocator<char>::allocate`,
  `erase`). Two current `compare-linked-function.py` limitations were observed
  on remaining STL helpers:
  1. Multi-contribution EH functions whose `__catch$` funclets are separate PDB
     section contributions (e.g., `std::string::_Copy` at `0x00453050`, 354B =
     177B body + 131B `catch$0` + 46B `catch$1`, which matched `bad_ins=0`
     across all 354B) fail the single-contribution size check.
  2. `noreturn` helpers ending with a trailing `int3` (`0xCC`) inside the PDB
     contribution (`_Xran` at `0x00452DC0`, `_Xlen` at `0x00452EF0`: 10B in
     `functions.csv` vs 11B PDB contribution) also fail that size check.
- **Avoiding unwanted `/GS` cookies on 12B structs:** Passing `const Vec3*`
  and reading its fields in probe stubs avoids pointer-to-int escape casts
  (`(int)pos`) that trigger VC10 `/GS` stack cookies on local 12B structs.
- **Bit-test and register-tie idioms:**
  - `if (((~(f >> 5)) & 1) && ((~f) & 1))` reproduces `not; test reg, 1`
    instead of VC10 folding `(f & 0x20) == 0 && (f & 1) == 0` into `test ..., 0x21`.
  - In `CbmSumU32` (`0x0046AC00`, 115B), initializing `unsigned int sum = 0;`
    before `byteLen -= byteLen & 3;` flips the entry register assignment from
    `edx` to `ebx` and eliminates all 6 prologue diffs.
  - Plain 1D pointer loop `for (int i = 0; i < 0x1500; ++i) sum += PopCnt(*p++);`
    auto-unrolls 3-way into the exact 252B `CbjCountIceBits` (`0x00410960`).
- **Tracking ledger hygiene:** `scripts/record-source.py` updates five CSVs
  (`config/function-boundaries.csv`, `config/functions.csv`,
  `config/implemented.csv`, `config/matches.csv`, `config/reccmp-functions.csv`).
  Always commit all five CSVs alongside `config/match-units.toml`,
  `docs/PROGRESS.md`, and `resources/progress.svg`.

## VC10 LTCG subsystem-wave findings (2026-11-28, gemini-4-neon)

Verified against TH128 (`resources/th128.exe`, VC10 RTM `cl 16.00.30319.01`,
`link 10.00.30319.01`, `/O2 /Ob1 /Oy- /GL`) across `CleanSmallWaveA..D`,
`LowFpuWaveA..C`, `EngineWave1A/B`, `ScreenFadeWave`, `AnmMgrWave2`,
`AnmWave3`, and `ItemWave1` (+56 exact functions, ~97.8 KB authored exact):

- **Array destructor `__ehvec_dtor` (`??_M`) requires `/EHsc`:** Without `/EHsc`,
  VC10 emits an inline reverse destructor loop (`sub esi, stride; call dtor;
  dec edi; jns`), inflating destructors like `ItemManager::~ItemManager`
  (`0x00428430`, 203B) by +8B. Enabling `/EHsc` emits `call ??_M@YGXPAXIHP6EX0@Z@Z`
  and matches `0x00428430` with 0B diff.
- **Interprocedural stack-alignment (`and esp, -8`) propagation from callees:**
  In VC10 `/GL`, functions with no local `double` (`RenderAnmSpriteText`,
  `UpdateWorldVms`, `SetInterruptAndUpdate`) still emit `and esp, -8` when
  they call a callee with an 8-byte aligned frame (`DrawTextToTexture`,
  `AnmVm::Update`). Putting `__declspec(align(8)) double` inside the probe
  stub reproduces the exact caller `and esp, -8` prologue.
- **`Vec3` stack layout & constructor temporaries:**
  - Declaring a 12-byte `Vec3 d` even when only `d.x`/`d.y` are used reproduces
    the exact stack offsets in 2D rotated-rect geometry (`PointInRotatedRect`
    `0x0046B470` 218B, `CircleInsideRotatedRect` `0x0046B860` 228B).
  - Assigning `v[i].pos = Vec3(x, y, 0.0f)` emits the exact 64B `fstp/mov` temp
    copy sequence in `SfwDrawSolidRect` (`0x00456840`, 474B) and
    `SfwDrawGradientRect` (`0x00456A30`, 488B).
- **x87 intermediate rounding splits:** Splitting `(float)(a - b) * t / dur + b`
  into `float t1 = ... * t; float t2 = t1 / (float)dur; float amp = t2 + b;`
  emits the exact `fstp; fld; fidiv; fstp; fld; fiadd` in
  `ScreenEffect::OnCalcShakeA` (`0x00457010`, 246B).
- **Parameter-slot reuse in circle drawing (`AnmWave3`):** `AddAngles`
  (`0x0046A660`) is `__stdcall` and `Vertex::SetPolar` (`0x004630A0`) is
  `__thiscall`. Copying `float angle = startAngle;` and storing the angle step
  back into `startAngle` reproduces `AnmManager::DrawFilledCircle`
  (`0x00462A00`, 396B exact) and brings `DrawCircleOutline` (`0x00462D60`,
  368B) to a 1B SIB difference.
- **Probe stub register-forcing idioms:** To force a callee's `this` into a
  specific callee-saved register under LTCG, `this` (and any blocker pointers
  loaded from globals, not constant addresses) must be dereferenced **both
  before and after** `Sleep(1)`: `this` alone -> `esi`, +1 runtime pointer ->
  `edi`, +2 runtime pointers -> `ebx`. Take `&Class::Method` in the probe to
  force standard `__thiscall`/`__fastcall`; take `&param` inside the stub to
  keep a parameter on the stack.
- **`fsincos` filtering:** Always scan candidate waves with Capstone for
  `fsincos` before authoring code; per natural-C++ policy, skip the ~22
  functions containing original inline-asm `fsincos`.

## VC10 LTCG large-function & batch findings (2026-11-28)

Verified against TH128 (`resources/th128.exe`, VC10 RTM `cl 16.00.30319.01`,
`link 10.00.30319.01`, `/O2 /Oy- /GL` and `/Ob1`) across `EnemyGetFloatVar`
(`3b1f79a`), `EnemySpawn` (`4ffed7a`), `CleanWaveA` (`66c1fba`), `SmallWave01`
(`9f3c1f6`), `TinyWave01` (`c9b8ddc`), and near-exact frontiers (`EnemyCtor`,
`BulletShootOne`, `LaserRunEx`, `LaserCurveHitbox`, `SurfaceBlit`,
`AsciiDrawString`):

- **Escaping global pointers to prevent over-CSE:** Assigning `g_Global = arg;`
  in the probe entry point tells VC10 LTCG that `g_Global` may alias fields of
  `this`, preventing hoisting/CSE across `this->id = g_Global->nextId;` (fixed
  the -6B reload diff in `Enemy::Enemy` `0x00415A70`).
- **Nested sub-structs for base-pointer caching:** Grouping fields `+0x11C8..+0x5177`
  into `struct EctEnemyData data;` with member constructors causes VC10 to emit
  `lea edi, [esi+0x11c8]` once and reuse `edi` across 13 timer ctors and
  `memset(&data, 0, 0x3fb0)`, eliminating all `ebx`/`edi` swaps.
- **Flushing deferred `add esp, 0xc` before a call:** Declaring a helper as
  `__thiscall` (member) instead of `__cdecl` forces VC10 to emit `add esp, 0xc`
  before the call instead of deferring stack cleanup across it.
- **Pure integer leaf callees preserve `st(0)` and scratch regs:** Removing
  `Sleep(1)` from integer-only probe stubs (`FindSub`, `PlaySe`, `FromAngleLen`,
  `SetScript`) lets VC10 keep `0.0` in `st(0)` and `0` in `edx` across the call.
- **Keeping `operator new` external:** Do not define global `operator new(size_t)`
  in LTCG probes; let `ltcg_link.cold_link` resolve `??2@YAPAXI@Z` as an external
  anchor so `push size; call ??2@YAPAXI@Z; add esp, 4` is preserved.
- **`data_spans` vs PE `DIR32` jump-table relocations:** In `config/match-units.toml`,
  `data_spans` must cover only trailing non-relocated data (such as a switch
  byte-index table, e.g., `EnemyManager::SpawnEnemy` `offset = 620, size = 16`).
  Never include the preceding `DIR32` jump-table pointers in `data_spans`, or
  `compare-linked-function.py` rejects with `declared data span overlaps a PE base relocation`.
- **Unrolling 5x circular-buffer search (`BulletManager::ShootOne`):** Placing
  `if (count >= 2000) return 1;` *outside* `for (count = 0; count < 2000; count++) { if (b->state == 0) break; ... }`
  causes VC10 `/O2` to emit the exact 5x-unrolled search loop.
- **Batch throughput with shared `output_dir`:** Packing 10–25 small/medium
  functions into one TU with `/Ob1` and a shared `output_dir` compiles the whole
  batch in a single ~20s Wine run; `build-match-unit.py --unit <first>` followed
  by `compare-linked-function.py --unit <u_i>` verifies every unit without
  redundant Wine builds.
- **Python inspection API note:** `scripts/linked_image.py` exposes
  `linked_image.PEImage(path).read_address(va, size)` and
  `linked_image.map_publics(map_path)` (returning dicts with `'symbol'` and
  `'address'`). `scripts/record-source.py` takes a descriptive `--boundary`
  note; `target-exact` is not a required literal. Establish a missing source
  mapping without `--exact` before canonical comparison. Add `--exact EVIDENCE`
  only after the complete strict comparison passes; the recording
  command does not run the comparator or validate an exact claim itself.

## VC10 LTCG isolated-TU findings (2026-11-28, claude-opus-5.5, OpusWave01..07)

Verified against TH128 (`resources/th128.exe`, VC10 RTM `cl 16.00.30319.01`,
`link 10.00.30319.01`, `/O2 /Ob1 /Oy- /GL`) on 19 exact functions in
`src/OpusWave01.cpp`..`src/OpusWave07.cpp`. Unresolved externals are
anchored by `ltcg_link.cold_link`, so callees and globals with standard ABIs
can stay declared-only.

- **Probe definitions can change alias analysis.** In these historical
  isolated contexts, a probe-defined global that was never assigned let
  LTCG merge loads across stores (`0x00420020` shrank 36B). Declaring the
  unresolved owner extern avoided that unsupported assumption. A historical
  address-escape control also prevented `rep stos` at `0x004518E0`; it did
  not recover that owner's complete target ABI. These are compiler
  observations, not rules to hide genuine global definitions or add unused
  escape sinks. Recover real owners and uses from TH128 evidence; do not
  introduce dummy clobbers or probe side effects solely to force codegen.
- **Constant-divisor `idiv` vs reciprocal multiply.** VC10 uses magic
  multiplies when the dividend is a register local and `idiv` (sharing
  quotient/remainder) when it is re-read from memory. `0x00420020` needs a
  local struct pointer with every term written as `stats->value / 100 ...`.
- **Probe arguments are constant-propagated into callees.** If every probe
  call passes the same value (`slot = 0xD2`, interrupt `1`, popup value `0`),
  LTCG specialises the callee and the caller loses the argument setup. Add one
  probe call with a runtime value (`0x00445010`, `0x00425080`).
- **Real callee sources fix private conventions.** `src/AsciiInf.cpp` +
  `src/ZunTimer.cpp` give `CreateTextF` its EDI receiver/ESI result slot;
  `src/AnmManager.cpp` + `src/AnmDraw.cpp` + `src/AnmInterp.cpp` give
  `GetVmById` (EDX receiver) and `StopVmById` (interrupt in EBX) once the probe
  also calls `GetVmById` on a non-global receiver and `StopVmById` with a
  runtime interrupt. A probe-local copy of the exact `MenuCursor::Move` body
  reproduces its convention for callers without the shared context.
- **Callee register choice follows the callee's needs.** A stub that keeps its
  parameter across a call receives it in ESI; to get EDI, make the stub pass
  another pointer to a helper whose own parameter lands in ESI
  (`0x0041E9B0`'s bullet-cancel callee).
- **Do not take a function's address when it loops over a `double` vararg.**
  Address-taken + `CreateTextF(..., (double)x)` in a loop makes VC10 emit
  `and esp, -64` in the function; calling it directly keeps the `ebp` frame
  and still leaves the stack parameter (`0x0044DBB0` frontier).
- **Branch layout and NaN semantics.** `if (!(a > b) && !(c < d)) return 1;
  return 0;` reproduces `0x0041F370`'s `test ah, 5 / jnp` out-of-line failure
  blocks; plain `if (a > b) return 0;` inverts the layout. Wall checks use
  `x < -192.0f` but `x >= 192.0f` (`0x0040B3D0`/`0x0040B440`).
- **Shared tails decide shrink-wrapping.** Ending both stage paths with one
  `frameCounter++; return 1;` moves `push edi` before the branch as in
  `0x00441310`; separate returns save EDI too late.
- **`atan2` with an early return.** `double angle = atan2(dy, dx); return
  (float)angle;` after an `if (dy == 0.0f && dx == 0.0f) return PI/2;` gives
  the target's `and esp, -8` frame (`0x0043C330`, `0x0043C3A0`, the latter
  `__fastcall` with the point in ECX). The same body without the early return
  (31B heading helpers) stays unaligned: open.
- **Misc.** A 0x7C4-byte constructor that memsets itself after member
  construction needs separately named `MenuCursor` members, not an array, to
  keep the per-object store order (`0x00410FA0`). The ternary
  `x = c ? a + 17 : g;` creates the target's shared store (`0x004415A0`
  scheduling still open). Packed replay/score structs with `__int64` or
  `double` at 4-byte offsets need `#pragma pack(4)`.

- **Extend an exact context instead of rebuilding it.** Copy the existing
  exact unit's probe body verbatim into the new probe, keep its support
  sources/profile, then add the new functions. Dropping part of the old probe
  (e.g. `ScreenFadeWave`'s gradient/rng calls) changed `SfwDrawSolidRect`'s
  private EDI/EBX convention; with the whole body all five screen-effect
  callbacks (`0x004567D0`..`0x00456EA0`) matched (OpusWave11). Same for
  `ZunTimer` (OpusWave18), `LifecycleWaveB` (OpusWave12) and `Rng` (OpusWave16).
- **Prefer the real callee's source over stubs** when the callee is exact
  somewhere: `SoundManager.cpp` (with its `/O2` support profile) for
  `PlaySfx`/`EnqueueBgmCommand`, `Chain.cpp` + `ThreadInf.cpp` for
  `CreateAndRegister*Immediate` (EBX priority, `this` dropped),
  `BulletHelpers.cpp` so LTCG knows `IsOutOfBounds` preserves ECX/EDX,
  `OneCallBatch1.cpp` for `Oc1ShowGuiAnms` (EDI). Still give the probe one call
  with a non-global receiver so `this` is not dropped (`EnqueueBgmCommand`).
- **Vector updates.** `ZunVec3::operator+=` reproduces the laser steps
  (`0x0042BA20`/`0x004312A0`); bullet `0x0040AB90` needs a D3DXVec3Add-style
  `Add(out, a, b)` with separate pointers (all three components `fld a; fadd
  b`, members reloaded afterwards). Inline by-reference helpers (`vel.Angle()`)
  prevent store-to-load forwarding the same way.
- **Switch block order follows source case order** even with tail-merged
  cases; `0x00457360` needed case 5 written before case 4. A local
  `ZunTimer *t = &timer` fixed one store slot in its timer reset.
- **Misc.** `(float)GetU32()` in a longer expression is not rounded (matches
  the exact `Rng::GetFloatSigned`). `if (g == 0) t = s; else if (g > 1.0f)
  t = s; else t = s / g;` gives `0x00434A20`'s `fld1; fcomp` layout. Three
  identical stores of `0 / -1` into a global struct need an escaped struct
  global to be re-read after `PlaySfx` (`0x004270C0`, `0x0041F410`).
  Free functions whose target receives the object in EAX and an int in ECX
  want the int declared first (`0x00444E70`, `0x00445080`, `0x004278B0`).

- **`/Ob2` gameplay TUs (OpusWave19/22).** With the caller and callee modules
  both at `/Ob2`, `Chain::CreateAndRegister*`, `AnmManager::ReleaseAnm` and
  `ThreadInf::Start` inline exactly as in the target. The inlined
  `CreateAndRegisterDrawImmediate` only matched after `src/Chain.cpp` stored
  `callback` before `onRegistration`/`onDeletion`; that order also keeps all 93
  Chain-dependent exact units (replayed). `AnmManager::PreloadAnm` keeps its
  ECX slot / EBX name convention only when `src/AnmLoading.cpp` (its
  `LoadAnm` callee) is also a support source; otherwise the slot moves to EAX.
- **Effect callback tables.** Slots in the AnmVm effect table (`0x004B1E9C`)
  are `__fastcall (AnmVm *, const float *)`; `0x00412830`/`0x00412B50` matched
  first try with a 4-byte colour union and an inline `SetTimer(1)`.

Open frontiers from the OpusWave batches (none is exact; source exists where a
file is named):

| Target | Size | Where | Remaining difference |
| --- | ---: | --- | --- |
| `0x004518E0` | 66B | notes only | LTCG passes the colour in ECX (free, `__stdcall` or dead-`this` member); target receives EAX. Needs an address-escaped text-image global or the loop becomes `rep stos`. |
| `0x004408E0` | 110B | notes only | `fild [+0xED8]` hoisted above the second pair store; struct vs field copy unchanged. |
| `0x004415A0` | 126B | `src/OpusWave02.cpp` (`Ow2StampReplayStage`) | score load vs frame-stats pointer load order; the ternary store is already required. |
| `0x00410EA0` | 222B | untracked `src/OpusWave03.cpp` | ESI/EDI roles in the ANM group-marking loop and one hoisted load. |
| `0x00438360` | 380B | untracked `src/OpusWave03.cpp` | inlined cursor `Set(0)` keeps three leaves (imm 0 / `xor eax,eax` store / count-1) where VC10 merges the zero leaves. Same blocker in `0x00443690` (378B) and the out-of-line setter `0x00411CE0` (33B, ECX value, EDX cursor). |
| `0x00427260`, `0x00427300`, `0x00424A60`, `0x00426FE0` | 152/150/278/76B | 152B has an unmapped `CleanBatchM.cpp` draft; 150B now maintained in `PlayerBombGauge.cpp` (146B frontier); other entries notes only | `PopupNotifications::Show` gets kind in EAX **and** on the stack with an EDI receiver; neither the real source nor stubs reproduce it, and the callers carry an unexplained 4-byte frame slot. |
| `0x0044DBB0` | 844B | `src/OpusWave05.cpp` (`Ow5DrawHighScoreMenu`) | loop IV allocation (EBX = rank incremented in both branches, exit test on alpha > 0x5F). Never take its address in the probe (looped `double` vararg ⇒ `and esp,-64`). Siblings `0x0044E4D0`/`0x0044D250` untouched. |
| `0x00425240` | 188B | notes only | target computes `index+0x8A` before `GetVmById` and reuses EDI as the second loop temp. |
| heading helpers `0x0041F780`, `0x00432DF0`, `0x0043E440`, `0x004408C0`, `0x0041F7A0`, `0x0043E210`, `0x0041EF00`, `0x00440860` (31–52B); `0x00440690` (141B) | | notes only | target has `and esp,-8` + 8-byte frame; every `atan2f`/`double` form tried stays unaligned (only early-return shapes such as `0x0043C330` align). |
| `0x00412270` | 129B | notes only | `add esp,4` after `operator new` lands one slot late; sibling `0x004123A0` has the same shape. |
| `0x00401AD0` | 2296B | untracked `src/AsciiDrawString.cpp` | three `fld st(1); fmul [scaleY]` vs `fld [scaleY]; fmul st(2)`; operand order and casts do not change it. |
| `0x00415A70` | 1091B | untracked `src/EnemyCtor.cpp` | one `push 0x34` scheduling window; reordering the float stores does not move it. |

## StageFog operations require an opaque PackRgba boundary (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM, `/O2 /Ob1 /Oy- /GL`: the four
complete owners at `0x00406CF0` (61B), `0x00406D30` (67B),
`0x00406D80` (61B), and `0x00406F40` (51B) match exactly in
[src/StageFogOperators.cpp](../src/StageFogOperators.cpp), with
`PackRgba` declared only and the existing StageInterp probe unchanged.
Canonical units: `stage-fog-sub`, `stage-fog-mul`, `stage-fog-add`,
`stage-fog-ctor`; cold construction and strict complete-owner/REL32 replay
passed for all four. Private evidence: `.analysis/stage-fog-review.txt`
and `.analysis/pending/stage-fog-*.result.json`.

Compiling the same bodies alongside the real `PackRgba` body in
`StageInterp.cpp` produced 59/65/59/49B: LTCG knows that the packer
preserves ECX, so it keeps the result pointer there. Keeping the packer
external naturally gives the target's ESI result pointer and ECX call
receiver, including the target scheduling. This is a reproducible source
visibility finding, not proof of the original TU or LTCG partition.
The existing StageInterp context and all its exact consumers are unchanged;
the isolated operators duplicate the candidate definitions for this diagnostic
context and are not to be linked together with StageInterp.cpp as a product.
The constructor has no incoming references in Ghidra; its boundary retains
medium confidence despite its complete exact match.

## ECL literal/variable argument decoding (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Ob1 /Oy- /GL`: the four
complete argument helpers `0x00414430` (43B), `0x00414460` (51B),
`0x0041E190` (49B), and `0x0041E1D0` (57B) are represented by
[src/EclArgDecode.cpp](../src/EclArgDecode.cpp). The VM view reads the
active context at +4; the enemy view first reads the VM pointer at +0x3F7C.
The current instruction's unsigned 16-bit mask at +8 selects the
`GetIntVar`/`GetFloatVar` resolver or the literal value.

Keep the real `EclVmHelpers.cpp` at its existing `/O2 /Oy- /GL` support
profile and reuse the whole existing EclVmHelpers probe. Natural integer
members give ECX receiver/EAX literal/stack index; float members give
EAX receiver/two stack arguments, matching the target private conventions.
The two VM-view owners have no incoming references in Ghidra; preserve
medium boundary confidence. Private target review:
`.analysis/ecl-arg-decode-review.txt` (no external interior references).

**A normalized diagnostic diff of zero is insufficient even for internal
branches.** Initially `if (mask) value = GetFloatVar(value); return value;`
gave the right owner sizes and all instructions, but its false branch skipped
the final `fstp`/`fld` float round-trip (one raw byte wrong per float owner).
`return mask ? GetFloatVar(value) : value;` naturally routes both paths through
that conversion, matching the complete bytes. `mkunit.py` rejected the first
version; only the corrected complete strict comparison can grant exact credit.

`EclVm::JumpToSub` (`0x004708A0`, 28B) remains non-exact. A bounded
`wip.py EclJumpToSub src/EclVmHelpers.cpp probes/ecl-vm-helpers-context.cpp
EclVmHelpersProbe@44` build with the normal WIP `/Ob1` profile reached 28B,
but name argument placement and active-context reloads differ (six normalized
instruction differences). Real `FindSub` visibility lets the compiler combine
loads differently; a matching size alone is insufficient. Private evidence:
`.analysis/ecl-jump-sub-review.txt`, `build/wip/EclJumpToSub/`.

## Transition template: capture duration before timer initialization (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Ob1 /Oy- /GL`:
`TransitionStep<int>::Step` at `0x0045D6C0` is a complete 335B match in
[src/TransitionSteps.cpp](../src/TransitionSteps.cpp). Use the real
`ZunTimer.cpp` plus the whole OpusWave18 timer probe/context; the easing
body is copied from the existing exact `AnmVmScript.cpp` implementation,
not a partial probe stub. Canonical unit: `transition-step-int`.
Private boundary/reference review: `.analysis/transition-steps-review.txt`.

An inline setter taking `duration` **by value** before `Initialize()` is
needed: the target retains the original duration in ECX and then updates
current/previous/currentF through the timer pointer. Directly initializing
and repeatedly reading the member reloads duration and changes store order.
For the integer interpolator, cast only after the full eased sum; storing
`(end - start) * eased` in an integer local truncates too early. The scalar
Hermite branch applies float casts to its weights, multiplies by the member
values, accumulates the complete expression and converts once at the end.
Keeping that expression in the Step body avoids an out-of-line helper under
`/Ob1`. No compiler-profile change or forced-inline directive was needed.

The same file keeps **non-exact** Vec3/Vec2/float candidates. The measured
baseline sizes are 783/607/336B against 783/607/332B. Vec3 still has x87 operand
order and save/restore scheduling differences; Vec2 also has a 0x2C vs 0x28
frame; float has a qword temporary and x87 stack/scheduling differences.
None receives exact credit. The 607B sibling `0x0041EB00` has the same target
shape as the scale interpolation owner but its source type identity is open.
The existing exact `InterpBatch1` unit and all shared inputs remain unchanged.

Reproduce the bounded baseline with:

```bash
scripts/repo-python scripts/wip/wip.py TransitionSteps src/TransitionSteps.cpp \
  probes/transition-steps-context.cpp,src/ZunTimer.cpp,src/OpusWave18.cpp \
  TransitionStepsProbe@16 'Step@?$TransitionStep@UIbVec3:0x004065D0:783' \
  'Step@?$TransitionStep@UIbVec2:0x0045DB20:607' \
  'Step@?$TransitionStep@M:0x0040CCF0:332' \
  'Step@?$TransitionStep@H:0x0045D6C0:335'
```

A separate float-only expression experiment (`.analysis/transitionsteps-float-double.cpp`,
`build/wip/TransitionFloatDouble/`) promoted each Hermite member operand to
`double` after the float weight cast. It left the float Step at 336B with
54 normalized instruction differences, identical to the baseline shape;
the integer Step stayed at 335B with only its six address fields differing.
These casts do not resolve the qword temporary or x87 scheduling. The
canonical source was not changed by this experiment.

## Formatted text with last-entry alignment (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Ob1 /Oy- /GL`: the complete
108B owner `0x00401900` is represented by
[src/AsciiAlignedText.cpp](../src/AsciiAlignedText.cpp), canonical unit
`ascii-create-aligned-text-format`. The independent partial derived view
reuses the existing AsciiInf layout without changing shared headers.
The whole AsciiInf probe plus real `AsciiInf.cpp` and `ZunTimer.cpp` support
naturally reproduces the ESI receiver and EDI result slot.

The function formats into a 256-byte local with `vsprintf`, calls
`CreateText`, then sets `entries[textCount - 1].alignmentX = 1` before
returning the ID. Target displacement `0x9AC` is
`0x9E4 - 0x164 + 0x12C`: entry-array base minus one stride plus alignmentX.
The update is unconditional, including when CreateText hits its capacity;
do not add a success/null guard absent from the target. Private complete
boundary/reference review: `.analysis/ascii-aligned-text-review.txt`
(no external interior references; four callers). The canonical comparison
covers all bytes and four address fields (cookie, vsprintf, CreateText,
security-check call). Original class names remain hypotheses.

## Stage timer setter and static coordinate result (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Ob1 /Oy- /GL`:
`SetStageValueTimer` at `0x00407980` is a complete 95B canonical cold match
in [StageValueHelpers.cpp](../src/StageValueHelpers.cpp), unit
`stage-value-set-timer`. It captures the stage owner pointer at `0x004B8A80`
and initializes/sets its ZunTimer at +0x438D8. Both DIR32 fields (owner
pointer and game-speed pointer) are reviewed. The boundary remains medium
confidence because Ghidra found no incoming references. Private target
review: `.analysis/leaf-state-review.txt`.

The same file's `GetStageScreenPoint` candidate at `0x00426F40` has the
complete 69B instruction shape, including the compiler-generated local
static initialization guard. Its x calculation is `(position.x + 128.0) +
192.0`, y is `position.y + 16.0`, and z is copied. The constants were read
through attested Ghidra (`.analysis/stage-value-constants.txt`). This owner
is **not exact**: the local point and its guard have no public MAP binding.
`mkunit.py`'s nearest-public fallback incorrectly proposed `__ftol2_sse`
plus unrelated large addends for these data addresses. That proposal was
retained privately as `.analysis/pending/StageValueHelpers-with-unresolved-static.toml`
and was not banked. Do not accept guessed linkage identities merely because
substituting target address fields yields the same instructions. A reviewed
way to authenticate these private data owners is still needed.

## Progress helpers need a separate easing TU (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Ob1 /Oy- /GL`: four complete
progress owners match exactly in
[TransitionProgress.cpp](../src/TransitionProgress.cpp), with real
`TransitionSteps.cpp` easing support in a separate TU. Units
`transition-progress-vec3`, `transition-progress-vec2`,
`transition-progress-float`, `transition-progress-fog` cover 44/44/44/50B at
`0x00406C70`, `0x0041EE40`, `0x0040CEF0`, `0x00406CA0`. All four canonical
cold complete-owner/REL32 comparisons passed. Only the fog helper has a
caller in Ghidra; the other three retain medium boundary confidence.
Private target review: `.analysis/transition-progress-review.txt`.

Putting these bodies beside the easing definition in `TransitionSteps.cpp`
left an unused extra 4-byte stack slot (`sub esp,8` instead of `push ecx`),
producing 46/52B owners. Splitting the actual sources while retaining `/GL`
naturally gives the target frame; this is a source-visibility observation,
not proof of the original TU partition. A separate result variable and
unsigned mode subtraction did not fix the same-TU frame. The derived
partial view reuses the existing transition layout without changing shared
headers or the integer Step context.

The correct body directly returns the conditional expression. Assigning it
back to `progress` has the right size but routes its false branch past the
final `fstp`/`fld`, one byte wrong per owner; the complete pre-check rejected
that version. Return-expression spelling plus the separate TU reproduces
both the frame and the common final float conversion.

The existing `TransitionSteps` source/header/probe were restored byte for
byte; the original 335B integer Step passed its strict comparator with its
still-valid canonical receipt (`.analysis/restored-transition-step-int.result.json`).
The new progress source has its own canonical context; no full cold replay
was required.

Additional non-exact Step experiments are retained privately. Field-by-field
vector operators did not fix the target x87 operand order; float `1.0f` and
`2.0f` suffixes did not remove the qword temporary. Reassociating the end
Hermite weight to `(3.0 - 2.0*t)*t*t` reached a 332B float owner but retained
53 normalized instruction differences and shortened the vector owners.
The original Step candidates remain unchanged and non-exact.

## MemFile Seek: preserve the real virtual context (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM: `Pbg::MemFile::Seek` at `0x00450FE0`
remains non-exact. Attested review `.analysis/leaf-state-review.txt` finds
two vtable data references at `0x004A4934` and `0x004A497C`, no external
interior references, and the complete 107B owner.

An isolated Seek-only TU with only direct probe calls lets LTCG change the
virtual method to a private register convention and remove its standard
frame. That is not the target ABI. Use the complete real
`src/PbgMemFile.cpp`, including its destructor/vtable-producing context:

```bash
scripts/repo-python scripts/wip/wip.py PbgMemFileSeek src/PbgMemFile.cpp \
  probes/pbg-memfile-seek-context.cpp PbgMemFileSeekProbe@12 \
  'Seek@MemFile:0x00450FE0:107'
```

The unmodified source gives 112B with the correct __thiscall/ret-8 ABI:
ESI is saved too late and FILE_BEGIN owns a second failure return. Routing
failures through an explicit shared label, either after the switch or in
the FILE_CURRENT case, instead gave 119B and duplicated the positive path.
Both experiments were retained under `.analysis/pbg-memfile-shared-failure-*.cpp`
and the original source was restored byte for byte.

This source also has seven existing normal-COFF exact units and a maintained
`pbg-memfile-seek` frontier with the same original normal profile. A bounded
build/strict comparison of that existing frontier also returned 112B and
rejected the full extent (`0x70` vs `0x6B`), recorded in
`.analysis/pbg-memfile-existing-context.result.json`. No profile was changed
and no /GL owner was converted. This is a source/control-flow frontier,
not a reason to repeat compiler-profile variants. No Seek exact row was added.

## Aligned debug menus and FPS rendering (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Ob1 /Oy- /GL`: the complete
`AlignedScriptTest::Draw` (516B at `0x00444A80`),
`AlignedSoundTest::Draw` (220B at `0x00443810`), and
`GmFpsCounterDraw` (215B at `0x0041FA90`) match canonically in
[AlignedTextDraw.cpp](../src/AlignedTextDraw.cpp). Units:
`aligned-script-test-draw`, `aligned-sound-test-draw`,
`aligned-fps-counter-draw`. All complete-owner/field cold comparisons passed.
Private target evidence: `.analysis/aligned-text-callers-review.txt` and
`.analysis/aligned-text-caller-data.txt`.

Reusing the whole AsciiAlignedText probe and real `AsciiAlignedText.cpp`,
`AsciiInf.cpp`, `ZunTimer.cpp` support gives the menu bodies' private EBX
receiver, the formatted callee's ESI receiver/EDI result slot, and the FPS
function's standard stack argument naturally. No shared source changed.
The script-test body matched on its first build, including both float-to-int
conversions and all states. Sound-test state 1 needs a source `switch`:
an `if (state == 1)` reused EAX=1 for the test/return and produced 224B;
the switch gives the target's load/decrement and 220B extent.

The FPS code preserves float counter+0x34, hides itself in modes 15/4,
uses red below double 30.0 and yellow below float 40.0f, then prints
`%2.1ffps` at (588,470,0) with a double 0.05 adjustment. It restores white
only after drawing. A common final return produced 188B by sharing exit
blocks. An explicit null early return produced 209B with an inverted branch
and a `lea` constant return. Keeping the positive drawing branch with its
own return, followed by the null-path return, naturally reproduces all three
target exit blocks and the complete 215B owner.

Target strings are the actual debug text (`Spt Test`, `Sound Test`,
`Loading %s`, `File %s`, `Ecl %s`, `Quit`), not Ghidra names or neighboring
source guesses. The class/view names and original TU partition remain
hypotheses despite exact function codegen.

The draw registration sites also reference 10B entries at `0x00443900`
(sound, reference `0x004434C3`) and `0x00444CA0` (script, reference
`0x004442D3`). Natural static `__fastcall (void *)` wrappers forwarding to
Draw reproduce `push ebx; mov ebx,ecx; call Draw; pop ebx; ret`. The probe
passes their addresses to the real Chain API declaration, matching the
observed callback role rather than adding register clobbers. Units
`aligned-sound-test-draw-hook` and `aligned-script-test-draw-hook` passed
canonical complete-owner/REL32 comparisons. The original authored-static
wrapper versus compiler-emitted entry-adapter distinction remains unproved;
the existing medium origin confidence was not promoted. Private review:
`.analysis/aligned-text-hooks-review.txt`.

The two wrappers share the existing AlignedTextDraw output context. After
its one cold rebuild, the three existing Draw owners were all strictly
compared again against that same artifact family, without another build.
Results: `.analysis/pending/aligned-*-draw.after-hooks.result.json`.

Semantic naming correction for future work: the old exact `CsbFogMgr`
destructor name at `0x0041F860` denotes the FPS counter's partial view, not
evidence of game fog behavior. It unregisters drawElem and clears
`0x004B894C`, the same global set by the 0x8C-byte GmFpsCounter constructor.
Its source name was left unchanged to avoid touching unrelated exact inputs.

## Timed bullet movement and numeric popup frontier (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Ob1 /Oy- /GL`:
`TimedBulletMove::MoveAndResetTimer` at `0x0040B970` is exact for its complete
206B owner in [MotionPopupHelpers.cpp](../src/MotionPopupHelpers.cpp).
Canonical unit `bullet-move-reset-timer` passed its cold complete-owner
comparison, including both DIR32 game-speed fields at offsets 46/168.
Private evidence: `.analysis/motion-popup-helpers-review.txt` and
`.analysis/pending/bullet-move-reset-timer.result.json`.

The target compares timer.current at +0xFE8 with duration at +0x1018. On
expiry it clears flag bits 0/3 at +0xA20 and returns 1. Otherwise it adds
movement at +0x100C scaled by `g_TimeScale` to position at +0x9D8, resets
the ZunTimer at +0xFE4, and returns 0. A local ZunVec3 delta followed by
the existing real `operator+=` reproduces the target x87 operand order.
The natural same-context method uses the target's private EAX receiver.
There is one external caller and no external interior reference.

The same source maintains the non-exact `numeric-popup-show` frontier at
`0x00444010`, whose full target owner is 210B. The manager pointer is
`0x004B8A90`, cursor is +0x14, and ten 0x40-byte entries start at +0x500.
The function stores decimal digits least-significant first, stores one zero
digit for zero, and uses sentinel 10 for negative values. It sets the style,
resets the timer, copies the position and advances the cursor. The target
receives position in EDI and two integers on the stack, returning with ret 8.
The manager DIR32 field is at offset 10; the timer's game-speed address
field is at offset 158. Both identities were read from the attested target.

The positive-first source produces 206B with 76 instructions, matching the
arithmetic and field-access sequence but keeping the negative block inline.
The target puts that block after the main return and jumps back to the shared
count=1 assignment. A negative-first if/else and explicit reachable labels
both produced 215B, with an extra jump and loop alignment. A guarded do/while
kept the positive-first 206B result. These experiments are retained under
`.analysis/motion-popup-helpers-{negative-first,positive-first,outlined-sentinel}.cpp`.
The canonical strict frontier comparison rejects its PDB contribution size;
no bytes were cropped and no exact row was added.

Both owners use the small probe in `probes/motion-popup-helpers-context.cpp`.
Only the new canonical context was cold-built, serialized through the existing
single-CPU Wine lock. No shared executable input changed. To rebuild the
accepted scope after a source change:

```bash
scripts/repo-python scripts/replay-exact-units.py --source src/MotionPopupHelpers.cpp
```

## StageFog Step: full 735B owner, two remaining addition sites (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Ob1 /Oy- /GL`:
[StageFogStep.cpp](../src/StageFogStep.cpp) now reconstructs the complete
735B owner at `0x004068F0`, with the target 0xD4 stack frame, 254 instructions
and all 16 reviewed relocation/call identities. It remains **non-exact**:
eight normalized instruction differences are isolated to two addition sites.
Canonical frontier: `stage-fog-step`. Private attested target/boundary review:
`.analysis/stage-fog-step-review.txt` (one caller, no interior references).
Attested data read `.analysis/stage-fog-step-constant.txt` confirms the
qword at `0x004A6668` is 3.0 (`0000000000000840`).

In mode 7 the target loads end.f0 before the 28B start copy, then adds the
copy's f0; the candidate first copies start and loads that copy's f0. In
mode 17's final velocity update the target loads end.f0 before velocity.f0;
the candidate commutes those loads. The remaining scalar coefficients,
copies, returns and all call positions agree. Source spelling, complete size
and normalized similarity grant no exact credit.

The useful source findings are specific to this TH128 compiler context:

- Ordinary out-of-line fog definitions in a separate TU produced 577B;
  making them visible in the same TU without `inline` produced 579B. `/Ob1`
  requires inline definitions for the mode-7/17 expansions. The new
  [StageFogInline.hpp](../src/StageFogInline.hpp) supplies their real bodies
  while retaining the opaque PackRgba declaration. This isolated context
  duplicates the existing operators; original source partition is unproved.
- A function-scope result object preserves the target copy/return paths and
  0xD4 frame. Branch-local results with direct return expressions gave a
  0xD0 frame and interleaved qword coefficient spills, despite a 735B extent.
- A float `t - 1` temporary inserted a float round-trip and produced 751B.
  A named double temporary avoided that round-trip but its reuse in w0 gave
  731B. Repeating `(t - 1.0) * (t - 1.0) * (2.0 * t + 1.0)` produces the
  exact target coefficient sequence. `(2*t+1) * ((t-1)*(t-1))` instead moves
  the square computation earlier, retaining four extra instruction differences.
- Swapping all addition operands worsened the mode-17 component loads;
  replacing the explicit start copy with a temporary constructor expression
  left the same eight differences. No volatile, register hints or inline
  assembly were used.

Measured logs and source snapshots are under `.analysis/stage-fog-step-*`;
the eight-difference diagnostic is `.analysis/stage-fog-step-repeated-tm1.log`.
The canonical cold comparison in `.analysis/stage-fog-step-canonical.result.json`
verified the full PDB owner and all 16 fields, then rejected 16 raw byte
differences at offsets 157..171 and 360/363. Its result remains `mismatch`.
Existing shared sources and their accepted contexts were unchanged. A direct
TH11 source read supplied only an alternative expression-grouping hypothesis;
the measurements above come entirely from TH128 target bytes and VC10 builds.

For the earlier numeric popup frontier, a bool-switch spelling produced
225B rather than 210B and changed register allocation. Private diagnostic:
`.analysis/numeric-popup-switch.log`. The maintained MotionPopupHelpers
source and its exact 206B movement context were not changed.

A bounded transfer experiment for Vec3/Vec2 remains private under
`.analysis/VectorTransitionSteps.{cpp,hpp}` with the probe beside it.
Calling the separate progress method shortened the owners to 775/599B;
keeping the progress division/mode guard and easing call in Step restores
783/607B and 292/233 instructions, matching the target sizes/counts. It
does not solve their operand ordering: 74/33 normalized differences remain,
and Vec2 still has a 0x2C rather than 0x28 frame. Diagnostic logs:
`.analysis/vector-transition-steps-{result,inline-progress}.log`. This is
not an improvement to the maintained vector candidates; their sources,
the exact integer Step and its consumers were left untouched.

A further natural addition-body variant returned the six-argument StageFog
constructor instead of assigning result fields. Under the same profile that
prevented the needed expansions and gave 612B/215 instructions, not 735B/254.
Private log: `.analysis/stage-fog-step-constructor-add.log`; the maintained
inline operators and their canonical frontier were unchanged.

## Player chain enable: 31B exact; typed enemy clear: 222B frontier (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`:
**EnablePlayerAndRebuildOptions, 0x00410F80..0x00410F9E / 31B**, is now
canonical exact in `src/ActorControl.cpp/.hpp`. The complete primary PDB
owner, DIR32 at +3 and REL32 at +25 pass with zero byte differences.
The same new ten-TU cold family compares **ClearEnemyControl,
0x00410EA0..0x00410F7D / 222B**: complete size agrees, but its sole address
field is at +7 instead of target +8, so it remains frontier. Only these two
new owners were built; existing source/header/profiles were unchanged.
[Canonical results](../.analysis/actor-control/canonical-results.json),
[cold build/comparison](../.analysis/actor-control/canonical-replay.log).

The 31B entry loads the player at **0x004B8A80**, ORs bit 1 into the two
chain elements at player +8/+0x0C, then calls the actual RebuildOptions
provider at **0x0043D380** with private EDI receiver. Both chain pointers
are used directly, as in the target. The ordinary member interface acquires
EDI naturally; no ABI shim or register hint is involved. The complete
31B owner has a sole call from **0x004115D0** inside unmaintained
**0x004113D0 / 1228B**, and one following INT3 byte before the independently
exact menu-owner constructor. No external interior entry exists.
[Entry/provider review](../.analysis/effect-motion/next-owner-review.txt).

The real PlayerOptions source and its existing seven support TUs are used,
with a new caller probe that invokes the original PlayerOptionsProbe using
dynamic player/resource/script/state/ID/interrupt/position/flags/gauge inputs.
AnmVm.cpp retains its existing non-Ob1 profile; AngleMath.cpp stays normal
COFF. This preserves the actual callee's generic API and linked interface.
The rebuild body's separate 2168B frontier and native product closure remain
open. Its exact caller does not prove that body exact.

The enemy clear now has maintained source using real **AnmManager, AnmVm,
AnmResource and ChainElem** views. Slots **loadedAnms[8..15]** are resource
pointers, not abstract integer group IDs. For each resource it walks world
and UI lists, snapshots next, and marks matching `vm->resource` (+0x42C)
with `flags |= 0x20000000` (+0x4B0). It then snapshots each enemy node's
next pointer and uses natural C++ delete through virtual destructor slot 5.
Finally it clears +0xC4/+0x5C and disables both chains. The partial enemy
layout and virtual interface names remain provisional; no destructor body
or runnable product is claimed.

Its complete **222B** physical extent includes seven loop-alignment bytes
missing from Ghidra's sparse 215B body. Six call sites in four actual owners
reference it; two following INT3 bytes are outside the extent.
[Physical extent](../.analysis/effect-motion/enemy-clear-span.txt),
[all callers/references](../.analysis/effect-motion/next-owner-review.txt).

Private controls retain useful source/context differences:

- A countdown with typed resource iterator emits **219B**. Manager EDI and
  slot ESI agree with the target, but the count moves into EBX and the frame
  changes. Its chain pointer load is hoisted before counter clearing.
- A conventional increasing group loop plus natural inline chain disabling
  emits **222B**, restoring the target stack count. Manager/slot become
  ESI/EDI, the global field moves to +7 and the tail load is still hoisted.
- Direct real-array indexing generates an **identical whole owner hash**
  for both clear and player enable versus the iterator control. It is the
  retained clearer source, not an additional exact improvement. All three
  controls preserve the 31B player's complete exact result.

Evidence: `.analysis/actor-control/{initial,countup-inline,direct-array}-observations.json`
and the corresponding source/logs. This confirms the older untracked
OpusWave03 clear's register/load frontier without changing that draft.
Do not repeat counter/index/inline-chain forms unchanged or force a stack
slot with volatile/address escapes.

The known maintained game-frame/shutdown callers still use their earlier
partial declarations; joining this new real clear requires a consistent
private type model and complete affected comparisons. The exact 31B entry's
actual caller is **0x004113D0**, not the separately maintained game-frame
owner at **0x004269D0**. No unrelated caller source was edited.

## Freeze masks: complete lengths and all sixteen fields recovered (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: the maintained AddMask
**0x004106E0 / 308B** and ClearMask **0x00410820 / 312B** now emit the
complete target lengths, with **all eight address fields per owner** replayed
successfully. Strict comparison still finds **60/67 ordinary byte differences**;
both remain frontier. This supersedes the earlier 303/307B source. Only the
two changed owners in their existing two-TU family were cold-built; no shared
provider/header/profile changed.
[Current canonical results](../.analysis/freeze-mask-matrix/canonical-results.json),
[cold build/comparison](../.analysis/freeze-mask-matrix/canonical-replay.log).

The useful source was already present, unmapped, as `EffBitmapMgr::OrMask`
and `ClearMask` in `src/EffectBitmapHelpers.cpp`. Their direct row/column
matrix expressions preserve the target's signed column-test shape. A bounded
comparison of that unchanged source gives **320/328B**, eight observed fields
each, strictly size-rejected. The code is a hypothesis until the target
comparison passes; it is not accepted merely because it was older source.
[Existing-source observations](../.analysis/freeze-mask-existing/observations.json).

Two target-driven corrections recover both lengths and all literal/call
fields: retain the first phase expression as float (`x + 384.0f` before
subtracting `w << 4`), and express row clipping as unsigned **row <= 447**
after the signed coordinate conversion. Keep the original direct expressions
`(startY+y)*12 + wordX + x` and `mask[y*w+x]`; the newer explicit carry/base
locals disturbed loop strength reduction and register allocation. The
corrected older implementation gives the same **308/312B, 60/67 differences**
when adapted to the current `FreezeMaskGrid` view, so the shared older source
and all of its accepted consumers remain untouched. The canonical source is
still `src/FreezeMaskGrid.cpp/.hpp`, with the same names and recipe/profile.
[Corrected existing-body control](../.analysis/freeze-mask-existing/typed-observations.json),
[current-view private comparison](../.analysis/freeze-mask-matrix/direct-observations.json).

The first ordinary difference is at **+0x7E** in both owners. Coordinate
conversion, private point/mask inputs and the 0x10 frame before that point
now agree. The target keeps destination row base in EDI and source row index
on the stack; the candidate retains the source index in EDI and spills the
destination base. Initialization, address formation, short/long branch
selection and loop alignment then diverge. No relocation masking or trimmed
comparison was used; all 620 bytes and physical alignment remain owned.

A new explicit carry-row-base local emits **323/327B** with a larger frame;
it is rejected. Reordering the left-column and row terms in the direct
index produces an **identical complete owner hash for both functions**;
it adds no improvement. Those controls and full observations are retained
as `.analysis/freeze-mask-matrix/{row-base,column-first}-*` and their `.cpp`
files. Do not repeat the initial source, corrected type/view, explicit base
or operand-order controls unchanged. A further attempt needs evidence for
source/caller context governing the two loop-index lifetimes; the float
conversion and field identities are no longer the current gap.

## Effect motion adapter and point distance: 48B canonical exact (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`:
**AdvanceEffectMotion, 0x00410BF0..0x00410BFF / 16B**, and
**EffectPoint2::DistanceSquared, 0x00410D50..0x00410D6F / 32B**, are now
canonical exact in `src/EffectMotionHelpers.cpp/.hpp`. One new three-TU cold
family with the actual CoreMathHelpers provider passes both complete primary
PDB contributions, all **48B / two REL32 fields**, zero differences. No
existing executable source/header/profile changed, so only the two new units
were built and compared.
[Canonical results](../.analysis/effect-motion/canonical-results.json),
[cold build/comparison](../.analysis/effect-motion/canonical-replay.log).

The adapter takes motion in EAX, preserves it in ESI for the actual
UpdateVelocity call at +3 (field +4), restores EAX, then tail-jumps to
StepPosition at +11 (field +12). Its ordinary stdcall source declaration
acquires those private inputs naturally under `/GL`; no ABI/register hint
or stub was needed. The complete owner has eleven preceding INT3 bytes and
ends immediately before the independently exact vector copy at 0x00410C00.
The complete comparison confirms this caller interface; the 398B step's
separate codegen frontier and native product closure remain unresolved.
[Attested physical span](../.analysis/freeze-mask/next-small-span.txt).

The distance member reads two coordinates from ECX and EAX, subtracts Y then
X on the x87 stack, squares and adds them, then rounds through a local float
before returning ST0 with plain RET. One natural squared-distance expression
emits this complete 32B body, as with other independently exact point-distance
copies. The two-coordinate view does not establish original class identity.
The next owner is the exact one-byte NoOp at 0x00410D70; it is outside this
32B comparison. Both new owners have no registered external entry/interior
reference, so boundary confidence remains **medium**, with original retention
still open.
[Attested distance review](../.analysis/freeze-mask/next-resolver-review.txt).

The same review confirms **0x00410D80 / 32B** is a three-call polar member
using `FSINCOS`, not a VM-ID resolver. It has the already known spill/reload
of `this`, and writes radius-scaled X/Y. No new source or exact claim was
made: it belongs to the previously documented 32B FSINCOS family, which the
natural-C++ policy excludes from another unchanged compiler-flag attempt.

A source scan also found the older, unmapped `EffBitmapMgr::OrMask` and
`ClearMask` bodies already in `src/EffectBitmapHelpers.cpp`. They use direct
matrix expressions rather than the newer explicit carry/base locals. A bounded new
two-TU comparison of that unchanged source emits complete **320/328B**
owners/eight fields each, strictly size-rejected. It does reproduce the
target's signed column-check shape. Evidence:
`.analysis/freeze-mask-existing/{build.log,observations.json}`. Next inspect
the observed float integer-subtraction and unsigned-row clipping differences;
source presence alone gives no exact credit.

## Freeze bit-mask stamp/erase and signed conversion evidence (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: maintained
`src/FreezeMaskGrid.cpp/.hpp` now covers **AddMask, 0x004106E0 / 308B**,
and **ClearMask, 0x00410820 / 312B**. One new two-TU canonical family
emits complete **303/307B** owners with eight observed address fields each;
both fail strict owner-size comparison. They remain source frontiers.
No shared executable input changed and no existing context was replayed.
[Canonical comparisons/owners/fields](../.analysis/freeze-mask/canonical-results.json),
[final cold build](../.analysis/freeze-mask/canonical-replay-final.log).

Both operate on the original manager's **5376 words at +0x65DE4**, twelve
words per pixel row and 448 rows, agreeing with the independently exact
CbjIceGrid/count view. The position arrives in EAX; grid/mask/height/word
width remain on the stack and both end RET 16. Five actual manager calls
reference AddMask; ClearMask's sole call is 0x0040F1F9. Class/TU identity
remains provisional. AddMask's complete 308B extent includes three loop
alignment bytes absent from Ghidra's sparse 305B body. ClearMask includes
one alignment NOP in its 312B body. Following twelve/eight INT3 bytes are
outside the respective owners; neither has an external interior entry.
[Attested reviews](../.analysis/tracked-area/neighbor-review.txt),
[complete AddMask extent](../.analysis/freeze-mask/add-span.txt).

The source mask uses `height` rows of `width` 32-bit words. Coordinates are:

- Signed bit phase: `int(x + 384.0f - width*16) % 32`.
- Left word: `int((double(x) + 192.0 - double(width)*16.0) * 0.03125)`.
- Top pixel row: `int(double(y) - double(height)*0.5)`.

Each source word contributes a right-shifted primary word and, only for
positive bit phase, a left-shifted carry to the next word. Clip those two
columns separately to 0..11 and each signed row through an unsigned 0..447
check. This permits a visible carry when the primary word is just left of
the grid. AddMask ORs both fragments; ClearMask ANDs their complements.
Keep separate source loads across the two destination writes, as in the
target; the source and destination pointer types can alias.

The **384.0** phase bias and **192.0** destination bias are distinct.
The phase uses signed remainder, not `& 31`. The byte reader independently
confirms double payloads **0.03125 / 384.0 / 0.5** at
0x004A6620/0x004A6628/0x004A65A8; 192.0/16.0 are the previously attested
shared literals. The natural float phase expression still emits the target
double-precision 384.0 memory operand under VC10. A forced double source
expression instead emits FILD/FSUBP where the target uses FISUB. Thus a
qword literal operand alone does not determine the source expression type.
[Attested constants](../.analysis/tracked-area/mask-constants.txt).

Completed private controls, all with the same profile and complete owners:

| Source model | Add/Clear sizes | Observation |
| --- | ---: | --- |
| 2D array, unsigned stored row | 350/354B | VC10 folds signed-then-unsigned conversion into an inline control-word/FISTP path; only seven fields remain. |
| 2D array, signed row and unsigned clipping | 316/320B | Restores all three `__ftol2_sse` calls/eight fields. |
| Flat word index, base outside row guard | 304/308B | Restores a 0x10 local frame; forced double phase still uses FILD/FSUBP. |
| Float phase, per-row base, signed row | **303/307B** | Maintained model; target FISUB and all literal identities emerge naturally, but full owner sizes differ. |
| Explicit countdown/source offset | 300/304B | Compiler advances the source pointer instead of preserving the target's relative source index. |
| Shared row index for source and destination | 312/320B | Larger 0x18 frame and different loop/alignment layout; rejected. |

Private sources and `*-observations.json` are in `.analysis/freeze-mask/`.
The initial array header is retained as `FreezeMaskGrid-2d.hpp`. The
maintained canonical source has the final whitespace/comments and current
receipt; historical controls were not rewritten to claim a pass.
Remaining differences involve column-range branch combining, integer-index
lifetimes and register reuse. A future control needs evidence for the
original clipping helper/view or caller context. Do not repeat these row,
array and countdown forms unchanged, or add padding to fill the size gap.

## Freeze pulse starts: complete 273B/211B source frontiers (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: two maintained entries
in `src/FreezePulseStart.cpp/.hpp` now cover **StartAvailableFreezePulse,
0x004101D0..0x004102E0 / 273B**, and **FreezePulse::Start,
0x004102F0..0x004103C2 / 211B**. The ten-TU canonical context emits both
complete target lengths and **13/nine fields**, but strict exhaustive
field-position replay fails. They remain frontier; equal sizes give no
exact credit. The sole changed existing-header consumer, the 146B pulse
update, was also cold-built and remains rejected with nine fields.
[Three complete results](../.analysis/freeze-pulse-start/affected-results.json),
[two-family cold comparison](../.analysis/freeze-pulse-start/canonical-replay.log),
[affected scope](../.analysis/freeze-pulse-start/affected-scope.json).

The allocating entry copies the ice gauge (0x004B4D6C) to manager +0x6B200,
scans exactly two 0x54-byte pulse slots starting at +0x10, and clears the
gauge both on exhaustion and after activation. The direct entry initializes
a supplied slot and neither copies nor clears the gauge. Both set active,
reset the timer, clear exactly 0x34 motion bytes, copy position by value,
create script 33/state 23 through the resource at manager +0x65DDC, set
manager +0x6B218 to one, and play sound 47 with position.x pan. They then
create a tracked area at the stored motion position, radius **50.0f**,
lifetime signed `storedGauge / 100`, kind one, storing the pointer at +0x38.
[Attested entries and references](../.analysis/freeze-pulse/adjacent-review.txt),
[attested radius](../.analysis/freeze-pulse/start-radius-bytes.txt).

The allocating entry's actual call is 0x0043F439. Its complete extent
includes three loop-alignment bytes; fifteen following INT3 bytes are outside.
The direct entry has no registered external reference and thirteen following
INT3 bytes; its boundary confidence stays medium because original retention
and class identity remain open. Its ESI receiver/EBX position and both
plain RETs emerge from ordinary C++ `/GL` interfaces, without register hints.

The real providers are FreezeTrackedArea, AnmHelpers, AnmManager,
EnemyDeath, SoundManager, AnmVmScript, AnmResource and AnmVm. SoundManager
keeps its existing non-Ob1 support profile; every source keeps `/GL`.
The probe exercises dynamic resource state/script, sound ID, area lifetime/kind
and manager lookup so the callees remain generic. Existing provider source
and accepted recipes were unchanged. The manager and position casts bridge
existing overlapping partial views; they add no runtime operation or product
closure claim. The animation creator's old frontier remains separate.

The first common-inline-helper/minimal-provider model gave **276B** for
allocation and an **8B wrapper** for direct initialization. Retaining two
complete source bodies, ordinary private C++ entry interfaces, a single
manager-slot view per Create call and real animation binding/registration
providers gives the maintained **273/211B** model. This grouped control does
not establish the original TU partition. No profile sweep was used.
[Initial observations](../.analysis/freeze-pulse-start/initial-observations.json),
[maintained private observations](../.analysis/freeze-pulse-start/providers-observations.json).

A local-manager-before-copy control leaves the allocator's entire owner hash
unchanged and grows the direct entry to **212B**; it was rejected and not
adopted. Canonical remaining differences include allocating manager/gauge
load order (target fields +5/+11, candidate gauge +5/manager +12), manager
reload placement before the vector-copy tail, and result/local register
scheduling. Target direct manager/call fields are +81/+116, candidate +91/+117.
Later fields agree again; never crop, mask or shift the mismatching prefix.
[Rejected local-manager observations](../.analysis/freeze-pulse-start/local-manager-observations.json).
Further work needs evidence for shared vector/view or caller context, not
another unchanged pointer-caching spelling control.

## Freeze tracked-area pool and two lists: 584B canonical exact (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: the maintained
`src/FreezeTrackedArea.cpp/.hpp` covers four complete owners: Initialize
**0x00410480 / 114B**, Clear **0x00410500 / 138B**, Create
**0x00410590 / 206B**, InsertIntoLists **0x00410660 / 126B**. The new
four-TU canonical context uses the real AnmHelpers and AnmManager providers.
All **584B / 15 address fields** pass complete primary PDB ownership and
exhaustive byte/field comparison with zero differences.
[Canonical results](../.analysis/tracked-area/canonical-results.json),
[cold build/comparison](../.analysis/tracked-area/canonical-replay.log).

The 0x68-byte area extends the existing 0x50-byte BombTrackedObject view.
The first 12 bytes are a node (owner, next, previous), active is +0x0C,
position +0x10, radius +0x1C, lifetime timer +0x20, phase timer +0x34,
state +0x48 and kind +0x4C. Two VM IDs occupy +0x50/+0x54, a counter
+0x58, and the second list node +0x5C. Initialize copies the whole vector,
sets active/state to one, resets the first node and inserts both nodes.
Clear resets active/lifetime, calls real DeleteVmByIdPtr twice and unlinks
both nodes. A generic natural node-removal helper preserves the target
aliasing and scheduling; no barriers or artificial clobbers were added.
[Initializer/clear review](../.analysis/freeze-pulse/tracked-area-related-review.txt).

The manager's 4000 areas begin at +0x10C, cursor at +0x65A0C, global-list
sentinel at +0x65A10 and grid sentinels at +0x65A1C. Each search iteration
advances the signed cursor modulo 4000. On exhaustion Create still returns
and initializes the last checked slot; it does not return null. Kind zero
sets phase current/previous to 3/2, all other kinds to 0/-1. The complete
206B extent includes six loop-alignment bytes absent from Ghidra's sparse
200B body. The ordinary constant `% 4000` emits the target IDIV naturally.
[Create review](../.analysis/freeze-pulse/tracked-area-create-review.txt),
[physical extent](../.analysis/freeze-pulse/tracked-area-create-span.txt).

Grid coordinates truncate `(x + 192.0) / -48.0` and
`y / double(-44.8f)`, then use sentinel index `-(10*xCell + yCell)`.
Retain the observed negative constants and indexing; no clamp was added.
The second node is inserted after the global sentinel. The existing reset
view begins at each grid sentinel's next word (+0x65A20), so its cell
stride/head offsets remain unchanged. Its node-to-object cast is a real
zero-offset base conversion.
[Insert review](../.analysis/freeze-pulse/tracked-area-insert-review.txt),
[double payloads](../.analysis/freeze-pulse/tracked-area-grid-constants.txt).

The initial scalar-position model gave 114B with 39 ordinary differences;
struct assignment makes Initialize exact. Directly spelling both unlink
blocks gave 138B/nine differences; a shared natural removal helper with
previous-before-next clearing left four differences. Next-before-previous
clearing makes Clear exact. All controls retained the same profiles and
real providers. Evidence: `.analysis/tracked-area/{initial,copy-unlink,
node-order}-observations.json`; the rejected spellings remain private.

The shared node view and pulse +0x38 pointer typing required only **five
existing cold families**: reset **237B / seven fields** and emission
**249B / three fields** remain exact. Advance, pulse update and player
update remain strict frontiers at **447/146/2744B**. No unrelated owner
was replayed.
[Affected scope](../.analysis/tracked-area/affected-scope.json),
[complete observations](../.analysis/tracked-area/affected-results.json).

The adjacent start functions store Create's returned area at pulse +0x38;
that field is now a typed pointer. Their radius payload at 0x004A6B18 is
**50.0f** (`00004842`), independently read through attested Ghidra.
[Radius bytes](../.analysis/freeze-pulse/start-radius-bytes.txt).
Original class/TU identity, full manager behavior and native product
closure remain open; the matching diagnostic context does not prove them.

## Registered card-effect calc/draw adapters: 12B canonical exact (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: **CardEffectCalcCallback,
0x004101B0..0x004101B4 / 5B**, and **CardEffectDrawCallback,
0x004101C0..0x004101C6 / 7B**, are canonical exact. One new two-TU cold
family passes both complete primary PDB contributions, the two sole REL32
fields and all twelve bytes with zero differences. Source:
`src/CardEffectCallbacks.cpp/.hpp`.
[Calc result](../.analysis/card-effect-callbacks/canonical-calc-result.json),
[draw result](../.analysis/card-effect-callbacks/canonical-draw-result.json).

Calculation forwards the ECX context through an ordinary manager member
interface and tail-jumps to **0x0040EAA0**, field +1. That manager entry saves
ECX to EBX and its observed epilogues return without stack arguments, with
integer results. Drawing pushes ECX for the reviewed one-pointer stdcall
`AsDrawFreezeHud` at **0x0040FEB0**, field +2, then returns its result. The
757B HUD owner is independently exact. No assembly, extra ABI argument or
register annotation is involved.
[Callback extent/neighbor review](../.analysis/freeze-pulse/callback-span.txt),
[manager interface review](../.analysis/freeze-pulse/manager-interface-review.txt),
[manager instruction listing](../.analysis/freeze-pulse/manager-complete-disassembly.txt).

The exact registration source `CbeInit40e820` independently binds these two
addresses at **0x0040E897 / 0x0040E8E7**, using calc priority 0x12 and draw
priority 0x18. Both entries are genuinely registered. The 5B entry has eleven
following INT3 bytes; the 7B entry has nine. No registration source or any
accepted provider was changed, so only the two new units were cold-built.

This establishes the adapters, not the 4540B manager implementation or a
native joined product. The callable manager class name is provisional and
its declaration asserts no layout. The existing manager inventory's complete
4540B owner includes a five-DWORD table and three alignment bytes omitted
from Ghidra's sparse 4517B body. Its instruction-only listing must not be used
as a cropped exact comparison or source credit.

## Freeze pulse: real motion caller and complete 146B frontier (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: **FreezePulse::Update,
0x004103D0..0x00410461 / 146B**, now has a maintained source mapping.
It updates velocity, steps position, then compares timer.current against
signed **(manager +0x6B200 - 2000) / 80**. Below that threshold it increments
the timer and returns zero. Otherwise it sends VM interrupt 1 and invokes
the shared tracked-object reset. A zero reset count plus missing VM clears
the ID and active word silently; all other completion paths play sound 71
and clear active. Completion returns one.
[Complete attested owner](../.analysis/core-motion/caller-4103d0.txt).

The sole call is from the manager update at 0x0040EACD. The 0x54-byte pulse
view has motion at +4 (0x34 bytes), an unknown word +0x38, timer +0x3C and
VM ID +0x50. Its timer initialized bit is therefore at +0x4C, consistent
with the already exact 7B CardEffectSub54 constructor. The adjacent start
owners independently initialize those offsets and clear exactly 0x34 motion
bytes. Their allocator scans **two** ordinary pulse slots, not all three
0x54 subobjects described by the manager constructor.
[Adjacent initialization reviews](../.analysis/freeze-pulse/adjacent-review.txt).
Original C++ class/TU identity remains provisional.

The old unmapped SgwEffect view names the reset as an opaque CheckExpire
member. This new source instead reuses the independently exact 237B
`ResetBombTrackedObjects` free-function model at 0x00410A60; no pulse input
is consumed by its observed body. The actual motion, ANM manager, sound,
timer, reset and RNG sources participate in the new eight-TU context.
SoundManager retains its existing profile without `/Ob1`. No existing
source/header or accepted consumer changed. The reused ZunTimer provider's
known 0.99-versus-widened-0.99f debt remains open; this owner does not compare
or grant exact credit to that callee or establish native closure.

The canonical complete candidate is **146B / nine decoded fields**, but
strict exhaustive-field acceptance rejects it. Target offsets are
**7/14/19/67/72/85/91/116/136**; candidate offsets are
**5/12/17/66/71/85/91/117/138**. The target saves EBX at entry, retains one
across the completion paths, and has an extra four-byte stack slot. The
candidate saves/restores EBX around the stop/reset calls and rematerializes
the two return values. No padding, artificial local, ABI hint or source
return change was used.
[Canonical observations](../.analysis/freeze-pulse/canonical-observations.json),
[strict rejection](../.analysis/freeze-pulse/canonical-compare.log).

A global-manager-only probe first gave **140B / eight fields** because
GetVmById's manager input was folded. An ordinary dynamic manager consumer
restores that interface and gives the maintained 146B/nine-field candidate.
Exposing the real reset entry through a returned function pointer and,
separately, keeping a full interrupt input live across the stop call both
produce the identical complete owner hash as that generic context. Neither
control is adopted. Inputs, full observations and listings are under
`.analysis/freeze-pulse/{generic,reset-entry,live-interrupt}-*`.

## Shared motion: correct nested angle ABI and real hundredth quantizer (2026-12-02)

TH128 JP v1.00a / VC10 RTM: maintained source now covers **StepPosition,
0x0046AE80 / 398B**, **ApplyPosition, 0x0046B010 / 373B**, and
**QuantizePosition, 0x0046C180 / 99B** in `CoreMathHelpers.cpp`.
The first adds Cartesian velocity before quantizing; the second only
quantizes Cartesian position. In orbital mode both form a polar offset,
optionally scale/rotate it for an ellipse, add the center stored in the
velocity slot, and quantize. Z follows the observed addition of double zero.
[Step target](../.analysis/bomb-state/player-update-related-review.txt),
[apply/quantize target](../.analysis/core-motion/related-review.txt).

The nested angle-difference helper has **two float arguments and RET 8**,
consistent with the independently exact 99B `ShortestAngleDifference2` at
0x0046C0E0. The third stack float seen before its call is radius already
reserved for the **outer FromPolar** call. Two NormalizeAngle calls consume
their own angle arguments while preserving that radius, then FromPolar
consumes angle/radius with RET 8. The earlier three-argument declaration
therefore described the wrong ABI. The declaration and both calls now take
two arguments. This is a nested outgoing-argument lifetime, not a reason to
add a dummy callee parameter.

The old probe-only `QuantizePosition` that incremented X by one is removed.
The real source rounds each X/Y product with double **100.0** to float,
calls double floor, rounds its result to float, then divides by double 100.
Keep both float round trips; Z is unchanged. Target's quantizer receives
the motion in ESI, whereas both larger target entries receive it in EAX.
The natural source still has no register constraints or assembly.

Private controls use one two-call probe and the actual three motion bodies.
The existing core `/O2 /Oy- /GL` profile expands the quantizer at the orbital
tails, producing **428B / 401B / 86B**. The usual game `/Ob1` profile keeps
the target's outlined calls and gives **360B / 333B / 86B**, with **14/14/5
fields**. This is the new canonical frontier context; no existing profile
was changed. Its fresh full-source canonical build confirms these same
360/333/86B contributions, complete normalization and 14/14/5 decoded
candidate fields. The strict comparator rejects the complete lengths before
field replay; equal counts do not establish matching offsets or identities.
The target still uses a 64-byte-aligned ESP frame while the
candidate uses EBP locals, and Cartesian store scheduling differs. All
complete-size comparisons reject. An explicit VC10 `floorf` wrapper control
leaves the large owners at 360/333B and makes the quantizer 88B; rejected.
[Private observations](../.analysis/core-motion/outlined-observations.json),
[floorf control](../.analysis/core-motion/floorf-observations.json).
Original TU/profile identity remains open; no exact credit is inferred.

One further private probe invokes all three methods through ordinary local
member-function pointers, following the existing core probe's ResetScale
pattern. With the same source and `/Ob1` profile, VC10 now emits **AND ESP,-64**
for all three, but keeps normal ECX entry receivers. Complete contributions
become **404B / 373B / 103B**, still 14/14/5 decoded fields. The quantizer
adds ESI save/setup/restore around its normal entry; the target instead
receives ESI directly. ApplyPosition reaches the target length but its zero
literal field is +346 rather than +345 and complete field acceptance fails.
All three strict comparisons reject. This demonstrates an address-use effect
on frame generation, not the target's original pointer usage or ABI. The
canonical direct-call probe and its 360/333/86B frontiers are unchanged.
[Member-pointer results](../.analysis/core-motion/member-observations.json),
[probe source](../.analysis/core-motion/member-context.cpp).

The changed shared source/header and old probe have a complete affected
scope of **33 owners / 14 contexts**, including **10 accepted owners**.
Their serial cold build/comparison is recorded in
[affected scope](../.analysis/core-motion/affected-scope.json),
[replay log](../.analysis/core-motion/affected-replay.log), and
[full current results](../.analysis/core-motion/affected-results.json).
The terminal run completed all **33 owners / 14 cold contexts**. All ten
accepted owners (**1353B / 35 fields**) pass with zero differences. The 23
frontiers remain rejected: complete-size/field checks or ordinary bytes still
differ. Current examples are enemy frame 4438B, composer 276B, pair step
577B and item creator 945B. The world creator retains its known full 228B /
14-field / one-frame-byte difference, and the 162B animation creator retains
30 byte differences; neither is a new match. No unchanged context was replayed.

## Notification stack-kind uses reviewed; mutable-parameter controls rejected (2026-12-02)

TH128 JP v1.00a / VC10 RTM: a fresh attested instruction review of the
notification dispatcher's **0x00424B80..0x00424F87 / 1032B code/alignment**
confirms that its kind stack slot is real. Case 7/8 reads **[EBP+8]** after
DeleteVmByIdPtr; both digit loops overwrite that slot with zero and use it
as the loop index. CreateVm's by-value result also reuses incoming parameter
slots. The entry uses EAX directly for its ten-way table. This supports one
source parameter with multiple lifetimes; it does not establish a third
source argument. [Attested instructions](../.analysis/popup-inputs/target-code.txt).
The separately reviewed 40B table belongs to the same complete 1072B owner;
the 1032B query is an instruction/data-flow review, not a cropped comparison.

Two private controls preserve the established VC10 profiles and real
SoundManager/PopupNotifications bodies. Reuse `kind` as each eight-digit
loop's index instead of a new `i`: the gauge becomes **143B / nine fields**,
and the popup **1008B / 54 fields**. Kind is now stack-only; the required
EAX copy does not emerge. A probe that exercises the real notification kinds
0/1/2/3/4/6/7/8/9 instead of an arbitrary kind leaves those same sizes and
interfaces. Both gauge comparisons strictly reject the 150B target. Popup
observations cover its full contribution and relocated table, but this
support owner is not an accepted primary-owner comparison.
[Mutable-kind control](../.analysis/popup-inputs/reuse-kind-observations.json),
[closed-kind control](../.analysis/popup-inputs/closed-kinds-observations.json).

Neither control is adopted. The maintained gauge remains **146B**, and no
accepted source/header or recipe changed. Do not repeat these source/probe
variants unchanged. Actual nested VM-provider interfaces remain a separate
context question; this small family still declares those dependencies.

## Player bomb gauge now replayable; duplicated notification input stays open (2026-12-02)

TH128 JP v1.00a / VC10 RTM: **AdjustPlayerBombGauge,
0x00427300..0x00427395 / 150B**, now has maintained natural source and a
canonical `player-bomb-gauge` frontier. Add the signed amount to root +0xB0,
cap above 30000, compare the new and old signed `/10000` tiers, then play
sound 72, show notification 2/0 and update the meter on a rising tier.
Otherwise clamp a negative total to zero. Real callers include card
activity, player update and player death. [Attested complete review](../.analysis/bomb-state/player-update-related-review.txt).

One new four-TU canonical cold family includes actual SoundManager and
PopupNotifications sources. Preserve SoundManager's existing `/O2 /Oy- /GL`
profile without `/Ob1`. The primary/probe/popup retain `/O2 /Ob1 /Oy- /GL`.
Generic notification inputs prevent constant folding its kind, while the
sound calls use the real singleton. The candidate is **146B / nine fields**,
with complete PDB ownership and normalization; strict size acceptance
rejects it. No exact credit or source changes to those accepted providers.
[Canonical observation](../.analysis/player-bomb-gauge/canonical-observations.json),
[size rejection](../.analysis/player-bomb-gauge/canonical-compare.log).

The target supplies kind 2 in **EAX and a stack slot**, before the stack value
0; the candidate supplies EAX kind plus only stack value. Target also keeps
an extra `push ecx` frame slot and pops it in both exits. The early global
load/amount addition scheduling differs too. Actual provider bodies
naturally recover the target EDX sound ID and EDI popup receiver, but do not
explain the duplicate input or frame. This confirms the older OpusWave
frontier note with a maintained, bounded reproduction. Do not add a fake
source parameter, stack padding or register declaration. Further work needs
the target dispatcher's actual stack-kind uses and caller evidence.
[Complete private instructions](../.analysis/player-bomb-gauge/disassembly.txt).

The main player update already declared this interface; it still does so.
No shared source/header was changed, no accepted consumer was rebuilt, and
the separate gauge recipe does not prove the update's linked context.

## Player draw entry exact; 138B body remains a 137B frontier (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: **PlayerDrawCallback,
0x0043C270..0x0043C279 / 10B**, is canonical exact using the real
`AnmDraw.cpp` provider and a generic VM/manager consumer. The complete
primary PDB owner and sole REL32 at +4 replay with zero differences.
The natural C++ call transfers ECX player to the drawing body's private ESI
input; no ABI hints, barriers or forced inline controls are used.
[Canonical result](../.analysis/player-draw/canonical-callback-compare.json).
Initialization takes the entry at 0x0043A5E1. Its role is drawing; the older
inventory note's destructor/cleanup alternative is retired. Authored entry
versus compiler-generated adapter identity remains unresolved.

`DrawPlayerState`, **0x0043C1D0..0x0043C259 / 138B**, now has maintained
source in `src/PlayerDraw.cpp`. Its canonical complete candidate is
**137B / seven fields**, strictly rejected with no exact credit. The target
uses ECX for the first manager load after two vector stores; the candidate
loads it earlier into EAX and therefore uses a one-byte-shorter absolute
load. The final VM/manager scheduling also differs. Both naturally use the
target's private EAX VM argument. Equal interfaces do not prove the body.
[Complete observations](../.analysis/player-draw/canonical-observations.json),
[private instruction listing](../.analysis/player-draw/disassembly.txt).

The three binary64 literals are independently read as **128, 192 and 16**;
keep the two sequential x additions. [Attested reads](../.analysis/bomb-state/player-draw-literals.txt).
The full 138B target ends in RET followed by six INT3 bytes and has only the
registered adapter's call reference. Its VM1-before-VM0 order and state != 2
guard are retained. The new separate header includes the update view without
changing any accepted input. One new three-TU canonical cold family checks
both owners; unchanged renderer and update families needed no replay.

## Player state update recovered; registered 7B callback exact (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: the new maintained
`UpdatePlayerState` source covers **0x0043B680..0x0043C1CF / 2896B**.
The physical extent contains **2876B of code/alignment plus the 20B local
switch table at 0x0043C1BC**. The sparse analyzer body omits 17 alignment
bytes and the table. All five table entries resolve within this owner;
their reported interior references are local, not extra entries. The
complete target has **102 fields**, including the dispatch base and five
local pointer entries. Do not crop to the sparse body or hide the relocated
table under data spans. [Attested instructions](../.analysis/bomb-state/player-update-b680-code.txt),
[literal/table reads](../.analysis/bomb-state/player-update-literals.txt).

The partial view follows three 0x4E8 VMs at +0x14/+0x4FC/+0x9E4, then
position +0xECC and fixed coordinates +0xED8. The already accepted TH128
`EbfPlayer` destructor independently supports this VM prefix. The main
routine handles five states, the 2000-record pool at +0x8EDC (stride 0x78),
protection/blink, VM/sprite updates, six additional bounds, timers and
active/blocked subsystem paths. The record's first four floats are two
growth pairs: **[+0] += [+4] and [+8] += [+0xC]**. They are not motion-position
updates; motion begins +0x18. The earlier emission parameter named `angle`
at +4 remains a provisional name in another view; this finding changes no
accepted emitter bytes. State 2 tests root **+0xA4 / 0x004B4D64**, whose full
semantic name remains unresolved. Timer threshold binary64 bits
**0x3FEFAE1480000000** represent widened **0.99f**, not binary64 0.99.

One new canonical cold family gives **2744B / 107 fields**, with complete
PDB contribution, complete normalization and all five local table targets
checked. Strict complete-size acceptance rejects it. The source uses
ordinary declared callee interfaces; the missing actual private provider
contexts still affect call allocation and optimization. This is source
presence with no exact or product-closure credit. Do not tune flags or
invent register constraints. [Canonical observations](../.analysis/player-update/canonical-observations.json),
[size rejection](../.analysis/player-update/canonical-main-compare.log).

The registered **PlayerUpdateCallback, 0x0043C260..0x0043C266 / 7B**, is
canonical exact in its independent two-TU cold family: ECX context is pushed
for the reviewed stdcall update interface, then its result is returned.
The complete contribution and sole REL32 at +2 replay with zero differences.
Initialization takes its address at **0x0043A5D1**. [Canonical exact result](../.analysis/player-update/canonical-callback-compare.json),
[entry and neighbor review](../.analysis/bomb-state/player-update-entry-span.txt).
Existing accepted sources and their consumers were unchanged.

The adjacent **0x0043C1D0 / 138B** draws the player when state != 2: write
VM0 position (x + 128 + 192, y + 16, z), copy it to VM1, then draw VM1
before VM0. Its **0x0043C270 / 10B** ECX adapter is registered at 0x0043A5E1.
This is drawing, not a destructor/cleanup path. Investigate with the real
AnmDraw provider and dynamic manager consumers before declaring the private
ESI player/EAX VM interfaces. The 398B motion update and the 150B gauge
helper were independently reviewed but are not reconstructed here.
[Related reviews](../.analysis/bomb-state/player-update-related-review.txt).

## Value-returning pair assignment reproduces the complete 23B leaf (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: natural C++
`PlayerOptionPairCopy::operator=` in `src/PlayerOptionPairCopy.cpp` reproduces
**0x0043E480..0x0043E496 / 23B** exactly. Copy x then y into the receiver,
then return `*this` **by value**. Generic consumers use both returned pairs,
so the compiler naturally retains ECX receiver, EDX source and EAX output
buffer, with a plain RET. No assembly, ABI hints or profile change is used.

One new two-TU canonical cold family passes the complete primary PDB owner,
the exhaustive empty address-field set and all bytes. Evidence:
`.analysis/player-option-pair-copy/canonical-replay.log`; private complete
comparison: the same directory's `result.json`. New source/header/probe
inputs are isolated; existing consumers did not change.

The independent span review is
`.analysis/bomb-state/player-option-pair-copy-review.txt`. There is no
registered entry reference, so boundary confidence remains medium and the
original class, scalar type and retention stay unproved. The isolated
integer-pair source models the observed two-word copy; it does not establish
that every option position uses this original type or that the game calls
this leaf. Source presence, exact codegen and native product closure remain
separate claims.

Applying a value-copy type and an intermediate returned position to both
motion models gives **254B / 497B**, rejected against 252B / 495B. Full
observations are `.analysis/player-option-wrap-copy-value/observations.json`.
That hypothesis was not adopted; the maintained motion owners remain
**252B / 12 differences** and **495B / four differences**. Do not repeat the
same value-copy insertion as though the isolated leaf match proved its use.

A final mutating-placement return control also leaves the maintained code
unchanged: let the inline member update the real position fields and return
that updated position by value, while its two callers ignore the result.
The complete owners become **254B wrapped / 461B orbit**, both rejected;
all field counts alone still agree. Source, cold receipts, observations and
full disassembly are `.analysis/player-option-wrap-mutator-value/`.
Neither by-value getters, value assignment insertion nor this mutating return
recovers the remaining stack operands. Keep the void member placement and
its canonical 252B/12-difference and 495B/four-difference results.

## Common option placement recovers complete lengths; remaining stack operands stay frontier (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: a shared member that
places an option around the player, with the polar leaf across an ordinary
thiscall boundary, brings **0x0043DD20 / 495B** to its complete length and
all **20 fields**, leaving only **four ordinary byte differences** at
+8/+421/+437/+456. These are stack allocation/local offsets, not relocation
fields. Do not normalize or pad them away. The primitive polar provider
still has its natural C++ source; its unknown original TU/inline-assembly
visibility is not established by a declaration-only caller family.

The other real polar caller, **0x0043DC10..0x0043DD0B / 252B**, is now fully
reviewed in `.analysis/bomb-state/player-option-offset-review.txt`. It picks
radius **64.0f unfocused / 24.0f focused**, places around player +0xED8/+0xEDC
with the same negative-128/truncate/subtract order, and advances heading by
**0.10471975803375244**, a binary32 value widened to double (float pi/30).
If X is below **-204*128** or above **204*128**, shift by **408*128**, set
wrap flag bit zero at +0xD8 and reset word +0xD4 to one. Back in range, set
the reset word only when the old wrap bit was set, then clear that bit.
The independent literal reads are
`.analysis/bomb-state/player-option-wrap-constants.txt`.

Both motions fit one partial option view: heading +0xA8, index +0xD0,
reset +0xD4 and wrap flags +0xD8. The new member placement writes +0x54/+0x58.
The exact focus checkpoint independently uses those same physical position
words; original class and complete allocation identity remain provisional.

Bounded private controls keep the existing profiles and cold-compile every
changed class definition together with its probe:

| Source/context | Wrapped 252B owner | Orbit 495B owner | Finding |
| --- | ---: | ---: | --- |
| Visible real cos/sin provider, direct placement | 249B | 461B | Compiler caches the global player pointer across the visible pure provider. |
| Independent ordinary polar declaration | 254B | 461B | Restores the target's post-call global reread; frame/scheduling still differ. |
| Existing ZunVec3 as the point base | 292B | 517B | Adds /GS cookie fields/calls absent from both targets; reject this layout, preserve /GS. |
| Shared static inline placement | 252B, field-offset rejection | 495B, 20 fields / four differences | Establishes the target alignment and nearly all scheduling without changing flags. |
| Free value return with the focus position type | 258B | 463B | Return/copy lifetimes do not recover the target. |
| Polar constructor declaration | 252B, field-offset rejection | 495B / four differences | Does not improve the setter interface; not adopted. |
| One option class and a placement member | 252B, ten fields / 15 differences | 495B, 20 fields / four differences | Remaining wrapped differences are four stack bytes and right-wrap statement scheduling. |
| Value-returning placement member/getter | 258B | 463B | Does not improve either complete owner; not adopted. |

Sources, receipts, full owners and observations remain under
`.analysis/player-option-wrap{,-opaque,-vec3,-placement,-value,-constructor,-member,-getter}/`.
The member's `private-observations.json` and placement's
`orbit-replay-result.json` hold complete exhaustive private comparisons.
None grants exact credit.

The retained canonical source uses the common placement member and one
option view for both motions. The polar definition moved to its own /GL TU;
the callers keep their /GL owner and the attested ordinary declaration.
Complete cold comparisons cover both affected caller owners and the leaf
in two families: **495B / 20 fields / four differences**, **252B / ten fields /
12 differences**, and **38B / two fields / strict size rejection** against
the 32B leaf. The 252B residuals are stack operands plus right-wrap store
ordering. An explicit wrapped-X local reverts to 15 differences; that result
is preserved separately and the earlier source restored, then cold-built
again. Evidence: `.analysis/player-option-wrap-member/retained-build.log`,
`retained-observations.json` and the three `*-retained-{result.json,error.txt}`
files. Earlier canonical/private results were not rewritten. No existing
exact source consumer changed, and no exact ledger row was added.

A fresh explicit-span review of **0x0043E480..0x0043E496 / 23B** finds a
second, independent two-word copy/result path: ECX receives the source in
EDX, then EAX receives an eight-byte copy of the updated receiver. This
supports a value-returning copy/assignment hypothesis. No registered entry
reference was found, so original class, scalar type and retention remain
unproved. Target evidence: `.analysis/bomb-state/player-option-pair-copy-review.txt`.
A focused value-copy candidate is isolated in `.analysis/player-option-wrap-copy-value/`;
it must pass complete comparisons before adoption.

## Ring option turn smoothing recovered; stack layout and polar leaf remain open (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: the complete
**0x0043DD20..0x0043DF0E / 495B** option orbit update and its
**0x0043E460..0x0043E47F / 32B** polar provider now have maintained source
in `src/PlayerOptionOrbit.cpp`. Canonical units are
`player-option-update-orbit` and `player-option-orbit-polar`. Both remain
frontiers. One new three-TU cold family uses the unchanged accepted normal
COFF AngleMath boundary and an escaping polar member pointer to preserve the
reviewed ordinary ECX/two-float/RET-8 interface. No existing input changed.

Only option index zero, unfocused and with either absolute motion component
**greater than 0.001f**, updates the shared player orbit angle. Desired angle
is atan2f of the separate direction pair at player +0xEFC/+0xF00. If the
absolute normalized shortest delta is **strictly less than float pi/16
widened to double**, snap to the desired angle. Otherwise recompute that
delta: divide by **3.0** when its absolute value is strictly below widened
float pi/4, or **5.0** otherwise; normalize the step, add the old angle and
normalize again. Do not merge the repeated difference/normalization calls
or replace either strict comparison with <=.

The selected raw focus value indexes angle/radius pairs at option +0x1C
with stride eight. Store the resulting heading at +0xA8 and call the polar
provider. Fixed position +0x54/+0x58 is player +0xED8/+0xEDC minus the
truncated product of each polar coordinate with **-128.0**. Preserve the
negative scale, conversion and subtraction order. Partial player/option
names and original type identity remain hypotheses. Attested full owners:
`.analysis/bomb-state/player-option-follow-review.txt` and
`player-option-orbit-polar.txt`; literal reads:
`.analysis/bomb-state/player-option-orbit-constants.txt`.

The complete canonical orbit candidate is **461B / 20 fields** against
495B / 20 reviewed fields. It naturally uses EDI for the option and ESI for
the player, but has an EBP-relative 0x0C frame where the target aligns ESP
to eight and allocates 0x14. Local addressing and scheduling remain open;
no alignment hints, unused locals or forced layouts were added. Equal field
counts do not establish matching offsets or identities; strict owner size
rejection occurs before replay. The natural double cos/sin provider is
**44B / two fields** against target **32B / no fields / FSINCOS**, also
strictly rejected. The private initial cosf/sinf provider was 60B and had
an extra intermediate float narrowing; the maintained formula narrows only
when storing the final products. Its orbit caller still emits 461B.

Complete canonical owner/decoder observations and both rejection files:
`.analysis/player-option-orbit/canonical-observations.json`,
`canonical-disassembly.txt`, `player-option-*-canonical-error.txt`.
Cold construction: `canonical-build.log`. Neither mapping adds exact credit.
The polar target's other registered caller is the 252B owner at 0x0043DC10;
review it next for independent evidence about point construction and layout.

## Option focus transition: copy assignment recovers the complete 108B owner (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: the full
**0x0043DF20..0x0043DF8B / 108B** focus transition is reconstructed in
`src/PlayerOptionFocus.cpp`, unit `player-option-update-focus`. A local
partial option view uses integer position pairs at +0x54/+0x5C/+0x6C,
primary AnmId at +0xB0 and the previous focus word at **+0xCC**. The existing
player view supplies focus at +0x43A88 through 0x004B8A80. Original class
and field names remain hypotheses; no shared PlayerOptions layout changed.

When focus is zero, a previously nonzero focus sends interrupt **6** to the
main VM, then copies +0x5C/+0x60 to +0x6C/+0x70. When focus is nonzero, a
previously zero focus sends interrupt **3**, then copies +0x6C/+0x70 to
+0x54/+0x58. Finally store the raw focus word, not a Boolean. The real
AnmManager source provides its private StopVmById ABI; a generic interrupt
consumer prevents constant-only propagation. The option receiver naturally
uses ESI. Target evidence, including both returns and neighboring bytes:
`.analysis/bomb-state/player-emission-predecessor.txt`.

The first trivial pair assignment with focus stored inside each branch gives
**112B**. Scalar copies with one shared focus write give **108B / 32 byte
differences**: loads and stores are scheduled in groups, with early register
restoration. A natural two-coordinate copy assignment operator plus the
shared focus write gives a complete **108B / three-field / zero-difference**
private replay. Both primary and probe were cold-compiled with the revised
position type. An earlier warm link retained the old probe type and is
explicitly excluded as an inconsistent cross-TU model. Private controls:
`.analysis/player-option-focus{,-shared-tail,-assignment}/`; the last
`result.json` and `cold-build.log` contain the valid private comparison.

Canonical acceptance cold-builds only this new three-TU family: complete
108B primary PDB contribution, all three reviewed fields and zero byte
differences. Evidence:
`.analysis/player-option-focus-assignment/canonical-replay.log`.
No existing executable input or known accepted consumer changed.

## Adjacent origin-VM wrapper: real registration does not fix private ABI (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: the complete
**0x00407E90..0x00407EA9 / 26B** entry forwards to `AnmResource::CreateVm`
at 0x004670B0 with null position and flags zero. Script/state are supplied in
ECX/EAX; the resource is on the stack, the AnmId result buffer in ESI.
The wrapper returns that buffer in EAX and uses RET 4. Its sole address field
is the CreateVm call at **+15**. Full target span, neighboring padding and
zero registered external interior references were reviewed in
`.analysis/bomb-state/adjacent-helper-review.txt`. No registered entry
references were found; original class/consumer identity remains unresolved.

A natural resource-member forwarding `return CreateVm(0, script, state, 0)`
with a real AnmId return emits **17B / one field**. Its linked CreateVm uses
EDI for position and EBX for resource, so the wrapper lacks the target's
frame/resource stack setup. A generic CreateVm consumer keeps position,
state and flags dynamic. Adding actual `src/AnmVm.cpp` registration providers
with their established `/O2 /Oy- /GL` profile leaves the wrapper's normalized
17B instruction sequence unchanged. Both strict comparisons reject the
complete size before field replay; no source mapping or exact row is added.

Private source/recipes, cold receipts, observations and complete wrapper
disassembly: `.analysis/anm-origin-wrapper/` and `.analysis/anm-origin-real-vm/`.
Do not repeat this provider-only control or force register/ABI hints. The
next useful evidence is a genuine consumer or a better-supported resource
source boundary; unrelated profile or parameter-order sweeps are unwarranted.

## Player emission bounded ring search is exact, including skipped alignment (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: the complete
**0x0043DF90..0x0043E088 / 249B** `BombItemEmitter::Emit` is reconstructed
in `src/BombEmission.cpp`, unit `bomb-player-emission`. The ordinary thiscall
interface returns the record pointer in EAX and uses RET 24 for six stack
arguments. The member-function pointer probe preserves that real interface.

The player partial view has **2000 records of 0x78 bytes at +0x8EDC**, with
a signed cursor at **+0x43A8C**. Advance the cursor modulo 2000 before testing
the selected record; an occupied record moves to the next or wraps to the
base. A bounded loop tests at most 2000 records. A free record is cleared,
marked with flag bits 0/1, its 0x34-byte motion subobject cleared again,
then position/radius/angle, timer and metadata are initialized. Exhaustion
returns the current record without initialization. Do not invent a null
failure return. These partial names do not identify the whole player class.

The initial while-occupied formulation emits **245B** through loop peeling
and a shared exit. The bounded loop with initialization/return inside the
free-slot branch reproduces **249B**, including the target's alignment
`LEA ECX,[ECX]` at **0x0043DFBD..0x0043DFBF**. Ghidra's 246-byte body omitted
those three bytes; the attested complete-span review includes them and
checks interior references and neighbors. No padding was added to source.
Target evidence: `.analysis/bomb-state/player-emit-span.txt`; private
controls: `.analysis/bomb-emission/` and `.analysis/bomb-emission-bounded/`.
The latter's `replay-result.json` records a full PDB owner and exhaustive
three-field replay with zero differences, prior to canonical adoption.

Canonical cold construction covers the new emitter and the reset consumer
of the expanded shared player header: **two families / 486B / 10 fields**,
zero differences. Final complete results:
`.analysis/bomb-emission-bounded/canonical-{emission,reset}-result.json`.
The retained build/replay log also records an initial source-ledger gate
rejection before the new reviewed source mapping was entered; final results
were produced afterward from those same cold artifacts. No historical result
was rewritten. The known frontier updater was cold-built separately and
compared over its full owner: **447B / 21 fields**, unchanged owner hash
`56ca040154afe7cb60f7f291b4870b0a27fa1e4cde67cbfb59676909dda9bf01` and
strict size rejection against 471B. See the same directory's
`advance-{build.log,error.txt,observations.json}`. It earns no exact credit.

## Bomb updater source recovered; generic provider interfaces still alter codegen (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: the complete
**0x00407C50..0x00407E26 / 471B** updater now has maintained source in
`src/BombAdvance.cpp`, frontier `bomb-effect-advance`. It refreshes player
protection to 10 frames; at 180 it cancels the card bonus, plays SFX 71,
invokes the real 237B grid reset and returns -1. At 120 it cancels lasers,
sets the manager's 12000/one transition fields and flag bit 2, releases its
effect/background, restores speed, interrupts the world VM, pans SFX 47 and
stops/plays the observed sounds. Before 120 it copies player position and
sets speed to **0.5f**, independently read at 0x004A68D8 in
`.analysis/bomb-state/advance-speed.txt`. Other paths return zero.

The initial real-provider context emits **447B / 21 fields** against target
**471B / 21 reviewed fields**. Constant-only CancelAll(1,0) and StopSfx(51)
calls lose their target argument setup; zero/state register allocation also
differs. This is a full PDB owner, not a cropped near match. Target field
inventory comes from the complete attested review in
`.analysis/bomb-tick-guarded-switch/effect-interface.txt`; private source,
recipe, result and disassembly observations are in `.analysis/bomb-advance/`.

A generic probe using supplied laser and sound parameters instead gives
**524B / 23 fields**: the laser parameters remain generic, but StopSfx's
positive constant path expands into the updater. A second generic sound
consumer leaves the same size/count. These controls recompile only the
probe, hash-check the copied primary/support objects and retain all existing
profiles. Evidence: `.analysis/bomb-advance-generic/` and
`.analysis/bomb-advance-generic-pair/`. Neither is adopted. They distinguish
parameter propagation from inlining; they do not justify noinline hints,
profile sweeps, register declarations or altered callee semantics.

The maintained context exposes the updater's verified ordinary stdcall
interface and the reset helper's integer-result interface, and uses actual
SoundManager, LaserMotherHelpers, AnmHelpers/Manager, AsciiInfCore, grid reset,
Rng and activation source. Existing accepted units and shared inputs are
unchanged; the 471B updater earns source presence only.
Canonical cold construction of this one new family confirms **447B / 21
fields** and strict complete-owner size rejection before field replay.
Evidence: `.analysis/bomb-advance/canonical-build.log`, `canonical-error.txt`
and `canonical-observations.json`. No unrelated accepted unit needed replay.

## Bomb tracked-object reset recovered: 237B and signed timer delays (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: the complete
**0x00410A60..0x00410B4C / 237B** helper is exact in
`src/BombGridReset.cpp`, unit `bomb-tracked-objects-reset`. One new cold
family passes the full primary-TU PDB contribution and all **seven fields**
with zero differences: `.analysis/bomb-grid-reset-rows/canonical-replay.log`.
No existing executable input or Rng profile changed.

The source walks a flat view of 80 cells in eight groups of ten, using a
group-local cell cursor and returning the total number of visited objects.
Each object gets `(int)g_BombResetRng.GetU32() % 5` as its timer value; this
naturally produces the observed signed CDQ/IDIV and preserves negative
remainders for high-bit-set raw random values. The real Rng implementation
supplies its private ESI receiver. A single cursor outside both loops gave
232B with different cursor/count stack slots; the accepted group-local form
gives the target 237B frame/control flow. The accepted flat cell array avoids
walking a pointer across separate two-dimensional subarrays. Private first
control: `.analysis/bomb-grid-reset/`; final source/input/frozen-support
records and strict private comparison: `.analysis/bomb-grid-reset-rows/`.

The player emission interface was independently reviewed at **0x0043DF90**:
ECX receiver, position pointer, two floats and three integers on the stack,
object-pointer result in EAX, RET 24 on both exits. It allocates from an
existing 0x78-stride, 2000-entry ring; its source and complete physical 249B
comparison remain open. Ghidra lists 246 body bytes over that 249B span,
so a future owned comparison must also cover the three skipped bytes.
Evidence: `.analysis/bomb-state/player-emit-review.txt`.

The qword scaling constant is exactly **3.799999952316284**, the double
promotion of `3.8f`, not the double literal `3.8`. The source explicitly
widens the object's float and `3.8f`, then narrows the product to float before
the call, reproducing the target spill/reload. Attested data:
`.analysis/bomb-state/emit-scale.txt`. Partial object/grid names remain
hypotheses; this exact owner does not establish all manager words' ownership.
The 471B updater can now use this real reset implementation as a provider.

## Two real screen-effect contexts do not recover the retained Chain call (2026-12-02)

TH128 JP v1.00a / VC10 RTM, `StartBombEffect` target **478B**: adding the
existing generic `Ow10ScreenEffect::Start` TU with its established profile
leaves the complete candidate at **532B / 21 fields**, including the expanded
Chain registration. The activation consumer remains **159B / eight fields /
zero differences**. Private evidence:
`.analysis/bomb-effect-callers/{unit,inputs,result}.json` and `relink.py`.
Only the added OpusWave10 TU was compiled; the primary and five supports
were copied from the current verified canonical receipt and hash-checked.

A separate natural inline view of the existing generic screen-effect factory
and full Start body, replacing the manually expanded shake block with
`Ow10CreateScreenEffect(8, 2, 10, 60, 30, 0)`, instead gives **361B / 17
fields**. Its allocation/clear expands, but the large Start body remains
a call; the target's fixed shake setup is absent from this owner. Its
activation consumer still passes complete 159B/eight-field replay. Evidence:
`.analysis/bomb-effect-generic/`, including the two genuine source bodies in
`ScreenEffectInline.hpp`. Only the changed primary TU was compiled, with
the existing five support objects frozen and hash-checked.

Both controls retain all compiler profiles and `/GL`; neither changes a
maintained executable input or earns new exact credit. These results rule
out those two source/context transfers, not all possible original inline
annotations or TU partitions. Keep the current 532B frontier while resolving
that evidence; do not add noinline hints or sweep Chain profiles. The separate
471B updater and its helper at 0x00410A60 provide another concrete source scope.

The attested **0x00410A60..0x00410B4C / 237B** helper review is now retained
in `.analysis/bomb-state/advance-reset-review.txt`. It has two ordinary entry
calls, no external interior entry, a contiguous RET extent and adjacent INT3
padding. It walks **eight groups of ten head pointers**, stepping 12 bytes
from the manager at 0x004B8938 +0x65A20, and follows each object's next pointer
at +4. Every visited object receives a timer update at +0x20; objects with
zero +0x4C also invoke the player's entry at 0x0043DF90 using position +0x10
and a scaled +0x1C scalar. The helper returns the total visited count.

The random operation is specifically **signed CDQ/IDIV by 5** after the
already-exact `Rng::GetU32` entry at 0x0046A460, using the generator at
0x004D2AE0. An unsigned modulo model would change behavior for high-bit-set
results, not just instruction selection. The source range-helper form is
unproved. Before implementing this owner, review the 249B player callee at
0x0043DF90 and read the qword at 0x004A68A8; its scale value has not yet been
decoded. The 12-byte stride proves the accessed heads, not a complete manager
layout or ownership of its other words.

## Bomb activation exact; effect-start source exposes a Chain inlining gap (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: `ActivateBombState`,
**0x00407810..0x004078AE / 159B**, is exact. It rejects an active Bomb,
sets active state and resets its timer, snapshots CardInf's active/60-frame
condition into +0x550, pans SFX 46 from player X, and starts the effect for
the zero combined mode. The object layout now names the three ANM IDs,
position at +0x53C, scalar fields +0x548/+0x54C and snapshot at +0x550,
without changing the 0x558B size. The 0x004B8934 view here is the maintained
CardInf, whose timer current is +0x28 and flags/bonus are +0x7C/+0x80.

The EAX-argument effect-start provider is real C++ in `src/BombActivate.cpp`,
not a custom-register ABI declaration. Its ordinary source body gives LTCG
the target interface used by the activation caller. It creates both ANMs,
sets the player's protection timer to 200, copies player position, updates
the card bonus flags, performs both observed counter increments and creates
the real 0x44B screen-shake object/Chain callback. Attested constants are
32.0f, 10.0f and 200.0f:
`.analysis/bomb-state/start-effect-{review,constants}.txt`.

`StartBombEffect` remains frontier `bomb-effect-start`: target **478B /
20 reviewed fields**, current complete public contribution **532B / 21
fields**. Canonical comparison rejects size before field replay; no exact
credit or cropped comparison is used. The candidate has an extra direct
`Chain::RegisterCalc` call because CreateAndRegisterCalcImmediate expands
where the target retains its 84B helper call. Next investigate genuine
callers/visibility, such as the existing generic screen-effect Start body;
do not add noinline/register hints or change the pinned Chain profile just
to retain that call. Evidence: `.analysis/bomb-activate/start-canonical-error.txt`
and `start-canonical-observations.json`. The 471B advancing updater remains
separate and unreconstructed.

Canonical cold scope covers the changed header's three accepted consumers
(constructor, tick and factory) plus activation: **four families / 384B /
22 fields**, all zero differences. Log:
`.analysis/bomb-activate/canonical-replay.log`. No existing timer, SoundManager,
ANM, EnemyDeath or Chain executable input/profile changed. The initial private
binding mistakes are retained separately from corrected, strict private
results in `.analysis/bomb-activate/{unit-reviewed,reviewed-result}.json`.

## Bomb factory needs the inline constructor view (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Oy- /GL`: `CreateBombState` at
**0x00407700..0x0040776B / 108B** is ordinary allocation/construction,
callback registration, and guarded cleanup/delete on registration failure.
The full target has one caller at 0x004262A8, no external interior entry and
adjacent INT3 padding; review: `.analysis/bomb-state/callback-review.txt`.

Using the existing separately compiled constructor gives **69B**, retaining
a constructor call instead of the target's expansion. Making the same real
body visible as `inline BombState::BombState()` gives the complete **108B /
seven fields / zero differences** in
`.analysis/bomb-factory-inline/result.json`. First failed source/recipe/result:
`.analysis/bomb-factory/`. Primary and support profiles were retained across
the two controls; constructor source visibility is the changed input.

Maintained `src/BombFactory.cpp` uses `src/BombStateInline.hpp`; its family
excludes `src/BombState.cpp`. The old standalone constructor unit retains
that out-of-line definition and is unchanged. As with the fog inline view,
these are isolated reconstruction contexts, not two constructor definitions
to link into one native product; original TU partition remains unproved.
The AnmVm constructor stays a real normal support object; GuiCoreWave cleanup
and AnmHelpers retain their established `/GL` profiles. Registration stays
an external declared interface, preserving the observed failure check even
though its current separate source model returns zero. No source padding,
custom ABI or compiler-profile control was added to make the expansion fit.
Canonical unit `bomb-state-factory` passed its complete cold comparison:
**one family / 108B / seven fields**, zero differences. Log:
`.analysis/bomb-factory-inline/canonical-replay.log`. Only the new factory
source/headers/probe and recipe changed; existing constructor/tick/global
destruction consumers did not need replay.

## Bomb tick uses an active guard and a state switch (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: ordinary
`int __fastcall TickBombState(void *)` reproduces the complete
**0x00407790..0x004077D5 / 70B** Chain callback. It returns 1 throughout.
Inactive state skips work; state 1 tests globals 0x004B4CF8/0x004B4CF4 and calls the
effect update at **0x00407C50**. A successful update clears active state;
otherwise the real timer at +0x14 increments. The active field is now named
at **+0x3C** in `BombState.hpp`, preserving the existing 0x558B layout.

A plain nested `if` emits 72B with CMP EAX,1. A standalone state switch emits
71B with SUB EAX,0 then DEC EAX. An outer nonzero guard plus a one-case switch
naturally emits the target TEST/DEC sequence and gives **70B / four fields /
zero differences** in `.analysis/bomb-tick-guarded-switch/replay-result.json`.
Earlier controls are retained in `.analysis/bomb-tick/` and
`.analysis/bomb-tick-switch/`. No padding, assembly, register hints or compiler
profile changes were used. The final probe stores the real callback and
context in the existing `ChainElem::callback`/`arg` fields, preserving the
ordinary callback ABI through an escaped function address.

Full target, reference and neighbor review:
`.analysis/bomb-state/callback-review.txt`. The callback address is registered
at 0x004074D0; there is no external interior entry. The effect updater's
interface is independently confirmed in
`.analysis/bomb-tick-guarded-switch/effect-interface.txt`: it loads the object
from [EBP+8], initializes its working volatile registers internally, returns
0 or -1 in EAX and ends both paths with RET 4. Its 471B implementation and
original name remain unreconstructed.
The adjacent 108B factory at 0x00407700 inlines Bomb construction and calls
registration at 0x00407490; it is the next lifecycle candidate. The 159B
activation entry at 0x00407810 initializes this timer and uses player X for
sound panning; its source is also open.
Canonical `bomb-state-tick` and the changed header's existing constructor
consumer both pass cold complete-owner/field comparison: **107B / seven
fields**, zero differences, in two families. Evidence:
`.analysis/bomb-tick-guarded-switch/canonical-replay.log`. No other canonical
source consumes this header; existing shared timer/ANM inputs are unchanged.

## Shutdown now has all field identities; source-shape controls normalize away (2026-12-02)

TH128 JP v1.00a / VC10 RTM, current `game-thread-shutdown` context with
the real DeleteVm helper: the full **1237B / 124-field** candidate has no
missing or extra target field identities, and all **nine** reviewed real/
string payload uses agree. This supplements the prior field-count observation;
offsets and code still differ. Complete diagnostics:
`.analysis/bomb-provider-delete/shutdown-complete-fields.json`, its
`-literals.json` companion, and `shutdown-diff.txt`/`shutdown-diff.py`.
The candidate contains **339 instructions versus target 332**. The net +4B
size difference hides mode-4/16 block placement, retained pause-ID slot
address, and pointer-register/copy differences across multiple delete paths.
This is not a four-byte-local fix or an exact comparison.

Four private controls retain the canonical `/GL` profiles and reuse its
receipt-verified support objects; drivers check frozen object/input hashes
before reporting results. Only the primary TU was recompiled for each trial:

- A natural scene `switch` emits **1245B / 128 fields** and is rejected as
  a layout hypothesis: `.analysis/shutdown-switch/`.
- A normal value-slot assignment operator leaves **1237B / 124 fields**:
  `.analysis/shutdown-slot-value/`.
- Explicit destructor/operator-delete disposal, retried because the real
  helper materially changed the linked context, also leaves **1237B / 124**:
  `.analysis/shutdown-disposal-real-context/`.
- Early mode exits to a shared cleanup label leave **1237B / 124**:
  `.analysis/shutdown-mode-exits/`.

The last three controls have exactly the current candidate's complete
relocation-replayed byte hash (including branch bytes),
`7e2b0ff5d3aa713c75feaec301030d2513388355ff4e5b6f6a74a8e8ec6d670f`.
Their ordinary source distinctions are normalized away here; repeating those
forms is not a new hypothesis. The hash compares compiler candidates, not
target equality. No maintained executable input or exact ledger changed.

## Real DeleteVm provider recovers Bomb global destruction (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: joining the real
`AnmHelpers::DeleteVmByIdPtr` source removes the ESI/EDI gap in
`DestroyBombGlobal` at **0x004077F0 / 27B**. The natural wrapper source is
unchanged. Its private complete PDB owner and all three fields now pass with
zero differences in `.analysis/bomb-provider-delete/result.json`.

The source correction is limited to the four DeleteVm calls in
`GcwEnemyFlagMgr::Cleanup` in `src/GuiCoreWave.cpp`. They use the maintained
AnmId/AnmHelpers interface instead of the provisional Gcw helper declaration;
the 4-byte ID views refer to the same reviewed object slots. Joining
`src/AnmHelpers.cpp` retains its existing `/GL` profile. This lets LTCG see
the real helper's register use and naturally selects the target EDI cleanup
receiver. No register hints or additional synthetic provider were introduced.
The private control of the existing cleanup owner remains **417B / all
42 fields / zero differences**, including the four updated call identities:
`.analysis/bomb-cleanup-real/result.json`. This is a visibility/codegen
finding, not proof of original TU partition or product linkage closure.
Canonical cold replay of both owners then passed **444B / 45 fields** with
zero differences, logged in
`.analysis/bomb-provider-delete/canonical-replay.log`. The wrapper is promoted
as `bomb-global-destroy`; the existing cleanup retains its exact claim with
the four real helper identities. A source/support-consumer search selects
only these two families and the `game-thread-shutdown` frontier.
That known consumer was also cold-built with its existing source/profiles
and the added real helper support. Its complete public contribution is
**1237B / 124 decoded fields**, versus target **1233B / 124 declared fields**.
The strict comparator rejects owner size before field replay; equal field
counts do not prove equal identities or offsets. It remains a frontier, with
no cropped comparison or exact credit. New evidence:
`.analysis/bomb-provider-delete/shutdown-build.log`, `shutdown-result.json`
and `inspect-shutdown.py`. This differs from the historical 1233B/125-field
shutdown controls; those earlier results are retained unchanged.

## Bomb construction preserves member initialization before whole-object clear (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: the complete
**0x00407460..0x0040748E / 47B** owner is reproduced by the ordinary
`BombState` constructor in `src/BombState.cpp`. Two real `ZunTimer` members
at +0x14/+0x28 clear bit 0 at +0x24/+0x38, then the real `AnmVm` member
at +0x4C is constructed. The constructor body clears all **0x558B**, sets
flag bit 1 at +0 and stores this in the global at **0x004B892C**.
The member initialization being overwritten is an observed source/lifetime
pattern, not padding introduced for code generation. Known source types
leave the unrecovered fields as layout-only byte ranges.

The natural placement-new caller gives LTCG the target ESI receiver and EAX
return without register or ABI hints. `src/AnmVm.cpp` is a normal support
object, consistent with the existing normal-COFF constructor evidence; this
experiment grants no new claim to that support object's code. The Bomb owner
retains `/GL`. The complete primary-TU PDB owner and all **three fields**
(AnmVm constructor, memset, global pointer) pass with zero differences in
`.analysis/bomb-state/result.json`; target review:
`.analysis/vector-scale-neighbor.txt`. No known incoming or external interior
reference exists; the boundary remains medium confidence. Original class
name and unknown field meanings remain provisional.
Canonical unit `bomb-state-constructor` subsequently passed its complete cold
replay (one owner / three fields), retained in
`.analysis/bomb-state/canonical-replay.log`. Existing shared inputs and
accepted consumers were unchanged; no unrelated replay was needed.

Neighbor **0x004077F0 / 27B** conditionally destroys the global at 0x004B892C
through **0x00407550**, then calls operator delete at **0x004729EC**.
Review: `.analysis/vector-last-neighbor.txt`. The separate **0x004071C0 / 62B**
review selects a 0x118-stride viewport record at +0x204, invokes Set2DView
at 0x00435090 and the device's SetViewport, then saves the index at +0x550;
see `.analysis/vector-neighbor-review.txt`. Its source and context remain open.

The 417B cleanup owner at **0x00407550** already has an exact source model,
`GcwEnemyFlagMgr::Cleanup` in `src/GuiCoreWave.cpp`. Its old class name is
provisional: the new Bomb construction and global-deletion evidence connect
that owner to this 0x558B object. In particular, the final freed field at
**+0x4F8 = 0x4C + 0x4AC** is the embedded AnmVm's `extraData`. The full
attested review, including no external interior entry and ordinary callers,
is `.analysis/bomb-state/destructor-review.txt`. This does not yet establish
the original C++ destructor/subobject-destruction source partition.

`src/BombGlobal.cpp` now supplies the natural global Cleanup/delete wrapper
as frontier `bomb-global-destroy`. A new two-support-TU context uses the real
`GuiCoreWave.cpp` cleanup body, retains its existing `/GL` profile, and leaves
missing helper implementations as declared external bindings. It reproduces
the complete **27B / three-field** owner but has **five ordinary byte
differences at +0/+2/+8/+16/+25**, all ESI versus target EDI selection.
The cleanup provider in this minimal joined context is 426B with an ESI
receiver, unlike its existing accepted context and target's EDI receiver.
Do not substitute that provider result for the existing exact claim. Private
source/contract/driver and result: `.analysis/bomb-global/`.
The next useful investigation is genuine provider visibility and ABI for
DeleteVmByIdPtr (0x004679B0), AddGrazeOrPoints (0x00427070) and the nested
cleanup at 0x004032C0. No register hints, dummy clobbers or toy providers
were added to select EDI; wrapper size alone earns no exact credit.
The canonical cold build and complete comparison confirm the same five-byte
mismatch, with all three fields replayed; logs:
`.analysis/bomb-global/canonical-build.log` and `canonical-result.json`.
No existing source/header changed for this new family, so accepted consumers
did not need replay.

## Normalize then scale uses an ordinary three-argument stdcall source (2026-12-02)

TH128 JP v1.00a / VC10 RTM `/O2 /Oy- /GL`: complete owner
**0x00407230..0x00407259 / 42B** calls D3DXVec3Normalize and multiplies
the output XYZ components by the supplied float. Natural source in
`src/VectorNormalize.cpp`, with a genuine direct caller in
`probes/vector-normalize-context.cpp`, reproduces the physical **ESI output,
EAX input, stack float / RET 4** convention. The source declaration is ordinary
three-argument `__stdcall`; LTCG removes the two pointer stack arguments.
The import keeps its real `dllimport`/stdcall declaration. No register hints
or custom ABI declarations are needed.

The private complete PDB contribution and exhaustive field replay have zero
differences, including the sole DIR32 field at +7 binding
`__imp__D3DXVec3Normalize@8` to **0x0049A2A0**. Target review:
`.analysis/leaf-timer-review.txt`; private source contract, cold driver and
result: `.analysis/vector-normalize/`. Original function name, source type
and TU remain unknown. There are no known incoming or external interior
references, so the boundary retains medium confidence despite complete
byte equality. Adjacent INT3 bytes lie outside the 42B owner.
Canonical unit `vector-normalize-scaled` subsequently passed its complete
cold replay (one owner / one field), logged in
`.analysis/vector-normalize/canonical-replay.log`. No existing shared input
or accepted consumer changed.

## StageFog addition controls do not change the remaining load order (2026-12-02)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Ob1 /Oy- /GL`, complete
`StageFogStep::Step` at `0x004068F0` (735B): the pending derived-value
constructor control produces **628B**, so complete PDB ownership rejects it
before field replay. It does not transfer the successful ANM constructed
vector approach to fog. Source, driver, receipt and result are retained in
`.analysis/stage-fog-constructed-value/` and
`build/wip/StageFogConstructedValue/`.

Two separate natural controls preserve 735B and pass all 16 field identities,
but retain the same **16 byte differences**, at offsets 157..168, 170..171,
360 and 363. Swapping only `f0 + rhs.f0` in the inline addition body and
swapping the mode-7/final-mode-17 call operands produce identical owner SHA-256
`b1aca6914151be6db498a4fa03bd9d5b604567f1e11c84ba04e928e19c08d1f2`.
Thus ordinary operand reversal is normalized away in these linked contexts.
Sources, cold-build drivers and full replay results:
`.analysis/stage-fog-f0-order/` and `.analysis/stage-fog-call-order/`;
artifact families: `build/wip/StageFogF0Order/` and
`build/wip/StageFogCallOrder/`. No canonical source or exact claim changed.

A value-parameter helper `AddFogValues(const StageFog &left, StageFog right)`
used for the two additions involving a start copy also preserves 735B and
all 16 fields, with precisely the same 16 differences. This does not establish
the original parameter ABI; it only rules out that isolated copy-timing
control. Evidence: `.analysis/stage-fog-value-argument/{build.py,result.json}`
and `build/wip/StageFogValueArgument/`.

A final derived-value control moves `PackRgba()` out of the six-float
constructor and calls it on the named constructed result before returning.
It also produces **628B**, rejected on complete owner size; keeping packing
outside that constructor does not recover the needed expansions. Evidence:
`.analysis/stage-fog-value-pack/` and `build/wip/StageFogValuePack/`.
Further operand-spelling controls have little support from these results;
the unresolved question is which natural source/context changes the first
load's scheduling while retaining the required inline expansions.

## BossDead and BossEscape restart eight VM slots (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Ob1 /Oy- /GL`: both complete 202B
owners at `0x0041E460` and `0x0041E530` are exact in
[EclVmRestart.cpp](../src/EclVmRestart.cpp). Units
`ecl-bank-restart-boss-dead` and `ecl-bank-restart-boss-escape` passed canonical
cold complete-owner comparisons, including all six fields per owner. The
first natural source build already matched the target instruction sequences.
Target review: `.analysis/ecl-vm-restart-review.txt`; canonical results:
`.analysis/pending/ecl-bank-restart-boss-{dead,escape}.result.json`.

Both functions iterate eight VM pointers starting at receiver+0x5C. For each
non-null slot they reset the timer at VM+0x1434, release every asynchronous
context and its list node via two delete calls, invoke `LfaEclVm::Reset`, and
set the active frame's sub/time to FindSub's result and 0.0f. The sub names
are the actual NUL-terminated `BossDead` and `BossEscape` strings at
`0x004A26C0`/`0x004A26CC`, verified by attested data reads in
`.analysis/ecl-vm-restart-strings.txt`.

The new partial VM view derives from the existing real LfaEclVm layout and
adds the target timer offset. Reset comes from unchanged `LowFpuWaveA.cpp`
with its existing `/GF /Oi /DNDEBUG /Ob1 /Oy- /GL` support profile. FindSub
comes from unchanged `EclVmHelpers.cpp` with its existing `/O2 /Oy- /GL`
profile. The probe reuses the whole EclVmHelpers context, preserving its
real call graph and the target's private EAX receiver naturally. No new
clobber stubs, compiler flags or shared source edits were needed.

Ghidra found no incoming references for either restart owner. Their complete
boundaries are delimited and compared, but retain medium confidence; these
exact bodies do not prove that a game path reaches them. `EnemyVmBank` and
`RestartTimerVm` are partial source-view names, not recovered original types.
Only the new canonical context was cold-built; no full replay was run.

## Startup shortcut detection: correct flag flow, unresolved aligned frame (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Ob1 /Oy- /GL`:
[StartupShortcut.cpp](../src/StartupShortcut.cpp) is a non-exact 353B candidate
for the complete 355B owner at `0x00455DD0`. Unit `startup-shortcut-check`
is a maintained frontier, with all 18 target field bindings recorded. Its
extra `and esp,-8` makes locals ESP-relative and reverses the two path-buffer
placements. The target uses an ordinary EBP frame. No exact credit is claimed.
Attested target/caller review: `.analysis/startup-shortcut-review.txt` and
`.analysis/startup-shortcut-caller-review.txt`.

The target initializes STARTUPINFOA, reads module path and console title into
261-byte buffers, then queries startup info. If lpTitle is non-null it clears
global flag 0x40, regardless of the file/extension checks; if lpTitle is null
it sets that bit. For a valid title it resolves `.lnk` names in a do/while
loop or copies the title, then sets `0x004D3998` when the result differs from
the module path. Its final result is 0 for a nonzero `0x004DB7E8`, otherwise
-1. The `.lnk` bytes at `0x004A51C0` were read through attested Ghidra in
`.analysis/startup-shortcut-string.txt`.

The older `WswCheckShortcutLaunch` candidate had a different flag flow: it
cleared 0x40 only in its changed-path return, set it on other non-null-title
paths, and left it unchanged for null. Its file-exists helper was also a probe
stub. The new isolated owner uses the real `FileSystem::FileExists` and real
`WswResolveShortcut`, with their established support profiles. Their sources
and accepted contexts were not edited. The old candidate is not an exact unit.

The first linked context produces 353B/113 instructions vs target 355B/111
(`.analysis/startup-shortcut-first-full.log`). A normal-COFF diagnostic, used
only to distinguish local lowering from LTCG effects, gives 363B with an
ordinary 0x258 EBP frame (`.analysis/startup-shortcut-normal-diagnostic.asm`).
The maintained owner retains `/GL`; no compiler profile was varied.

The actual WinMain at `0x004539D0` has an aligned 0x112C frame, calls this
owner at `0x00453AA2`, and later initializes frame timestamps with
GetElapsedSeconds at `0x00453C74`/`0x00453C8B`. A bounded probe reproducing
that check-before-timing call relationship, using real SupervisorTime.cpp
with its original profile, still gives the same 353B candidate and keeps
alignment inside both callees. That disproves the simple sibling-timing-call
explanation; it does not recover WinMain. Private probe/log:
`.analysis/startup-shortcut-timing-probe.cpp` and
`.analysis/startup-shortcut-timing-caller.log`. The maintained frontier uses
the smaller original probe without timing support.
The canonical cold build reproduced 353B; its strict comparison rejected
the complete PDB extent before field replay, recorded in
`.analysis/startup-shortcut-canonical.result.json`. The 18 target selectors
agree with the attested instruction dump; this is not a successful linkage
replay against a matching candidate. No shared input changed, so no existing
exact family needed a cold rebuild.

## Joystick merge: real input owners, positive Y and logger boundary (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Ob1 /Oy- /GL`:
[JoystickMerge.cpp](../src/JoystickMerge.cpp) reconstructs both input paths
of the 812B owner at `0x004689E0`, but remains a maintained non-exact frontier
(`joystick-merge-input`). Private attested review:
`.analysis/joystick-merge-review.txt` and `.analysis/joystick-merge-tail.txt`.
There are three input-poll callers and no external interior references.

The DirectInput tail tests positive Y, not X. At `0x00468CD8` POP EDI advances
ESP by four bytes, so the later `[esp+0x40]` at `0x00468CE7` is the earlier
state.y slot. Both older CleanCoreWave/InputBatch2 candidates incorrectly
used X for that final direction. The new owner uses the real SDK JOYINFOEX
and DIJOYSTATE2, including its 0x110-byte state buffer and button bytes at
+0x30. No alignment attributes or replacement clobber stubs were added.

The binding words belong to the existing `g_InputStates[0].padButtons`
array at InputState+0x234, rooted at `0x004DAFF8`. The initializer span
`0x00499A40..0x00499B0C` writes nine words and repeats the defaults at 0x248
strides (`.analysis/joystick-bindings-initializer-span.txt`). Xrefs to
`0x004DB236`/`0x004DB238` also confirm fields beyond the first five used by
this function (`.analysis/joystick-bindings-xrefs.txt`). The new source
therefore reuses tracked Input.hpp, JOYCAPSA and Supervisor declarations;
it does not extend the earlier five-word partial view with guessed padding.
Indices 0/1/2/3/4 map to masks 1/2/0x200/8/0x100 respectively.

Two source-visibility observations remain unresolved. With the real empty
CoreMath logger visible through LTCG, VC10 removes its call and produces a
770B owner; retaining CoreMath's established profile leaves that unchanged.
The real normal-COFF DebugLog.cpp boundary, already used by exact FileSystem
callers of `0x0046C320`, retains the call but saves HRESULT in EDI across it.
The target's one-byte RET logger preserves the Acquire result in EAX and
the caller compares EAX after logging. The four other logger callers are
file operations; they do not establish a different logger prototype. No
passthrough return value or invented ABI was introduced.

The all-LTCG probe also owns the eight-byte stack alignment instead of the
callee. A same-TU normal-COFF diagnostic with the real empty logger still
removes the call and gives 770B, so merely changing the owner's compilation
kind does not explain the target. The maintained owner retains `/GL` and
uses the established normal logger boundary. Logs and snapshots:
`.analysis/joystick-merge-{first,core-profile,normal-logger,normal-diagnostic}*`.
These are observations, not an exact claim or proof of original TU ownership.
The initial normal-logger candidate was 787B. Reusing the real input owners
gives a 785B canonical contribution, still rejected against the full 812B
extent before field replay (`.analysis/joystick-merge-real-input-owners.result.json`).
All 32 target field selectors agree with the attested main/tail instruction
dumps. The linked result remains a failure; no row was added to matches.csv.
Existing Input/DebugLog/Supervisor sources and accepted contexts were unchanged.

## BGM fade dispatch: four real methods, constant-register frontier (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Oy- /GL`:
[BgmFadeDispatch.cpp](../src/BgmFadeDispatch.cpp) is a maintained 226B
frontier for the complete 243B owner at `0x00436100`, including its final
tail jump to SetVolume. Unit `bgm-fade-dispatch` records all eight target
fields. Attested review: `.analysis/bgm-fade-dispatch-review.txt` (one caller,
no external interior references). It has no exact credit.

The sound pointer at `0x004DAE94` is checked once, then the function dispatches
mode 1 (fade out/stop), 2 (fade in), 4 (fade high), 3 (fade low) in that order.
Remaining/total/mode are at +0x14/+0x18/+0x1C. Mode 1 stops buffer zero on
expiry; the other modes only clear the mode. Volume formulas are the existing
CSoundView methods' 5000/-5000/1000/-1000 ramps. The pointer is reloaded after
each phase that can call out. A switch or a pointer cached across all phases
would discard that observed flow.

The maintained source calls those real methods directly. Their out-of-line
bodies expand under the same default `/O2` profile as the accepted sound
context, while SetVolume remains a call. No shared sound source changed.
The inspected SetVolume contribution still has 122B and the target's private
EAX receiver/ECX volume inputs; the dispatch mismatch is not explained by
an obvious callee-register mismatch.

Target code loads/decrements/stores each counter and uses literal zero
mode-reset stores. VC10 instead lifts zero and minus-one into saved registers,
uses an in-memory counter add, and shrinks the combined owner to 226B/79
instructions versus 243B/79. Manually expanded natural C++ produced the same
226B shape. Positive-branch code with captured remaining counts changed the
decrements but still promoted zero, producing 224B. Reusing the whole real
CSoundManager probe left the method-call version at 226B. These failed
variants are retained under `.analysis/bgm-fade-dispatch-*`; the maintained
probe is the smaller one. No barriers, register hints or padding were added.
The canonical cold build reproduced 226B and the linked comparator rejected
the complete PDB extent before field replay
(`.analysis/bgm-fade-dispatch-canonical.result.json`). All eight target field
selectors, including the final REL32 tail transfer, agree with the attested
instruction dump. They have not passed a matching-owner replay. Only this
new context was cold-built; the existing exact sound family was not replayed.

## Timed screen shake: unsigned decay arithmetic and callback ownership (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Ob1 /Oy- /GL`:
[ScreenShakeB.cpp](../src/ScreenShakeB.cpp) exactly reconstructs the complete
352B owner at `0x00457110`. Canonical unit `screen-shake-b-calc` passed its
cold linked comparison, including all 14 DIR32/REL32 fields and call identities.
The PDB section contribution is exactly 352B; difference count is zero.
Evidence: `.analysis/screen-shake-b-review.txt`,
`.analysis/pending/screen-shake-b-calc.result.json` and
`.analysis/screen-shake-b-bank.log`. No shared executable input changed.

Two address references (`0x00407BD9`, `0x00457459`) identify this as a callback;
there are no external interior references. The existing exact ScreenEffect
Start owner registers this callback for type 8, priority 15. Expressing real
Chain registration in the probe preserves the target's incoming ECX; a
sole direct caller lets LTCG choose EDI and produces 339B. The probe retains
real Rng and ZunTimer support with their established profiles.

The owner compares its three timing phases using signed integer sums. Its
decay numerator instead adds the three parameters as unsigned integers before
converting to float; the divisor is unsigned too. Converting only after a
signed sum yields a 348B owner: VC10 reuses the comparison sum and emits an
extra TEST instead of the target's separate ADD/sign-correction path. An
ordinary inline comparison helper still gives 348B. Unsigned addition before
conversion reproduces all 352B/131 instructions naturally. Attested constant
`0x004A6660` is float 2^32 (`0000804f`), used by both unsigned conversions;
see `.analysis/screen-shake-b-constant.txt`. Diagnostic logs are
`.analysis/screen-shake-b-{first,registered,value-compare,unsigned-sum}.log`.

The +0x1C integer scales the amplitude; +0x20/+0x24/+0x28 control attack,
hold and decay. Two independent GetU32 calls on Rng `0x004D2AE0` select
zero/positive/negative offsets for X `0x004D3384` and Y `0x004D3388`.
Nonzero `0x004D2AD4` returns chain result 7; the object guard at `0x004B8954`
blocks timer/RNG updates and returns 1. Existing source names `g_SfwPaused`
and `g_SfwStage` remain identity hypotheses, not established game semantics.
The callback's timer is the real owner field at +0x30. No fabricated helper
body, ABI adjustment or register hint is needed.

## Screen-effect allocation and embedded timer reset (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Ob1 /Oy- /GL`:
[ScreenEffectFactory.cpp](../src/ScreenEffectFactory.cpp) recovers allocation
at `0x004572B0` (79B) and timer reset at `0x00457320` (59B). The shared
[owner layout](../src/OpusWave10.hpp) remains 0x44 bytes; formerly opaque
fields are flags at +0 and the state word at +0x2C.

The factory uses ordinary `new Ow10ScreenEffect`, then `memset` of the whole
object, ORs flags with 2, and calls the real Start with six logical inputs.
The implicit timer constructor naturally emits the pre-memset AND clearing
bit 0 at +0x40. LTCG passes draw priority in EDI and the other five factory
inputs on the stack; Start receives the owner in ESI. The three target calls
are operator new `0x0047296C`, memset `0x0047BB30`, Start `0x00457360`.
Keeping the existing complete Start probe and real Chain/ThreadInf support
reproduces this without special ABIs or helper stubs. Both diagnostic builds
retain the full 79B/35-instruction owner with zero normalized differences.

Reset writes 1 to +0x2C, calls the real inline timer Initialize, then resets
currentF/current/previous to 0/0/-1. Its contribution is 59B/16 instructions,
with one DIR32 to game speed `0x004B6F58` and a natural private EAX receiver.
Its padded target span has no incoming references, so boundary confidence
remains medium despite the complete byte comparison. The factory has five
incoming calls and high boundary confidence. Attested evidence:
`.analysis/screen-effect-create-review.txt` and
`.analysis/screen-effect-create-tail.txt`; diagnostic evidence:
`.analysis/screen-effect-factory-{first,reset}.log`.

Canonical cold comparison passed both complete owners and all four linkage
fields: `.analysis/pending/screen-effect-{create,reset-timer}.result.json`.
The layout edit required the 11 existing exact consumers in four contexts
(OpusWave10/19/22 and ScreenShakeB), all of which passed scoped cold replay
in `.analysis/screen-effect-factory-consumers.log`. Their sources, probes
and profiles were unchanged. Rebuild this new pair with
`scripts/repo-python scripts/replay-exact-units.py --source src/ScreenEffectFactory.cpp`.
Keep replay scoped to this pair when only ScreenEffectFactory.cpp changes.

## BGM track lookup: basename flow recovered, cookie epilogues remain (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Ob1 /Oy- /GL`:
[BgmTrackLookup.cpp](../src/BgmTrackLookup.cpp) is a 205B frontier for the
complete 223B owner at `0x00457C40`. It reuses the real SmwSoundMgr and
SmwTrackInfo declarations from SoundMgrWave.hpp. The target has three callers,
no external interior references and a following INT3; attested review is
`.analysis/registration-wave-review.txt`.

Path processing first chooses the last slash; it searches for a backslash
only when no slash exists. A bare path is copied unchanged into a 128-byte
stack buffer. The +0x1984 table has 0x34-byte records and a zero first name
byte terminates the search. Both a missing entry and entry zero return zero.
The compiler naturally passes path in ECX and manager on the stack, despite
the ordinary member declaration. No ABI hints or escaped function pointers
are needed. Its first 69 instructions agree in normalized diagnostics.

The remaining target flow tests the selected name byte and has distinct
zero/index returns, each with a security-cookie epilogue. VC10 instead emits
MOVSX/NEG/SBB/AND and a single epilogue, shrinking the owner by 18B. Reversing
the final if and expressing the sentinel dispatch as a switch both retain
the same 205B/83-instruction result; target is 223B/91 instructions. Logs:
`.analysis/bgm-track-lookup-{first,positive-first,switch}.log`. The maintained
body uses the positive return test. Canonical frontier `bgm-track-lookup`
records all five target fields, including both cookie calls; these selectors
agree with the attested dump but cannot grant credit without a matching owner.
Existing SoundMgrWave.cpp and its accepted contexts were unchanged. This
isolated comparison body must not be linked together with its older definition
in SoundMgrWave.cpp in a product. The canonical cold build reproduced 205B;
the strict comparator rejected its complete PDB extent before field replay
(`.analysis/bgm-track-lookup-canonical-compare.log`). No exact credit.

## Real timer setter inlining fixes scene-flash store scheduling (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Oy- /GL`:
[SceneFlash.cpp](../src/SceneFlash.cpp) exactly reconstructs the complete
272B owner at `0x00406450`. Canonical cold unit `scene-flash-30` passed the
full PDB contribution and all 11 fields with zero differences. Attested target
review: `.analysis/registration-wave-review.txt`; acceptance:
`.analysis/pending/scene-flash-30.result.json`, `.analysis/scene-flash-bank.log`.
It has one caller, no external interior references and an adjacent function
starting immediately after the final RET.

The function captures `0x004B8924` before allocation, creates a type-2 screen
effect for 30 frames with zero parameters and draw priority 11, sets the
captured owner's timer at +0x37FC to 30, and ORs its +0x37F8 flags with 2.
The data owner's original class identity remains unresolved; SceneFlashOwner
is an observed partial view. Timer/flag updates still run when allocation
returns null. The target constant at `0x004A66F8` is float 30 (`0000f041`),
verified by `.analysis/scene-flash-constant.txt`.

Use the real ScreenEffectFactory.cpp, OpusWave10.cpp and ZunTimer.cpp bodies
as default `/O2 /GL` support here: factory, Start and SetCurrent inline into
this caller. Chain/ThreadInf retain this context's existing `/Ob1` boundary,
so both immediate registration calls remain out of line. These are separate
comparison contexts; no accepted callee profile or source was changed.

An expanded inline timer initialization/store sequence already reproduced
272B/68 instructions, but the final flags OR moved before the timer stores
and three normalized differences remained. Calling the real
`owner->timer.SetCurrent(30)` gives the target current/currentF/previous/flags
store order naturally. Logs: `.analysis/scene-flash-{first,real-timer}.log`.
Only the new canonical context was cold-built; existing exact units did not
consume any changed executable input. No shared header changed.

## Mother startup: a small real context resolves the saved zero (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Oy- /GL`:
[OpusWave23.cpp](../src/OpusWave23.cpp) now exactly reconstructs the complete
245B startup owner at `0x00433110`. Canonical cold unit `mother-startup`
passed its complete PDB contribution and all ten fields with zero differences.
Attested target review: `.analysis/registration-wave-review.txt`; acceptance:
`.analysis/pending/mother-startup.result.json`, `.analysis/mother-startup-bank.log`.
One constructor caller, no external interior references and following INT3
support high boundary confidence.

The natural source was already present and is unchanged: register non-immediate
calc/draw callbacks at priorities 3/60, assign the entries at owner +8/+0xC,
and start the embedded ThreadInf at +0x10 with the owner argument. The target
calls RegisterCalc `0x004681D0`, RegisterDraw `0x00468270`, Stop `0x0046ACF0`
and beginthreadex `0x0047435E`; callback identities are `0x004335B0`,
`0x004335C0`, `0x00432F50`. Real Chain.cpp and ThreadInf.cpp inline their
small wrappers while retaining those calls.

The older, larger OpusWave23 context gave 248B and kept zero in ECX instead
of the target's saved EDI. The maintained
[mother-startup-context.cpp](../probes/mother-startup-context.cpp) needs only
real Chain/ThreadInf support and ordinary startup calls, including a runtime
thread entry. That linked context gives the target EDI lifetime naturally,
with 245B/84 instructions and zero normalized differences on the first build
(`.analysis/mother-startup-small-context.log`). It contains no forced function
escape, dummy clobber or fake callee body. This establishes the accepted
context, not the original TU partition or which removed input caused the
older allocation. The older untracked opus-wave23 probe remains preserved.
Only the new canonical context was cold-built; shared sources were unchanged.

## Mother draw: real binding, dynamic API inputs and named AnmId values (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Ob1 /Oy- /GL`:
[MotherCallbacks.cpp](../src/MotherCallbacks.cpp) reconstructs Draw at
`0x00433510` (160B), plus the calc/draw entries at `0x004335B0` and
`0x004335C0` (10B each). Complete target review is
`.analysis/mother-callbacks-review.txt`. Draw has one callback caller; both
entries are referenced by the exact startup owner. There are no external
interior references. Whether the original entries were explicit source
adapters or generated LTCG entries remains unproved; ordinary fastcall
adapters reproduce them naturally.

At state +0x520 == 1, Draw creates script 0 with initial state 23, null
position and flags 0, stores its AnmId at +0x518 and advances that state.
At +0x524 == 1 it ensures the text owner's cached VM at +0x1C89C exists,
using the +0x1C894 resource, script 22, initial state 23 and position
(480,392,0), then advances the second state. Frame count +0x528 always
increments; the result is 1. The shared text pointer is `0x004B8920`.
Attested constants `0x004A67A0` and `0x004A6AC8` contain floats 480/392
(`.analysis/mother-draw-constants.txt`). Partial views do not establish the
complete original owning classes.

The measured steps explain the required real context:

- AnmResource/AnmManager without AnmVmScript produced 182B with an extra
  cookie, resource/position in EDI/EBX and deleted constant API inputs.
- Adding the real BindVmAtPosition and registration definitions from
  AnmVmScript.cpp removed the cookie and recovered ECX/EAX inputs, but left
  148B: every caller still fixed initialState and flags.
- An ordinary direct CreateVm call with runtime position/script/state/flags
  retains the complete target argument list. This gives 156B, with separate
  return temporaries and reads through returned EAX pointers.
- Named AnmId locals plus the inline ensure-if-missing helper give the target
  shared result slot, slot address in EDI and direct stack result reads:
  160B/49 instructions, zero normalized differences. Both 10B adapters already
  matched with real Close/Draw bodies in the first successful build.

Logs: `.analysis/mother-callbacks-{complete-id,real-bind,runtime-create,named-id}.log`.
The API remains a natural AnmId return by value; no manual output-pointer ABI,
clobber stub, volatile access or compiler flag change was introduced. CreateVm
itself remains a separate codegen frontier. Existing shared source and headers
were unchanged; only this new canonical family requires cold comparison.

Canonical cold comparison passed all three complete PDB contributions and
all seven fields: `.analysis/pending/mother-{draw-update,calc-callback,draw-callback}.result.json`
and `.analysis/mother-callbacks-bank.log`. Total accepted scope is 180B.

## Mother shutdown calls score persistence before freeing its state (2026-11-30)

TH128 Japanese v1.00a target observations, no new exact claim:
`0x00433210` is a complete 478B EH-bearing shutdown owner with two reviewed
callers and no external interior references. It stops the +0x10 thread,
cuts both chain entries, releases stage ANMs and slot 1, clears `0x004B8A64`,
deletes the shared text owner, releases slot 0, calls `0x00443040`, then
frees/deletes the state at `0x004B8A88`. Finally it frees owner +0x4DC and
resets the +0x10 vtable to `0x004A6050` before another Stop. Evidence:
`.analysis/mother-callbacks-review.txt`. The final thread sequence is
consistent with the real ThreadInf member destructor after explicit Stop;
that membership/EH reconstruction still needs a compiled natural source.

The `0x00443040` call is score persistence, so its existing opaque helper
name must not be interpreted as a plain cleanup. It stages data in a 2MiB
allocation, calls `0x00450560` and `0x00469B20` (AL=0xAC), restores working
directories, uses FileSystem::OpenWriteStream and WriteFile, and frees its
temporary buffers. The filename at `0x004A3BA4` is `scoreth128.dat`; the nearby
literal identifies `score.cpp:53 ScoreInfo` under src/game. Its early path returns
-1 and its final path returns 0 with a plain RET: an ordinary no-argument
integer-returning interface fits the observed calls. The shutdown caller
ignores that result. These are target observations, not proof of either
transform algorithm or original C++ name.

Private evidence: `.analysis/mother-shutdown-callee-review.txt` (the 839B
physical span contains a seven-byte gap in Ghidra's ranges and its printed
instruction list truncates at 250), plus the filename and complete return
tail bytes in `.analysis/mother-save-score-bytes.txt`. Review the complete
physical span before accepting that larger owner. Existing EhBatchB.cpp has
an unaccepted loading-manager destructor candidate, but its placeholder
thread view needs reconciliation with the real ThreadInf. No shared source
or ledger changed for these findings.

## Mother shutdown: real ThreadInf and an observed unlink boundary (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Oy- /GL /EHsc`:
[MotherShutdown.cpp](../src/MotherShutdown.cpp) exactly reconstructs the
complete 478B owner at `0x00433210`. Canonical cold unit `mother-shutdown`
passed the complete PDB contribution and all 43 fields, including the
owner-qualified EH-handler address at +6, with zero differences. Evidence:
`.analysis/pending/mother-shutdown.result.json`, `.analysis/mother-shutdown-bank.log`.
The earlier target review and score-persistence findings above remain valid.

The source uses a real ThreadInf member at +0x10 and a VM extra-data owner
whose pointer lies at outer +0x4DC. Explicit initial Stop plus implicit member
destruction generates the final real ThreadInf vtable store/Stop and the EH
state naturally. The VM pointer is cleared even when already null. The score
state frees its two buffers after saving, while shared text destruction uses
its observed one-stack-pointer/RET-4 interface. These partial views do not
establish all original allocation sizes or owning class identities.

The first build already gave 478B/126 instructions; only four normalized
differences remained at the two unlink calls. Both the Chain method body and
the real CleanBatchC unlink body let LTCG exchange ECX/EDX in this context.
The attested 125B target at `0x004686D0` instead reads chain from ECX and
entry from EDX (`.analysis/mother-unlink-review.txt`). Retaining its known
fastcall declaration as an out-of-line interface, with the real Supervisor
lock operations inline, gives zero normalized differences. No forced function
escape, fabricated clobber, manual vtable store or compiler-profile search was
used. This accepted context does not settle the unlink routine's original TU
partition or compilation kind. Logs:
`.analysis/mother-shutdown-{first,real-unlink,opaque-unlink}.log`.

The mkunit diagnostic proposed an unrelated nearest-public CreateVm binding
for +6. That unreviewed proposal is retained in
`.analysis/mother-shutdown-mkunit-unreviewed.toml`; it was not banked.
The real MAP static `__ehhandler$??1MotherLifecycle@th128@@QAE@XZ` supplies the
Oracle's existing narrow `eh_static` binding to target `0x00499486`. The
separate handler code gains no credit. Only this new canonical context needed
cold comparison; shared source and headers were unchanged.

## Mother scene exit: destruction order and remaining stack slot (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Ob1 /Oy- /GL`:
[MotherExit.cpp](../src/MotherExit.cpp) maintains the complete scene-exit
candidate at `0x00433ED0` (168B target). Attested review:
`.analysis/mother-exit-review.txt`, three call sites from two callers,
no external interior references, following INT3. It consumes no incoming
argument and clears `0x004D59E8`, then destroys game `0x004B8954`, title
`0x004B8A9C`, Mother `0x004B8A64`, ending `0x004B8944`, replay `0x004B8A84`
and help `0x004B8A58`, in that order. Global clearing is left to the owners;
this caller performs the destruction/deallocation pairs and help Shutdown.

The first natural delete-expression version gave 168B/55 instructions but
extra pointer moves and different EBX save/restore placement. Explicit
cached-pointer destruction/deallocation removes the pointer-move differences,
giving 166B/53 instructions. Target saves EBX at entry and has an additional
PUSH ECX/POP ECX stack slot; candidate saves EBX only around the ending owner.
Logs: `.analysis/mother-exit-{first,explicit-destruction}.log`. Equal extent
in the first version was not an exact match. No stack padding, register hint
or compiler-profile search was introduced.

The context retains the real Mother shutdown inputs/profiles and real
ending/replay/help bodies, with dynamic owner calls to retain their interfaces.
Game/title destruction uses their observed stack-pointer interfaces; their
full bodies are not reconstructed in this context. Callee stack alignment is
a possible explanation for the remaining slot/save placement, not an established
finding. Canonical frontier `mother-exit-scenes` records all 19 reviewed target
fields. Existing shared sources were unchanged. Previously untracked
ReplayWave1.cpp/hpp are retained as reproducible context inputs; no owner from
that support file gains exact credit, and its older probe remains untracked.

The canonical cold build reproduced the 166B complete PDB contribution;
comparison against the full 168B target rejected the extent before field
replay (`.analysis/mother-exit-canonical-compare.log`). The field selectors
remain target observations, not passed replay evidence. No exact credit.

## TitleInf identity and complete scene-destructor spans (2026-11-30)

TH128 Japanese v1.00a: the title vtable at `0x004A46CC` has one slot,
pointing to the already exact 6B `TaGetTitleSize` owner at `0x00444D10`.
That owner returns `0x5BEC`. The preceding complete-object locator at
`0x004ACF88` points to type descriptor `0x004B7524`, whose target name is
`.?AVTitleInf@@`. This establishes the original class name and virtual role
of the existing getter; it adds no exact credit and does not change its
canonical source identity. Private attested evidence:
`.analysis/title-vtable-bytes.txt`, `.analysis/title-slot-zero-review.txt`,
`.analysis/title-rtti-col-bytes.txt`, `.analysis/title-type-descriptor.txt`.
The source-level getter name and complete inheritance layout remain unknown.

The complete title destructor is `0x00445450..0x004456B0` (609B), with
no external interior references and following INT3. Ghidra indexes incoming
calls at `0x00433F01` and `0x0044573C`; the existing exact
`TaTitleMgrExact_DestroySelf` unit additionally binds its call at
`0x00445751` to this owner (its REL32 field begins at +2). The attested
18B span `.analysis/title-destroy-self-review.txt` confirms this third call;
the analyzer caller list is incomplete. Ghidra's
600 body bytes omit three alignment bytes before the replay loop and six
before the child-VM loop; acceptance must cover all 609 physical bytes.
It installs the title vtable, stops ThreadInf at +0x5BD0, unlinks chain
entries +0x0C/+0x10, releases ANM slots 24/25, destroys 100 replay pointers
at +0x5A34, and sends interrupt 1 to the selected VM (+0x620) and its children
when it has no previous child link. Finally it frees/clears +0x5BC4, clears
global `0x004B8A9C`, and implicitly destroys ThreadInf. Its EH handler address
is `0x004995CE`. The resulting partial layout ends at +0x5BEC, agreeing with
the virtual size getter. Evidence: `.analysis/scene-destructors-review.txt`.

The game destructor at `0x00426430..0x00426900` owns all 1233 contiguous
bytes, including its final RET-4. It has two incoming calls, no external
interior references and following INT3. The ordinary review truncated its
instruction listing at 250 instructions; the attested explicit-span query
`.analysis/game-shutdown-span.txt` decodes all 1233 bytes without changing
the analyzer database. Use that full span for further source work. Neither
scene-destructor observation is a compiler match.

## TitleInf shutdown source and inlining frontier (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Oy- /GL /EHsc`:
[TitleShutdown.cpp](../src/TitleShutdown.cpp) expresses the complete 609B
title shutdown described above, using the real ThreadInf, AnmManager,
AnmVm and replay types. Its virtual size getter returns `sizeof(TitleInf)`;
it does not introduce a dummy vtable slot or a manual vtable store. The
known unlink keeps the observed opaque ECX-chain/EDX-entry interface, as in
the exact Mother shutdown. Shared source and headers are unchanged.

The initial call to the real `StopVmById` remained out of line, giving
468B/116 instructions against the target's 609B/165 instructions. Expanding
the observed VM query/callback/child traversal in the destructor gives
730B/202 instructions: VC10 also expands the final ThreadInf Stop, retains
the member address in EBX, and spills the replay counter. Target keeps that
Stop out of line, saves the member address in the EH stack slot, and uses
EBX for the replay count. Replacing explicit replay destruction/deallocation
with ordinary `delete` leaves the 730B shape unchanged. An ordinary inline
interrupt helper is outlined instead (448B/114 instructions). Private logs:
`.analysis/title-shutdown-{first,direct-interrupt,delete-replays,inline-helper}.log`.

Using ThreadInf's independently exact, non-EHsc owner profile also leaves
730B (200 instructions), adding an EH-state reset absent from the target;
this is not a solution. That bounded result is retained in
`.analysis/title-shutdown-thread-owner-profile.log`. The frontier retains
the exact Mother context's ThreadInf profile instead. No forced inlining,
register hints, artificial stack slots or compiler-profile sweep was used.

Canonical frontier `title-shutdown` covers all 609 target bytes, including
the nine alignment bytes, and records all 37 reviewed external fields.
Its +6 selector uses the owner-qualified MAP static
`__ehhandler$??1TitleInf@th128@@QAE@XZ` for target `0x004995CE`; handler code
is separate and uncredited. These field declarations are target observations,
not passed replay evidence. The existing 6B getter gains no duplicate credit.
The unresolved decision is natural source/TU context that expands the VM
logic while retaining the real out-of-line ThreadInf Stop. Inspect the real
title constructor and creation caller before adding more isolated source
variants; the older exact constructor uses partial menu/thread views.

Canonical cold build `build-match-unit.py --unit title-shutdown` reproduces
one complete 730B PDB contribution. `compare-linked-function.py --unit
title-shutdown` rejects its extent before field replay; see
`.analysis/title-shutdown-canonical-{build,compare}.log`. The 37 fields have
not passed canonical replay. Only this new context was rebuilt; no exact
ledger row changed. Tracking validates 1599 source mappings and the unchanged
1502 exact functions / 115622 codegen bytes.

The follow-up attested review `.analysis/title-construction-review.txt`
confirms that `0x004456C0` is a 106B creation owner: allocate 0x5BEC, call the
201B constructor at `0x004451B0`, clear `0x004D59E8`, and start the embedded
ThreadInf with the already exact boot-wait callback `0x00445280` and the new
title object as argument. It does not return early for null allocation before
thread access. The constructor has four nontrivial menu blocks at +0x28,
+0x100, +0x1D8 and +0x5944, a timer at +0x2B4 and ThreadInf at +0x5BD0,
then zeroes the full object and sets flag 2/global owner. These operations
are useful next context evidence; the original member type names remain
unknown. The old exact constructor itself gains no new credit.

## TitleInf construction and creation with real members (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Oy- /GL`:
[TitleConstruction.cpp](../src/TitleConstruction.cpp) exactly reconstructs
creation at `0x004456C0` (106B) and the constructor at `0x004451B0` (201B).
Canonical cold units `title-create` and `title-constructor` passed their
complete primary-TU PDB contributions and all seven/four fields respectively,
with zero differences. Evidence: `.analysis/title-construction-bank.log`,
`.analysis/pending/title-{create,constructor}.result.json`; attested target
review `.analysis/title-construction-review.txt`.

The real TitleInf layout now embeds the existing TaMenuBlock views at +0x28,
+0x100, +0x1D8 and +0x5944, ZunTimer at +0x2B4, and ThreadInf at +0x5BD0.
The constructor uses implicit member construction, the observed whole-object
memset, flag 2 and the global-owner assignment. The real ThreadInf supplies
its own vtable store and four initial field clears; there is no placeholder
thread vtable address or dummy virtual function in this class. The accepted
201B constructor replaces `TaTitleMgrExact_ctor` in the canonical recipe and
ledgers; it is not counted twice. Older TitleArchiveHelpers views remain
unchanged for their other exact owners. The existing 6B getter remains
credited once under its existing canonical identity.

Creation uses ordinary `new TitleInf`, resets the Mother scene flag, starts
the embedded real thread with the boot-wait address and the title pointer,
and returns the new object. It retains the target's thread access after the
allocation-null branch; no early failure return was added. The ThreadInf
Start implementation naturally expands here while its Stop stays out of line.
The support profiles are preserved from the existing Mother/Title shutdown
context, with ReplayWave1 retaining its own non-EHsc profile. This acceptance
does not establish the original TU partition.

Ghidra has no function object for the already exact 167B boot-wait owner at
`0x00445280`. An explicit attested span decodes all 167 bytes, both plain RET
paths and the two data references from creation, with no interior references:
`.analysis/title-boot-callback-span.txt`. The source keeps the existing
no-argument cdecl function and explicitly converts its address to the SDK
ThreadStartRoutine type only for the observed registration. It adds no
adapter or new callback body, and does not change the callback's prototype.
The original source-level callback declaration is not established by this
address registration.

The richer real construction/caller context does not solve title shutdown:
its complete diagnostic support contribution is still 730B versus 609B.
Evidence: `.analysis/title-construction-first.log`. This rules out simply
adding this caller as the missing inlining context; do not repeat the earlier
isolated helper or ThreadInf-profile variants. Existing menu, timer, ThreadInf,
ANM and replay sources/headers are unchanged. Only the new construction family
and the existing `title-shutdown` consumer of the expanded header need scoped
cold comparison.

The affected `title-shutdown` context was also cold-replayed after the layout
expansion. Its complete PDB owner remains 730B and the strict comparator
rejects the extent before field replay:
`.analysis/title-shutdown-construction-members-{build,compare}.log`. No new
shutdown credit is claimed. Tracking validates 1600 mappings, 1503 exact
functions / 115728 codegen bytes, with authored exact totals 1468 / 114333B.
Only creation's 106B is net new credit.

## Game shutdown head: play-time units and the remaining aligned frame (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM: the 119B owner at `0x00427420`
accumulates play time in hundredths of a second, not milliseconds. The target
multiplier at `0x004A6590` is the double `100.0` (attested bytes
`0000000000005940`). Its floating comparison admits a zero delta: after
comparing zero against delta, TEST AH,0x41/JP skips negative and unordered
values but keeps zero and positive values. The old source used `1000.0` and
`dt > 0.0`; [LowFpuWaveB.cpp](../src/LowFpuWaveB.cpp) now uses `100.0` and
`dt >= 0.0`. The legacy field name `playTimeMs` remains for now, but its
observed units are hundredths. The existing score display independently
uses `/100` for seconds; its implementation was not changed.

Complete target evidence: `.analysis/game-shutdown-head-callees.txt` (119B,
five calls, no interior references, following INT3),
`.analysis/game-play-time-factor.txt`. The owner consumes this in EDI and
reads its timestamp at +0x88; game shutdown supplies the object rooted at
`0x004B4CC0`. Replay state +0x74 or scene -1/3 returns before reading the
clock. A negative/unordered delta still refreshes the timestamp; an accepted
delta is converted to signed 64-bit hundredths and added at score +0x33B0.
The conversion call is the archive-classified `__ftol2` entry at `0x0048FAF6`,
not the separate `__ftol2_sse` entry at `0x0048FAC0`.

The new ordinary two-call probe gives 106B versus the complete 119B target.
After correcting the comparison, the instruction differences are the target's
PUSH EBP/MOV EBP,ESP/AND ESP,-8/PUSH ECX prologue and the corresponding
frame teardown at each return. Target has no physical holes or owned table
to crop. The first diagnostic also exposed the old TEST AH,5 condition:
`.analysis/game-play-time-first.log`. Link-normalized diagnostics alone would
also hide a wrong floating literal binding, so the multiplier was read and
reviewed independently before changing source.

The accumulator now calls the known global `GetElapsedSeconds` interface.
Adding its real, already exact SupervisorTime implementation with its
established profile still gives 106B and does not restore the aligned frame
(`.analysis/game-play-time-real-clock.log`). This rejects that specific
missing-callee-body hypothesis; it does not prove why the target keeps the
frame. The new context contains no synthetic getter, clobber or forced
address escape, and no alignment hint was added. Canonical frontier
`game-play-time-accumulate` retains the full 119B target and eight reviewed
fields without exact credit.

The shared-source change was cold-replayed through its two existing contexts:
`LowFpuWaveB` (laser-base constructor, cancel-all-lasers, screen fade) and
`OpusWave20` (one/two/three-VM laser constructors). All six complete owners
and their fields remain exact. Evidence:
`.analysis/game-play-time-{lowfpu,opus20}-replay-build.log` and
`.analysis/game-play-time-replay-*.json`. Existing context sources were not
modified. No broad replay was needed.

The other head callee, `0x00414210`, is a complete 79B stdcall owner with
two float arguments and RET 8. It captures ASCII owner `0x004B8920`, constructs
position `(x,y,0)`, and creates resource script 22/state 23/flags 0 only when
the pause VM at +0x1C89C is absent. Resource is +0x1C894. Six direct calls
from four analyzer callers and no interior references are reviewed in
`.analysis/game-shutdown-head-callees.txt`. Reuse the real MotherAsciiState,
AnmId and AnmResource types when writing this helper; its result slot reuses
the incoming first-argument stack slot in the target. No source or exact
credit is claimed for that owner yet.

For the larger 1233B shutdown, provisional decompilation is retained in
`.analysis/game-shutdown-decompile.c` and the target-call/source ledger map
in `.analysis/game-shutdown-callee-map.tsv`. Ghidra's extraout-ECX parameters
are not valid ABI declarations. The complete attested instruction span is
still `.analysis/game-shutdown-span.txt`; cross-check each private callee
before composing the existing destructor implementations.

The canonical cold GamePlayTime build reproduces one complete 106B PDB
contribution; `compare-linked-function.py --unit game-play-time-accumulate`
rejects the declared 119B extent before replaying fields. Evidence:
`.analysis/game-play-time-canonical-{build,compare}.log`. Tracking validates
1601 mappings with the unchanged 1503 exact functions / 115728 codegen bytes.
The source correction, not this frontier's comparison, is the advance here.


## Pause VM creation: real result value and incoming-slot reuse (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Ob1 /Oy- /GL`:
[PauseVmCreation.cpp](../src/PauseVmCreation.cpp) exactly reconstructs the
complete 79B owner at `0x00414210`. Canonical cold unit
`pause-vm-create-if-missing` passed the complete primary-TU PDB contribution
and both reviewed fields, with zero differences. Evidence:
`.analysis/pending/pause-vm-create-if-missing.result.json`,
`.analysis/pause-vm-creation-bank.log`. The first natural source candidate
already gave 79B/27 instructions with zero normalized differences
(`.analysis/pause-vm-creation-first.log`).

The function takes two float arguments and returns with RET 8. It builds
`(x,y,0)`, captures the real MotherAsciiState view, and creates resource script
22/state 23/flags 0 only if the pause VM ID is zero. The new AnmId local is
returned by value from the real AnmResource API, then stored in the captured
owner. VC10 naturally reuses the dead incoming x slot for the hidden result;
there is no source alias between float x and the ID and no forced stack slot.
The two fields bind ASCII global `0x004B8920` and CreateVm `0x004670B0`.
This caller's acceptance gives no exact credit to the still-frontier callee.

The context extends the real MotherCallbacks family, including its runtime
CreateVm caller and AnmVmScript body, preserving the observed private calling
convention. Shared sources/headers are unchanged; only this new family needed
a cold build. Complete target flow and its six direct references from four
analyzer callers are in `.analysis/game-shutdown-head-callees.txt`; no
external interior reference or physical hole is omitted.

## GUI stage cleanup and dialog destruction through real ANM helpers (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Oy- /GL`:
[GuiStageCleanup.cpp](../src/GuiStageCleanup.cpp) exactly reconstructs
stage cleanup at `0x00420C50` (136B) and dialog destruction at `0x00420BF0`
(94B). Canonical cold units `gui-stage-cleanup` and `gui-dialog-destroy`
passed their complete primary-TU PDB contributions and all seven/eleven
fields respectively, with zero differences. Evidence:
`.analysis/gui-stage-cleanup-bank.log`,
`.analysis/pending/gui-{stage-cleanup,dialog-destroy}.result.json`.
The first natural candidates already matched both sizes and all normalized
instructions (`.analysis/gui-stage-cleanup-first.log`).

Stage cleanup consumes no incoming value: it captures the GUI global,
destroys/clears the dialog at +0x5A1C, and only when game flags &9 is zero
releases ANM slot 27, clears +0x5904, frees +0x5A20 and clears that pointer.
Both the conditional and final pointer stores are retained as observed.
Ghidra's extra fastcall parameter is not read by this body. The observed
ABI is represented by a no-argument static method. Complete attested flow,
one direct caller and no interior references:
`.analysis/game-gui-enemy-cleanup-review.txt`.

Dialog destruction calls the real `AnmHelpers::DeleteVmByIdPtr` on ten AnmId
members at +0x40..+0x64, deallocates the object, and returns its original
pointer. Target this is EDI; each ID pointer is passed in ESI. The existing
real helper body, with its established `/Ob1` profile, recovers these private
interfaces naturally. Target has three direct callers and no interior
references (`.analysis/gui-dialog-destruction-review.txt`). The new 94B
canonical unit replaces `csb_gui_sub_obj_destroy`, so net new credit is only
136B. The older source/probe remains unchanged for its other exact owners.
The new context has ordinary calls and no synthetic helper implementation.
Original class names and full allocation sizes remain unknown.

AnmManager and AnmResource use their existing default-O2 source bodies;
resource release expands in the stage caller while the ten-call dialog owner
stays out of line. No compiler-profile search or register hint was needed.
Shared inputs are unchanged, so only this new canonical family was cold-built.
The previously exact pause-VM helper and other consumers needed no replay.

## Next GUI and enemy owners: complete spans and member cleanup (2026-11-30)

TH128 Japanese v1.00a: GUI destruction at `0x00420CE0` owns 749 physical
bytes, including three loop-alignment bytes omitted from Ghidra's 746 body
bytes. It consumes one stack pointer and returns with RET 4, despite the
analyzer's extra thiscall parameter. EH handler address is `0x00499500`.
It first calls the GUI's 381B clear routine at `0x00420A70`, unlinks three
chain entries, clears two extra VM IDs, walks ten VM IDs and marks VMs of a
selected resource for deletion, releases ANM slot 27, clears the GUI global,
then destroys two inline VM buffers and two arrays of eight VM owners.
The vector destructor callback is the already exact 34B owner at
`0x00403090`; the arrays have stride 0x4E8. All four GUI destructor calls,
complete flow and following bytes are in
`.analysis/gui-dialog-destruction-review.txt`. No new credit for this owner.

The complete clear routine is contiguous `0x00420A70..0x00420BEC` (381B),
with one reviewed caller and no interior references. Target this arrives in
EBX. It destroys the dialog, frees or transfers its table to global
`0x004D2E20` according to game flags &9, disables the calc chain, clears
three extra VM IDs, resets ten state words, deletes ten digit-VM trees, and
resets the GUI row states/flags. Full evidence:
`.analysis/gui-dialog-clear-review.txt`. An existing unaccepted semantic
candidate is `GcwGui::Reset` in GuiCoreWave.cpp; use the newly accepted dialog
owner and real AnmHelpers interfaces for further composition. Its original
class identity is not established by that older view.

Enemy-manager destruction at `0x00415660` owns 384 physical bytes, including
eight loop-alignment bytes omitted from the 376 analyzer body bytes. It takes
the manager in EAX, caches it in EDI, calls enemy clear `0x00410EA0`, unlinks
two chains, frees 32 file pointers in the registry at manager +0xB4, destroys
the registry's sub table, releases ANM slots 8..15 and clears the manager
global. The vtable `0x004A26DC` and +0x0C/+0x8C registry layout correspond
to the already recovered SptResourceInf definition in EclResource.hpp.
Evidence: `.analysis/game-gui-enemy-cleanup-review.txt`. Future source should
use that real type's ownership rather than manually installing a vtable.
No exact credit is claimed for this owner or the larger game shutdown.

## GUI clear: indexed row records preserve the target store order (2026-11-30)

TH128 Japanese v1.00a, VC10 RTM `/O2 /Oy- /GL /EHsc`:
[GuiLifecycle.cpp](../src/GuiLifecycle.cpp) exactly reconstructs the complete
381B GUI clear owner at `0x00420A70`. Canonical cold unit `gui-clear-dialogue`
passed its complete primary-TU PDB contribution and all ten fields with zero
differences. Evidence: `.analysis/gui-lifecycle-bank.log`,
`.analysis/pending/gui-clear-dialogue.result.json`.

The first source already gave 381B/104 instructions, but VC10 moved the
flags OR/POP EDI before the three row-state clears. Repeated OR statements
and three bit-fields gave the same unwanted order. The already exact indexed
row setter at `0x0041FC20` provided a stronger source model: stride 0x54,
current field +0x10 from each record, and matching timer fields at +0x50.
The working records start at GUI +0x5904, so their current fields are
+0x5914/+0x5968/+0x59BC and timer fields +0x5954/+0x59A8/+0x59FC.
The three records end at +0x5A00, before the flags at +0x5A04.

The source now calls the real indexed operation for rows 0/1/2, then updates
flags and clears the timers. That operation lives in the existing non-EHsc
GuiStageCleanup TU and expands into the exact three stores in the caller.
This gives the target order without a barrier, volatile field, register hint
or forced stack slot. It does not establish the original TU partition.
Logs: `.analysis/gui-lifecycle-first.log`,
`.analysis/gui-lifecycle-row-records.log`. Full target flow and its one
caller remain in `.analysis/gui-dialog-clear-review.txt`.

The full 15B indexed setter is also cold-exact under the coherent GuiStageState
view (`gui-clear-row-state`), replacing `gm-gui-clear-row5914` without new
credit. The new VM storage destructor is the complete 34B registered callback
at `0x00403090`; it frees/clears real AnmVm.extraData at +0x4AC and is exact
under `gui-vm-storage-dtor`. It replaces `ascii-vm-free-extra-thiscall` without
duplicate credit. Evidence: `.analysis/gui-rows-bank.log`,
`.analysis/pending/gui-clear-row-state.result.json`,
`.analysis/gui-vm-storage-replayed.result.json`.

The changed GUI source/header have two previously exact consumers. Both
`gui-dialog-destroy` (94B, eleven fields) and `gui-stage-cleanup` (136B, seven
fields) passed their complete scoped cold comparisons in the extended real
lifecycle context. Evidence: `.analysis/gui-lifecycle-replay-*.json`. The two
new canonical contexts preserve their existing per-source compiler profiles.
No other shared implementation or older helper source changed. Original
class/field names and the full GUI allocation size remain unknown.

## GUI destructor: four confirmed unwind groups, complete 788B frontier (2026-11-30)

The target EH handler at `0x00499500` selects FuncInfo `0x004AE064`, with
magic `0x19930522`, state count four and unwind map `0x004AE044`. Attested
bytes are retained in `.analysis/gui-eh-handler-{bytes,full}.txt` and
`.analysis/gui-eh-function-info.txt`. The actions are:

| State | Previous | Action | GUI member cleanup |
| --- | --- | --- | --- |
| 0 | -1 | 0x004994B0 | array +0x10, eight VMs |
| 1 | 0 | 0x004994C9 | array +0x2750, eight VMs |
| 2 | 1 | 0x004994E4 | inline VM +0x4E90 |
| 3 | 2 | 0x004994F2 | inline VM +0x5378 |

Every group uses the same 34B callback `0x00403090`; the array iterator is
`0x00472ECD` with stride 0x4E8. This confirms four real ownership groups
without inventing distinct callback types. GuiStageState now has these real
AnmVm storage members; their ordinary implicit destruction produces the
EH state, scalar frees and two vector-iterator calls naturally. The embedded
array names remain provisional.

The complete 749B target at `0x00420CE0` includes three alignment bytes and
ends at `0x00420FCC`. The new `gui-shutdown` frontier retains all 45 reviewed
fields, including the owner-qualified static
`__ehhandler$??1GuiStageState@th128@@QAE@XZ` for +6 -> `0x00499500`.
The handler's separate code and metadata are not credited. Its canonical
context, already cold-built for GUI clear, emits one complete 788B PDB owner;
comparison rejects that extent before field replay
(`.analysis/gui-shutdown-owner-compare.log`). No GUI destructor credit.

The first 78 instructions agree after field normalization. The remaining
candidate promotes deletion mask 0x20000000 into EDI across the VM/resource
loops and outlines a positive child path after the main return. Target uses
a local EDX mask and immediate resource-mask stores. Candidate also retains
EH-state updates 2/1 before scalar destruction that the target omits. Its
physical post-return tail belongs to the complete 788B contribution and must
not be cropped. The 381B clear owner and 34B callback being exact do not make
this caller exact.

Bounded failed source contexts are retained privately:

- `.analysis/gui-lifecycle-owner-context.log`: separate non-EHsc VM-release
  TU, using the callback's already accepted profile, leaves 788B; that extra
  TU was removed.
- `.analysis/gui-lifecycle-real-api.log`: bit-fields and the real lookup/
  resource APIs leave the same body. Bit-field declarations were reverted.
- `.analysis/gui-lifecycle-pointer-loop.log`: explicit pointer/countdown
  iteration stays 788B and adds an instruction; the index loop was restored.
- `.analysis/gui-lifecycle-buffer-contract.log`: standard `throw()` on the
  CRT-buffer destructor has no effect and was removed. The target unwind
  map does not establish that original source contract.
- `.analysis/gui-lifecycle-delete-api.log`: using the real DeleteVmById
  operation instead of its expanded body keeps the same result. The shorter
  real API composition is retained.

Do not repeat those variants or infer a different target from the near match.
The next useful investigation is the destructor's real creation/failure-call
context and the two scalar cleanup states, using the attested target and EH
map above. Source reconstruction, target metadata and byte acceptance remain
separate here.

## GUI creation: complete allocation and real receiver contract (2026-11-30)

The original Japanese TH128 v1.00a GUI constructor at `0x004200E0`
proves a complete allocation size of 0x5A40 and two more embedded ZunTimers,
at +0x58E0 and +0x5A08. Their +0x10 flag words are cleared during ordinary
member construction before the complete-object memset. The owner flag is
at +0. These refine the earlier incomplete layout; original field names
remain provisional. Complete constructor/factory target review is in
`.analysis/gui-creation-context-review.txt`. Both owners are contiguous,
with no incoming interior references and padding after their returns.

The 146B factory at `0x00420FD0` allocates, constructs, calls Initialize
and destroys/deallocates on failure. The 121B Initialize at `0x004201A0`
reads its GUI receiver from ESI. It is a real member operation, not a
no-argument global function: the factory's ESI stays live across the call.
An initial no-argument declaration passed the byte comparator but
was retired after the callee review; that result is not accepted ABI
evidence (`.analysis/gui-create-rejected-noarg.result.json`). The maintained
source now calls `gui->Initialize()` and provides its real body.

Initialize loads front.anm in slot 5 into +0x5A34, reports failure through
the real GameErrorContext, initializes dialog resources and registers three
real Chain callbacks. Priorities are 0x1C, 0x32 and 0x2E; resulting entries
are stored at +8, +0xC and +0x58F4. Full attested evidence:
`.analysis/gui-init-registration-review.txt`. An initial all-constant call
context specialized PreloadAnm's arguments and the calc callback, yielding
102B. The revised probe supplies ordinary runtime preload and registration
calls; it does not force address escapes or supply fake callee bodies.

The full real AnmVm construction context leaves the GUI constructor at
186B against 184B and the destructor at 788B against 749B. The owning
GuiVmStorage view currently adds a 12B constructor wrapper; that wrapper
must not be bound or credited as the target's 116B AnmVm constructor.
The bounded normal-support experiment instead gives a 192B GUI constructor
with additional scalar EH states and the same wrapper/destructor. Logs:
`.analysis/gui-construction-first.log`,
`.analysis/gui-construction-normal-vm-compare.log`,
`.analysis/gui-construction-real-init.log`. Keep the real AnmVm.cpp support
in the GL context. The existing standalone normal-COFF 116B exact owner
is unchanged; these observations do not settle original TU ownership.

The runtime call context first gave 121B with one remaining EAX-versus-ECX
slot argument. Adding the existing real AnmLoading implementation and the
already established PreloadAnm support profile recovered the private ECX-slot/
EBX-filename interface. The caller then agrees completely; the 124B preload
callee also has zero diagnostic normalized differences, without new credit
for that support owner. Logs: `.analysis/gui-construction-runtime.log` and
`.analysis/gui-construction-loading.log`. No new compiler profile was invented.

Canonical cold comparison now passes `gui-initialize`: the complete 121B
primary PDB contribution and all twelve fields, with zero differences.
`gui-create` passes the complete 146B and seven fields, including the exact
owner-qualified static EH handler. Evidence:
`.analysis/gui-construction-final-cold-build.log` and
`.analysis/gui-construction-final-gui-{initialize,create}.json`. The latter
replaces `eba-create-gui` once; the old placeholder sources stay unchanged
for their other units. Net new exact credit is 121B. The old 184B Cbg
constructor record remains; the new 186B owning view does not replace it.

Both existing changed-header contexts were cold-built. All five exact
GUI consumers passed complete comparisons in
`.analysis/gui-construction-consumers-replay.log`. The existing 749B shutdown
frontier still fails the full extent check, as recorded in
`.analysis/gui-shutdown-after-construction-layout.json`; no destructor credit.
Only the new construction family and those two affected families were
cold-built. Source and profile inputs of other established units are unchanged.

## GUI dialog resources: next complete 301B owner (2026-11-30)

The Japanese v1.00a resource initializer at `0x00420220` owns the complete
301B through `0x0042034C`, with padding next and no interior references.
It takes one stack object pointer and returns with RET 4. Its two callers
are GUI Initialize and game start at `0x00425E60`. The full target review is
`.analysis/gui-init-registration-review.txt`; no source or exact credit is
claimed for this owner yet.

It loads ANM slot 27 using the current stage-info pointer at `0x004B8A98`,
whose filename is at +0x18, and stores the result at GUI +0x5904. Thus the
first word of the current GuiRowState view is a resource pointer; `state`
is still a provisional name/type, not evidence for an integer state machine.
Failure logs the existing corrupt-data string and returns -1.

If `0x004D2E20` holds a saved table, it transfers that pointer into GUI
+0x5A20, calls `0x00425BD0` with two cdecl stack arguments (a format string
and stage-info +0x14), and clears the saved pointer. The old no-argument
GdNoOp view alone does not describe this call. Otherwise it clears the
shared path buffer at `0x004DB878`, concatenates stage-info +0x14,
and calls the existing `FileSystem::OpenPath` interface with null size and
isExternal=0. A null load shares the failure path.

Success sets timer +0x58E0 to zero, writes -1 at +0x5A24/+0x5A2C, copies
the score at `0x004B4CC4` into +0x58FC, and returns zero. The normal target
loop alignment and complete 301B span must remain part of any future
comparison. Next inspect the format string bytes at `0x004A27A0` and the
existing ZunTimer::SetCurrent implementation before writing this source;
use the attested review above, not adjacent-game layouts.

## GUI resource source: complete 301B timer-store frontier (2026-11-30)

For Japanese TH128 v1.00a and pinned VC10 RTM `/O2 /Oy- /GL`,
`src/GuiResources.cpp` now implements the complete resource initializer
at `0x00420220`: slot-27 preload, saved-table reuse, path capture/concatenation,
OpenPath failure handling, lazy timer reset, index sentinels and score snapshot.
Its full primary PDB contribution is 301B/88 instructions, including the
normal loop alignment. It remains non-exact. The canonical frontier records
all sixteen target fields, but rejects their exhaustive offsets: the candidate
score relocation is at +266, while the target's is at +272. The previous-timer
store moves after the current-timer store and score load. No byte credit.
Evidence: `.analysis/gui-resources-canonical-gui-resource-initialize.json`,
`.analysis/gui-resources-canonical-field-observations.json`.

The header now names the first row word as `AnmResource *resource`, adds the
observed score snapshot at +0x58FC and the two -1 fields at +0x5A24/+0x5A2C.
Original field names and complete stage-info/global data ownership remain
unproved. Score reads use the existing Ow2GameGlobals view at +4; its header
is unchanged. This is a partial view, not new global-allocation exact credit.

Attested string bytes prove the skipped-load trace is `%s load Skip\n`:
`.analysis/gui-resource-path-strings.txt`. The adjacent literal names FrontInf;
that supports a class-name hypothesis without proving its original C++ type.
The empty trace at `0x00425BD0` is one complete RET, with one caller that
pushes format/path and removes eight stack bytes. Review:
`.analysis/gui-dialog-trace-owner.txt`. The ordinary ellipsis-only empty
`GuiDialogTrace(...)` retains those pushes and preserves EDX naturally.
Canonical cold `gui-dialog-trace` passes its whole 1B contribution, with no
fields and zero differences:
`.analysis/gui-resources-canonical-gui-dialog-trace.json`. This replaces the
older no-argument GdNoOp view once and adds no exact count or bytes.

The initial source used SetCurrent(0), loaded the path after clearing the
shared character buffer, and had eight normalized instruction differences.
Capturing the path first recovers the target read order; using the established
Initialize/currentF/current/previous reset pattern leaves three differences.
The maintained source keeps that simple form. Further bounded experiments
failed and should not be repeated without new evidence:

- Swapping the explicit current/previous assignments leaves three differences.
- SetCurrentF(0), nested inline reset and a by-value inline setter leave four.
- An aggregate score-owner view does not fix the store scheduling; it is kept
  for source coherence, with the base +4 binding reviewed separately.
- Combining creation and resources into one diagnostic TU using the existing
  construction profile does not improve the nested-reset candidate.

Logs and source snapshots stay private under `.analysis/gui-resources-*`,
including `first`, `reset`, `ordered`, `float-current`, `score-owner`,
`nested-reset`, `value-inline` and `unified`. Small later experiments reused
unchanged support objects and produced no receipt; canonical checks still
used a complete cold family build. No profile search, register hints or
barriers were added.

The five pre-existing exact lifecycle/stage consumers passed their two scoped
cold families after the header/type changes:
`.analysis/gui-resources-old-consumers-replay.log`. The complete destructor
contribution remains 788B against 749B; its current strict extent rejection is
`.analysis/gui-resources-shutdown-compare.log`. No destructor credit.

The two established construction owners also passed complete cold comparison
after replacing the resource dependency anchor with its real implementation
and runtime resource callers: `.analysis/gui-resources-construction-consumers-replay.log`.
Together with the earlier five, all seven existing GUI exact consumers passed.
Only the new resource family and the three affected existing families were
cold-built. The resource source now resets inline, so the unused ZunTimer.cpp
support was removed from these new contexts; its shared source is unchanged.
The canonical candidate still has exactly 301B/88 instructions and three
normalized scheduling differences (`.analysis/gui-resources-canonical-normalized.log`).

## GUI draw callback: use the real VM draw interface next (2026-11-30)

The Japanese v1.00a GUI draw body at `0x004225F0` owns 138B and receives
its GUI in EBX. It draws eight VMs at +0x10 and eight at +0x2750 with stride
0x4E8; it conditionally draws +0x5378 if enemy-manager +0x5C names a boss
whose +0x50AC bits 5 and 0 are both clear. It returns 1. The sole caller is
the complete 10B callback at `0x00422D70`, which preserves EBX, copies ECX
into it, calls the body, restores EBX and returns. The callback is registered
by GUI Initialize; it has no direct call references or interior references.
Full attested evidence: `.analysis/gui-draw-callback-review.txt`.

The actual draw calls go to `0x00461B00`: `AnmVm::Draw(AnmManager *)`,
with VM in EAX and manager on the stack. The old CbkAnmMgr::DrawVm(void *)
view does not express that API. Reuse the maintained AnmVm layout and real
AnmDraw.cpp implementation to recover this private interface naturally;
do not add a custom-register declaration or fake rendering callee. The
138B legacy owner was listed exact at this review; the real-renderer audit
below withdraws that claim. The 10B callback now has its own complete natural
comparison. Neither observation grants exact credit for the draw body.
The same query found no Ghidra function at `0x00422D60`; this does not revoke
its existing 7B exact owner. Review its explicit physical span if changing
that owner; Ghidra boundaries remain provisional.

## GUI draw: exact 10B callback, synthetic 138B claim withdrawn (2026-11-30)

For original Japanese TH128 v1.00a and pinned VC10 RTM `/GL /Ob1 /Oy-`,
`src/GuiDrawing.cpp` now uses the real owned AnmVm objects and maintained
AnmVm::Draw(manager) implementation. The registered ECX callback at
`0x00422D70` passes a complete cold primary-TU PDB comparison: all 10B and
its one REL32 field at +4, targeting `0x004225F0`, agree with zero differences.
Canonical evidence: `.analysis/gui-drawing-canonical-build.log` and
`.analysis/gui-drawing-canonical-gui-draw-callback.json`. Its EBX save/restore
and private draw-body call arise naturally; the original explicit-wrapper
versus compiler-emitted-adapter source form remains provisional.

The real draw body remains 137B against the complete 138B target, with 44
instructions each. Only the final scalar VM's argument preparation differs:
target loads manager into ECX, forms the VM in EAX, then pushes ECX; candidate
loads manager into EAX, pushes it, then forms the VM in EAX. The shorter
absolute EAX load accounts for the missing byte. Unit `gui-draw` is frontier
and records all seven target fields. The canonical comparator rejects the
complete extent before field replay; no draw-body credit. Evidence:
`.analysis/gui-drawing-canonical-gui-draw.json`,
`.analysis/gui-drawing-canonical-normalized.log`. Do not extend the 137B
contribution into its following padding.

The previous `cbk-gui-draw` claim depended on a synthetic renderer in
`probes/clean-batch-k-context.cpp:57`: four GetTickCount calls and volatile
sink arithmetic stand in for DrawVm. That artificial callee is not valid
natural-source evidence under the current rules. Its 138B claim is withdrawn
from the current matches ledger and replaced by the real-source frontier.
The old source/probe and historical results remain unchanged; Git records
the withdrawal. This is a focused audit of the three DrawVm calls in this
owner, not certification of unrelated legacy contexts. The new callback adds
10B; removing the old 138B claim gives a net change of -128 exact bytes and
no net change in exact function count.

The final probe models the body through its sole registered callback caller,
as observed in the target. A runtime vm/manager draw call preserves the real
renderer API without artificial callee work. Named VM captures, captures of
both arguments, an inline manager-first forwarding helper and the removal
of extra direct body calls all leave 137B. Logs/source snapshots:
`.analysis/gui-drawing-{first,vm-local,manager-first,registered-caller,draw-arguments}.*`.
The simple direct member calls are retained. No compiler-profile search,
register hints or dummy clobbers were added.

Both existing registration contexts now include the real callback and renderer.
All three exact consumers (GUI Initialize, creation factory and release trace)
passed scoped cold comparison:
`.analysis/gui-drawing-registration-consumers-replay.log`. The resource
initializer still rejects its full field-offset set in
`.analysis/gui-drawing-resource-frontier-compare.log`. Only the new drawing
family and those two affected families were cold-built. Existing shared
implementations and headers are unchanged, so the other five stage/lifecycle
units needed no replay in this batch.

## GUI remaining callbacks: complete overlay span and calc ABI (2026-11-30)

The original Japanese v1.00a overlay draw at `0x00422680..0x00422D55`
is a contiguous 1750B body with no external interior references. The ordinary
review output truncates at 250 instructions; it is not the complete listing.
The explicit span review `.analysis/gui-overlay-draw-span.txt` decodes all
1750 bytes without that truncation. The body carries the GUI in EBX, uses a
0x20-byte local frame, and ends by restoring the ASCII state and returning 1.
Its sole caller, callback `0x00422D80..0x00422D89`, has the same 10B ECX-to-EBX
bridge shape as the newly exact draw callback. At that initial review neither overlay owner had
source/exact credit; the later implementation is recorded below. Review: `.analysis/gui-overlay-draw-review.txt`.

This body formats/enqueues ASCII text rather than calling the VM renderer
directly. Its complete callee set is:

| Target | Current maintained interface | Current ledger state |
| --- | --- | --- |
| 0x00401790 | AsciiInf::CreateTextF | exact |
| 0x004017F0 | th128::AsciiNumberText::CreateCommaNumber | exact with real API; see following section |
| 0x00420020 | Stats::DecodeEncodedPair | exact |
| 0x00467420 | AnmManager::GetVmById | exact |
| 0x004679B0 | AnmHelpers::DeleteVmByIdPtr | exact |
| 0x0048FAC0 | __ftol2_sse | classified CRT exclusion |

The opening blocks look up VM IDs at GUI +0x58CC and +0x58D4, copy their
color alpha byte at VM +0x3F3 into ASCII color alpha +0x1C84F, and format values using GUI
+0x5A38 and the state associated with `0x004B8934`. +0x58D8 gates the second
block. Those GUI words currently lie in unknown header ranges; inspect all
uses before naming or typing them. Reuse the maintained ASCII state and
real formatting/lookup interfaces. The draw callback's 10B acceptance does
not authorize a fake EBX callee for the overlay callback.

The existing 7B calc callback at `0x00422D60` is present despite the absence
of a Ghidra function object there: attested bytes decode as push ECX, call
`0x004210B0`, return. The calc body prologue loads GUI from EBP+8; the two
observed tail epilogues return with RET 4. Evidence:
`.analysis/gui-calc-callback-abi-bytes.txt` and the contiguous tail decode
`.analysis/gui-calc-callback-abi-stream.txt`. This supports the existing
external one-stack-pointer interface; it does not establish the complete
5438B source or original C++ annotation. Unlike the synthetic renderer,
`GuiDialogHelpers` supplies no fake GdGuiCalc body: its existing natural
opaque declaration and 7B credit remain. Any future modern GUI-owner view
should replace that record once, after full comparison, without extra credit.


## Comma-number formatter: real text queue and member result are exact (2026-11-30)

For original Japanese TH128 v1.00a and pinned VC10 RTM `/GL /Ob1 /Oy-`,
`src/AsciiNumber.cpp` reproduces the complete 270B owner at `0x004017F0`.
The canonical cold comparison passes all twelve fields, including sprintf,
security-cookie checks, formats, the global ASCII pointer and the real
AsciiInf::CreateText call. Evidence: `.analysis/ascii-number-bank.log` and
`.analysis/pending/ascii-number-with-commas.result.json`. The one caller is
GUI overlay draw, with three call sites and no interior references;
`.analysis/gui-overlay-format-review.txt` records the complete boundary.

A member UDT return naturally supplies result ESI, value ECX and the
position pointer on the stack (RET 4), then reuses the caller's result area
for CreateText. The view derives from the existing AsciiInf layout without
adding state. All observed formatter callers use the global ASCII instance;
the real-source context preserves that usage and its global load naturally.
The original class name/source spelling remains unproved. No register hints,
profile search or artificial work are involved.

The legacy cbf-format-comma record is replaced once: its CbfSetText probe
uses volatile sink arithmetic instead of the actual text queue and declares
an explicit output interface. Its source and historical results are retained.
Replacing this same 270B owner leaves totals unchanged. An explicit-output
candidate was 280B, while a free function returning the POD ID was 276B
and returned in EAX. Those failed source snapshots/logs are under
`.analysis/ascii-number-{explicit-output,free-value}.*`; the final member
comparison is `.analysis/ascii-number-member.log`. Do not reuse the fake API.

Only the new three-TU formatter family was cold-built; shared AsciiInf inputs
are unchanged. Rebuild after a formatter edit with
`flock .analysis/wine-build.lock scripts/repo-python scripts/replay-exact-units.py --unit ascii-number-with-commas`.
The overlay review also corrects an earlier interpretation: VM +0x3F3 is
color alpha, not font. AsciiInf receives it at color +0x1C84F; its independent
font field is +0x1C854. Preserve those distinct fields in the overlay source.

## GUI overlay: real 1750B source frontier and callback context (2026-11-30)

For original Japanese TH128 v1.00a and pinned VC10 RTM `/GL /Ob1 /Oy-`,
`src/GuiOverlay.cpp` now implements the complete overlay owner at
`0x00422680..0x00422D55`. Its candidate owns 1741B/420 instructions against
1750B/423; it has no exact credit. Canonical `gui-overlay-draw` records all
86 target address fields. These cover all six real callees, global state,
float constants and format literals. Do not truncate the owner to accept a
prefix or extend the candidate into padding. Full boundary/target evidence:
`.analysis/gui-overlay-draw-span.txt`, `.analysis/gui-overlay-format-review.txt`,
`.analysis/gui-overlay-constants.txt`, `.analysis/gui-overlay-extra-data.txt`.
The private decompilation is a hypothesis only.

The source reuses AsciiInf/AsciiNumberText, AnmManager::GetVmById,
AnmHelpers::DeleteVmByIdPtr and Mc1DecodeEncodedPair. The stats instance at
`0x004B8934` already has the maintained CardInf layout: +0x94 is its completed
frame count and +0xA8 its encoded duration. No stats or ASCII shared header
was changed. GUI +0x58CC and +0x58D4 are VM IDs; +0x58D8 gates the latter
block. The shared GUI header splits only those unknown ranges, retaining
all following offsets and size. Its existing exact consumers require replay.

The completed-frame display divides by 60, caps the integer seconds at 999,
and prints `(frames % 60) * 100 / 60` as the fractional part. Its decoded
comparison uses the real checksum decoder. VM +0x3F3 supplies color alpha.
The last Boss display instead reads the already-separated GUI words +0x5A24
and +0x5A28 directly; it does not divide them again. The real VM at +0x4E90
supplies that display's color and X scale. The source includes the observed
second bonus-ID lookup and its unconditional alpha read; it does not invent
an additional null-handling path.

Known differences include the initial alpha/position register preparation,
the lifetime of the timer-ID pointer, vector-assignment scheduling and Boss
argument registers. The candidate also removes the world-VM alpha write
before the following whole-color assignment; the target retains it. Returning
a reference to the packed alpha byte, explicitly capturing the timer-ID
pointer, and assigning a complete AsciiColor value all left the same
1741B/420-instruction candidate. Keep the simple field form and real APIs.
Snapshots/logs: `.analysis/gui-overlay-{first,alpha,timer-id,color-value}.*`.
No profile search, artificial clobber or fake callee was used.

The corresponding `0x00422D80` callback is 10B, with its sole REL32 field at
+4 naming the actual overlay owner. The real body generates its EBX save,
ECX-to-EBX transfer and call naturally. The original explicit callback versus
compiler-generated adapter spelling remains unproved. A diagnostic complete
field comparison passed in `.analysis/gui-overlay-mkunit.log`; the canonical
cold comparison now also passes in
`.analysis/gui-overlay-replayed-gui-overlay-callback.json`.
The unrelated older untracked Ght probe uses Sleep/volatile sink stand-ins;
it is not part of this context and confers no exact credit.

The expanded context also leaves the old Draw at 137B/138B and the resource
initializer at 301B with its same three scheduling differences:
`.analysis/gui-overlay-support-frontiers.log`. Do not repeat those prior
source variants on the assumption that the overlay solved their contexts.


The canonical callback comparison accepts all 10B of the primary PDB
contribution and its REL32 at +4 with zero differences. The nine affected
existing owners also pass complete extent/field comparison in
`.analysis/gui-overlay-affected-replay.log`. Only six relevant families were
cold-built: the new overlay, three expanded registration contexts and two
shared-GUI-header consumers. Stats and ASCII implementations/headers remain
unchanged. The existing formatter family therefore required no further cold
replay in this batch. The new credit is one function / 10B.

Four affected frontiers were compared separately. Overlay (1741/1750), Draw
(137/138) and shutdown (788/749) reject their complete primary PDB extents;
resource initialization retains its 301B extent but rejects the exhaustive
field offsets. Current results are in
`.analysis/gui-overlay-canonical-{gui-overlay-draw,gui-draw,gui-resource-initialize,gui-shutdown}.json`
and `.analysis/gui-overlay-canonical-owner-sizes.txt`. These remain failures,
not partial exact scores. The overlay nevertheless recovers the 0x20 frame,
two vector slots and the member result temporaries through ordinary C++.
The last Boss format is confirmed as `%.2d` at `0x004A2258` by the attested
`.analysis/gui-overlay-boss-format.txt`; do not bind a guessed duplicate pool
address.

After an overlay-source change, replay GuiOverlay.cpp, GuiDrawing.cpp,
GuiConstruction.cpp and GuiResources.cpp, then compare their affected
frontiers. Shared GuiStageCleanup.hpp edits additionally require GuiLifecycle
and GuiStageCleanup; AsciiNumber.cpp edits require its own family plus the
four GUI families. This source dependency scope replaces the earlier narrower
commands. No full-repository cold replay is needed for these changes.


## Dialogue script/timer wrapper: complete 33B exact (2026-11-30)

For original Japanese TH128 v1.00a and pinned VC10 RTM
`/O2 /Ob1 /Oy- /Gy /MT /GL`, `src/GuiDialogTick.cpp` reproduces all 33B at
`0x004231C0..0x004231E0`. The cold primary-TU PDB comparison accepts both
REL32 fields: +6 to the real script executor at `0x004231F0`, +25 to the real
ZunTimer::Increment at `0x00402AC0`. No ordinary bytes differ. Evidence:
`.analysis/gui-dialog-tick-canonical.result.json` and
`.analysis/gui-dialog-tick-canonical-replay.log`. New credit is one function,
33B. The first natural candidate already had the complete target code shape.

The wrapper returns 1 for any nonzero script result. For zero, it increments
the timer embedded at +4 and returns 0. The source uses a partial dialogue
view and the maintained timer implementation. Its private incoming EAX,
executor ECX and timer ESI interfaces arise naturally. No register hints,
fake return/callee, or shared-header modification was needed. The executor
is an opaque member declaration only; its ECX receiver and observed plain-RET
integer-return paths are reviewed in `.analysis/gui-dialog-script-abi-review.txt`.
This does not grant exact credit to the executor or establish its original
class name/source spelling.

Ghidra has no function at the wrapper and no incoming references were found.
The explicit `.analysis/gui-small-4231c0-span.txt` decodes all 33B, both returns,
padding on both sides and zero interior references. Boundary confidence stays
medium, independent of the successful compiler comparison. The original
reason for retaining this unreferenced wrapper remains unknown.

The executor has a direct target caller at GUI Calc `0x00421CAA`; do not route
that call through the wrapper without evidence. Its sparse Ghidra body contains
6011 addresses and ends at `0x00424978`, whereas the inventory owns 6204B
through `0x00424A2B`, including the switch tables. Do not use the sparse body
as its eventual exact comparison extent. Only the new three-TU wrapper family
was cold-built; unchanged timer consumers needed no replay. After a source
edit use `flock .analysis/wine-build.lock scripts/repo-python scripts/replay-exact-units.py --unit gui-dialog-tick`.


## GUI value helpers: 32B exact distance, 38B quantization frontier (2026-11-30)

For original Japanese TH128 v1.00a and pinned VC10 RTM
`/O2 /Ob1 /Oy- /Gy /MT /GL`, the first natural GuiPoint2D::DistanceSquared
expression in `src/GuiValueHelpers.cpp` matches all 32B at
`0x00425B40..0x00425B5F`. Canonical cold evidence:
`.analysis/gui-point-distance-squared-canonical.result.json` and
`.analysis/gui-value-helpers-canonical-replay.log`. Its complete primary PDB
contribution has no address fields and zero byte differences. It computes
`(x-other.x)^2 + (y-other.y)^2` and rounds the float result through its local
store/reload before returning ST0. This ECX/other EAX arise naturally from the
ordinary member and runtime pointer caller.

The two-coordinate source view does not establish the original type identity.
The attested `.analysis/gui-small-remaining-review.txt` covers all 32B and
shows no incoming/interior references. The next helper starts directly at
`0x00425B60`; it is not owned padding or part of this math function. Keep
medium boundary confidence separate from exact codegen. Only the new two-TU
family was cold-built; shared source/headers are unchanged. New exact credit
is one function / 32B.

The same family implements the complete 38B getter at `0x00425A10..35` as
`value - value % 10`, where value is signed state +0x1C divided by 100.
This truncates to a multiple of ten toward zero, including negative inputs;
its game-specific meaning remains unproved. Attested physical span, padding,
no incoming/interior references and the single DIR32 field at +7 are in
`.analysis/gui-small-425a10-span.txt`. The binding is g_RibGameState +0x1C
at `0x004B4CDC`; no guessed field/address alias was added.

The complete canonical getter contribution is 44B against 38B. The target
uses signed IDIV with divisor 10 in ESI, while VC10 expands the direct
remainder expression into reciprocal multiplication and a scaled quotient.
An explicit div() candidate instead produced 51B and an extra CRT call.
Sources/logs: `.analysis/gui-value-helpers-div-call.cpp`,
`.analysis/gui-value-helpers-first.log`, `.analysis/gui-value-helpers-modulo.log`.
`gui-rounded-value` remains frontier; its canonical comparator rejects the
complete extent in `.analysis/gui-rounded-value-canonical-compare.log`.
There are no known callers to establish a different divisor specialization
context. Do not invent one or vary compiler profiles to force acceptance.

After source edits, cold-replay `gui-point-distance-squared` with the Wine
lock and explicitly compare `gui-rounded-value`. The dialogue-wrapper family
has no dependency on this new source and needs no replay for these edits.

## GUI VM actions: natural AnmId-return interfaces (2026-11-30)

For original Japanese TH128 v1.00a and pinned VC10 RTM
`/O2 /Ob1 /Oy- /Gy /MT /GL`, `src/GuiVmActions.cpp` implements the complete
49B row-VM creation at `0x00425100` and 55B player-VM replacement at
`0x00425300`. Target observations and complete listings are in
`.analysis/gui-small-remaining-review.txt`. Both have no incoming/interior
references; preserve medium boundary confidence and do not claim their
original class/source spelling. The source uses partial GUI/player views,
not allocation-size models.

The first method returns without creating a VM when pending scene is 8 or
game flags have bit 0x20 set. Otherwise it uses GUI +0x5904's resource to
create script 0 at null position, initial state 23, flags 0, and discards the
returned AnmId. The second deletes GUI +0x5A30's old ID, then uses player
`0x004B8A80` resource +0x10 to create script `26 + 3*index` with those same
position/state/flags, storing the AnmId returned by value. The first method's
ECX receiver and the second's EAX GUI / EDI index / ESI ID pointer arise
naturally. No explicit output-parameter ABI or register hint was added.

The first candidate passes a complete diagnostic comparison for both owners
and all six address fields in `.analysis/gui-vm-actions-mkunit.log`. The
context includes real AnmResource, ANM manager/helpers, VM script and VM
implementations. Its runtime factory caller preserves the generic CreateVm
API; it does not specialize all positions to null or all flags to zero. The
only distinct support profile is the established AnmVm.cpp `/O2 /Oy- /GL`
profile without an added /Ob1. No compiler-profile search was performed.

The real DeleteVmByIdPtr remains 70B with zero normalized differences in this
context. CreateVm itself remains 363B against its complete 364B target; the
registration result/callee interfaces still differ. Diagnostic evidence:
`.analysis/gui-vm-actions-real-callees.log`. Matching these two callers does
not establish an exact factory body. Shared source/headers are unchanged;
only this new seven-TU family needs cold comparison for the new actions.


Both canonical cold comparisons now pass complete primary-TU PDB extents
and all three fields per owner with zero differences:
`.analysis/gui-vm-actions-canonical-gui-row-vm-create.json`,
`.analysis/gui-vm-actions-canonical-gui-player-vm-replace.json`,
`.analysis/gui-vm-actions-canonical-replay.log`. New credit is two functions,
104B. The flags declaration reuses the existing g_GuiStageFlags symbol without
including the unrelated full GUI ownership header. Shared executable inputs
are unchanged, so no older GUI or ANM family needed cold replay. After action
source/header edits, use
`flock .analysis/wine-build.lock scripts/repo-python scripts/replay-exact-units.py --source src/GuiVmActions.cpp`.

Fresh complete target review of the adjacent 206B/254B/188B owners is in
`.analysis/gui-vm-actions-neighbors-review.txt`. Their direct callers are the
script executor at 0x004231F0. The first creates script 0x52, stores its ID at
GUI +0x58CC, reads the stage bonus table at 0x004B7220, adds bonus/10 to score
with a 999999999 cap, sets flag 0x100 and resets timer +0x5A08. The other two
own dialogue +0x68, find child scripts offset by 0x8A and 0x96, and write the
float at VM +0x440. These are target observations for the next source scope,
not additional exact credit. Keep their complete post-return child-found
paths and their real ANM interfaces.


## Dialogue child-VM values: complete 188B exact, two full frontiers (2026-12-01)

For original Japanese TH128 v1.00a and pinned VC10 RTM
`/O2 /Ob1 /Oy- /Gy /MT /GL`, `src/GuiScriptEvents.cpp` reproduces the complete
188B setter at `0x00425240..0x004252FB`. Canonical cold evidence:
`.analysis/gui-dialog-effect-value-canonical.result.json` and
`.analysis/gui-script-events-canonical-replay.log`. All four fields and both
post-return child-found paths pass with zero differences. New credit is one
function / 188B. Its original class spelling remains unproved; the dialogue
+0x68 view is partial. Target caller/boundary evidence for all three new
methods is `.analysis/gui-vm-actions-neighbors-review.txt`.

The setter resolves the root ID twice, clearing it if lookup fails, and finds
child scripts index+138 and index+150. It writes the incoming float to each
child's floatVariables[0] at +0x440. The loop includes the parent sentinel,
compares the signed short script index at +0x41E and handles script -1 by
excluding the root. Source preserves the target's unchecked failed lookup;
it adds no new null path. The private EAX receiver and RET 8 arise naturally.

The initial split `FindChild(Resolve(id), script)` form was 189B. An inline
child-by-ID helper, which captures the script argument before resolving the
VM, recovers the target load/save order and all 188B. Logs/snapshots:
`.analysis/gui-script-events-first.*`,
`.analysis/gui-script-events-combined-flat.*`. This is the same logical API
as the maintained AnmHelpers child-by-ID helper; shared sources were not
changed. No register hints, forced inlining or fake callee was introduced.

The stage-bonus source creates script 82, records the label ID and table value,
adds bonus/10 to score with a 999999999 cap, sets flag 0x100 and resets the real
+0x5A08 timer lazily. Its complete candidate is 206B/48 instructions, but the
label/bonus stores move around global reads. Five scheduling differences
remain; `gui-stage-bonus` records all eight target fields, including the
DIR32 pointer immediate to game speed at +165, and rejects the exhaustive
field offsets. Flat score/stage declarations and explicit scalar ID copying
left the same result, so the established aggregate view is retained.
Evidence: `.analysis/gui-script-events-canonical-gui-stage-bonus.log` and
`.analysis/gui-script-events-bonus-first-full.log`. No bonus exact credit.

Creation deletes the old +0x68 ID, builds (x,y,0), creates script index+156
through the real AnmId-returning factory and initializes the two child values.
The candidate remains 253B against the complete 254B target. The target saves
EBX at entry and keeps a 16B frame; the candidate delays the save to the first
child loop and uses 12B. The full post-return paths and seven target fields
remain in `gui-dialog-effect-create`; canonical comparison rejects its extent
in `.analysis/gui-script-events-canonical-gui-dialog-effect-create.log`.
Do not fill the frame or code with unused padding.

A shared inline value-setter abstraction was not inlined by VC10: creation
became 97B and the setter 29B, with extra calls. A normal three-float vector
constructor left 253B. These failed experiments stay under
`.analysis/gui-script-events-{shared-setter,position-ctor,scalar-id}.*`.
The isolated constructor experiment reused support objects without a receipt;
only the final complete cold family supports exact credit. Keep the simpler
source and investigate actual ownership/caller semantics before repeating
these source shapes or changing profiles.

Only the new eight-TU event family was cold-built; existing VM/GUI/ANM inputs
are unchanged. After edits, replay `gui-dialog-effect-value` with the Wine
lock and compare both frontiers explicitly. GuiVmActions.cpp/header changes
now require both that original family and this consumer; GuiStageCleanup.hpp
changes require this family in addition to its earlier GUI consumers. No
full-repository cold replay is justified by these additions.

## Dialogue construction: 0x1B0 layout and complete frontiers (2026-12-01)

For original Japanese TH128 v1.00a and pinned VC10 RTM, the dialogue constructor
at `0x00422D90` owns 888B through `0x00423107`; its factory at `0x00423110`
owns 171B through `0x004231BA`. Both are complete frontiers in
`src/GuiDialogConstruction.cpp`, with all 30 and nine target address fields.
Neither grants exact credit. Complete target evidence:
`.analysis/gui-dialog-constructor-full-span.txt`,
`.analysis/gui-dialog-construction-review.txt`,
`.analysis/gui-dialog-start-caller.txt` and
`.analysis/gui-dialog-constructor-constants.txt`.

The allocation is 0x1B0 bytes. Three real ZunTimers occupy +4, +0x18 and +0x2C;
MenuCursor occupies +0x78..+0x14F. Its existing default constructor explains
all five stores before the body-wide memset, including count 999 at +0x80.
No dummy stores are needed. The script pointer is +0x154, position triples
are +0x158/+0x164/+0x170, flags +0x180, and the final position is +0x1A0.
Other field names remain provisional. The target then creates scripts 0..3
with null position/state 23/flags 0, stores the returned AnmIds at
+0x54/+0x58/+0x5C/+0x60, performs twelve distinct real VM lookups, writes
bytes +0x4D0/+0x4D1 to 21 and sets VM flag 0x10. The first three positions
are (8,0,0); +0x19C is 192 and the last position is (320,0,320).

The constructor calls two no-argument/plain-RET cleanup routines at
0x0040C9F0 and 0x004174F0. Their complete reviewed spans are retained in
`.analysis/gui-dialog-constructor-callees.txt`; declarations stay opaque,
without substitute implementations. Between them the constructor caches each
laser node's next pointer and calls vtable +0x1C with (0,0) unless state +0x0C
is 1. The existing LaserMotherHelpers view supplies those observed fields.

The factory's real ECL caller pushes one index and ignores EAX; incoming ECX
is unused. A free stdcall source is sufficient. It destroys the old dialogue,
allocates the full object, obtains the script from table[index].scriptOffset
at entry +4 (8B stride), records the new pointer/index, and updates progress
0x004B4D1C while clearing 0x004B4D24 only on change. Table bounds, original
class spelling and the original destroy-versus-deleting-destructor spelling
remain unproved. The factory includes C++ EH; its manifest names the exact
owner-qualified static handler, target 0x0049987B, using `eh_static = true`.
It does not bind that field to a nearby unrelated public symbol.

The fixed primary profile is the established GUI construction profile
`/TP /MT /O2 /Gy /GF /Oi /DNDEBUG /Isrc /GL /Ob1 /Oy- /EHsc`.
The eight-TU context uses real GuiStageCleanup, AnmResource, AnmManager,
AnmHelpers, AnmVmScript and AnmVm bodies, retaining their existing profiles.
The probe keeps generic runtime CreateVm arguments; it does not specialize
all VM creation to this constructor's constants. Shared inputs are unchanged.

The first valid candidate was 902B. Named AnmId results recover the target's
reused incoming stack slot and reduce it to 888B/270 instructions. A local
inline timer-reset helper leaves 22 normalized instruction differences,
principally store/call scheduling. The factory is 169B/55 instructions versus
171B/55: its frame uses PUSH ECX instead of SUB ESP,8. All other normalized
instructions agree, but a short owner is still rejected. Diagnostic logs:
`.analysis/gui-dialog-construction-{complete-type,named-results,reset-helper}.log`.

An inline VM-creation helper left the same 888B/26-difference candidate.
A progress aggregate setter, by value or const reference, left the factory
at 169B. Ordinary delete with a real ten-ID destructor instead produced a
178B factory and separate 83B destructor, unlike the existing 94B destroy
owner. Those experiments are preserved privately and retired; the maintained
source uses the simpler flat progress declarations and existing real Destroy
API. Do not insert unused frame storage, force registers/inlining or vary
profiles to bridge the missing bytes.

Only this new eight-TU family needs a cold build. After edits:

```bash
flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit gui-dialog-construct
scripts/repo-python scripts/compare-linked-function.py --unit gui-dialog-construct
scripts/repo-python scripts/compare-linked-function.py --unit gui-dialog-start
```

Canonical evidence is `.analysis/gui-dialog-construction-canonical-build.log`
and `.analysis/gui-dialog-construction-canonical-{construct,start}.log`.
Existing exact GUI/ANM contexts were not rebuilt for unchanged support sources.
Future GuiStageCleanup.cpp/header or MenuCursor.hpp changes also require this
new consumer. Its complete source and layout provide a starting point for
script execution at 0x004231F0; they do not establish an exact script parser
or a native runnable product.

## Screen coordinates and life-piece rewards (2026-12-01)

For original Japanese TH128 v1.00a and pinned VC10 RTM
`/O2 /Ob1 /Oy- /Gy /MT /GL`, two new complete owners pass canonical cold
comparison: `GuiGamePosition::ToScreen` at 0x00426F10 (35B, three DIR32s)
and `GuiRewardState::AddLifePieces` at 0x00427030 (61B, five fields).
Evidence: `.analysis/gui-screen-position-canonical.result.json` and
`.analysis/gui-score-rewards-canonical-pieces.result.json`.
New credit is two functions / 96B. Original class spelling remains unproved.

The 35B method returns a ZunVec3 by value: x is `(x + 128.0) + 192.0`,
y is `y + 16.0`, and z is copied. Natural C++ UDT return gives source ECX,
hidden result EAX and plain RET, with all ten target instructions on the
first candidate. Keep both double additions and the final float conversion;
do not replace them with one float constant. Constants are independently
attested in `.analysis/stage-value-constants.txt`; the full owner and its
0x0043ED43 reference are in `.analysis/gui-reward-neighbors-span.txt`.
This is distinct from the 69B local-static result at 0x00426F40. That older
candidate's private result/guard identities remain unbound; no duplicate
credit or Oracle exception is introduced here.

The 61B member resets pieces to zero and returns when lives >=9. Otherwise
it adds the incoming signed amount, resets pieces and calls AddLife when
pieces >=5, then refreshes the global life meter. It discards overshoot
rather than subtracting five. The member receiver EAX, amount ECX and
plain RET arise naturally from real C++ bodies. Partial game state rooted
at 0x004B4CC0 places lives at +0x3C and pieces at +0x40; the final meter call
reads the global state, not necessarily the receiver. No allocation-size
claim is made. The 61B span has padding on both sides and no known incoming
or interior references, so boundary and origin confidence remain medium.

The same new source implements the complete 76B AddLife target at 0x00426FE0.
It increments lives, caps at eight, otherwise plays SFX 18 and shows
notification kind 4/value 0, and always refreshes the meter. It has two
reviewed direct callers. The maintained candidate is 72B and stays frontier,
with all seven target fields; canonical comparison rejects its full extent.
The real notification body has a different private interface: target
receiver EDI plus kind EAX and two stack slots, candidate receiver on the
stack plus kind EAX. Do not misdeclare Show or add a fake forwarding body.
Exactness of the 61B caller is not AddLife/Show exactness.

The initial reward probe called Show only on the global GUI pointer; LTCG
specialized away that receiver and AddLife was 66B. A generic runtime GUI
receiver preserves the real API and gives 72B. Logs:
`.analysis/gui-score-rewards-first-full.log`,
`.analysis/gui-score-rewards-generic-gui-full.log`. SoundManager.cpp keeps
its established profile without /Ob1. Real notification, SoundManager,
ANM resource/manager/helpers/script and VM bodies supply the linked context;
no substitute callees or compiler-profile search are used.

Only the new two-TU coordinate and nine-TU reward families were cold-built.
Shared source/headers are unchanged. After edits:

```bash
flock .analysis/wine-build.lock scripts/repo-python scripts/replay-exact-units.py --unit gui-game-position-to-screen
flock .analysis/wine-build.lock scripts/repo-python scripts/replay-exact-units.py --unit gui-life-pieces
scripts/repo-python scripts/compare-linked-function.py --unit gui-life-add
```

PopupNotifications.cpp, SoundManager.cpp or the real ANM support changes now
additionally require the reward family. The coordinate family depends only
on its new source/header and unchanged ZunMath.hpp. The shared linked images
remain non-runnable diagnostic artifacts.

The adjacent 278B owner at 0x00424A60 is score-display catch-up and reward
threshold checking, not a string helper. Target review is
`.analysis/gui-dialog-string-review.txt`. It advances GUI +0x58FC using the
persisted +0x5900 step, updates high-score state and checks one of two score
threshold tables before calling AddLife. It remains unmapped/unimplemented.
Its complete span includes the notification path following OR/TEST bit 4;
do not omit owned instructions because a path appears unreachable. Keep
this separate from the 6204B dialogue script parser and the existing 1072B
notification frontier.

## Score-display catch-up: complete 278B frontier (2026-12-01)

For original Japanese TH128 v1.00a and pinned VC10 RTM
`/O2 /Ob1 /Oy- /Gy /MT /GL`, `src/GuiScoreDisplay.cpp` now implements the
complete target at 0x00424A60..0x00424B75. Its canonical frontier declares
all nineteen address fields, including both Show and AddLife calls. The
maintained candidate is 273B/68 instructions against 278B/71; no exact
credit. Target evidence: `.analysis/gui-dialog-string-review.txt`.
Canonical evidence: `.analysis/gui-score-display-canonical-build.log` and
`.analysis/gui-score-display-canonical-compare.log`.

The GUI view has displayed score at +0x58FC, a signed step at +0x5900 and
flags at +0x5A04. The step starts from signed (score-displayed)/32, caps at
0x8D55E and substitutes one only for zero. It keeps the larger old step,
caps that at the remaining delta, advances displayed score and clears the
step upon reaching score. There is no extra lower clamp. It then updates
the high-score value and copies the observed game fields +0x68 to +0x6C.
Flag 0x10 suppresses reward checks. Rank 4 selects the table at 0x004B1E50;
other ranks select 0x004B1D4C. Crossing a threshold calls AddLife and increments
the +0x7C index once per invocation. Table bounds and original class names
remain unproved; declarations make no array-length claim.

The existing GuiRewardState view is extended with these observed game fields;
lives +0x3C and pieces +0x40 retain their offsets. Only its existing nine-TU
reward family and the new ten-TU score-display consumer are affected. The
61B `gui-life-pieces` exact unit is cold-replayed after this shared header
change; `gui-life-add` is compared separately and stays frontier. No shared
GUI ownership header or notification source is changed.

The first natural boolean-ternary condition produced 269B and materialized
the threshold comparison with SETGE/TEST. Separate early-return tests recover
the target's two comparison paths and common exit, yielding 273B. The
remaining differences include score in EDI rather than EBX, the corresponding
save/restore, and the real notification call's receiver/kind interface.
A named score snapshot alone did not change register allocation. Logs and
source: `.analysis/gui-score-display-first-full.log`,
`.analysis/gui-score-display-score-early-return.log` and
`.analysis/gui-score-display-first.cpp`.

The source retains the physically owned Show(3,0) path after setting flag 4
and testing it again. VC10 itself keeps the OR/TEST/call path, without a
volatile declaration or optimization barrier. Do not delete those owned
instructions based on source-level constant reasoning. Calling an exact
fragment or matching a private callee entry does not prove the enclosing
score-display body.

A bounded notification experiment used named AnmId return values at all
thirteen CreateVm sites. That naturally reduced Show's frame from 0x34 to
the target's 0x10 and produced 1060B versus 1072B, but retained a bounds check
and a stack receiver instead of target EDI with duplicated register/stack
kind. Adding the real CardInfActions Finish caller plus observed constant
notification calls did not recover that interface. Reusing kind as the digit
loop counter left the same result. AddLife stayed 72/76B and this score
function stayed 273/278B. The shared notification source and generic probe
are restored; snapshots/logs stay private under
`.analysis/gui-notification-{named-results,named-constant,parameter-counter}.cpp`
and `.analysis/gui-score-display-{named-notification,constant-callers-reanchored,parameter-counter}.log`.
Do not repeat those source shapes without new evidence; no profile was varied
and no register, frame-padding or fake-callee workaround was added.

Fresh attested notification evidence separates its 1032B code/alignment span
from the 40B owned dispatch table:
`.analysis/gui-notification-code-span.txt` and
`.analysis/gui-notification-owned-table.txt`. The initial whole-span decode
stopped at table address 0x00424F88; its partial file is not evidence of a
completed 1072B instruction decode. The corrected code query and bounded byte
read both completed successfully. These observations confer no Show credit.

After score-display edits, build and compare only its frontier. After
GuiScoreRewards.cpp/header edits, additionally replay the reward family:

```bash
flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit gui-score-display-update
scripts/repo-python scripts/compare-linked-function.py --unit gui-score-display-update
flock .analysis/wine-build.lock scripts/repo-python scripts/replay-exact-units.py --unit gui-life-pieces
scripts/repo-python scripts/compare-linked-function.py --unit gui-life-add
```

The affected replay is recorded in
`.analysis/gui-score-display-affected-replay.log`. Notification source is
unchanged, so its four older CardInf/text families need no cold replay for
these additions. Exact totals remain unchanged; the new source mapping is
reported separately by generated progress.

## Two-bomb-piece grant: complete 79B exact (2026-12-01)

For original Japanese TH128 v1.00a and pinned VC10 RTM
`/O2 /Ob1 /Oy- /Gy /MT /GL`, `src/GuiBombPieces.cpp` reproduces all 79B at
0x00427100..0x0042714E. Canonical cold evidence:
`.analysis/gui-bomb-pieces-canonical.result.json`; all ten address fields
and the complete primary-TU PDB owner pass with zero differences. New credit
is one function / 79B. Target review is `.analysis/gui-life-loss-review.txt`.
The old evidence filename does not describe its behavior: it grants two bomb
pieces and does not remove a life.

If bomb count at game +0x44 is >=9, it clears pieces at +0x48 and returns.
Otherwise it adds exactly two pieces, resets pieces to zero at >=5, invokes
the real Ow8AddBomb and refreshes the global GUI meter through the existing
three-argument stdcall interface. It discards excess pieces. No incoming
register or stack argument is read by the target. The reviewed caller at
0x00428E7C overwrites EAX immediately after returning, consistent with the
void source interface; original unspecialized source prototype/name remain
unproved. The bounded caller window is `.analysis/gui-bomb-pieces-caller.txt`.

The first natural source already matches all nineteen target instructions
and all ten fields in `.analysis/gui-bomb-pieces-first.log` and
`.analysis/gui-bomb-pieces-mkunit.log`. The new four-TU family includes the
real OpusWave08.cpp and SoundManager.cpp, retaining SoundManager's established
profile without /Ob1. The meter remains an existing target-reviewed opaque
declaration; no substitute body or ABI hint was added.

Ow8AddBomb itself emits 63B/19 instructions versus 64B/17 in this new context,
with a retained ESI value and a different final meter-call sequence. Matching
the 79B caller is not additional callee credit. Its earlier canonical 64B
context is unchanged and was not rebuilt. No shared executable input changed,
so only the new family needed cold comparison. Future OpusWave08.cpp/header
or SoundManager.cpp changes additionally require this new consumer:

```bash
flock .analysis/wine-build.lock scripts/repo-python scripts/replay-exact-units.py --unit gui-add-two-bomb-pieces
```

The preceding exact AddBomb owner ends at 0x004270FF without a padding gap;
the new 79B owner ends at 0x0042714E, followed by one padding byte and the
existing bomb-decrement helper at 0x00427150. Its single direct caller and
absence of interior references support the reviewed high-confidence extent.

## Game-thread frame and player restart: complete frontiers (2026-12-01)

For original Japanese TH128 v1.00a and pinned VC10 RTM, the complete
1227B frame owner at 0x004269D0..0x00426E9A is now maintained in
`src/GameThreadFrame.cpp`, with all 94 target address fields. It remains a
1191B/345-instruction candidate against 1227B/342, without exact credit.
Target evidence: `.analysis/game-thread-update-full-span.txt` (complete,
no interior references); decompilation is only a source hypothesis in
`.analysis/game-thread-update-decompile.c`. Canonical evidence is
`.analysis/game-thread-stage-canonical-build.log` and
`.analysis/game-thread-frame-canonical-compare.log`.

Registration at 0x0042619C passes callback 0x00426ED0 to
Chain::CreateAndRegisterCalc at 0x00468830, priority 11. The next registration
uses the separate 0x00426EE0 callback on Draw, priority 62. Evidence:
`.analysis/game-thread-callback-registration.txt` and
`.analysis/game-thread-tick-callback-refs.txt`. Therefore GtGameThreadDraw /
DrawHook are legacy working names for the Calc path, and the score-update
call at 0x00426E23 is from this game-thread body, not GUI Calc. The score
boundary note is corrected without changing its source or comparison inputs.
The separate GUI Calc call to the dialogue parser at 0x00421CAA is unchanged.

The frame owns a ZunTimer at +0x10 (current at +0x14), flags at +0x60 and
replay mode at +0x74. Banner flag 0x100 with bonus time <120 returns 1 before
advancing. At frame zero it records elapsed time for non-replay mode, ends
the GUI bonus, handles the exit request and starts the background/fade. A
live transition defers system rebuilding using flag 0x800. Otherwise it clears
bullets/player/items/enemies/lasers, clears both game counters, prepares replay,
zeros an 0x54-byte EspSpawnData and spawns `main`, rebuilds GUI/player, restores
the observed required/optional chain pairs, handles BGM and stops stage/pause
VMs. The frame-30 deferred branch repeats that setup and resets its timer.
The `main` literal is independently attested in
`.analysis/game-thread-main-script-literal.txt`.

Frame five sets the stage-ready word to two. A completed transition is shut
down and freed through the observed two calls. Flag 4 sets flag 0x80 and
returns 1. The special-mode path handles exit inputs and effects at frames
3600/4140, then the body updates displayed score. Each of flags 0x10/0x20/0x40
returns 3. Otherwise it conditionally increments the route record's frame
counter (stride 0x66C, field +0x65C, cap 215999999), increments game +0x60/+0x64
and advances the embedded timer. Views remain partial; original classes,
record bounds, allocation sizes and TU ownership are unproved.

The 15-TU context uses real timer, thread/time, ANM manager/script/VM, spawn,
screen-effect factory/start, chain, effect helpers and the new player reset.
Standard no-argument and stdcall boundaries whose bodies are absent remain
reviewed declarations, not substitute implementations. Callee evidence is
`.analysis/game-thread-frame-callees-review.txt`; the larger 1708B/2168B
listings are truncated and establish only the inspected entry/interface,
not full reconstruction of those callees. Source profiles retain /GL and the
established no-/Ob1 SupervisorTime.cpp and AnmVm.cpp exceptions. No flags were
searched to recover the target frame.

The candidate takes its context in EAX and lacks target AND ESP,-8 / 0x5C
frame (candidate 0x54). Modeling the actual registered callback and adding
real player-reset/delete bodies did not change the 1191B owner. Its new 7B
callback is MOV EAX,ECX / JMP, while target is PUSH ECX / CALL / RET. It is
not accepted or substituted for the already exact legacy 7B callback.
Logs: `.analysis/game-thread-frame-{first,registered-callback,real-reset}.log`.
A normal no-argument FrameThreadState::OnCalc member, forwarded by the same
registered callback, also produced the identical 1191B body and MOV/JMP
bridge. That ordinary class-source hypothesis is preserved in
`.analysis/game-thread-frame-member-method.{cpp,hpp,log}`; the canonical
free-function source is restored byte for byte. Do not repeat that change
without new evidence. Do not add an unobserved address escape, alignment
storage, register hint or normal-COFF owner to force that interface.

The existing natural GtGameThread::DestroySelf source now has a complete
20B/two-call-field frontier at 0x004269B0. It emits 18B, missing the target's
PUSH/POP ECX stack allocation. No unused local is added. The target has no
incoming/interior references and retains medium boundary confidence.
Evidence: `.analysis/game-thread-small-entries-review.txt`,
`.analysis/game-thread-destroy-entry-first.log` and
`.analysis/game-thread-destroy-self-canonical-compare.log`. Shared legacy
source/probe are unchanged; only its new two-TU context is built.

`src/PlayerStageReset.cpp` implements the complete 399B owner at 0x0043AB20,
including all twelve address fields and the final timer reset. It sets state
+0xF78, resets timer +0x438FC to -1 and +0xF80/+0xF94 to zero, clears three
flag bits, clears +0xF70/+0xF74, deletes/clears IDs +0x87A8/+0x87AC, refreshes
the life meter, restarts option ANMs, rebuilds the player, restores scale to
one and resets timer +0x43910. The -1.0 constant is attested in
`.analysis/player-stage-reset-constant.txt`.

Its four-TU candidate is 399B/86 instructions but saves ESI later and restores
it earlier, and schedules the second ID clear / GUI global load differently.
The integer-first setter order from ZunTimer::SetCurrent did not change that
result. Real DeleteVmByIdPtr (70B) and GetVmById (89B) have zero normalized
differences in `.analysis/player-stage-reset-real-helpers.log`; this is
not proof of the enclosing reset. Adding this real body to the frame context
also leaves its 399B shape unchanged. Evidence:
`.analysis/player-stage-reset-{first,integer-first-full}.log` and
`.analysis/player-stage-reset-canonical-compare.log`. No player-reset exact
credit is claimed, and the shorter interface review does not certify the
opaque 2168B player rebuild.

Only these three new contexts need cold builds; existing executable inputs
are unchanged. After edits build the affected frontier(s) with the Wine lock
and run their strict comparators:

```bash
flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit game-thread-frame --unit player-stage-reset
scripts/repo-python scripts/compare-linked-function.py --unit game-thread-frame
scripts/repo-python scripts/compare-linked-function.py --unit player-stage-reset
```

The frame consumes PlayerStageReset.cpp/header and GuiScoreDisplay.hpp. The
reset additionally consumes GuiScoreRewards.hpp. Those shared input changes
now require these additional contexts. GameThreadHelpers source changes
additionally require `game-thread-destroy-self`, built/compared explicitly.
Knowledge and source coverage add no exact bytes.


## Game-thread construction exact; frame alignment recovered (2026-12-01)

For original Japanese TH128 v1.00a with pinned VC10 RTM, the complete 30B
owner 0x00425E40..0x00425E5D is exact in `game-thread-construct`.
The canonical comparator verifies its complete PDB contribution and both
REL32 call identities: configuration defaults at 0x004277C0 and memset at
0x0047BB30, operand offsets 9 and 19. Evidence:
`.analysis/game-thread-construct-canonical.result.json` and
`.analysis/game-thread-construction-canonical-build.log`. The source is
`src/GameThreadConstruction.cpp`; its three-TU context uses real
GuiLaserWave.cpp and a generic construction/config-reset probe. The profile
is the established configuration-reset /GL /Ob1 /Oy- context, not a flag
search. The 119B ResetDefaults helper also has zero diagnostic normalized
differences here; its existing exact context is unchanged.

The target clears embedded timer bit zero at +0x20, constructs the 60B
configuration at +0x24 through the real ResetDefaults call, then zeros the
whole 0x78-byte object. Natural member constructors followed by the enclosing
constructor's memset reproduce that sequence and private EDI receiver.
`FrameThreadSettings` is a source type hypothesis wrapping the existing
configuration layout, without fake callees or manual pre-memset writes.
Names, original inheritance and TU partition are unproved. Whole-object size
is independently supported by the 0x78 allocation and repeated initialization
sequence in factory 0x00426910..0x0042697C (109B). Evidence:
`.analysis/game-thread-construction-full-span.txt` and
`.analysis/game-thread-factory-review.txt`. The 30B standalone owner has no
known incoming/interior references and retains medium boundary confidence.

The factory's virtual +0x14 call uses the existing
`g_Supervisor.d3dDevice` at 0x004D2E70. The local SDK IDirect3DDevice9 vtable
identifies this as EvictManagedResources. Factory semantics also set stage
ready to zero, publish the frame, set flag 4 and replay mode, and launch
entry 0x00426420 through 0x00434CB0. That five-byte entry jumps to the full
1467B startup worker at 0x00425E60, not the constructor. Its plain-RET,
zero-input body returns status in EAX. Existing task-launcher C++ callback
typing remains unresolved as discussed in the earlier worker review; do not
invent an incompatible function-pointer cast to claim a factory match.
The startup decompilation in
`.analysis/game-thread-construction-decompile.c` is only a hypothesis.
Factory/startup observations confer no exact credit.

A used `const double startedAt = GetElapsedSeconds()` followed by the real
global double store changes the frame candidate from 1191B/345 instructions
to 1188B/341. VC10 now naturally emits target AND ESP,-8 and SUB ESP,0x5C,
without unused alignment storage. Its context still arrives in EAX rather
than the target stack slot, and frame/register scheduling still differs.
The seven-byte callback remains MOV EAX,ECX / JMP, not target PUSH/CALL/RET.
This is a source/context frontier, with no new frame or callback credit.
Diagnostic evidence: `.analysis/game-thread-frame-named-time.log` and
`.analysis/game-thread-frame-named-time-prologue.log`. Earlier 1191B failures
above are historical results, not current measurements.
The affected canonical cold build retains 1188B/341 instructions and the
recovered prologue in `.analysis/game-thread-frame-construction-shape.log`.
Its complete-owner comparator rejects the size mismatch in
`.analysis/game-thread-frame-construction-compare.log`; the existing 1227B,
94-field recipe is retained unchanged. No shortened comparison is accepted.

Only the new three-TU construction and affected 15-TU frame contexts are
cold-built. Player reset, legacy game-thread helpers, configuration source
and their old exact consumers are unchanged. Future GameThreadFrame.hpp
changes require both new contexts; GuiLaserWave.cpp/header changes also
require construction in addition to their existing consumers. Use:

```bash
flock .analysis/wine-build.lock scripts/repo-python scripts/replay-exact-units.py --unit game-thread-construct
flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit game-thread-frame
scripts/repo-python scripts/compare-linked-function.py --unit game-thread-frame
```


## Startup loading cleanup exact and explicit player receiver (2026-12-01)

For original Japanese TH128 v1.00a and pinned VC10 RTM /GL /Ob1 /Oy-,
`LoadingScreenState::Finish` is exact at 0x00434E50..0x00434EAC (93B).
The canonical three-TU build uses the real AnmManager.cpp, not a substitute
StopVm function. All eleven address fields and the complete primary-TU PDB
contribution replay with zero differences in
`.analysis/loading-screen-cleanup-canonical.result.json`.
Build evidence: `.analysis/loading-screen-cleanup-canonical-build.log`.
Its generic probe also exercises arbitrary interrupt values; the compiler
naturally keeps the target private EBX interrupt / EDI receiver conventions.

The sole startup call at 0x004263D9 supplies 0x004D2E68 in EDI. The callee
checks +0x93C (global 0x004D37A4) for state one, sends interrupt one to the
three IDs at 0x004B8A68/6C/70, zeros those IDs and state, then conditionally
clears the flag at 0x004D2E24. This is loading-screen cleanup, not an input
mode setter. The failure path in the startup owner instead sends interrupt
two and leaves state two. Fresh complete callee/interface review is in
`.analysis/game-thread-startup-new-callees.txt`. The partial state base and
source type names remain hypotheses; no complete Supervisor layout is claimed.

That review also exposed a concrete error in the previous frame/reset
frontiers: the 2168B function at 0x0043D380 reads its incoming EDI player
receiver (for example at 0x0043D3DC), whereas their old `RebuildFramePlayer()`
declaration passed no receiver. Calls are now explicit
`PlayerStageResetState::RebuildOptions()` calls. The method's natural source
thiscall remains a hypothesis; its target private EDI interface still needs
the real body/link context. No fastcall/register declaration is used to force
it. Interface evidence: `.analysis/game-thread-frame-callees-review.txt`
(the complete entry through this first EDI use is present; the larger body
listing is truncated) and `.analysis/game-thread-construction-full-span.txt`
(the startup loads the player into EDI immediately before 0x004260CB).
Earlier 399B/1191B/1188B measurements used the old missing-receiver declaration
and are historical, not evidence for the corrected sources.

`src/GameThreadStartup.cpp` now maintains the whole 1467B startup control flow,
with a 152-field canonical frontier `game-thread-startup`. It waits for ANM
availability with exit checks, delivers interrupt two and calls the real
interface `AnmVm::Update()` (0x00459D90), initializes score/power/lives,
registers Calc 11 / Draw 62, copies the 60B settings, creates/restarts stage
systems, handles BGM and waits, then performs success/failure cleanup. The
last 0x0040E5B0 call uses the frame itself as a chain-pair owner; the real
30B EnableChains body is present without a duplicate exact ledger claim.
The five-byte 0x00426420 entry forwards to this complete real candidate.
The original C++ callback type bridge through the shared task launcher
remains unproved, and no incompatible callback cast is introduced.

Six factories and the loading-screen cleanup are completely reviewed
in `.analysis/game-thread-startup-new-callees.txt`; they remain opaque
boundaries, not fake implementations. In particular 0x00441000 consumes
replayMode and 0x00403990 consumes stageArgument as stack arguments, despite
the old startup decompilation omitting them. Existing typed EhBatchA/GUI/
Card/BGM declarations are reused. Full startup target evidence remains
`.analysis/game-thread-construction-full-span.txt`; decompilation is only
a hypothesis. Original allocations, class names and TU partition are not
inferred from diagnostic success.

The first six-TU diagnostic emits 1424B/361 instructions versus 1467B/366,
without target eight-byte stack alignment. Giving the actual power conversion
a used double quotient leaves that code shape unchanged; do not repeat it
as an alignment workaround. Evidence:
`.analysis/game-thread-startup-{first,named-quotient}.log`. That first candidate
also exposed default double-member alignment moving FPS stores to +0x28/+0x30.
The reviewed target stores at +0x24/+0x2C. Only StartupFps now uses local
four-byte packing, with an offset assertion; no compiler profile changes.

New startup consumes LoadingScreenCleanup.cpp/header, GameThreadFrame.hpp,
PlayerStageReset.hpp, AnmManager.cpp, Chain.cpp and AnmVm.cpp. Preserve AnmVm's
established no-/Ob1 profile. PlayerStageReset edits also require the frame;
GameThreadFrame.hpp edits require the constructor and startup. These four
contexts are the bounded affected build scope. The cleanup's separate
three-TU exact context is unchanged by the later frame/player header edits.


The final packed-FPS canonical startup still emits 1424B/361 instructions,
now with the correct +0x2C/+0x24 stores; its full-owner comparator rejects
1424/1467. Evidence: `.analysis/game-thread-startup-canonical-shape.log`,
`.analysis/game-thread-startup-canonical-compare.log` and
`.analysis/game-thread-startup-packed-fps-build.log`. The complete 5B entry
passes its canonical owner and sole REL32 field replay in
`.analysis/game-thread-startup-entry-canonical.result.json`. This grants five
entry bytes, not startup-body, launcher, factory or runtime closure credit.

After correcting the player receiver, the canonical frame is 1200B/343
instructions versus 1227B/342, retaining AND ESP,-8 / SUB ESP,0x5C; reset is
401B/87 versus 399B/86. Their full-owner comparisons reject both. Evidence:
`.analysis/game-thread-frame-receiver-{shape,compare}.log` and
`.analysis/player-stage-reset-receiver-{shape,compare}.log`. The changed
FrameThreadState header also caused its exact 30B constructor to be rebuilt
and compared, passing in
`.analysis/game-thread-startup-affected-constructor.result.json`.
Initial affected build evidence:
`.analysis/game-thread-startup-affected-canonical-build.log`; the subsequent
FPS-only header fix rebuilt only the six-TU startup family. No unchanged
exact family was cold-replayed. The only new credit is 93B cleanup plus 5B
entry. Future edits use the bounded commands:

```bash
flock .analysis/wine-build.lock scripts/repo-python scripts/replay-exact-units.py --unit loading-screen-finish
flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit game-thread-startup-entry --unit game-thread-startup
scripts/repo-python scripts/compare-linked-function.py --unit game-thread-startup-entry
scripts/repo-python scripts/compare-linked-function.py --unit game-thread-startup
```


One bounded inline-power-setter hypothesis was also measured. Calling a real
inline clamping helper separately for 0/200/400 emits 1420B/360 instructions,
still without the target prologue and without a full match. The original
factored source is restored exactly; its canonical receipt verifies current
inputs, so no redundant cold replay is needed. Failed source and diagnostic:
`.analysis/game-thread-startup-inline-power.cpp` and
`.analysis/game-thread-startup-inline-power.log`. Do not repeat that extraction
without new evidence for the original helper/context.


## Complete player option reconstruction and real caller closure (2026-12-01)

For original Japanese TH128 v1.00a and pinned VC10 RTM /GL /Ob1 /Oy-,
`src/PlayerOptions.cpp` now maintains the reconstructed full control flow of the 2168B owner at
0x0043D380, including both switch-table paths. The new eight-TU canonical
candidate is 1908B, not exact. It naturally consumes its player receiver in
EDI. A separate real 175B indicator-VM creator at 0x0041F2A0 is maintained
in the same source and emits 174B, also nonexact. Complete-owner rejections:
`.analysis/player-options-rebuild-canonical-compare.log` and
`.analysis/player-indicator-create-canonical-compare.log`. Current sizes,
decoding and EDI evidence: `.analysis/player-options-canonical-shape.log`.
Neither new owner receives exact credit.

The player's options begin at +0x87B4: eight 0xE4-byte slots, each with state,
fixed-point current/previous positions, unfocused/focused offsets, main and
indicator IDs at +0xB0/+0xB4, index +0xD0 and reset word +0xD4. Position data
at player +0xF7C has float coordinate arrays at +0x28 and +0x78. Coordinates
are multiplied by double 128.0 then truncated to integers. Player +0xED8 is
an integer position pair; +0x438F8 is the previous option count; +0x4397C
holds the angle and +0x43A88 selects focused offsets. The target view and
layout checks replace previously unnamed bytes without changing existing
reset/timer offsets. Original type names and allocation ownership remain
hypotheses.

The function computes count from game power divided by +0x78 and selects
one 16-int start-index row using character*2+shotType. It compares the real
Ow2Gauge::GetRank result with game +0x74. The high branch replaces indicator
VMs with scripts 14/15/13/14/17/18 and state 12; the low branch sends interrupt
one to all eight indicator IDs without clearing them. It resets the angle
through the real normal-COFF NormalizeAngle boundary when the previous count
is zero, then returns early if count did not change. Otherwise it deletes
old main VM trees, calculates focused/unfocused fixed-point offsets and
creates scripts 11/12/11/12/15/16, marks active slots state two, stops the
remaining main VM trees with interrupt one, stores count and resets all eight
slot words. Invalid selector defaults retain the target's owned behavior;
no new guards or failure matrices are added.

The 2168B extent includes RET at 0x0043DBC5, two alignment bytes and two
six-entry pointer tables at 0x0043DBC8/+0x18. The twelve table references are
internal to this complete physical owner, despite appearing external to the
sparse analyzer function. Its canonical recipe declares all 68 address
fields, including fourteen local fields (two table bases and twelve entries).
Target code: `.analysis/player-rebuild-code-span.txt`; table bytes and next
padding: `.analysis/player-rebuild-tables.txt`. The original attempt to apply
review_span to the whole extent failed while decoding table data; its partial
output is not complete evidence. Use separate code and data queries, retaining
the whole extent for the Oracle. Decompiled output in
`.analysis/player-rebuild-decompile.c` is only a source hypothesis.

The 175B resource method uses the real Supervisor lock 9, increments active
VM count, allocates a VM, applies nonnegative initial state, zeros position,
binds its script and registers at the world-list head. Its resource is ECX,
state is EAX and the hidden AnmId result/script are stack arguments. All eleven
target fields are declared. Complete target review:
`.analysis/player-rebuild-resource-entry.txt`. `PlayerOptionResource` is a
source subtype sharing AnmResource's physical layout; original inheritance
is unproved. This keeps the new interface local while reusing the actual
allocator, binder and register implementations, with no ABI shim or fake body.

The first candidate used a named aggregate registration result and emitted
169B. Capturing the actual returned ID value before constructing the result
emits 174B. Remaining differences include the real RegisterWorldVmAtHead
frontier's private receiver/hidden-result interface (candidate EDI/EAX versus
target EBX/stack). Do not declare a false ABI to obtain the missing byte.
Primary rebuild measurements were 1876B initially, 1892B with the generic
rank getter preserved, and 1908B with the target high-rank-first branch.
Evidence: `.analysis/player-options-{first,scalar-id-generic-gauge,high-rank-first}.log`.
A generic, used gauge getter in the probe prevents specializing that separate
public API to the single global object. No compiler profile search is used.
The eight-TU context uses real ANM manager/VM/script/resource and OpusWave02
sources; AnmVm.cpp retains no /Ob1, and AngleMath.cpp remains normal COFF.

The real body is now included in all three maintained callers, replacing
only their previous opaque RebuildOptions boundary. With this closure the
player reset returns to 399B/86 instructions (from 401B/87), but still fails
its exhaustive field-offset check. ESI save/restore lifetime and ID/global
scheduling differ. Evidence:
`.analysis/player-options-reset-consumer-{compare,diff}.log`. The old matching
size and diagnostic normalization never establish exactness.

A useful next source hypothesis is the AnmId temporary lifetime: the target
has a 0x40 aligned frame and twelve distinct return temporaries across the
two switches, whereas this candidate uses a 0x24 frame with named locals.
Direct assignment of returned AnmId values is not yet measured. Keep this
as a source/context hypothesis; do not add unused stack storage or alignment
hints. The shared world-head registration ABI is another genuine frontier.


The real callee closure also changes the other callers materially: frame is
1233B with the target stack argument, RET4 and aligned 0x5C frame; startup
is 1422B/358 instructions with natural AND ESP,-8 / SUB ESP,0xC. Existing
5B startup entry still passes in
`.analysis/player-options-startup-entry-replay.result.json`. Initial caller
evidence: `.analysis/player-options-consumer-shapes.log` and the frame/startup
consumer comparison logs. This does not grant either enclosing body credit.

The frame comparison then exposed two loads for one physical player pointer:
its chain view and reset view used separate symbols for 0x004B8A80. The source
now names the real +8/+C chain pointers on PlayerStageResetState and uses one
local player for enabling and RebuildOptions. Its diagnostic shrinks from
1233B to 1221B, with the first 249 normalized instructions agreeing. The two
target player fields now bind the same typed global symbol. Evidence:
`.analysis/game-thread-frame-player-view.log`. This fast link reused support
objects for diagnosis only; final evidence uses a fresh bounded cold build.
Tail disposal, effect-creation type/priority private ABI and record-counter
scheduling still differ. No prefix or partial-owner match is accepted.

One additional private diagnostic reused real EhBatchB destruction and
SceneFlash sources, ordinary C++ delete and an explicit counter pointer.
It emits 1255B and inlines flash setup where the target retains a call;
it does not recover the redundant target null check or effect-call ABI.
Source/log: `.analysis/game-thread-frame-real-delete.cpp` and
`.analysis/game-thread-frame-real-delete.log`. That source/context is not
retained, and no noinline hint or profile search is used to force its calls.
The maintained owner keeps the previously reviewed opaque stdcall disposal
boundary. Its original C++ spelling and linked ownership remain unresolved.

The real 7B Calc callback now passes canonical comparison in the frame
context: `.analysis/player-options-real-calc-callback.result.json` verifies
its full primary-TU PDB owner and direct REL32 call to RunGameThreadFrame.
The canonical unit ID `gt-game-thread-draw-hook` is retained, but its maintained
source is now GameThreadFrame.cpp::GameThreadFrameCallback. This replaces the
legacy DrawHook mapping at 0x00426ED0 without additional function/byte credit.
It is Calc priority 11, not Draw; the source and real interface now agree with
that observation. The 1221B body is still a separate nonexact frontier.
Future frame source/header changes require this exact callback comparison
in addition to the explicit frame-body comparison. GameThreadHelpers.cpp
itself remains unchanged; its other exact owners need no new replay here.


Final current-input cold evidence is
`.analysis/player-options-unified-player-build.log` and
`.analysis/player-options-final-shapes.log`: options 1908/2168B, indicator
174/175B, reset 399/399B (field-offset mismatch), frame 1221/1227B and startup
1422/1467B. Their complete-owner comparisons reject all five frontiers in
`.analysis/player-options-final-{rebuild,indicator,reset,frame,startup}-compare.log`.
The existing 5B startup entry passes in
`.analysis/player-options-final-startup-entry.result.json`; the modern 7B
Calc callback passes as above. Exact totals remain 1519 functions / 116987B.
Only the four consuming contexts were cold-built, followed by the same
bounded set after the observed player-view correction. No compiler/analyzer
tool changed, no unrelated exact family was replayed, and no runtime/product
closure is claimed. After options source/header changes use the existing tools:

```bash
flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit player-options-rebuild --unit player-stage-reset --unit gt-game-thread-draw-hook --unit game-thread-startup-entry
scripts/repo-python scripts/compare-linked-function.py --unit player-options-rebuild
scripts/repo-python scripts/compare-linked-function.py --unit player-indicator-create
scripts/repo-python scripts/compare-linked-function.py --unit player-stage-reset
scripts/repo-python scripts/compare-linked-function.py --unit gt-game-thread-draw-hook
scripts/repo-python scripts/compare-linked-function.py --unit game-thread-frame
scripts/repo-python scripts/compare-linked-function.py --unit game-thread-startup-entry
scripts/repo-python scripts/compare-linked-function.py --unit game-thread-startup
```


## Scene-owner destructor exact with real owned members (2026-12-01)

For original Japanese TH128 v1.00a and pinned VC10 RTM, the complete 601B
owner at 0x00403710..0x00403968 is exact in `scene-owner-dtor`, maintained as
SceneFlashOwner::~SceneFlashOwner in `src/SceneOwnerLifecycle.cpp`.
`.analysis/scene-owner-dtor-canonical.result.json` verifies the complete
primary PDB contribution and all 49 address fields, including the owning
compiler-generated EH handler at target 0x00499446. Cold producer evidence:
`.analysis/scene-owner-lifecycle-canonical-build.log`. No historical result
was changed and no byte credit is claimed for that separate handler's code.

The destructor cuts chain entries at +8/+C/+0x383C under Supervisor lock zero,
frees data +0x10/+0x3840/+0x1C8, cleans and deletes background +0x3818, and
conditionally releases ANM slot (resourceFlags & 1)+3 when the game flag is
clear. It clears either global at 0x004B8928/24 when equal to this, then C++
automatically destroys three VMs at +0x2934 and eight at +0x1CC. Each stored
VM uses the existing GuiVmStorage extra-data destructor at 0x00403090.
The compiler emits both real EH vector cleanup calls; no manual iterator or
fabricated callback body is supplied. Full target evidence:
`.analysis/scene-owner-destruction-review.txt`.

This ties the existing flash view to the lifecycle: its flags +0x37F8 and
20B timer +0x37FC end at the resource flags +0x3810. SceneFlash.hpp now names
the observed members and both owned VM arrays, with the old timer offsets
preserved. It remains a partial physical view; original class name, complete
allocation layout and TU ownership are not established. The +0x3818 child
calls the real 252B StageBgMini::Cleanup at 0x004032C0, not ThreadInf cleanup.
All supporting source is TH128-local.

Two target lifetime details matter. The background pointer is captured
before Cleanup and that original pointer is deleted, rather than rereading
the member after a callback-capable call. The resource-slot address is also
captured once; Release is followed by reading/deleting its current value and
zeroing the same slot. The first manager/index reconstruction was 619B; the
captured pointers recover the 601B extent. Ordinary typed `delete`, following
the actual cleanup/Release calls, recovers the target's scratch-load and
array-address code shape. Target and source behavior both include the
redundant message-buffer zero store.

The chain boundary uses existing CbcChainCut's reviewed ECX-chain/EDX-entry
fastcall API, also used in the GUI lifecycle. Its independent exact /GL
owner at 0x004686D0 remains unchanged; it is not compiled into this owner or
replaced with a fake body. This selected link's direct Chain::CutImpl model
chooses private EDX-chain/EAX-entry and differs at the three calls. Using the
known separate API preserves the observed boundary. Original C++ API spelling
and actual cross-TU ownership remain unproved; the accepted claim is the
reproducible 601B owner and its exact call identities. The owner retains /GL
and /EHsc; actual ANM/Chain support profiles and the no-/Ob1 AsciiInfCore
profile are retained without a compiler-profile search.

Bounded diagnostic history is preserved in
`.analysis/scene-owner-lifecycle-{first,typed,owned-profiles}.log`,
`.analysis/scene-owner-cbc-boundary.log` and
`.analysis/scene-owner-cpp-delete.log`. The first is 619B; typed captured-pointer
versions are 601B with ten instruction-shape differences; the existing
fastcall boundary reduces that to four; ordinary typed delete leaves zero.
No register hints, barriers, dummy clobbers or padding were added.

GameThreadFrame now deletes the typed SceneFlashOwner directly and its
recipe binds the real destructor, replacing the opaque ShutdownFrameTransition
boundary. This keeps the frame at 1221/1227B; it still fails full-owner replay.
Its redundant-null-test, effect creation ABI and record-counter frontier
remain unresolved. Existing exact owners all pass after the header change:
Calc callback 7B, flash start 272B, game-thread constructor 30B and startup
entry 5B. Results: `.analysis/scene-owner-affected-{calc,flash,construct,startup-entry}.result.json`.
Full frame/startup rejections: `.analysis/scene-owner-{frame,startup}-frontier.log`;
current sizes: `.analysis/scene-owner-final-shapes.log`. Only the new six-TU
lifecycle and four existing consuming contexts were cold-built. No other
exact family needed replay. Future changes to SceneFlash.hpp require these
consumers, including both exact entries; lifecycle-body changes additionally
require the frame context which contains the real destructor.

The earlier player-return-temporary hypothesis was separately falsified:
direct aggregate assignment and `.id` scalar-member assignment both emit
1748B with a 0x3C frame, merging branches the target retains. Evidence:
`.analysis/player-options-direct-return.{cpp,log}` and
`.analysis/player-options-scalar-member.{cpp,log}`. The maintained 1908B
PlayerOptions.cpp was not edited, so its callers needed no replay for those
private tests. Do not repeat either form as a standalone explanation for
the target's 0x40 aligned frame.

After lifecycle edits use the new unit and the real frame context:

```bash
flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit scene-owner-dtor --unit gt-game-thread-draw-hook
scripts/repo-python scripts/compare-linked-function.py --unit scene-owner-dtor
scripts/repo-python scripts/compare-linked-function.py --unit gt-game-thread-draw-hook
scripts/repo-python scripts/compare-linked-function.py --unit game-thread-frame
```

## Scene initialization and real STD loading exact (2026-12-01)

For original Japanese TH128 v1.00a and pinned VC10 RTM, the complete scene
initialization owner at 0x004034A0..0x0040370D is exact: 622B and all 21
address fields. The two registered five-byte Calc/Draw entries at
0x00404AA0/0x00404AB0 also pass complete primary-TU PDB ownership and their
REL32 fields. Maintained source: `src/SceneOwnerInitialization.cpp`.
Evidence: `.analysis/scene-owner-initialize-canonical.result.json` and
`.analysis/scene-owner-{calc,draw}-callback-canonical.result.json`.
The 299B STD loader at 0x00405130 is now exact in
`src/SceneStdLoading.cpp`, with all eleven fields and real FileSystem/ANM
APIs: `.analysis/scene-std-loading-canonical.result.json`. Its old canonical
ID `cbf-load-std` is retained and its mapping migrated; this adds no duplicate
credit. Only initialization and the two entries add 632B / three functions.

The initializer captures the current stage value into +0x3810, sets the
primary owner global, and loads the STD path. Failure uses the real Fatal
method at 0x0046A320, not Log at 0x0046A250. Success copies the complete third
Supervisor camera (0x118 bytes from 0x004D329C) into +0x3848, then sets position
(0,0,-600), target (0,300,600), up (0,1,0), offset (0,0,0), and the +0x290C
squared-distance value to 3100*3100. It allocates three chain entries and
registers Calc/Draw/secondary Draw at priorities 13/2/5, then resets the
+0x38 timer to zero, clears +0x3814/+0x94/+0xE0 and sets flags bit 0.
Full initialization review: `.analysis/scene-owner-construction-review.txt`;
factory, pointer entries and callee reviews:
`.analysis/scene-owner-factory-callback-review.txt`,
`.analysis/scene-owner-init-details.txt` and
`.analysis/scene-owner-init-callees.txt`.

The factory allocates exactly 0x3960 bytes. The copied camera ends at this
same extent, joining the prior lifecycle/flash view to a complete physical
allocation view; SceneFlash.hpp now checks that size and the camera/timer
offsets. The +0x3840 buffer previously called messageData is raw STD data,
with size +0x3844. The working copy is +0x10, its pointer table +0x14, two
relative sections +0x18/+0x1C, and its ANM resource +0x1C4. Section/member names
remain working hypotheses; the original C++ class and TU identity are unknown.
The loader relocates each pointer-table entry by the working-buffer base and
allocates a count*0x4E8 VM buffer without constructing those VMs.

A real callee closure settled the initializer's private interface without
register hints. The initial call through CreateAndRegister helpers outlined
allocation; explicit natural new/SetCallback/Register operations recover
all three expansions. An opaque Cbf-style preload dependency then leaves
LoadStd with the wrong receiver interface and initialization at 620B.
A second generic loader caller does not fix it. Using the actual
AnmManager::PreloadAnm and its real LoadAnm support recovers the filename
EAX / stack receiver boundary, the initializer's pointer lifetime, and all
622 bytes. Existing Chain, ANM and logger bodies are unchanged; the empty
ellipsis release logger is the already target-reviewed RET owner described
in the ANM loading section, not an artificial dependency body. SetCurrent(0)
uses the real timer implementation and reproduces the integer/float stores.
No /GL was removed or compiler profile searched.

Private diagnostics are retained in
`.analysis/scene-owner-initialize-{first,owned,explicit,generic,real-loading,maintained}.log`.
The first rough candidate used Log and the helper calls; the intermediate
owned-profile test used SetCurrent(-1), which does not implement the target
reset and was discarded. Explicit-allocation and generic-caller tests use
correct zero reset semantics but remain 620B. Real-loading and maintained
candidates give 622B/183 instructions and loader 299B/102, both with zero
normalized differences before strict canonical replay. Diagnostic results
alone gave no exact credit.

Canonical replay cold-built seven contexts (64 TUs total): the two new eight-TU
initialization/loader contexts plus the existing lifecycle (6), frame (21),
flash (7), constructor (3) and startup (11). Header consumers were enumerated
through the existing recursive input contract. The five existing consumers
all pass in `.analysis/scene-owner-init-affected-*.result.json`. All nine
complete canonical comparisons pass. Full frame (1221/1227B) and startup
(1422/1467B) comparisons remain frontiers; see
`.analysis/scene-owner-init-{frame,startup}-frontier.log` and
`.analysis/scene-owner-init-final-shapes.log`. No ANM source changed, so its
other exact families required no replay. Canonical producer log:
`.analysis/scene-owner-initialize-canonical-build.log`.

After initializer or loader edits build and compare both owning contexts;
a SceneFlash.hpp change additionally requires the five existing contexts.
Only changing the lifecycle body requires its own context and the frame.

```bash
flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit scene-owner-initialize --unit cbf-load-std
scripts/repo-python scripts/compare-linked-function.py --unit scene-owner-initialize
scripts/repo-python scripts/compare-linked-function.py --unit scene-owner-calc-callback
scripts/repo-python scripts/compare-linked-function.py --unit scene-owner-draw-callback
scripts/repo-python scripts/compare-linked-function.py --unit cbf-load-std
```

The Calc and Draw entries forward ECX to declared members at 0x00403A70 and
0x004041A0. Both bodies begin by consuming ECX; neither body is reconstructed
or credited here. The secondary entry at 0x00404AC0 still adapts ECX to EBX
for its 865B body and remains unimplemented. Full next-owner physical review
must include Calc's sparse-body gap before attempting its reconstruction.
The unrelated unreferenced 20B wrapper at 0x00404AD0 canonicalizes the STD
load status to zero/-1; its incoming receiver remains a separate question.

## Complete scene Calc frontier and a live shared geometry buffer (2026-12-01)

For original Japanese TH128 v1.00a and pinned VC10 RTM, the complete scene
Calc owner at 0x00403A70..0x00404196 is now maintained in `src/SceneCalc.cpp`
and reproducibly compared as `scene-calc`: target 1831B / 57 fields,
candidate 1833B / 485 instructions versus 484. It remains nonexact, with a
0x4C frame versus 0x44 and different temporary/control scheduling. The new
`scene-mesh-set-rectangle` owner in the same primary TU covers all 303B and
six fields at 0x00412550; candidate size/instruction count are 303B/107, but
field offsets and x87/spill ordering differ. Neither grants exact credit.
Canonical rejections: `.analysis/scene-calc-canonical-compare.log` and
`.analysis/scene-mesh-rectangle-canonical-compare.log`. The first rejects the
complete PDB contribution size; the second rejects exhaustive field offsets.
Producer: `.analysis/scene-calc-canonical-build.log`.

Calc's complete physical review includes the five-byte jump/alignment gap
0x00403E8B..0x00403E8F omitted from Ghidra's sparse body. It has no external
interior references, and the registered five-byte entry jumps to its start.
Evidence: `.analysis/scene-calc-complete-span.txt`; a compact derived listing
is `.analysis/scene-calc-disassembly.txt`. Decompiler hypotheses are in
`.analysis/scene-calc-decomp.txt`; they incorrectly describe the function as
void and do not reliably recover its x87 arguments/locals. Both early and
normal target returns are one. Complete callee review:
`.analysis/scene-calc-callees-review.txt`.

The owner returns early for flag 8 or flag 4 with fade count >=60. It clears
camera view offsets/extra vector, normalizes +0x3854 into +0x386C, sets the
background color to 0x808080, and updates background objects/script and eight
world VMs unless flag 4 has reached 30. An overlay-update request ticks three
VMs under temporarily forced game speed one, then restores speed. It clears
the request, publishes the complete 0x118 camera to 0x004D329C, handles mesh
visibility/distortion, increments +0x3814 and returns one. Active CardInf
flags bit 0 hides the mesh; otherwise its strip VMs are enabled.

Mode one resets the rectangle to (-192,0,384,128), sets vertex alpha 0xC0,
and displaces only interior vertices by the two sine waves. Mode two uses
the radius captured before its two-unit decrement, clears alpha outside
the circle, and otherwise combines a normalized radial displacement with
sine displacement. Preserve the target center (224,240), carried Z
subtraction, white/byte-color operations, and phase-Y update from the newly
updated local phase X. Do not substitute an assumed screen center or an
independent Y increment. SetRectangle produces a planar grid; both modes
write the vertex and backing-position Z values to zero.

A real three-element float displacement buffer is a useful compiler finding.
A non-POD vector candidate had no GS cookie, chose an EAX Calc receiver and
needed a seven-byte ECX-to-EAX adapter. Using the actual coordinate buffer
passed to D3DXVec3Normalize recovers GS and a natural ECX receiver, making
the probe adapter five bytes. Sharing that live buffer between both modes
also keeps mode-one sine calculations before the interior-vertex guard,
instead of sinking them into the guarded block. This supplies real geometric
work, not padding, a register hint, a fake callback, or a dummy clobber. It
is a compiler/source observation; the original vector type/TU is unproved.
The frame is still eight bytes too large, so the buffer finding alone is
not exactness evidence.

Valid bounded diagnostics:

| Source experiment | Calc candidate | Finding |
| --- | --- | --- |
| Non-POD vector displacement | 1846B / 496 instructions | No GS; EAX receiver; adapter 7B |
| Float buffer confined to mode two | 1856B / 497 | GS and adapter 5B; frame 0x4C |
| Separate early returns/common finish | 1833B / 490 | Target guard/exit structure recovered |
| Real VM support and POD phase pair | 1833B / 490 | Pair copy uses integer moves; frame remains 0x4C |
| Live buffer shared by both modes | 1833B / 485 | Target unconditional sine placement recovered |

Evidence is in `.analysis/scene-calc-{first,array,flow,real-vm,pair-full,shared-buffer,maintained}.log`.
Two ad-hoc pair drivers omitted reused support objects; their `pair` and
`pair-consistent` logs are invalid contexts and must not be interpreted or
reused. A fresh four-TU `pair-full` build restored the real executable entry,
Rng and VM sources before accepting the POD-pair observation. No invalid
result entered a ledger. Canonical production uses the existing receipt and
executable-entry checks, without those private drivers.

The complete 303B rectangle writes x+192+128 and y+16, computes grid steps,
copies positions/vertices, computes u=x/640 and v=y/480 with lower clamps,
sets opaque white/rhw one, and copies vertex pairs into the VM buffers.
Its target EAX receiver arises naturally with the real CopyPairs body.
A row-origin parameter-reuse experiment changes some spills but is still
nonexact; a two-component grid-step object increases its frame from 0xC to
0x14. Keep the straightforward maintained source. Evidence:
`.analysis/scene-calc-callee-first.log`, `.analysis/scene-calc-flow.log`,
`.analysis/scene-calc-grid-step.log` and
`.analysis/scene-mesh-rectangle-decomp.txt`. The scene's real object-update
helper is 149/154B here; adding AnmVmScript.cpp does not recover its target
alignment. Existing canonical 154B object-update, 131B CopyPairs and 38B Hide
owners remain independently mapped; these alternative emitted helpers add
no duplicate credit.

A final constructor hypothesis was measured after the affected cold build:
a three-float vector constructor over the physical EndVec3 base produces
the same 303B/107 rectangle and the same remaining differences as the simple
POD initializer. `.analysis/scene-calc-vector-ctor.{cpp,log}` retains this
negative result. The maintained source is unchanged by that private test.

SceneFlash.hpp now names camera direction/view offsets, overlay state,
radius, phase pair and distortion mode while retaining the checked 0x3960
view. The first STD pointer table (+0x14) walks objects in the target object
updater. Parser branch 0x0040568C adds an offset to +0x1C, confirming that
section as commands. Header/loader names are corrected accordingly; the
+0x18 section keeps a working instance-record name. Initialization now
copies the same third camera through its typed 0x004D329C view.

At that checkpoint, eight canonical contexts / 68 TUs were affected
(the current shared-header scope is eleven / 91; see RE_HANDOFF.md):
the new four-TU Calc family and the seven existing header consumers. The new family contains
real Rng.cpp and AnmVmScript.cpp, with /GL retained throughout. Existing
registration contexts retain their reviewed ECX Calc declaration rather
than acquiring an unproved original TU partition. Neither shared Rng nor
ANM implementation changed, so their other families need no replay. Existing
exact comparisons are `.analysis/scene-calc-affected-*.result.json`; full
frame/startup frontiers are compared separately. All nine exact consumers
passed. Frame remains 1221/1227B and startup 1422/1467B; see
`.analysis/scene-calc-{frame,startup}-frontier.log` and
`.analysis/scene-calc-final-shapes.log`. Canonical exact totals remain
1523 functions / 118220B. No compiler/Oracle tool or runtime harness changed.

For body-only edits, rebuild the new family and compare both complete owners:

```bash
flock .analysis/wine-build.lock scripts/repo-python scripts/build-match-unit.py --unit scene-calc --unit scene-mesh-set-rectangle
scripts/repo-python scripts/compare-linked-function.py --unit scene-calc
scripts/repo-python scripts/compare-linked-function.py --unit scene-mesh-set-rectangle
```

Both are expected rejections until the remaining differences are explained.
Keep the real callback's ECX interface and shared live buffer. Do not repeat
the non-POD vector displacement, scalar-only phase copy or grid-step-object
experiments as standalone explanations, change profiles to fit the frame,
or crop the owned gap/extent. Header edits additionally require the seven
existing contexts and all nine exact consumers.


### Scene rectangle address replay and the ordered Calc weight test

For Japanese TH128 v1.00a under VC10 RTM /GL, scalar rectangle step locals
recover every address-field offset in the complete 303B owner at 0x00412550.
The strict result is still **mismatch: 12 bytes**, with all six address fields
replayed, primary PDB ownership retained, and 107 instructions matching the
target count. This is a source improvement, not exact credit. Evidence:
`.analysis/scene-rectangle-refinement-canonical.log`; source diagnostic:
`.analysis/scene-rectangle-scalar-step.{cpp,log}`.

The remaining normalized differences are just these four instructions:

| Addition | Candidate | Target |
| --- | --- | --- |
| Y load | `fld st(3)` | `fld dword ptr [ebp-8]` |
| Y add | `fadd dword ptr [ebp-8]` | `fadd st(4)` |
| X load | `fld st(4)` | `fld dword ptr [ebp-0xc]` |
| X add | `fadd dword ptr [ebp-0xc]` | `fadd st(5)` |

The byte differences occupy offsets 230..234 and 259..265. Reversing source
addition operands, explicit double promotion of the additions, a natural
stdcall free-function interface, a real generic caller, and a direct vertex
position view all retain the same four differences. Double step locals instead
produce 330B / 121 instructions; retain float steps. The read-only TH11
StageMesh source suggested the scalar-step lifetime hypothesis; only the
TH128-local target and VC10 comparisons establish this result. TH11 constants,
compiler profiles, force-inline hints and volatile stores were not adopted.
Private evidence: `.analysis/scene-rectangle-{add-order,promoted-add,free-api,
double-stride,generic-consumer,vertex-position-view}.{cpp,log}`.

Calc also contained a real floating-point predicate error. At 0x00403EF0 the
target loads weight, compares it with zero at 0x00403EF4, then tests AH bit 0
at 0x00403EFA and jumps to alpha-zero on C0. Less-than and unordered/NaN both
take that path. The previous `if (weight < 0) ... else ...` incorrectly let
unordered values enter the displacement/color branch. The maintained ordered
`if (weight >= 0) ... else ...` preserves the target decision. Do not revert
it to reduce candidate size. Target evidence:
`.analysis/scene-calc-disassembly.txt`; candidate:
`.analysis/scene-calc-ordered-weight.{cpp,log}`.

With both changes, the complete Calc candidate is 1834B / 485 instructions,
versus target 1831B / 484. Its frame remains 0x4C versus 0x44. The four-TU
canonical build completed in `.analysis/scene-calc-refinement-canonical-build.log`;
`.analysis/scene-calc-refinement-canonical.log` correctly rejects the owned
extent size. No crop, profile change or relocation omission was used.

Additional bounded diagnostics, all retaining the ordered weight predicate:

| Source hypothesis | Calc result | Decision |
| --- | --- | --- |
| Guarded loops/common indices and hoisted row work | 1850B / 489 instructions | No frame improvement; reject |
| Plain POD EndVec3 displacement | 1834B / 485 | Same GS/ECX code as float array; array syntax alone is not the explanation |
| Separate camera-zero and relative vectors | 1838B / 486 | No improvement; retain initialized carried Z |
| Packed BGRA union vertex view | 1823B / 482 | Changes relative-vector copies away from target; size alone is insufficient |

Evidence: `.analysis/scene-calc-{guarded-loops,pod-displacement,scoped-relative,
color-union}.{cpp,log}`. These private drivers verify the current canonical
receipt and reuse all three support objects (real probe, Rng.cpp and
AnmVmScript.cpp); the generic-consumer diagnostic recompiles its changed probe.
Only the ordered predicate and scalar float rectangle steps are maintained.
No shared header, support source, tool or exact ledger changed; the affected
replay was limited to this four-TU family and its two full owners. Totals remain
1523 exact functions / 118220B. Next investigate the x87 addition operand
selection or the Calc local/copy lifetimes from real source/consumer evidence,
using the two canonical commands above after a source change.


### Exact secondary scene draw and a four-byte 3D camera frontier

Japanese TH128 v1.00a, VC10 RTM /GL: the complete secondary scene drawing
owner at 0x00404730 is now **exact: 865B / 69 address fields**. Its third
registration callback at 0x00404AC0 is also **exact: 10B / one REL32**.
Both cold canonical results prove primary `source.ltcg.obj` PDB contributions,
complete extents, all reviewed fields and zero final byte differences:
`.analysis/scene-secondary-draw-canonical.result.json` and
`.analysis/scene-secondary-draw-callback-canonical.result.json`. The four-TU
producer is `.analysis/scene-secondary-draw-canonical-build.log`; maintained
source is SceneSecondaryDraw.cpp with its new isolated header and probe.

The draw owner returns one immediately under scene flag 8. Unless fading
has reached 60, it flushes sprites, copies the current global view offsets
into its camera, publishes all 0x118 camera bytes, applies 3D matrices and
selects viewport index two. It disables fog, draws ANM groups 27 and 28 with
the observed depth comparisons, and restores the scene camera's fog color,
start and end states. Under scene flag 1 it enables fog and calls the real
stdcall layer renderer for layers 8,9,10,11. It sets manager color modulation
to 0x80808080/disabled, or 0xFF404040/enabled under +0x2918. Positive fade
time advances by -1 using the real timer implementation; completion changes
scene flags and packed color. The final render state disables Z writes,
selects ALWAYS depth comparison, and disables fog. Preserve the repeated
flush/state calls, even where adjacent state values agree.

The callback saves EBX, transfers its ECX scene argument into EBX, calls the
draw owner, restores EBX and returns. This private interface emerges from
ordinary C++ under /GL with the real implementation. It differs from the
five-byte Calc/main-Draw entry jumps. Source class/TU identity remains
unproved; byte credit covers these complete owners, not a native product.

The first 780B / 206-instruction candidate reloaded the global ANM manager
after the timer update. The target keeps the manager captured before that
call and flushes that same object afterward. Preserving that real lifetime,
loading fog parameters before flushing, and using a common return recovered
865B / 217 instructions. State-store ordering matches in the final context,
which accesses both device and fog cache through the existing AnmFogState
view of the same Supervisor region (root +8; device absolute 0x004D2E70, fog cache
0x004D37F8). Separate fog/global declarations and a separate graphics-view
global did not recover it. No register hints, volatile barriers, fake callees,
padding or profile changes were added.

A single fixed-camera caller lets LTCG replace the 3D camera receiver with
a global access. The real generic camera API call in the new probe retains
the EDI receiver, also recovering the target draw-side call setup. Evidence:
`.analysis/scene-secondary-draw-{first,cached,graphics,camera,generic-camera}.log`;
source snapshots are retained beside those diagnostic logs. Early runs used
the declarations-only header and the two-argument probe; the final header
exports the camera view and the three-argument probe exercises its API. No
incomplete support-object context was used. Final production cold-builds all
four TUs: primary source, registration/generic-camera probe, AnmManager.cpp
and ZunTimer.cpp.
The shared sources/headers are unchanged; unrelated exact contexts need no
replay.

The camera method at 0x004351F0 is a complete **375B / fourteen-field
frontier**, not exact. It builds target=pos+at and eye=pos+offset, calls the
imported LookAtLH and PerspectiveFovLH functions, uses the unsigned viewport
width/height aspect, field of view +0x48, and near/far 30/1800. It uploads
view/projection matrices, normalizes at cross up into the right vector at
+0x30, and publishes offsets +0xE8/+0xEC to the manager. The physical view
also names fog start +0xFC, end +0x100 and color +0x114 without modifying the
older SceneFlash camera header. Target evidence:
`.analysis/scene-secondary-dependencies.txt` and
`.analysis/scene-camera-constants.txt`; provisional decompilation:
`.analysis/scene-draw-decomp.txt`.

Its current strict comparison replays all fourteen fields and differs in
four bytes at offsets 280,281,283,284. At the second multiplication in
right.y, the candidate loads `[edi+0xc]` then multiplies `[esi+8]`; the target
loads `[esi+8]` then multiplies `[edi+0xc]`. The 375B / 121-instruction size,
frame, GS cookie and other instructions agree. Reversing those operands in
C++ leaves codegen unchanged; `.analysis/scene-camera-cross-order.{cpp,log}`
retains that negative result. Acceptance result:
`.analysis/scene-camera-apply-3d-canonical.result.json`. Keep it a frontier
until the complete comparison has zero differences.

Further scene work can follow the unimplemented 1411B main Draw or 744B
stdcall layer renderer at 0x00405300. The latter has only 735 Ghidra body
bytes because its 0x004053E7..0x004053EF gap is omitted; review the full
physical span before coding or crediting it. The existing interior-valued
dword near the 3D camera remains chance data, not an incoming code reference.
Use the three scoped commands in RE_HANDOFF.md after changing this new
source family. Totals are now 1525 exact functions / 119095B (1490 authored /
117700B), with 1643 source mappings and 117 authored source frontiers.

### Complete scene-layer and sixteen-sample object-culling frontiers

Japanese TH128 v1.00a / VC10 RTM /GL now has complete maintained source for
DrawSceneLayer at 0x00405300 (744B) and CullSceneObject at 0x00404AF0
(1592B), in SceneLayerDrawing.cpp. Both remain nonexact: canonical candidates
are 741B / 198 instructions and 1541B / 443, versus 200 and 444 target
instructions. Full PDB contribution-size checks reject both; no cropped
comparison or exact ledger entry was used. Evidence:
`.analysis/scene-layer-drawing-final-shapes.log`,
`.analysis/scene-layer-scene-layer-draw-canonical.result.json` and
`.analysis/scene-layer-scene-object-cull-canonical.result.json`.

Direct attested physical-span review decodes all 744B / 1592B, with no
external interior references. The layer's nine-byte 0x004053E7..0x004053EF
alignment region contains LEA ESP,[ESP] and MOV EDI,EDI; it belongs to the
complete comparison even though Ghidra omits it. Evidence:
`.analysis/scene-layer-complete-span.txt` and
`.analysis/scene-object-cull-complete-span.txt`; compact disassembly and
provisional `.analysis/scene-layer-cull-decomp.txt` are retained separately.
The canonical frontier recipes include all 29 layer and fourteen cull
address fields. Size rejection occurs before candidate field replay.

The layer walks 0x10 instance records (+0x18 section), terminated by a
negative signed object index. Objects from +0x14 have a signed byte layer,
flags at +3, position +4 and size +0x10; parts start at +0x1C. Part type,
byte count, script and VM index occupy four shorts; the stride byte count
is stored as a signed short. Instance and part streams advance by their
observed record/stride sizes. The caller snapshots the instance position
into a local three-float vector for culling. Culled instances clear flag 1
and increment +0x37F0. Accepted objects set flag 2 and their instances set
flag 1; +0x37EC counts accepted objects and +0x37F4 counts drawn parts.
Only part type zero draws. Modes >=4 update VM world position and optional
sprite-relative scale; mode 8 enables fog. The bit-12 depth-write state
is cached across parts and restored when necessary. Keep every target
flush/state call. The manager byte +0x4E9690 is set to one; its source name
is a working description.

Culling first rounds the object world center and camera eye (pos+offset),
then compares their squared distance with the limit. Target 0x00404BDC
uses TEST AH,5 / JNP after comparing limit with distance: only ordered
excess distance is rejected. Unordered values continue. Do not use the
decompiler's positive `distance <= limit` condition, which changes that
case. The source's `if (distance > distanceSquared) return 1` preserves it.

The projection uses sixteen local samples in this order: eight cuboid
corners; four middle-X-plane corners; two middle-X/middle-Z samples at the
Y endpoints; then (centerX,minY,centerZ-halfZ/2) and
(centerX,maxY,centerZ+halfZ/2). Preserve those last four TH128 samples.
Half-extents are rounded floats before endpoints are formed. All sixteen
identity-matrix stores precede imported D3DXMatrixTranslation, then
D3DXVec3ProjectArray uses two 12-byte strides and the real viewport,
projection, view and world matrices. Projected samples require ordered
0 <= z <= 1. X/Y min and max checks are independent. The rectangle test
includes all edges: x 128..512 and y 16..464. Initial bounds are minX 520,
minY 472, maxX 120, maxY 8. Target bottom comparison uses a double constant;
retain the source literal type. Constants:
`.analysis/scene-object-cull-constants.txt`.

Bounded compiler observations, all retaining /GL and the real dependencies:

| Source/context | Layer | Cull | Finding |
| --- | --- | --- | --- |
| POD position copy; fixed camera cull caller | 738B / 198 | 1610B / 449 | Camera parameter specialized away |
| Scalar position initializer; generic cull API caller | 741B / 198 | 1582B / 457 | Natural target ECX/EDX and stack camera interface retained |
| Constructor/member-operator vector type | 741B / 198 | 1951B / 555 | Much larger; rejected |
| Independent depth conditions; named POD vectors | 741B / 198 | 1582B / 457 | No recovery of layer frame/conditions |
| Local difference and explicit scalar identity initialization | 741B / 198 | 1541B / 443 | Maintained clean POD geometry flow; still nonexact |
| Member source interface changed to observed free fastcall shape | 741B / 198 | 1541B / 443 | Identical code shape; ABI spelling does not explain the frame |

Logs are `.analysis/scene-layer-drawing-{first-retry,refined,vector,
independent-depth,scalar-identity,fastcall}.log`. Early snapshots preserve
the corresponding primary/header/probe versions. The original `first.log`
is a Wine-path connection-reset failure, not a codegen result. Its six
objects had already compiled; a bounded retry reused all six unchanged
objects and completed the link. Later private variants recompiled the two
changed TUs and retained all four unchanged real support objects. Final
canonical production rebuilt both six-TU contexts from current inputs.

The maintained layer frame is 0x1C versus target 0x14. It also moves the
viewport-index store past the instance sentinel load and simplifies the
second depth-write test. Cull aligns ESP to eight bytes and allocates
0x20C, while the target uses the ordinary EBP frame / 0x1FC. The remaining
vector temporary/copy lifetimes are unresolved. Do not remove /GL, disable
GS, add padding, force-inline hints or volatile clobbers to fit either.
Read-only TH11 StageLayerDrawing/StageCulling supplied source hypotheses;
its twelve samples, viewport 32..416, bit-11 depth flag, min/max else-if
and compiler profile are not TH128 evidence and were not adopted.

The existing secondary-draw context now uses the real new layer/culling
and AnmDraw sources and the same generic API probe, replacing the previous
external layer boundary. Its full 865B / 69-field draw owner and 10B /
one-field callback still pass cold strict replay with zero differences:
`.analysis/scene-layer-scene-secondary-draw-canonical.result.json` and
`.analysis/scene-layer-scene-secondary-draw-callback-canonical.result.json`.
The camera still replays fourteen fields with four differing bytes in
`.analysis/scene-layer-scene-camera-apply-3d-canonical.result.json`.
All five owned comparisons used `.analysis/scene-layer-drawing-canonical-build.log`.
Shared ANM/timer/header implementations and Oracle tools are unchanged;
no unrelated contexts were replayed. Use RE_HANDOFF.md's five-owner recipe
after a new source/header/probe edit. Totals stay 1525 exact / 119095B,
with 1645 source mappings and 119 authored frontiers. Main scene Draw is
the next unimplemented renderer; retain this source/context evidence when
using it to investigate the remaining layer or cull stack layouts.

### Exact main scene Draw: real lifetimes and a typed counter/flag view

Japanese TH128 v1.00a, VC10 RTM /GL: SceneFlashOwner::Draw at 0x004041A0
is now **exact: 1411B / 93 reviewed address fields**. The cold result proves
a complete primary `source.ltcg.obj` PDB contribution and zero byte
differences after exhaustive field and call-identity replay:
`.analysis/scene-main-draw-generic-callback-canonical.result.json`. Production used the new
eleven-TU context in `.analysis/scene-main-draw-generic-callback-canonical-build.log`.
The existing five-byte registration entry remains independently credited;
the new probe's equivalent forwarder adds no duplicate credit.

Attested review decoded all 1411 bytes with no external interior references,
including the loop alignment, GS epilogue and the sole entry reference:
`.analysis/scene-main-draw-complete-span.txt`. Compact instructions are in
`.analysis/scene-main-draw-disassembly.txt`. The earlier decompilation is
provisional and loses arguments at several COM calls; use the disassembly
for their complete values and ordering.

The owner returns one under flag 8. Unless fading has reached 60, it flushes
sprites, copies view offsets into the scene camera, publishes all 0x118
bytes, applies 3D matrices and viewport index two, enables Z writes, selects
LESSEQUAL and sets the camera's fog color/start/end. Two real D3DRECT buffers
clear color and depth: black under fade flag 4 before frame 34, otherwise
the camera fog color. The frame comparison is signed (JGE). The existing
header's counter type is provisional, so the new code expresses this read
with a local int cast; no shared-header churn was needed.

Under fade flag 4, timer <30 allocates the real 0x44 screen-effect owner,
zeroes it, selects type 3 / duration 30 / zero parameters, registers calc
priority 15 and draw priority 11, attaches the deletion hook and initializes
the two real timers. Otherwise it clears the packed color's high byte and
scene flag 1. A nonzero color high byte publishes the complete packed color
to the captured manager, enables modulation, and is then cleared. The three
scene counters are reset on both enabled/disabled paths.

If scene flag 1 is set and world VM zero has a sprite entry (+0x5F4, VM
+0x428), the owner temporarily applies the 2D camera, disables fog/Z writes,
draws each of the eight VMs with a non-null sprite entry, then restores Z
writes and the 3D camera. It enables fog, draws scene layers 0..7, flushes,
and advances +0x2910 when nonzero. Finally it publishes the normal/dark
modulation state, disables Z writes and selects ALWAYS. Do not replace the
sprite-entry tests with script-pointer tests or collapse repeated flushes.

Useful compiler/source findings:

| Source form | Main candidate | Finding |
| --- | --- | --- |
| Factory/SetCurrent calls | 1190B / 313 instructions | Calls remain outlined; 10B callback adapter |
| Real type-three creation and timer state operations | 1396B / 360 | Natural ECX member, 5B callback and target protected frame |
| Explicit lazy initialization, signed clear threshold | 1411B / 362 | Same full size/count; 24 normalized instruction differences |
| Actual timer/manager lifetimes and captured color | 1411B / 362 | Four normalized differences remain: flag test versus three counter stores |
| Separate bool flag snapshot | 1413B / 362 | Materializes DL, changes scheduling; rejected |
| Typed contiguous counter/flag physical view | 1411B / 362 | Zero normalized differences; cold canonical replay exact |

Evidence: `.analysis/scene-main-draw-{first,expanded,lazy-init,state-lifetimes,
flag-snapshot,typed-state}.log`, with corresponding primary-source snapshots.
The final typed source is maintained. Calls stayed outlined in the large
owner even though the small exact scene-flash caller had inlined them.
The maintained main source contains the actual allocation, registration
and lazy initialization work seen in the target, rather than an altered
shared factory or timer implementation. No compiler profile search was used.
The primary and screen-effect/timer TUs retain the existing scene-flash
/O2 default-inline profile; geometry/manager/draw/viewport/chain/thread TUs
retain their existing /Ob1 profiles. All eleven TUs retain /GL.

The timer pointer preserves the observed owner/subobject access order.
Capture the packed color before setting manager modulationEnabled, and
retain the manager acquired after the 2D/3D transition for the subsequent
fog flush. The final four instruction differences were an object-model
finding: counter stores through the opaque byte-array view preceded the
flag test. A local physical view names counters at +0x37EC/+0x37F0/+0x37F4
and their adjacent flag word at +0x37F8. Accessing all four through that
same typed view lets VC10 schedule TEST before the three MOV stores. Its
flag offset is checked against SceneFlashOwner. The prefix describes real
owner storage and creates no object allocation or emitted padding. Original
class/TU identity remains unproved. No register hints, volatile barriers,
force-inline attributes, fake callees or target bytes were added.

The first private producer verified current receipts before reusing nine
unchanged support objects; it compiled only the new primary, probe and 2D
viewport TU. Later variants recompiled only the primary, retained the other
ten objects, and dropped the now-unused factory object. Final acceptance
cold-built all eleven current TUs. The final probe registers the actual main
forwarding behavior and exercises real generic camera, layer, cull, effect
and chain APIs with an input callback parameter; it defines no synthetic
game globals. The final entry is SceneMainDrawProbe@44. The earlier @40
probe and final generic-callback version are preserved in
`.analysis/scene-main-draw-{legacy,generic}-probe.cpp`; both canonical result
files remain intact, and the generic-callback result above is current.

Existing source/header implementations and canonical units were untouched.
Secondary draw and its callback still agree diagnostically in the expanded
context; camera, layer and cull remain their previously recorded frontiers.
Their calls in an exact main owner do not credit those bodies or establish
a native executable. Main-only edits need only `scene-main-draw`; layer
source/header/probe edits now additionally affect this caller, so the
updated RE_HANDOFF.md recipe covers three contexts / six owned comparisons.
Canonical totals are 1526 exact functions / 120506B (1491 authored / 119111B),
1646 source mappings and 119 authored source frontiers.

### STD interpreter ownership and command semantics; camera output-helper negatives

Original Japanese TH128 v1.00a / VC10 RTM /GL scope: the STD interpreter at
0x004055F0 owns a 3056B review extent through 0x004061DF. The instruction
span is 2951B through RET 4 at 0x00406174, followed by one NOP at
0x00406177, a nineteen-entry table at 0x00406178 and a seven-entry table at
0x004061C4. The next function starts at 0x004061E0. All twenty-six table
references into the body originate within this complete extent; they are
not separate callers. Do not use Ghidra's 2951B body as the comparison size.

Successful attested evidence is `.analysis/scene-std-interpreter-code-span.txt`
(2952B including the NOP) and
`.analysis/scene-std-interpreter-owned-bytes.txt` (all 3056B). The corresponding
`.log` files contain mapped-.text attestation. The first private
`scene-std-interpreter-complete-span.txt` attempt tried to decode the tables
as instructions and failed at the last byte; it is a failed query, not a
complete extent proof. The later split code/byte queries supersede it.
Decompiler output remains a private hypothesis in
`.analysis/scene-std-interpreter-decomp.txt`.

The sole reviewed caller is Calc at 0x00403B25. The target takes its scene
pointer on the stack and returns zero with RET 4. The current command is at
scene +0x4C; command time/opcode/signed size are +0/+4/+6. Due commands are
executed while command.time <= scriptTimer.current. The source names and
original TU identity remain unknown.

| Opcode | Observed operation |
| --- | --- |
| 0 | Stop command processing without advancing the command or incrementing the script timer; still update camera interpolation and motion. |
| 1 | Set the script timer from argument 1; jump to command-base + argument 0; retest time without applying the old command's size. |
| 2, 3, 10 | Set camera position / start ordinary position interpolation / start mode-eight position interpolation with two tangents. Opcode 2 also stores the rounded position delta at camera +0xF0. |
| 4, 5, 11 | Set camera at vector / start ordinary at interpolation / start mode-eight at interpolation. |
| 6, 18 | Set camera up vector / start its interpolation. |
| 7 | Set camera field of view. |
| 8, 9 | Set packed RGBA and float fog channels/start/end / start fog interpolation. |
| 12 | Set the low-byte camera-motion mode and reset its timer; mode zero also clears the camera offset vector. |
| 13 | Set the clear color at 0x004D3828. |
| 14 | Negative script index clears world-VM flag 1; otherwise reset the VM, set the word at VM +0x4D0 to 0x1010, and bind the script. |
| 17 | Clean up/delete the old mesh, reset radii/phase, and construct a 17x7 mesh for distortion mode 1 or 17x17 otherwise. |
| 15, 16, other | Advance by the signed command size. Opcode 16 is also the separate label-search helper's marker. |

The vector transition views start at scene +0x50 (at), +0x9C (position)
and +0xE8 (up), each 0x4C bytes. Fog transition starts at +0x134 and has a
0x1C value type; its duration is +0x1B8. Camera fog is the complete 0x1C
view at camera +0xFC, including packed RGBA at +0x114. Frame-end updates
occur in at, position, fog, up order, only for nonzero durations. The vector
step uses a hidden aggregate result; the older void InterpolateVector
hypothesis is not evidence for that ABI.

Motion modes 1/2 normalize the angle before cos/sin and wrap at 512/2048.
Modes 5/6/7 do not call NormalizeAngle: the observed sine input is the
float-rounded `t * double(float(pi)) * 2 / period - double(float(pi))`, with
periods 2048/512/512 and timer wraps 2048/1024/512. Ghidra's one-operand
`FMUL ST1` spelling is ambiguous: pinned Capstone decodes DC C9 as
`fmul st(1), st(0)`, leaving pi live until the final reverse subtraction.
Do not read it as multiplying ST0 by ST1. The decompiler misses the x87
intrinsic argument. Mixed double constants
include promoted -0.1f, 0.05f and 0.01f. Mode 1 subtracts double 1 from the
rounded cosine before scaling offset/up; mode 2 rounds its first sine and
normalized angle before reuse. Mesh construction at 0x00412430 is still an
unimplemented dependency and needs its own target review.

Two bounded camera helper diagnostics retain the existing compiler profile
and five declared support objects from the verified secondary-draw receipt.
`.analysis/scene-camera-cross-output.log` uses an alias-safe output-reference
aggregate helper: it remains 375B / 121 instructions with two normalized
instruction differences, now at the first product of right.x instead of the
previous right.y product. `.analysis/scene-camera-cross-pointer.log` uses
three scalar locals and a pointer-returning helper: it worsens to 369B /
119 instructions and a 0x24 frame. Neither is adopted or earns exact credit.
Secondary draw/callback remain diagnostically 865B/10B with zero normalized
differences; no maintained executable input changed, so no cold replay was
needed for these private rejected variants.

### Handoff cleanup and interrupted STD/mesh source, 2026-12-01

No new exact owners were accepted after main Draw. Canonical totals remain
1526 functions / 120506B. Main Draw is implemented and exact; the old
handoff's source-absent statement and rectangle-field-offset warning were
obsolete. The rectangle's six fields replay and its remaining twelve bytes
are two addition load sites. The handoff is now a short current-state guide;
prior chronological details remain in Git and this knowledge base.

The latest private combined STD/mesh diagnostic is
`.analysis/scene-std-interpreter-mesh.log`. Natural /GL C++ with the
interpreter's target-supported `/EHsc` gives 3308/3056B for the interpreter,
234/274B for the mesh constructor and 164/166B for its VM creator. The
interpreter now has the EH framework, but frame size 0xB0 versus 0xA0,
aggregate copies/lifetimes and private interfaces differ. Mesh construction
still takes two stack arguments/RET 8 versus the target's register column
and one stack argument/RET 4. The VM creator's AnmId result storage and loop
shape also differ. The 16B callback has zero normalized differences only;
its target already has the exact EndVmMini::OnMeshUpdate mapping. None of
these diagnostics earns additional credit.

The first 3316B draft lacked EH and misread DC C9 as writing ST0. That read
was corrected before source adoption: modes 5/6/7 compute the float-rounded
`2*pi*t/period - pi` input. The later `/EHsc` and combined variants preserve
that correction. Do not reuse the first draft's arithmetic or infer a shared
AnmId ABI change merely from one private result-storage convention.

Mesh constructor and VM creator were reviewed independently through attested
Ghidra: `.analysis/scene-mesh-{constructor,vm}-review.txt`, plus their
producer logs. Construction allocates two arrays with `columns * 4 - 1`
bytes, then columns*rows vertices/positions. It creates columns-1 VM strips,
installs the draw callback/owner and clears blend bits. The creator uses
resource 0x004D33F0, script 82/state 29, allocates rows*2 vertices and selects
render mode by rows > 2; only z/rhw/color are initialized in that loop.
The unusual allocation size and untouched vertex fields are target behavior.

The operator requested transfer/cleanup before canonical recipes or source
mappings were added. Five authored source/header/probe files were moved
byte-for-byte from src/probes into
`.analysis/pending/scene-std-20261201/`, preserving their relative paths.
They remain local drafts. Original `.analysis/scene-std-interpreter-*` and
`scene-mesh-construction-*` inputs/logs/drivers are retained too.
No maintained executable input or ledger changed during cleanup; no compiler,
Ghidra run, broad CI, replay or progress refresh was needed for documentation.

Current recipe include-closure inspection shows SceneFlash.hpp reaches eleven
linked contexts / 91 TUs. The old eight / 68 count predates layer/secondary
and main Draw. Use the handoff's affected-scope guidance and current recipes,
not old checkpoint counts.

Old WIP compiled objects/executables/PDBs/maps were removed, retaining text
logs and the three active SceneStdInterpreter, SceneStdInterpreterMesh and
SceneMeshConstruction directories. Obsolete support objects absent from both
current recipes and current receipts were also removed. Current receipt
artifacts, target, compiler, Wine prefix, Ghidra project, dirty/untracked
source work and private target observations were retained. Older WIP binary
paths in historical notes may now be absent; regenerate only the relevant
experiment. The removal list is local `.analysis/storage-cleanup-20261201.txt`.

### Rectangle step storage and lifetime exclusions, 2026-12-01

For Japanese TH128 v1.00a, VC10 RTM `/GL`, the remaining two addition sites
in the complete 303B SceneMesh::SetRectangle owner are sensitive to step
storage and evaluation lifetime. Moving declarations alone does not fix them.
No maintained source or exact ledger changed in this investigation.

Bounded private builds reused the receipt-verified SceneCalc support objects,
compiled only the changed primary TU, and linked serially with the existing
profile. These are complete-owner diagnostic instruction comparisons, not
strict acceptance results:

| Source hypothesis | Rectangle observation | Evidence below `.analysis/` |
| --- | --- | --- |
| Divide width/height parameters in place | 303B/107 instructions; 21 normalized differences; coordinate loads now agree, but step stack order, cleanup and prologue differ | `scene-rectangle-parameter-step{,-full}.log` |
| Use signed `cols-1`/`rows-1` in that variant | Same 303B/107 and 21 differences | `scene-rectangle-parameter-signed-step.log` |
| Signed divisors with maintained scalar locals | Same four addition-instruction differences as maintained source | `scene-rectangle-signed-local-step.log` |
| Scalar currentX/currentY, copying the position into the vertex | 298B/108; 8B frame instead of 12B and different coordinate stores/loop | `scene-rectangle-scalar-coordinate.log` |
| Coordinate increments in for update expressions | Same four addition-instruction differences | `scene-rectangle-for-step.log` |
| Compute steps before initializing position | 303B/107; loop additions agree, but frame grows to 20B and prologue/storage differ | `scene-rectangle-step-lifetime.log` |
| Declare steps before position, initialize them afterwards | Same four addition-instruction differences | `scene-rectangle-step-declaration.log` |

Each log has a same-stem `.cpp` and `.py` private input/driver (the `-full`
log additionally prints every instruction). The observations rule out signed
divisor spelling, loop-update placement and declaration order as standalone
fixes. The early-computation variant separates the loop operand choice from
the required spill/lifetime layout; equal total size is insufficient.
The maintained canonical result remains the twelve-byte strict rejection in
`scene-rectangle-refinement-canonical.log`; it was not rewritten or replayed
for these private inputs. Original source/TU identity remains unproved.

### Camera cross-product exclusions and mesh member-result recovery

SceneScriptMesh::CreateVm at 0x00435BC0 is now **exact: all 166B and five
address fields**, under Japanese TH128 v1.00a and pinned VC10 RTM `/GL`.
Use a natural member AnmId result, increasing vertex index, and z/rhw/color
initialization order. Evidence:
`.analysis/scene-mesh-create-vm-field-order-canonical.result.json`, produced
by `.analysis/scene-mesh-field-order-canonical-build.log`. Both physical
return paths and every real call identity are included. Original class/TU
identity is not proved by exact codegen.

Japanese TH128 v1.00a, pinned VC10 RTM `/GL`: scalar component locals followed
by aggregate return leave the same right.y product-order difference in the
375B Apply3DView owner. A pointer-output helper with an aggregate temporary
instead differs at the initial target.x addition and right.x product. Writing
that temporary's components individually produces the same result. Evidence:
`.analysis/scene-camera-cross-{scalar-return,pointer-aggregate,component-assignment}.log`.
These diagnostics retain 121 instructions; secondary draw/callback retain
their normalized agreement. None replaces the maintained camera source or
earns exact credit.

The mesh VM creator at 0x00435BC0 has a more useful source hypothesis:
**a nonstatic mesh member returning AnmId**, rather than the draft's free
function. With the shared AnmId unchanged, VC10 naturally emits target-style
EBX result storage, EDI row input and no EBP frame. The constructor also
naturally acquires EAX column input and RET4; this does not require a custom
calling-convention declaration. Original membership/type identity remains a
hypothesis until exactness and broader ownership evidence settle it.

The first member-only family emitted a 258B constructor and 147B creator.
Its only resource call used fixed script82/state29/flags0, allowing LTCG to
remove resource API parameters and receiver loads. A real interpreter family
with three observed constructor call shapes did not prevent that specialization.
The maintained generic ANM core probe preserves the dynamic resource/manager
APIs. Combined with a normal increasing vertex index, this gives 264/274B for
construction and **165/166B, 56/56 instructions** for creation. The remaining
creator differences select a vertex pointer based at z (+8), whereas the
target bases it at rhw (+12). Flat vertex fields and array indexing do not
fix this. Moving the rhw store before z changes the pointer base but also
changes the store/constant order; it remains 165B and was not adopted.

Private evidence is `.analysis/scene-mesh-member{,-family,-generic-api,
-flat-vertex,-indexed-vertices}.log` and `scene-mesh-rhw-first.log`.
The member family's interpreter is 3284/3056B, still nonexact. It stays a
private draft; constructor call-shape changes alone do not fix mesh codegen.
Each experiment's source/driver is retained below `.analysis/`.

Initializing z, then rhw, then color recovers the target's complete loop:
the compiler schedules the color write first while basing pointer induction
at rhw. `.analysis/scene-mesh-field-order.log` first gave 166B/56 instructions
with zero normalized instruction differences. The subsequent canonical cold
build and strict field replay, rather than that diagnostic, establish exactness.
Do not reorder the three independent initializations merely for field order.

The successful attested query
`.analysis/scene-mesh-caller-412100-20261201.txt` confirms a third constructor
shape, columns16/rows16, in addition to the STD columns17/rows7 and
columns17/rows17 calls. Its producer has both mapped-text attestation and
query completion. An earlier batch with guessed interior address 0x0041C2E0
failed its instruction-boundary check; its partial output is not the successful
query. The fourth call at 0x0041C32A remains a caller-context question.

Mesh construction and creation are now maintained in SceneMeshConstruction.cpp
with two source mappings, frontier `scene-mesh-constructor` and exact unit
`scene-mesh-create-vm`. The eight-TU canonical context retains `/GL`, real ANM
and ending-mesh implementations and the existing generic ANM probe. Cold
construction completed in `.analysis/scene-mesh-canonical-build.log`;
`.analysis/scene-mesh-canonical-owners.json` records the complete 264B/165B
primary-TU contributions. Both strict comparisons reject their full extent
sizes in `.analysis/scene-mesh-{constructor,create-vm}-canonical.result.json`.
These were the first canonical rejections, retained without rewriting them.
After the field-order source change, the creator's complete 166B primary-TU
owner passes all five fields with zero byte differences. The constructor still
rejects its 264/274B size in
`.analysis/scene-mesh-constructor-field-order-canonical.result.json`; its nine
fields are declared, but size rejection occurs before their replay. Only the
creator enters matches.csv. The existing exact 16B mesh callback is not counted
again. Totals become 1527 exact functions / 120672B, including 1492 authored
functions / 119277B, with 1648 source mappings and 120 authored frontiers.

Only the new eight-TU context was cold-built. Existing shared inputs did not
change, so unrelated exact contexts were not replayed. Body-only mesh edits
need that context and both complete comparisons; use the handoff commands.

### Mesh lookup/zeroing refinement and complete caller shapes

For Japanese TH128 v1.00a, pinned VC10 RTM `/GL /O2 /Ob1 /Oy-`, a shared
natural inline ID resolver and full-object zero initialization improve the
SceneScriptMesh constructor to **269/274B, 93/95 instructions**. The complete
166B creator still passes all five address fields with zero byte differences:
`.analysis/scene-mesh-create-vm-resolve-helper-canonical.result.json`, produced
by `.analysis/scene-mesh-resolve-helper-canonical-build.log`. Only the existing
eight-TU context was cold-built; no shared header, recipe or exact ledger changed.

The resolver takes AnmId by reference, calls the real manager lookup and clears
the ID on failure. This recovers the constructor's target byte-offset index and
preserved ID-array base. memset over the checked 24B physical owner recovers
the target null-surface comparison/zero stores and SIB operand order in the
loop. All six data fields are zeroed; there is no added padding or inert local.
The remaining differences are the 8B versus 12B frame, delayed versus entry
EBX save, grouped 16B versus four individual 4B malloc argument cleanups,
loop-entry jump/alignment and resulting epilogue order. The constructor still
fails the complete owner-size requirement in
`.analysis/scene-mesh-constructor-resolve-helper-canonical.result.json`.

Useful private exclusions (same-stem sources/drivers below `.analysis/`):

| Hypothesis | Observation |
| --- | --- |
| `scene-mesh-ctor-split-zero` | Independent field assignments alone remain 264B/90 instructions |
| `scene-mesh-ctor-resolve-helper` | Reference resolver gives 269B/92; remaining three loop SIB spellings differ |
| `scene-mesh-ctor-resolve-pointer` | Pointer resolver gives the same result; no additional improvement |
| `scene-mesh-ctor-zero-storage` | Resolver plus memset gives maintained 269B/93 and removes those SIB differences |
| `scene-mesh-ctor-named-id` | Explicit returned-ID local gives 270B/93 and changes the target result copy; frame remains 8B |
| `scene-mesh-ctor-count-local` | Explicit shared vertex count leaves the same 269B/93 result |
| `scene-mesh-ctor-guarded-loop` | Guarded do/while leaves the same 269B/93 result |
| `scene-mesh-ctor-observed-callers` | All three observed constructor argument pairs leave the same 269B/93 result |
| `scene-mesh-ctor-eh` | One target-neighbor-motivated /EHsc measurement leaves the original 264B/90 constructor and exact creator unchanged; no profile change adopted |

The fourth constructor call is now confirmed as **17 columns / 17 rows** at
0x0041C323..0x0041C32A by the successful attested
`.analysis/scene-mesh-fourth-call-setup.txt` query. The complete known shapes
are therefore 16/16, 17/7 and 17/17 (the last occurs twice). A large-caller
decompilation in `scene-mesh-fourth-caller-decomp.cpp` has an unmapped-memory
warning; the instruction query, not that hypothesis, establishes these arguments.

The related 348B effect factory at 0x00412100 has one contiguous complete owner,
no external interior references and two direct calls from the 88B callback at
0x00412D40. The successful attested reviews are
`.analysis/scene-effect-{factory,dispatch}-review.txt`, with corresponding
producer logs. The callback receives an AnmVm, follows +0x4AC, emits twice
when its timer changes below 50, and updates a float/byte and the timer.
The factory selects a resource VM or 16x16 mesh from the fixed definition at
0x004B1E98 and the owner at 0x004B8940. The latter already has the independently
exact EffZero24Global constructor at 0x00411E20; these physical views do not
justify editing that shared source or awarding another mapping to its constructor.

### Exact fixed-definition effect factory, 348B / seventeen fields

Japanese TH128 v1.00a, VC10 RTM `/GL /EHsc /O2 /Ob1 /Oy-`:
SceneEffectDefinition::Create at 0x00412100 is **exact over all 348B and
seventeen address fields**, including the owning function's authenticated
EH handler address. Evidence: `.analysis/scene-effect-factory-canonical.result.json`;
producer: `.analysis/scene-effect-factory-canonical-build.log`. The primary-TU
PDB contribution, complete control flow, internal alignment, field offsets,
targets, addends and real call identities all agree. Handler code and effect
definition data have no exact credit from this comparison.

Use a natural const member of the effect definition. The known record at
0x004B1E98 is its receiver in the probe, so LTCG folds that address into direct
field loads while retaining normal member AnmId result storage. Unlike a
fabricated ABI, the source uses its actual receiver fields and returns an
ordinary value. Original class/TU identity remains unproved. The owner at
0x004B8940 has resource +0x10 and embedded list anchor +0x18, consistent with
the independently reconstructed 36B global-owner view.

For nonnegative scripts the factory creates a state-23 resource VM, validates
the ID, runs the optional initialization callback with VM/context and copies
update/draw/destroy/stop callbacks. Script -1 creates a zero-initialized 32B
node, appends it, creates a 16x16 mesh and copies update/draw callbacks.
Other negative scripts retain result zero. Keep the observed allocation/null
paths; no additional failure matrix or runtime claim is needed for this codegen
checkpoint.

The first private member candidate was 348B/112 instructions with only two
normalized instruction differences: loading the resource result through its
returned pointer instead of its stack temporary, and the compiler's alignment
NOP. Naming the returned AnmId before assigning the function result restores
both. Private observations are `.analysis/scene-effect-factory{,-named-result}.log`;
their inputs/drivers remain below `.analysis/`. No target bytes, padding or
calling-convention override was introduced.

The canonical context has ten TUs: the new owner/probe plus the complete existing
eight-TU mesh context. Its owner alone uses /EHsc; explicit support profiles
retain those sources' existing /GL profiles. Only this new context was cold-built
after the prior eight-TU mesh refinement. Counts become 1528 exact functions /
121020B, including 1493 authored functions / 119625B, with 1649 source mappings
and 120 authored frontiers.

A future mesh source/header/probe edit now reaches **two contexts / eighteen
TUs**, with exact mesh creator, exact effect factory and frontier constructor
owners. An effect-factory-only edit reaches its ten-TU context. The next useful
owner is the 88B emission callback at 0x00412D40; its reviewed instructions are
in `.analysis/scene-effect-dispatch-review.txt`. Model its +0x4AC context and
embedded timer naturally, verify the double at 0x004A68F8, and link the real
ZunTimer implementation before judging its private timer receiver.

### Exact effect-06 emission drawing and update frontier

Japanese TH128 v1.00a, pinned VC10 RTM `/GL /EHsc /O2 /Ob1 /Oy-`:
SceneEffectEmissionDrawCallback at 0x00412DA0 is **exact over all 73B and four
address fields**. Evidence: `.analysis/scene-effect-emission-draw-canonical.result.json`;
producer: `.analysis/scene-effect-emission-canonical-build.log`. Both manager
loads and the real ApplyState / DrawFilledCircle call identities replay with
zero byte differences. The 348B factory remains exact over seventeen fields
in `.analysis/scene-effect-emission-factory-canonical.result.json`.

Ghidra has no function at the drawing entry; the completed, attested explicit
73B review is `.analysis/scene-effect-emission-draw-span.txt`. It includes
both padding neighbors, the effect-table reference and zero external interior
references, without changing the database. The earlier `review` query only
reported the label/reference and did not provide a function body. Keep those
observations distinct.

Drawing captures the extraData context, applies the VM render state, reloads
the manager and draws a 32-segment filled circle at context x/y with scale as
radius, zero angle and both full colors, then returns zero. Real AnmDraw.cpp
and AnmWave3.cpp implementations recover the private manager/VM and circle
register interfaces; the new context does not use the old wave's stub bodies.

The 0x2C-byte context matches the independently exact StartAnmVmEffect06 at
0x00412C80: position +0, ZunTimer +0xC, scale +0x20, DWORD colors +0x24/+0x28.
The successful attested `.analysis/scene-effect-definition-records.txt` read
binds the first record at 0x004B1E98 to red-ring callbacks (start 0x00412830,
update 0x00412970, draw 0x00412B00). The next record at 0x004B1EB0 binds the
existing initializer and new emission update/draw entries. This is target
observation, not additional data or callback exact credit.

The complete 88B update at 0x00412D40 is now maintained as a **87B frontier**.
Below age 50 it emits two red-ring effects when current differs from previous,
subtracts double 1.5 from scale, adds three to the high byte of color2 and calls
the real timer increment; age 50 or later returns one. The double is verified
by `.analysis/scene-effect-emission-constant.txt`. Its strict rejection is
`.analysis/scene-effect-emission-update-canonical.result.json`; the complete
87B PDB owner is in `scene-effect-emission-update-canonical-owner.json`.
Size rejection occurs before replaying its four declared target fields.

The remaining update difference is the cached current load: source loads EAX
before the threshold comparison, whereas target compares memory first and
loads current again on the active path. Positive guard placement restores
target branch layout, but not that read pattern. Frame/alive predicates,
DWORD color with byte view, and a separate callback TU retain 87B. A result
variable gives 82B and a shared epilogue instead of the target's two returns.
Private same-stem evidence is `scene-effect-emission{,-positive-guard,
-frame-predicate,-alive-predicate,-color-view,-split,-return-value}.log`.

A directed real-timer API measurement distinguishes provider eligibility:
`timer-guard` uses ZunTimer::operator< and gives 93B with an actual call under
/Ob1; caller-only /Ob2 (`timer-inline`) still gives 93B. /Ob2 on both caller
and timer provider (`timer-provider`) permits inlining but returns to the same 87B
cached-load candidate. No policy change was adopted, and this does not explain
the original source/TU pipeline. All logs have the `scene-effect-emission-`
prefix below `.analysis/`; do not repeat these flags as a one-byte fix.

One thirteen-TU canonical context now covers exact factory, frontier update
and exact draw. It adds real ZunTimer, AnmDraw and AnmWave3 source; all retain
/GL and their recorded support profiles. Only affected source was cold-built;
no shared implementation changed. Future mesh edits reach this thirteen-TU
context plus its original eight-TU context: five owners / twenty-one TUs.
Totals become 1529 exact functions / 121093B, including 1494 authored functions
/ 119698B, with 1651 source mappings and 121 authored frontiers. The existing
initializer and no-op callbacks receive no duplicate credit.

## 2026-12-01: shared ring callbacks and the line-renderer call interface

The original Japanese TH128 v1.00a ring effects share a 0xD8-byte state:
sixteen XY points at +0, sixteen DWORD colors at +0x80, angle at +0xC0
and ZunTimer at +0xC4. The complete 396B update at 0x00412970 returns one
at age 16; on a changed timer it saturating-subtracts 16 from existing point
alphas, adds a random polar step to the previous point and wraps a random
angle offset. The draw entry at 0x00412B00 applies VM state and submits the
current point count. Both red and green table entries reference these callbacks.
Evidence: [update review](../.analysis/scene-effect-ring-update-review.txt),
[44B explicit draw span](../.analysis/scene-effect-ring-draw-review.txt),
[polar helper](../.analysis/scene-effect-ring-polar-review.txt), and
[464B renderer review](../.analysis/scene-ring-polyline-review.txt), each with
its same-stem producer log. No reviewed owner has external interior references.

The attested [constant read](../.analysis/scene-ring-constants.txt) fixes radius
as `8*r + 8`, pi as double(float(pi)) = 3.1415927410125732421875, and the low
speed threshold as double(float(0.99)) = 0.9900000095367431640625. The angular
offset divides by double 10. The first private draft incorrectly assumed radius
`2*r + 2`, full double pi and full double 0.99; normalized instruction comparisons
hid those literal differences. The maintained ring source corrects them. Address
replay establishes code linkage, not ownership or correctness of the separately
linked constant data. In particular the existing AngleMath.cpp full-double pi
literal differs from the now-read target data at 0x004A6580; its prior code-only
exact result does not establish that literal's data closure. Keep that separate
from the new ring literals and from any future native-product claim.

Pinned VC10 RTM /GL measurements distinguish a real ABI/source-shape issue.
The old Aw3AnmManager::DrawPolyLine draft retains stack parameters and an
indexed loop; it is not a complete reconstruction of 0x00462B90. A free C++
renderer with pointer increments recovers the target's four-point loop unroll.
Submitting `--count` line primitives and then advancing by `count + 1` vertices
lets LTCG naturally promote count to EAX while points/colors use ECX/EDX. No
register annotations, invented clobbers or assembly are involved. A read-only
count stays on the stack; explicit fastcall still leaves the third parameter
on the stack. Changing only the buffer-check expression does not fix that.
The caller then reaches 44B and zero normalized instruction differences.

The renderer itself remains a frontier despite reaching the target's 464B:
its frame is eight rather than twelve bytes, manager/count register allocation
differs, and it recomputes the final cursor increment rather than retaining the
target's byte count. Retaining an explicit pre-decrement byte count instead
restores the stack-passed count and loses the exact caller shape. Same-stem
private logs under `.analysis/scene-ring-effect-` are `first-build`, `second-build`,
`small-build`, `renderer-build`, `cdecl-build`, `buffer-build`, `count-build` and
`byte-count-build`; they are diagnostics, not exact receipts. Early private
sources/scripts predate the final merged module and are not current build commands.

The natural polar leaf uses cos/sin and emits 34B rather than the target's 32B
FSINCOS owner. That also prevents the update from reusing the target's preserved
ECX point pointer. The update additionally differs in its timer comparison copy
and slow-speed x87 addition order. Keep both as whole-owner frontiers; no inline
assembly, volatile access or inert byte adjustment is justified.

The new canonical SceneRingEffect context has seventeen real /GL TUs. It retains
the existing effect/mesh consumers to preserve their observed private renderer
call context, plus real RNG and angle providers. No shared implementation or
existing canonical recipe changed. Ring source/header/probe edits need only its
four selectors; changing mesh/effect inputs also reaches this new consumer.

The corrected cold build is [scene-ring-corrected-canonical-build.log](../.analysis/scene-ring-corrected-canonical-build.log).
The [draw result](../.analysis/scene-ring-draw-canonical.result.json) accepts the
complete 44B primary-TU PDB contribution and all three fields with zero differences.
Update 394/396B and polar 34/32B are rejected at the complete-extent gate; line draw
464/464B is rejected because its exhaustive field offsets differ. Results are
`scene-ring-{update,polar,line}-canonical.result.json`; complete owner metadata is
`scene-ring-canonical-owners.json`, and renderer fields are retained separately in
`scene-ring-line-canonical-fields.json`. No frontier gains exact credit.
Totals become 1530 exact functions / 121137B, including 1495 authored functions /
119742B, with 1655 source mappings and 124 authored frontiers. No full replay or
Oracle infrastructure change was needed.

## 2026-12-01: ring parameter order exclusion and Ending initialization

The ring line renderer's count-first signature does not solve its retained-byte-count
problem under pinned VC10 RTM /GL. With natural primitive-count decrement it still
emits 464B and preserves the 44B caller; retaining byte count again produces a
466B renderer and a 48B caller. Evidence: `.analysis/scene-ring-count-first.log`
and `scene-ring-count-first-bytes.log`. Those private experiments reused verified
canonical support objects, changed no compiler profile and left maintained ring
source/recipes untouched. Do not repeat parameter ordering as the missing lifetime
fix. No new ring exact credit is claimed.

The original Japanese TH128 v1.00a Ending owner initializer is the full 521B
0x004131D0..0x004133D8, with one stack owner argument and an int status result.
It allocates two 0x24-byte ChainElem values, enables flags 0/1, registers calc at
priority 32 and draw at 59, and stores them at owner +8/+0xC. The GUI resource at
+0x1C894 lazily creates script 22, layer 23, at (480,392,0), writing its AnmId at
+0x1C89C. A six-entry script-path table starts at 0x004B1E68. The selected ending
indexes completion bytes at persistent state +0x337E: a previously zero byte sets
owner +0x20 bit 0; persistent bit 0 is always set, and mode zero also sets bit 4.
It loads the selected script, logs the verified damaged-data message on failure,
or constructs a 0xF0 state from the loaded blob plus its DWORD offset at +4.
Evidence: [owner review](../.analysis/ending-owner-constructor-review.txt) and
[constants/table read](../.analysis/ending-init-constants.txt), with producer logs.
This is initialization, despite the older private evidence filename saying constructor.

The 50B callback at 0x004136E0 tests mode at 0x004B4D28. Positive mode requests
next scene 2 or 16 according to supervisor bit 0x2000 and returns one; otherwise
it forwards context ECX to the owner's private EDI Calc receiver. The complete
116B Calc at 0x00413650 calls script advance, increments its real embedded timer
at state +4, increments owner +0x24, and may return six for skip input on frames
not divisible by twelve. Script completion requests the same next scene.
Evidence: [callback span](../.analysis/ending-calc-callback-span.txt) and
[Calc review](../.analysis/ending-owner-calc-review.txt). Both have no external
interior references. Existing EndingMeshHelpers.cpp has an older unmapped Calc
shape with an opaque timer call; the new typed view uses real ZunTimer code so its
private call interface is measured rather than declared to fit.

Compiler measurements keep the whole owners separate. The first initializer was
537B; an AnmId reference plus named resource result recovers the target's retained
GUI handle address/stack result and reduces it to 522B. Completion-byte address
scheduling, GUI register choice and the script-state construction call still differ.
The target's 714B constructor at 0x00413730 takes receiver and script on the stack
and ends RET 8; a declaration alone emits normal C++ ECX-thiscall in the caller.
Keep the natural constructor declaration and reconstruct its real /GL provider;
a calling-convention keyword on the declaration did not change its emitted QAE
identity. No fabricated constructor ABI or helper body is retained.

The [complete constructor review](../.analysis/ending-script-constructor-review.txt)
shows three timer construction masks, a ThreadInf-compatible member vtable write
at state +0xD0 followed by memset of the entire 0xF0 object, five VM creations for
scripts 68..72 (the earlier stride hypothesis is corrected below),
three separate ID resolutions per VM, and timer resets. Do not repair the observed
vtable clearing or fold the repeated resolutions based on an adjacent-game guess.
At that checkpoint the constructor was declaration-only, not a maintained body
or exact mapping. The later construction section below records its maintained body.

Private logs are `.analysis/ending-initialize-{first,reference,early-guard,status-local}-build.log`.
The original positive guard gives 114B Calc with shared returns; a ternary gives
117B arithmetic selection, an early completion guard gives 116B with the completion
block before the update block, and a result local gives 123B. The early guard is
retained as natural source with an explicit block-layout frontier. The callback
remains 50B with zero normalized differences in these contexts. No profile changes
or new barriers were used. The existing constant-one draw callback at 0x00413720
has independent exact credit already; its new logical callback view adds none.

The final [ten-TU cold build](../.analysis/ending-initialize-canonical-build.log)
uses real Chain, ANM manager/resource/VM, GameErrorContext and ZunTimer providers;
it excludes the unused mesh probe and EndingMeshHelpers implementation from the
private first build. No shared implementation changed. The
[50B callback result](../.analysis/ending-initialize-callback-canonical.result.json)
passes all four fields with zero differences. The initializer's 522/521B extent
is rejected, and the 116/116B Calc is rejected for exhaustive field offsets because
its completion block precedes the update block. Their results are
`ending-initialize-{owner,calc}-canonical.result.json`; complete owner metadata and
Calc fields are `ending-initialize-canonical-owners.json` and
`ending-initialize-calc-canonical-fields.json`. They add no exact credit.
Totals become 1531 exact functions / 121187B, including 1496 authored functions /
119792B, with 1658 source mappings and 126 authored frontiers. Only the new context
was cold-built; prose/knowledge changes need diff review alone.

## 2026-12-01: complete Ending state constructor and inlined EH provenance

The original Japanese TH128 v1.00a state constructor at 0x00413730 now has a
complete natural C++ body in EndingInitialization.cpp. Pinned VC10 RTM /GL produces
its full 714B contribution. All eighteen address fields replay, including the
owner-qualified EH address, real ThreadInf vtable, supervisor field addends and
real allocation/script/registration call identities. Four ordinary bytes remain
at offsets 278..281: target copies the returned ID from ESI into ECX before storing
the slot; candidate stores the slot and reloads ECX from it. This remains a frontier,
not exact. No padding, clobbers, assembly or incorrect ABI is introduced.

The +0xD0 subobject is represented by the real ThreadInf member, followed by an
unknown DWORD at +0xEC. The exact ThreadInf constructor/vtable and Stop mappings,
and [member review](../.analysis/ending-state-member-review.txt), support this
physical view; the original type name remains unknown. Earlier prose calling it
a base vtable was a hypothesis. Its construction precedes whole-object memset,
which overwrites that vtable; preserve the observed order.

The target instruction at 0x00413802 is ADD EBX,0x44 after loading loop index i.
Scripts are **68+i**, not i*68. The first private 754B draft and earlier prose
misread that as a stride. No such body was credited. The maintained body corrects
it, retains five VM creations, resolves each ID three times, writes bytes at
+0x4D0/+0x4D1 and state bit 0x10, then resets all three timers and sets flags/color.
The inline creation adapter preserves resource evaluation before entering critical
section 9 and captures the returned AnmId before leaving it. A single manager
snapshot per VM preserves the target's lookup context across the three resolutions.
The shared ANM and ThreadInf source implementations are unchanged.

A real /GL constructor provider naturally recovers its two-stack-argument interface
and RET 8. The owner initializer consequently improves from 522B to 521B. Its GUI
register/completion-byte scheduling still differs, so equal size grants no credit.
The existing 50B callback continues to pass; Calc retains its block-layout frontier.

EH provenance is visible in target metadata. Attested
[handler bytes](../.analysis/ending-state-eh-handler-bytes.txt) lead to FuncInfo at
0x004AE17C; its [nine-DWORD descriptor](../.analysis/ending-state-eh-info-bytes.txt)
ends in one. A caller built /EHsc with ThreadInf built under the older default
support profile gives a descriptor ending zero and a 717B constructor with an
extra normal-exit state write. Building the real inlined ThreadInf provider /EHsc
recovers descriptor one and removes that three-byte write. This refines only the
new consumer's support profile; standalone ThreadInf's 21B constructor cannot by
itself distinguish that inlined EH requirement. Do not propagate the choice to
unrelated contexts merely because their standalone bytes match.

Removing /EHsc from the primary is a rejected measurement: constructor shrinks to
678B and initializer to 484B by losing the target EH registration. The retained
primary keeps /EHsc and /GL. The EH handler code and separately owned descriptor
are analysis evidence here, not newly credited exact contributions.

Private evidence is `.analysis/ending-state-construction-{first,find-return,
capture-id,manager-snapshot,value-order,first-value,default-eh,thread-eh,
scalar-lookup,raw-id}.log`.
Forward-return lookup bodies recover control flow; explicit returned-ID capture
recovers the pre-unlock value; manager snapshot reduces 737B to 717B; provider EH
recovers 714B. An explicit first lookup from the named result changes register
allocation unfavorably. Scalar IDs/lookup parameters give the same residual four
bytes, so the maintained state keeps its existing AnmId array view. Do not repeat
these as arbitrary source-spelling or profile searches.

The [same-primary-object control](../.analysis/ending-state-thread-default-control.log)
relinks one verified canonical primary object with only ThreadInf recompiled under
its default EH profile. Its [report](../.analysis/ending-state-thread-eh-control.json)
records the shared object SHA-256, 717B/descriptor-zero versus 714B/descriptor-one.
This isolates provider EH provenance from source spelling and caller compilation.
The final eleven-TU canonical context declares /EHsc for ThreadInf while keeping
all prior providers' profiles. Source/header changes affect all four Ending owners;
no other context or shared source body changed.

Final producer: [ending-state-final-canonical-build.log](../.analysis/ending-state-final-canonical-build.log).
The [constructor result](../.analysis/ending-state-final-ending-script-state-constructor.json)
accepts complete PDB ownership and all eighteen fields, then reports exactly four
ordinary-byte differences at 278..281. The
[existing callback](../.analysis/ending-state-final-ending-owner-calc-callback.json)
remains exact over 50B/four fields. Initializer 521/521B and Calc 116/116B reject
at exhaustive-field placement; their complete contributions and the constructor
are in `ending-state-final-owners.json`. No new match row is added. Exact totals
remain 1531 functions / 121187B (authored 1496 / 119792B); the new maintained body
raises source mappings to 1659 and authored frontiers to 127. The native product
remains unlinked and unvalidated.

## 2026-12-01: Ending script dispatch and image-loading owners

The original Japanese TH128 v1.00a Ending interpreter at 0x00413A20 now has a
complete natural C++ implementation in EndingScript.cpp. Pinned VC10 RTM /GL
emits a 1696B contribution, matching the full target extent; it remains a frontier
because address-field positions and ordinary instructions differ. The adjacent
82B global-state loader and 76B state-argument loader pass their complete canonical
comparisons, with four and three fields respectively. These claims cover code
owners, not a linked native game or runtime validation.

The interpreter owns 1624B of code/alignment at 0x00413A20..0x00414077 and all
18 DWORD jump-table entries at 0x00414078..0x004140BF. Ghidra's 1621B function
boundary omits the three-byte alignment and table. Its eighteen apparent external
interior references all originate in that owned table; they are local bindings,
not independent entries. Evidence: [full disassembly](../.analysis/ending-script-run-disassembly.txt),
[code span](../.analysis/ending-script-run-code-span.txt), and
[table/string/float reads](../.analysis/ending-script-run-table-and-constants.txt).
The new recipe declares all 88 fields, including table base and eighteen local
entries; it does not hide the DWORD table behind a data span.

The extended 0xF0 physical view identifies the image filename at +0x70, four
resource pointers at +0x80, sixteen image VM IDs at +0x90 and the image slot at
+0xEC. Header frame/opcode/payload-size are a ushort and two bytes. These are
physical views, not proof of original class/TU names. Async flag 4 returns zero
without advancing timers. Opcode 7 starts loading and also returns without a
script-timer increment. Opcode 12 deletes text VMs, loads the next file, zeroes all
0xF0 bytes, resets three timers and continues at the new cursor without skipping
its first instruction. Opcode 0 returns minus one.

Text clearing passes a single space, not an empty string. Capture the resolved
text VM before decrypting its format; this recovers target loads/lifetimes. Keep
four separately scoped AnmId results for opcode 8 and difficulty cases 15/16/17,
and preserve the post-creation cursor/index reloads. Wait cases 5/6 use unsigned
20-frame hold comparisons and signed remainder by six. Case 5's negative argument
resets the wait timer to 999 each visit; case 6 instead clears the line and global
0x004D2AD4 when it completes. Timer thresholds are the observed widened float
0.9900000095367431640625 and float 1.01; [constant reads](../.analysis/ending-script-timer-and-pause-constants.txt)
also confirm double 1.0 and pause coordinates 480/392. The slow increment rounds
the float sum before the CRT conversion.

The [82B entry](../.analysis/ending-image-thread-span.txt) ignores the supplied
context and reads the global owner's state. The [76B companion](../.analysis/ending-image-thread-review.txt)
reads its state in EAX and has no observed callers. Both preload slot 32+index,
store the returned resource using the reloaded index, clear async flag 4, interrupt
the captured GUI VM with one and clear its ID. The worker is declared with its
observed zero-argument RET ABI; the call site explicitly casts its address to
ThreadInf's single-argument callback type. Do not falsely give the worker RET 4.
[ThreadInf Start](../.analysis/ending-thread-start-review.txt) forwards routine and
argument to the target CRT. [CRT startup](../.analysis/ending-thread-crt-startup-review.txt)
pushes that argument, calls the routine, then passes EAX directly to endthreadex.
[CRT exit](../.analysis/ending-thread-crt-exit-review.txt) calls ExitThread. This
explains the normal machine path despite the callback type mismatch; it does not
establish portable C++ callback compatibility or validate game execution.

The first private interpreter was 1560/1696B; a named text VM and case ordering
recovered control flow and separate results, giving 1576B. A large inline-marked
reset wrapper still remained outlined. Expanding its one use directly and
preserving full BGM interfaces gives 1696B. Real ScreenEffect Start and dynamic
Chain priority consumers recover EDI as draw priority, rather than accidentally
specializing its interface. The 24-TU context retains each existing provider's
profile, including default /O2 for EnemyEclHelpers/EndingMeshHelpers/SoundManager
and /EHsc for the existing EndingInitialization/ThreadInf providers. No shared
source implementation changes. Private logs are `ending-script-{first,ordered,
expanded-context,instruction-view}-build.log` under `.analysis/`. An explicit
current-instruction local and reversing the slow-add source operands did not
improve the emitted interpreter and were not adopted.

The complete same-size interpreter still rejects at exhaustive field placement;
its first differing field offset is 610 versus target 609. Dispatch uses EAX for
the cursor and ECX for opcode instead of the target's reverse assignment; waiting
retains a count in EDX instead of EDI, case 6's SFX block is laid out differently,
and reset flag/x87 load scheduling remain. Do not mistake equal extent or a
normalized diagnostic for exactness. Final canonical results are
`ending-script-canonical-{ending-script-run,ending-image-load-thread,ending-image-load}.json`;
producer is [ending-script-canonical-build.log](../.analysis/ending-script-canonical-build.log).
Only this new context was cold-built, and only its three primary owners compared.

Two further constructor hypotheses were rejected independently before this work:
moving the manager snapshot before the ID-slot store retained 714B but worsened
register allocation (22 normalized instruction differences); typed mode-byte
fields without a shared snapshot gave 734B and three manager reloads. Logs are
`ending-id-{before-store,typed-mode-view}.log`. Existing constructor/callback
sources and receipts are unchanged; the constructor remains a four-byte frontier.

The two new exact owners add 158B: totals are 1533 functions / 121345B, including
1498 authored functions / 119950B. The three new source mappings give 1662 mappings
and 128 authored frontiers. Generated progress remains ledger-derived.

## 2026-12-01: observed tick wrapper recovers exact Ending Calc

For original Japanese TH128 v1.00a and pinned VC10 RTM /GL, preserving the observed
script/timer wrapper recovers the complete 116B EndingOwner::Calc at 0x00413650.
All five fields replay and all ordinary bytes agree. Its shared inline sequence
also has a complete 32B standalone owner at 0x00413A00, with two exact call fields.
The additional global image-loading copy at 0x00413110 is exact over 82B/four
fields. Three new rows add 230B; this does not close the 1696B interpreter frontier
or validate a native game product.

The [32B target span](../.analysis/ending-state-cleanup-wrapper-span.txt) executes
AdvanceEndingScript on the captured state, returns **one** on script completion,
otherwise increments the state's first timer and returns zero. It has no observed
incoming/interior references. Its body appears inline at the beginning of the
116B owner Calc. The maintained TickEndingState API and shared inline
implementation preserve that source structure. The owner then increments its
frame counter, reloads its current state flags, applies the twelve-frame skip
condition and selects the completion scene. The direct comparison form previously
emitted completion before update; retaining this real helper restores the target's
update-first layout naturally, without changing flags, compiler options or ABI.
The original class/TU names remain unproved.

The [82B copy](../.analysis/ending-loading-entry-span.txt) is CC-delimited and has
no observed incoming/interior references. It reads global Ending state and has the
same complete behavior as the already exact worker at 0x004140C0, including
PreloadAnm, async-flag clear and captured GUI VM interrupt/ID clear. It is maintained
as LoadEndingImageFromGlobal; /OPT:NOICF retains its independent public contribution.
Why the original retains both copies is unknown. No new target code or data is
embedded, and neither unused owner proves a reachable runtime path.

The [hold-frame callee review](../.analysis/ending-wait-hold-callee-review.txt)
confirms 0x004141A0 has exactly four calls, all inside the interpreter. Its 26B body
uses ECX for bit index and EAX for mask/result and preserves EDX. The real provider
in the current context emits the same instructions, so the interpreter's EDX
versus EDI wait-count choice is not explained by a missing target EDX clobber.
Duplicating case 6 cleanup had no code effect. Moving the identical real hold
function into the primary TU, omitting the separate provider, also left the
interpreter at 1696B with the same fields and code differences; the hold function
remained 26B. These private variants were not adopted. Do not change calling
conventions or invent clobbers to make this caller fit.

Private experiments: `.analysis/ending-script-{duplicate-clear,local-hold}.log`,
`ending-script-{baseline,local-hold}-code-diff.txt`, and
[successful tick diagnostic](../.analysis/ending-inline-tick.log).
The code-only diagnostic excludes the already reviewed 72B relocated table from
instruction alignment to avoid false decoded instructions; it still reports the
whole 1696B owner and all 88 fields. It is not an acceptance lane.

The new source/header edits reach exactly the existing eleven-TU initialization
context and the 24-TU script context. Both were cold-built once and all nine primary
owners compared. Final producer is
[ending-inline-tick-canonical-build.log](../.analysis/ending-inline-tick-canonical-build.log);
results are `.analysis/ending-inline-tick-canonical-UNIT.json` for initialization,
Calc, callback, constructor, tick, interpreter and three image loaders. The 50B
callback and previous 82B/76B image loaders remain exact. The initializer remains
521/521B with field-placement rejection, constructor remains 714/714B with four
ordinary differences, and interpreter remains 1696/1696B with field-placement
rejection. Exact additions require the full receipts/comparisons, not the private
normalized diagnostic.

The reviewed global destruction entry at 0x00413630 remains unmapped. Its 27B
body snapshots the global owner in EBX, calls the destructor at 0x004133E0 and
deletes the captured pointer, with two call sites inside 0x004358E0. Before using
the older EndingIceWave context for new lifecycle credit, replace its synthetic
GetTickCount-based support implementations with real providers. This checkpoint
uses none of those synthetic bodies and changes no historical result.

## 2026-12-01: replace synthetic Ending lifetime credit with real providers

Original Japanese TH128 v1.00a / pinned VC10 RTM /GL now has a real-provider
EndingLifetime context. The complete state destructor at 0x00412FC0 remains exact
178B/four fields, and the newly mapped global destroy entry at 0x00413630 is exact
27B/three fields. The complete owner destructor at 0x004133E0 replays all 37 fields
but differs at four ordinary bytes, so its former 417B exact row is retired.
Counts are 1536 exact functions / 121185B (authored 1501 / 119790B), 1665 source
mappings and 128 authored frontiers: adding 27B while withdrawing 417B lowers
accepted bytes by 390. Historical reports and source/probes are preserved.

This corrects evidence quality, not a target change. The former CleanBatchK probe
implements CbkThreadBase::Reset with GetTickCount calls and volatile sink writes;
the EndingIceWave probe similarly synthesizes the state destructor and resource
release provider. Those bodies do not implement the target callees and cannot
supply new natural-source exactness evidence. The two canonical unit IDs
`cbk-ending-sub-dtor` and `eiw-ending-dtor` now select EndingLifetime.cpp and real
providers. The 178B owner passes again with real ThreadInf and ANM types; the 417B
claim is replaced with an explicit source frontier. No old result is edited into
a pass, and no duplicate exact credit is added for renamed physical views.

[Complete target review](../.analysis/ending-lifetime-full-review.txt) covers the
178B and 417B destructors, 27B destroy entry and 125B Chain cut. Each of the three
lifetime functions owns a contiguous span, has no external interior references
and has reviewed neighbors. The state destructor first calls ThreadInf::Stop, captures
one ANM manager, marks five found VM trees for deletion and clears every ID. The
implicit real ThreadInf member destructor then writes its real vtable and calls
Stop again. The maintained 0xF0 state includes the full 0x1C ThreadInf member at
+0xD0 and final DWORD at +0xEC; the original class/TU names remain unknown.

Owner cleanup snapshots each Chain receiver before its element-null test, enters
critical section zero conditionally, cuts the element and leaves the section.
It deletes the state, releases ANM slots 32/33/34/35 with a fresh manager snapshot
for each slot, frees the script file and clears the owner/auxiliary globals. The
first ANM manager snapshot precedes the state-pointer clear in the target; keeping
that lifetime recovers the corresponding instruction order. The destroy entry
captures the owner once, explicitly calls its destructor and deallocates that
captured pointer after the destructor clears the global. This gives 27B; the
initial direct delete form gave 31B with an extra ESI save/copy/restore.

The initial real Chain::CutImpl context permuted its private argument registers.
The maintained context uses the existing real CbcChainCut body and its declared
fastcall API, with no synthetic provider or volatile function-pointer constraint.
LTCG still privately permutes it here: target passes chain in ECX and element in
EDX, while this linked family uses element in ECX and chain in EDX. The 417B
caller therefore differs in the four ModRM bytes at 45/47/125/127. Every other
byte and all 37 fields replay. The target cut review identifies 29 caller
functions; original TU partition, full caller context and normal-COFF/LTCG
ownership remain unresolved. Do not invent clobbers, function-address escapes or
calling-convention changes to remove those four differences.

Private diagnostics are `.analysis/ending-lifetime-{first,real-chain}.log`.
Canonical producer: [ending-lifetime-canonical-build.log](../.analysis/ending-lifetime-canonical-build.log).
Final results are `.analysis/ending-lifetime-canonical-UNIT.json` for the three
selectors, with complete metadata in `ending-lifetime-canonical-owners.json`.
This is one twelve-TU context using real ANM manager/resource/VM/script, ThreadInf,
Chain and CleanBatchC sources, retaining their established profiles. Only this
new affected scope was cold-built. No existing shared source/header or old
probe implementation changed, so unrelated contexts were not cold-replayed.
The old initialization/script exact owners and frontiers are unaffected. Native
product/type unification and runtime validation remain later work.

## 2026-12-01: reviewed Chain cut ABI and exact dispatch consolidation

For Japanese TH128 v1.00a / pinned VC10 RTM /GL, the 417B Ending owner destructor
now passes all 37 fields and every ordinary byte under the independently reviewed
Chain cut interface. This replaces the retired synthetic-context claim with a
fresh scoped result. State destructor 178B/four fields and global destroy
27B/three fields also pass. Source and compiler switches are unchanged. The
original full-provider family still differs in four bytes; its shared linked
closure and original TU/COFF/LTCG ownership remain unproved.

The [runtime caller review](../.analysis/chain-runtime-callers-review.txt) confirms
ECX-chain/EDX-element at the standalone Cut wrapper (0x00468680), Calc and Draw.
The earlier complete cut review lists 29 callers and independently decodes all
125B of the callee. This is the same real CbcChainCut declaration already used
by the exact 601B Scene owner at 0x00403710. Its reviewed interface can be retained
as an independently owned routine; forcing its implementation into every caller's
LTCG family is not established by target evidence.

The [same-primary-object control](../.analysis/ending-lifetime-abi-boundary.log)
relinks the unchanged authenticated EndingLifetime primary object with only the
separate CbcChainCut implementation outside that link. The existing target-reviewed
fastcall declaration retains the observed interface. No new signature, source
shim, function-address escape, clobber or compiler switch is introduced. Other
real ThreadInf/ANM/Chain providers remain. The canonical caller context cold-builds
all eleven TUs; CbcChainCut has its own existing source/owner. Its unresolved
binding is the Oracle's ordinary symbolic data anchor in a non-runnable image,
not a substitute function implementation.

| Ending owner context | Complete size | Replayed fields | Ordinary differences |
| --- | ---: | ---: | ---: |
| Full CbcChainCut provider linked into the family | 417B | 37 | 45/47/125/127 |
| Independently reviewed Chain cut interface | 417B | 37 | zero |

The original twelve-TU output at `build/match-linked/EndingLifetime` remains
untouched. `.analysis/ending-lifetime-full-provider-context.json` retains its
contract and primary-object identity; its receipt and object identity were
verified after the new comparisons. The new canonical output is separately
`build/match-linked/EndingLifetimeBoundary`. Neither result is rewritten or used
to assert a runnable shared product. The source-level target interfaces and
complete code-owner comparisons are the claims here.

The same target review found an actual behavioral divergence in ChainWave's
previously unmapped Calc copy: on callback result 2 it retried after the pause
check. Target 0x004683BE branches to 0x00468364, which rechecks pauseFlag first.
The corrected natural source places the retry label before that check, preserving
onUnreg handling if the callback sets pauseFlag. Status 6 still restarts the
traversal, and callback/locking/count behavior is retained. The existing TH128-local
LowCallWaveA source supplied a source hypothesis; the complete TH128 comparison
settles the migrated body.

Calc now passes over all 332B/27 fields in ChainWave.cpp, alongside unchanged
Draw 284B/25 fields, CutList 105B/nine fields and Cut 79B/nine fields. These four
owners total 800B. The former `lcw_run_calc_chain` unit ID and address retain one
credit row, now mapped to CwChain::RunCalcChain; the older source/probe remain.
Calc owns its 293B code, three alignment bytes and nine DWORD table entries at
0x00468438..0x0046845B. All nine apparent Ghidra external interior references
originate in that owned table. [Table read](../.analysis/chain-calc-dispatch-table.txt)
and the complete local relocation replay preserve every entry. Linear diagnostic
decoding of table DWORDs produces false instructions; that diagnostic is not an
acceptance score. Draw's complete table remains included as well.

Cold producers are `.analysis/ending-lifetime-boundary-canonical-build.log` and
`chain-dispatch-repair-canonical-build.log`. Final seven results are
`.analysis/chain-boundary-canonical-UNIT.json`, with complete owner/field metadata
in `chain-boundary-canonical-owners.json`. All seven pass over 1422B. Only the two
affected contexts (eleven and two TUs) were rebuilt; no shared Chain.cpp/header
was changed and no unrelated replay ran. Counts become 1537 exact functions /
121602B (authored 1502 / 120207B), 1665 mappings and 127 authored frontiers. The
417B addition is newly proved caller-owner credit, not restoration of the old
synthetic evidence. Runtime and product closure remain outstanding.

## Large ANM interpreter: full owner, operand order and literal identity (2026-12-01)

The 13,604B `AnmVm::Update` owner at `0x00459D90` is still a frontier.
For original Japanese TH128 v1.00a and VC10 RTM `/O2 /Ob1 /Oy- /GL`,
its canonical recipe now declares all **436 target address fields**:
286 external REL32 calls and 150 DIR32 fields, including the two dispatch
roots and every one of the 120 local DWORD destinations. The first table
is `0x0045D0D4+464` (opcodes -1..114); the second is `0x0045D2A4+16`
(view modes 0..3). Code, internal alignment and both tables remain one
complete owner, ending at `0x0045D2B3`. An equal function size never proved
these bindings. Full target review/code:
`.analysis/anm-update-large-target-{review,code}.txt`;
[recipe](../config/match-units.toml), [source](../src/AnmVmScript.cpp).

The main source now follows two concrete target ordering constraints:
opcode 40 keeps UI/world limit resolution and RNG calls in separate paths,
then shares the destination-address resolution/store at `0x0045C279`;
opcode 47 resolves its destination at `0x0045C45F` before calling AddAngles
at `0x0045C47C`. All four resolver call counts are now correct: integer
value 82, float value 93, integer address 13 and float address 12.
The previous source had 14 integer-address and 11 float-address calls.
The frame update reloads `g_TimeScale` at its observed call boundaries.
The artificial shared scratch union is replaced by independent view corners
and typed interpolation temporaries; consumers use the helpers' returned
result pointers. The target's view-mode switch falls through to normalization
without the old invented `cornersValid` guard. Volatile cursor/state/geometry
scheduling hints are removed from this owner.

Two literal identities change actual behavior and are independently checked
against their cold-linked source constants:

| Use | Target address / binary64 bits | Source meaning |
| --- | --- | --- |
| Mode-9 angular step | `0x004A6578`, `401921fb60000000` | Widen binary32 two-pi (`6.283185482025146484375f`), then divide by a float-rounded segment count. The old full-precision binary64 two-pi was wrong. |
| Timer lower threshold | `0x004A6698`, `3fefae1480000000` | Widen `0.99f`; equality takes the scaled path. The old binary64 `0.99` (`3fefae147ae147ae`) would admit the binary32 boundary value into the increment path. |

Attested data reads: `.analysis/anm-update-large-constants.txt`.
Complete cold observations, including candidate fields, call identities and
literal bytes: `.analysis/anm-update-large-complete-observations.json`.
The fresh 16-TU cold producer is `.analysis/anm-update-large-final-cold-build.log`.
The candidate is **13,628B**, frame `0xCC` versus target `0xEC`, with 432
fields (283 REL32 / 149 DIR32) versus 436. The strict Oracle rejects the full
PDB extent: `.analysis/anm-update-large-canonical.err`. It has four rather
than two cookie-check calls, and folds target child/RNG/binding/allocation
sites (4/5, 3/4, 1/2 and 1/3 respectively). The two zero-double geometry
references are absent and there is one extra game-speed reference.
These observations grant no exact credit. Original source/TU ownership and
remaining aggregate lifetimes are still open; do not restore volatile hints
to recover the old 13,604B length.

A natural shared-exit-label trial improved the opening branch layout but
expanded the complete owner to 13,992B, retaining the wrong cursor/frame
choices. It was rejected, not retained:
`.analysis/anm-update-large-exit-edges-{relink.log,diff.txt}`.
The final comparison also retains the separately compiled normal-COFF ANM
update wrapper; its original ownership/alignment is not settled by this work.

The literal review invalidates three historical symbolic claims:
`zun-timer-add` (97B), `zun-timer-increment` (88B), and
`zc2-fade-on-calc` (193B) declared `__real@3fefae147ae147ae` at
`0x004A6698`. Their sources still need repair; the old result files are left
intact and these recipes are now frontiers. The main interpreter's local
threshold is corrected without changing the shared timer implementations.

The same call-identity review places the pinned VC10 `_atan_.obj` section
uniquely at `0x0048FBA0`, with `__CIatan` at `0x0048FBE0`; `_acos_.obj`
places `__CIacos` at `0x0048FF60`. Thus the old 21B `SaSinF` recipe's
`__CIsin -> 0x0048FBE0` binding is wrong. That exact claim is also withdrawn;
its compiler-generated origin remains excluded. Bounded CRT observation:
`.analysis/anm-update-large-crt-calls.txt`. Do not relabel a source sine call
as target atan merely to reproduce call bytes. These four withdrawals total
399B; they do not revoke independently compared callers of the timer API.

The shared script source affects 105 retained exact owners across 29 existing
link contexts. All 105 complete cold comparisons passed. Their bounded replay is recorded in
`.analysis/anm-update-large-affected-replay.log`; the selected owners are
`.analysis/anm-update-large-affected-units.json`. No full-game replay is needed.

## Distinct large ECL dispatchers (2026-12-01)

The next large ECL targets are separate owners, not alternate boundaries for
one interpreter. Direct hash-attested review:
`.analysis/ecl-large-functions-target-review.txt`.

- `0x0046E100..0x0046FE1C`, **7,453B**, is the generic context runner:
  receiver EBX, one stack delta-time argument, frame `0x130`, opcodes 0..92.
  It owns a 64-entry DWORD table at `0x0046FCC0` and a 93-byte dispatch table
  at `0x0046FDC0`. The only observed direct caller is `0x0046FE20` (163B).
  The existing `EclRunContext::Run` draft belongs here. Its old probe contains
  synthetic provider bodies and must not supply a new exact proof.
- `0x00417FF0..0x0041C94F`, **18,784B**, is the enemy extension-command
  dispatcher: incoming receiver ECX, VM pointer at owner+`0x3F7C`, active
  context+4, current instruction+4, opcode at instruction+4. It subtracts
  `0x100` and accepts a range of 360 opcode values, then uses a 155-entry
  DWORD table plus a 360-byte selector table. Two additional five-entry
  tables belong to the same owner. Its frame is `0x470` with a real EH
  handler reference at `0x004998AE`. The sole observed caller is the 11B
  wrapper at `0x00417FE0`. The generic context runner's draft does not
  reconstruct this large game-command body.

Only the generic runner now has a maintained source-present frontier mapping
(`ecl-run-main`); the enemy extension body remains unmapped. These observations
supply no exact or native-product credit.

The clean generic-runner context uses a minimal caller of real `RunAllContexts`
and compiles the maintained runner, [ECL math providers](../src/EclRunMath.cpp)
and existing timer implementation. It uses the previously registered ECL
`/O2 /Oy- /Gy /MT /GL` profile, retaining the timer provider's measured `/Ob1`
profile. It does not include the old synthetic probe. The three existing ECL
getter/push recipes now share this context; only `ecl-run-get-int-arg` had an
accepted match before this work. The 48B pointer getter and 74B push were
frontiers, not additional accepted claims.

Full runner/caller code: `.analysis/ecl-main-large-target-code.txt`.
Provider target review: `.analysis/ecl-main-large-provider-review.txt`.
Independent angle-constant reads: `.analysis/ecl-main-large-angle-constants.txt`.
The target runner has 114 direct external call fields, two local dispatch roots,
64 local DWORD entries and a 93-byte raw selector table. The complete canonical
comparison must keep that last byte table as an owned `data_spans` region.

The interrupted draft's swapped math operations were rejected: opcode 80
calls `__CIcos` at `0x004902C0`; opcode 88 calls `__CIsqrt` at `0x00490090`.
The original three dirty files are preserved under
`.analysis/pending/ecl-large-20261201/`. Continued source work retains the
observed stdcall rotation boundary and uses an 8B two-dimensional vector view
for the target's paired X/Y temporaries. Original high-level type identity
remains provisional. For opcodes 86 and 89, destination resolution precedes
the final square-sum/angle-difference computation. Opcode 87 rounds Y and X
differences to floats, in that order, before atan2; its destination is resolved
after the math call.

The provider source implements real angle normalization, shortest-angle
difference, polar X/Y conversion, sixteen-mode easing, scalar/Hermite stepping
and lazy timer reset. For `0x0040CCF0`, nonpositive duration skips the tick but
still evaluates the selected mode; it is not an unconditional endpoint return.
Mode 7 integrates the goal into the start; mode 17 integrates velocity and
acceleration. Hermite mode 8 rounds the timer ratio and each coefficient to
binary32, then accumulates goal/start/tangent products in the observed order.
The old fake probe did not implement these operations.

The `0x00470380` polar leaf is a 32B FSINCOS implementation that writes X/Y;
`0x004703A0` is a separate existing no-op-hook owner. The standard C++ cos/sin
provider remains a codegen frontier. Shared timer literal repairs and native
closure remain outstanding; including their current real source body does not
restore the withdrawn timer claims. The older `EclVmHelpers` layer also uses a
partial duration-slot view and a void hook declaration, while the generic
runner consumes an integer hook result. Its types must be reconciled before
joining the models into a native product.

Final cold runner producer: `.analysis/ecl-main-large-final-cold-build.log`.
The independent primary-math mirror is a diagnostic under
`build/wip/EclRunMathProviders`, with unit inputs in
`.analysis/ecl-main-large-provider-unit.json`. It does not confer new exact
credit for helper owners already counted through other source models.

The final ECL candidate is **7,141B / 179 fields** versus target
7,453B / 180 fields: 113 versus 114 REL32 calls, and 66 DIR32 fields on
both sides. The only call-count disagreement is two versus three async-spawn
sites. The full 64-DWORD table and 93-byte selector are included. The strict
complete-PDB gate rejects the size; no cropped or masked score is accepted.
The 150B integer argument getter replays exactly in this real context, including
its one ftol relocation, replacing its former synthetic-probe producer and
preserving existing credit. The pointer getter is 47/48B and general Push
72/74B; both remain frontiers. Results:
`.analysis/ecl-main-large-final-results.json`,
`.analysis/ecl-main-large-final-observations.json`, and
`.analysis/ecl-main-large-final-ecl-run-get-int-arg.result.json`.

Inlining is a real source-structure constraint here. The initial 6,869B runner
emitted 30 out-of-line generic Push calls, whereas the target expands every
script push. Ordinary `inline` changed no code. A typed by-value template
remained out of line (6,773B); forcing that typed form produced 7,797B and
changed the target's raw-word float-copy structure. Those variants were
rejected. Keeping the existing word-copy API as a forced-inline primitive
produces the current 7,141B owner and the correct direct-call inventory except
for the one folded spawn. It preserves the single capacity check before the
tag/value pair; adding another guard would change the target stack behavior.
Private snapshots/logs use the `ecl-main-large-{inline-push,typed-values,
typed-inline,forceinline-push}` prefixes.

The target aligns the context runner itself (`and esp,-8`, frame `0x130`)
and leaves the 163B RunAllContexts caller unaligned. The current compiler
hoists alignment into the caller; its runner uses frame `0x134`. A separate
real scheduling TU and a noinline runner annotation did not change this.
The partition trial was not retained; its source is
`.analysis/EclVmScheduling-rejected-partition.cpp`. The minimal real caller
is retained because it allows the observed private VM receiver in EDI.
The caller also reaches 163B, but its alignment/access instructions still
reject byte equality. A raw absolute-entry search found no Run-address
reference in the target: do not invent an address escape to stop hoisting.
Original TU ownership and alignment policy remain unresolved.

The final primary-math mirror is
`.analysis/ecl-main-large-final-provider-observations.json` (producer
`.analysis/ecl-main-large-final-provider-build.log`). It covers full generated
contributions: normalization 144/144B, angle difference 99/99B, polar 34/32B,
rotation 81/94B, scalar step 355/332B, reset 52/52B and easing 736/728B.
Equal lengths of support owners add no exact credit. Source/mirror receipts
and PDB ownership stay distinct from the primary-runner exact lane. In total,
105 ANM exact owners plus the existing 150B ECL getter passed this work's
current-input comparisons; both large interpreter owners remain frontiers.

## ECL caller and in-place rotation evidence (2026-12-01)

For original JP TH128 v1.00a / pinned VC10 RTM, the 7,453B generic
runner remains a frontier. Splitting its dispatch into target/candidate
case ranges shows that many repeated 4..10B length differences accompany
ESP-relative versus EBP-relative local accesses. Range lengths are diagnostic
only: shared tails cross case boundaries. The private case review is
`.analysis/ecl-large-case-review.py` and `.analysis/ecl-large-cases/`.

`RunAllContexts` has five target caller **functions**, not one generic
external wrapper: 0x00416160, 0x00417370, 0x004174F0, 0x00417800 and
0x004446D0. Enemy Calc at 0x00416160 contains two direct sites. Evidence:
`.analysis/ecl-large-upper-callers.txt`, `.analysis/ecl-large-upper-review.txt`
and `.analysis/ecl-large-enemy-calc-caller.txt`. The target's original
whole-link caller context remains unresolved; adding an invented address
escape is not justified. The complete 163B scheduler is now mapped separately
as `ecl-run-all-contexts`, with all three call fields. Its candidate also has
163B, but the exhaustive field/byte comparison rejects it.

Rotation at 0x0046A790 has **two** target callers: generic Run and Enemy Calc.
At 0x0041685C..0x00416866, ESI points to a stack vector and `MOV EDI,ESI`
passes that same vector as output. This is a real in-place API use. The
current clean probe now preserves that observed aliasing shape through a
meaningful in-place rotation wrapper. The provider uses sinf/cosf and saves
new X before writing Y then X, following the target's input/output lifetimes.
This is also the natural algorithm in the separately maintained
EngineWave1B rotation implementation; its existing 94B credit is not counted
again or rebound by these diagnostics.

The isolated Y-first source trial still produced 81B when only the generic
nonaliasing caller was visible; adding the target-observed in-place caller
produced 87B, restoring the saved-X lifetime. The retained sinf/cosf form
produces 85/94B. Alignment, float temporaries and input-load scheduling remain
frontiers. Trial logs/observations use `ecl-large-rotation-{order,alias}`;
current canonical producer is `.analysis/ecl-large-real-alias-canonical-build.log`.
The current full-owner observations and strict comparisons are
`.analysis/ecl-large-real-alias-observations.json` and
`.analysis/ecl-large-real-alias-results.json`. Main Run is still 7141/7453B,
179/180 fields; the existing 150B getter passes, and the pointer getter,
Push and scheduler remain rejected. Only this ECL context needed cold
compilation; ANM inputs are unchanged.

Two squared-length spellings for opcode 86 were measured and rejected.
`pow((double)x, 2)` emits extra out-of-line integer-power calls (7125B /
181 fields); exponent `2.0` emits extra real-power calls (7109B / 183 fields).
Neither recovers the target's inline double squares, even though an aggregate
length alone looks closer in another direction. Retain the direct square
expression. Private source/build/observation files use
`ecl-large-pow-{square,real-square}` and `EclVmRun-pow-*`.

An additional meaningful float-operand wrapper was also measured because the
target has callers beyond generic Run. It changed neither the 7141B runner,
its frame, nor the 85B rotation, so it was not retained. Diagnostic producer:
`.analysis/ecl-large-operand-context-build.log`; complete observations:
`.analysis/ecl-large-operand-context-observations.json`.

## Enemy extension dispatcher ownership and waits (2026-12-01)

The original JP target's 18,784B owner at 0x00417FF0 now has a complete
hash-attested instruction dump and table read:
`.analysis/enemy-ecl-hook-large-code.txt` and
`.analysis/enemy-ecl-hook-large-tables.txt`. All **4,595 instructions / 17,762B**
are contiguous through 0x0041C551. Two alignment bytes precede the 155-DWORD
main table at 0x0041C554. The selector at 0x0041C7C0 owns 360 bytes; two
five-DWORD secondary tables at 0x0041C928 and 0x0041C93C end the complete owner
at 0x0041C94F. The code contains 535 CALL instructions: 522 direct and 13 indirect. This is target
ownership evidence, not an implemented source mapping or exact result.

The selector handles 175 opcodes through 154 nondefault entries; 185 values
select the default zero return at 0x0041C52C. Decompiler case labels are
**selector indices**, not ECL opcodes. Its private hypothesis also loses the
integer return type and warns about the jump table; never copy those labels
or its void return into maintained source.

The 11B wrapper at 0x00417FE0 adds 0x11C8 to ECX and tail-jumps to the owner.
Thus this owner receives the enemy's embedded data view. Its VM backlink
at data+0x3F7C corresponds to whole-enemy+0x5144, independently agreeing with
the existing constructor view. The main context at VM+4 owns instruction+4.
The wrapper and the generic ECL runner do not receive interchangeable `this`
pointers.

Two opcodes return -1 through 0x0041C52E, bypassing the normal XOR EAX,EAX:

- **0x1A3**, selector 0x40, entry 0x0041B3B5: wait when GUI+0x5A1C is nonzero
  and the active GUI object's +0x17C getter at 0x00414DF0 returns zero.
- **0x1A4**, selector 0x41, entry 0x0041B3DD: wait while any manager pointer
  at +0x5C, +0x60 or +0x64 is nonzero.

Generic Run's hook-result check then skips instruction advance and time
addition but still evaluates active interpolators. Successful/default
extension commands return zero and advance normally. This distinction is
necessary when implementing the complete hook.

**0x20E**, selector 0x7D, entry 0x0041C292, provides a concrete EH dependency:
it destroys an existing data+0x3F80 mesh, stores the decoded scalar and mode,
and allocates a 24B SceneMesh only for an ordered positive scalar. Its
constructor call at 0x0041C32A uses **17 columns / 17 rows**. The allocation's
construction state at frame+0x488 is the observed source of the real EH
lifetime; use the existing natural mesh constructor rather than a fake
cleanup provider. SceneMesh is still a 269/274B frontier in its own context.
Full enemy-hook source reconstruction remains outstanding. Start with these
verified receiver/return/EH facts and the complete opcode selector before
writing its large switch.

## Ending interpreter reset lifetime refinement (2026-12-01)

For original JP TH128 v1.00a with pinned VC10 RTM /GL, the complete 1,696B
Ending interpreter at 0x00413A20 now follows the target's opcode-12 reset
store order: initialize/reset the final timer, then OR state flags with 2,
then store the white text color. A small natural `ResetScriptTimer` inline
helper shared by the three timer resets recovers that order. It replaces
three duplicated sequences without changing the shared timer implementation,
ABI or compiler options. The target sequence is at 0x00413F33..0x00413F40 in
`.analysis/ending-script-run-disassembly.txt`.

The full extent still owns 1,624B code/alignment plus all 18 DWORD entries,
with 88 exhaustive address fields. It remains a frontier: the first differing
field offset is still candidate 610 versus target 609. Remaining differences
include dispatch cursor/opcode register allocation, the wait-count lifetime
across the real hold-frame calls, case-6 sound/cleanup layout, and the slow
timer addition's x87 load order. This refinement does not add exact credit.

The bounded private measurements retain complete extents/tables and are only
diagnostics. Their logs and code-only reports use `.analysis/ending-large-*`:

| Source hypothesis | Complete size / fields | Observation |
| --- | --- | --- |
| Reverse case-6 if/else | 1696 / 88 | Same candidate code; not retained. |
| Ordinary inline `CanSkipWait(state, remaining)` | 1584 / 84 | Helper remains outlined; contradicts the target call structure. |
| Force that helper inline | 1728 / 90 | Also absorbs hold-frame calls into global input reads; not retained. |
| Add noinline only to the caller TU's hold-function declaration | 1728 / 90 | Does not prevent that absorption; not retained. The provider definition was unchanged. |
| Use compound float addition for the slow tick | 1696 / 88 | Does not change the x87 operand order. |
| Widen both addition inputs to double, then round the result to float | 1696 / 88 | Same remaining operand-order difference; not retained. |
| Explicit case-6 sound/completion labels | 1696 / 88 | Same wait layout; not retained. |
| Three calls to the small timer-reset inline helper | 1696 / 88 | Restores the reset/flag-store ordering; retained. |

Private experiments compile only their changed primary TU and borrow the
unchanged, receipt-verified provider objects for diagnostics. The retained
source must instead be cold-built through the canonical 24-TU context.
The directly affected recipes are exactly `ending-script-run` and the three
already accepted `ending-image-load-thread`, `ending-image-load` and
`ending-image-load-global-copy` owners. Other Ending initialization and ANM
contexts do not compile the changed source and need no replay.

The retained source's canonical cold producer is
`.analysis/ending-large-reset-canonical-build.log`. All three existing image
loaders pass again over their complete 82B/four-field, 76B/three-field and
82B/four-field owners. The interpreter correctly rejects at exhaustive field
placement. Complete current owner/field observations are
`.analysis/ending-large-reset-canonical-observations.json`; strict results are
`.analysis/ending-large-reset-canonical-UNIT.{json,err}` and the result index
`ending-large-reset-canonical-results.json`. The code-only explanatory diff
is `ending-large-reset-canonical-code-diff.txt`; it keeps the full table and
all fields in scope and confers no exact credit. No ledgers or progress totals
changed, and no full-game or unrelated ANM replay was run.

## Enemy frame update: full source frontier and real caller context (2026-12-01)

Original JP TH128 v1.00a / pinned VC10 RTM now has a complete natural C++
frame-update algorithm in [EnemyFrame.cpp](../src/EnemyFrame.cpp), with the
0x3FB0 embedded data view in [EnemyFrame.hpp](../src/EnemyFrame.hpp).
The complete target owner is **0x00416160..0x00417360 / 4,609B**. Its target
receiver arrives in ECX and represents whole-enemy+0x11C8. The method returns
**-1** for cull/script/callback termination, **1** for completed death handling,
and **0** for ordinary completion or the already-updated guard. Ghidra's void
return hypothesis loses that distinction. There are no owned tables or external
interior entries; the two caller functions are 0x00414FF0 and 0x004158F0.
Evidence: `.analysis/enemy-frame-large-review.txt` and the complete
instruction dump `.analysis/ecl-large-enemy-calc-caller.txt`.

The source covers all observed frame paths: movement/interpolation, clipping,
two ECL executions, damage/interrupt/death processing, player collision,
directional animation, fourteen animation attachments, hit flashing, mesh
warping and timer advancement. The first four 0x34 records are previous,
current, relative and absolute motion states. Layout assertions bind the VM
backlink at +0x3F7C, HP block at +0x3E3C, flags at +0x3EE4 and pair interpolator
at +0x338. Original class/field names remain hypotheses. The separate position
composer at **0x00416030..0x0041615B / 300B** is also maintained: sum relative
and absolute positions, derive velocity, step current position, optionally clamp
against center/size bounds, then update relative position to preserve the clamp.
Its seven incoming sites belong to this frame owner and the large enemy hook.

The target contract declares **135 fields: 71 REL32 calls + 64 DIR32 fields**.
The entire Ghidra instruction dump was checked against all 4,609 canonical PE
bytes before field enumeration. The stripped target has no HIGHLOW entries for
these absolute operands; all 64 absolute memory fields must be accounted for
from decoded instructions. The immediate flag mask **0x00400000** is not an
address, despite equaling the image base. Treating every image-range immediate
as a pointer falsely adds two fields here. The composer owns one call field
and one double-0.5 field. All target FP constant bytes were independently read
through attested Ghidra in `.analysis/enemy-frame-large-constants.txt`.

Useful target findings that changed the source:

- Clip arithmetic keeps double half-width/height through the comparisons;
  rounding those intermediates to float is unsupported. DC C9 multiplies
  **ST1**, leaving the double 0.5 available for the Y calculation.
- Damage is divided by five for player modes 0/2. The special-hit accounting
  quarters damage above current HP; the separate spell predicate then divides
  applied damage by thirty. The latter operation disappears from the original
  decompiler hypothesis because its private call/result registers are wrong.
- The damage collector receives the current position, hitbox size and optional
  special-hit output. The earlier four-argument/two-position interpretation was
  incorrect; the complete 959B callee review below proves three stack arguments
  and RET 0xC. Do not substitute the copied previous-motion record.
- Script interrupts reset age, free asynchronous nodes, reset the real VM and
  select a new subroutine. One path executes that new sub immediately; the
  later interrupt path defers execution. The two expanded reset sequences
  preserve the six observed FreeList/Reset/FindSub calls.
- Width/height come from VM +0x64/+0x44 and +0x60/+0x40 products. Child heading
  comes from current angle at data+0x50, not radius at +0x54. Direction changes
  preserve the resolved VM resource and secondary position across deletion.
- Hit sound has three separate observed sites: explicit sound ID, default
  0x23 and low-HP 0x24. A merged source sound variable initially folded these
  into one call; the retained branch form preserves all three.
- Mesh radius squared is held as double; squared XY distance is first rounded
  to float. The resulting weight is rounded to float and must compare ordered
  nonnegative: negative **or unordered** hides the vertex. Channels use normal
  C++ truncating conversions; no x87 assembly or rounding-mode workaround is
  introduced. Normalize the full XYZ displacement before the sine offsets,
  then clamp texture sample coordinates to the observed 129/511 and 17/463
  boundaries and derive UVs by 640/480.

The thirteen-TU context uses real existing ECL, math, ANM manager/helper,
damage/drop, timer and sound implementations. It retains the established
profiles of those providers, including LowFpuWaveA's existing /Ob1 profile;
all game owners retain /GL. The preexisting untracked
`EnemyCheckInterrupts.cpp/.hpp` draft is adopted unchanged after checking its
complete 536B target in `.analysis/enemy-frame-large-provider-review.txt`.
It is a real provider, not a stub; it still has no independent exact claim.
That review also covers the 398B motion step, 607B pair interpolation and
162B animation creator. Eight logical provider interfaces still need to be
joined to their private implementations/ABIs; no native product closure is
claimed by these source views or the linked anchors.

The first complete frame candidate was 4288B / 129 fields. Expanding the
observed reset calls and preserving the three sound sites produced 4386B /
135 fields. The precision/boundary/composer pass produced 4368/4609B. Replacing the
trivial whole-record snapshot assignment with two vector copies and six
scalar float assignments restores the target's scalar x87-copy semantics.
The maintained candidate is **4433/4609B**, an aligned 0x50 frame versus
target 0x54, and all **135 fields**. The first call field moves from offset
84 to 149, versus target 161; copy scheduling still differs.
Every declared external direct-call identity has exactly the target's count
(71 total); positions and ordinary bytes still differ. Its incoming private
receiver is currently EBX versus target ECX. The composer is **276/300B**,
with both fields and frame 0x1C, but private receiver EDI versus target ESI.
Both complete canonical comparisons correctly reject the owned sizes. No
cropped or normalized score enters the exact ledger.

Current producer: `.analysis/enemy-frame-large-snapshot-build.log`. Complete
PDB/field observations: `.analysis/enemy-frame-large-snapshot-observations.json`;
strict results: `.analysis/enemy-frame-large-snapshot-UNIT.{json,err}`.
The current comparison also verifies all 71 external direct-call identity
counts; the earlier inventory is `enemy-frame-large-final-call-inventory.json`.
The first and second cold observations are retained separately. This real
caller context still emits generic ECL Run at 7141/7453B; RunAllContexts is
155/163B. Thus adding this observed caller does not by itself solve the earlier
ECL alignment frontier. Other support extents are motion step 364/398B and
interrupt checker 559/536B; none gains separate credit here.

Only the new frame/composer context was built and compared. Existing accepted
contexts consume none of the newly authored files and were unchanged. The two
new source mappings add 4,909B of source-covered target scope, with **zero new
exact credit**. Exact totals remain 1533 / 121203B; source mappings are 1669
and authored source frontiers 134. Prior untracked wave drafts and the inactive
dirty synthetic ECL probe remain preserved.

Next join the real **607B pair interpolator at 0x0041EB00** before attempting
caller register changes. Its attested body receives the interpolator in EDI
and output buffer in EBX, and preserves ESI. The target frame keeps its data
in ESI through these four calls, then moves it to EBX later. The current
opaque logical interface hides that linked private register contract.
Hypothesis: reconstructing the real provider can recover part of the caller's
allocation naturally. This is not evidence for a dummy clobber, register
annotation, invented address escape or compiler-option change.

## Enemy frame pair interpolation: real provider and value-return exclusions (2026-12-01)

The 4,609B enemy update now reaches a real two-component interpolation body,
not an unresolved declaration. This is a **source frontier**, with no new exact
credit. The target is Japanese TH12.8 v1.00a, VC10 RTM `/GL`, complete
**0x0041EB00..0x0041ED5E / 607B**. The source lives beside the existing scalar
interpolator in `src/EclRunMath.cpp`, so both use the same real easing provider.
The full target review is `.analysis/enemy-frame-large-provider-review.txt`:
four calls from the frame owner, no external interior entries or owned tables,
RET at the end, then CC before the distinct setter at 0x0041ED60. Its complete
contract has two REL32 fields (timer Increment and easing), the global time
scale address and the double-3.0 literal at 0x004A6668.

The target distinguishes expiration from nonpositive duration. Positive
duration ticks the timer, reloads duration, then clamps an expired timer and
clears duration. Only mode 7 returns the initial pair on expiration; other
modes return the endpoint. Nonpositive duration skips the tick but still runs
the mode logic. Mode 7 adds the endpoint into the initial pair. Mode 17 adds
velocity into the initial pair, produces that result, then adds the endpoint
into velocity. These are not interchangeable with an unconditional early
endpoint return.

Progress is rounded to float after dividing currentF by the integer duration.
Hermite basis arithmetic uses double intermediates, then rounds each of four
coefficients to float. Each scaled pair and each partial pair sum also rounds
to float; a flattened scalar dot product loses those boundaries. The source
uses natural pair operations with read-only inputs and independent float
results. Ordinary easing applies only to unsigned mode-1 <= 15, followed by a
float pair subtraction, float scaling and initial-pair addition.

Useful failed approaches are retained privately. The first by-value,
in-place pair helpers emitted 725B and unnecessary integer copies of the
input pairs. Read-only inputs eliminated that copy pattern and naturally
selected EDI input / EBX output in a diagnostic link. Returning the existing
POD `EmVec2` by value instead generated EAX/EDX results, unlike the target.
A separate vector value with a real conversion constructor recovered a hidden
output buffer but still did not recover the complete target code. Neither
value-return experiment is adopted. Original vector class identity and return
semantics remain unresolved; these observations do not justify ABI annotations,
dummy clobbers or invented address escapes.

The primary-math unit must preserve **every source's original profile** when
changing the primary owner. In particular, the probe, ZunTimer, AnmManager and
AnmHelpers retain `/Ob1`; inheriting the math primary's default would drop it.
The initial math-primary experiments did drop those inherited settings and
therefore cannot establish caller improvements or regressions. That context
was corrected before final cold comparisons. The interrupted build and all
failed experiment logs remain private; historical results were not rewritten.

For the next provider, **0x004065D0 / 783B already has a maintained source
view**, `InterpolateVector` in `src/AnmVmScript.cpp`. Do not create another
unreconciled implementation for the opaque frame declaration. Its anonymous
namespace currently prevents direct reuse from the enemy TU. Review its whole
target and genuine calling sites before selecting a shared interface. Moving
or exposing that body would affect the ANM interpreter context and its known
accepted consumers; the current pair-only change does not touch those inputs.

The final primary-math cold candidate is **577/607B**, frame 0x2C versus
0x28, with all four field identities present. Field offsets are 21, 67, 303
and 497 versus target 21, 70, 336 and 527. Thus the timer call already occupies
the right offset, but subsequent stores and vector arithmetic still differ.
The target repeats the duration's stack copy immediately before lazy timer
initialization; a useful next source hypothesis is the existing real
`ZunTimer::SetCurrent(duration)` boundary rather than manually spelling its
stores. This has not been compiled or credited. Final primary evidence is
`.analysis/enemy-frame-pair-math-snapshot.{json,asm}` and its `-strict.{json,err}`;
producer log: `.analysis/enemy-frame-pair-math-snapshot-build.log`. The complete
comparator rejects the size; no partial extent or instruction mask is accepted.

Joining this provider confirms the earlier caller-allocation hypothesis in a
bounded, useful way. The final **4455/4609B** frame candidate now has incoming
**ECX**, keeps data in **ESI**, and allocates **0x54**, all as observed in the
target. Its first pair call and two normalization fields reach the correct
161/183/192 offsets. All 135 field identity/addend counts agree, although
positions after those calls and ordinary bytes still differ. The composer
remains 276/300B with its two identities. The caller still reads through the
returned pointer and emits MOV EDI,EAX where the target reads its known stack
output; that is the next natural result-storage hypothesis. These observations
are complete-candidate diagnostics, not cropped exactness evidence.

Final frame evidence: `.analysis/enemy-frame-pair-frame-snapshot.{json,asm}`;
strict results use `-enemy-frame-update` and `-enemy-frame-compose-position`.
All field/addend identity counts are recorded in
`.analysis/enemy-frame-pair-snapshot-field-counts.json`. Three affected contexts
were cold-built serially at the final source state and all eight selectors
compared. The existing **150B GetIntArg / one __ftol2_sse field** remains exact,
zero differences; the other seven selectors remain rejected frontiers.
ECL Run remains 7141/7453B and RunAllContexts 163/163B with differing fields.
The 105 accepted ANM owners have unchanged executable inputs and were not
replayed. Total accepted credit stays **1533 functions / 121203B**; source
mappings become **1670**, authored source frontiers **135**.

## Handoff cleanup and unadopted pair-buffer trial (2026-12-01)

The maintained enemy update remains **4455/4609B with frame 0x54** at source
checkpoint `de88f0a`. The subsequent private caller trial ignores the pair
function's returned pointer and reads its known output buffer. With the corrected
per-source profiles it produces **4468/4609B**, all 135 fields, and target call
field offsets **161/183/192/232/276/298/307/347**. The pair output stack slot
now agrees, but the frame grows to **0x5C** versus target 0x54. This diagnostic
is **unadopted**, not an exact result or a completed interface reconstruction.
The pair stays 577/607B and the composer 276/300B. Evidence and source remain
in `.analysis/enemy-frame-pair-buffer{.json,.asm,-caller.cpp,-build.log}`.

The operator then requested cleanup and handoff, ending reconstruction work
for this session. No executable source, recipe or ledger changed during cleanup;
no compiler, analyzer or replay was run for the documentation edits. The long,
repetitive handoff was replaced with the current state, remaining hypotheses
and affected context selectors. Earlier instructions and measurements remain
in Git at `de88f0a:docs/RE_HANDOFF.md`; that historical text is not current
guidance. In particular, the old EndingLifetime full-provider control's receipt
is no longer replayable after artifact cleanup. The accepted separate-interface
context, EndingLifetimeBoundary, and all current canonical receipt-listed
artifacts remain.

Cleanup removed 467 generated noncanonical build files, **23.78 MiB logical /
24.50 MiB allocated**. Historical logs, source variants, dumps, anchors, the
original executable, compiler, Wine prefix and Ghidra project remain. All 187
preexisting dirty/untracked work files were verified unchanged. Removal record:
`.analysis/storage-cleanup-handoff-20261201.txt`. Trial binaries must be rebuilt
if needed; their absence grants no reason for a broad replay.

## Shared ANM/enemy vector interpolation and vector value types (2026-12-01)

The maintained shared-provider implementation calls the existing `InterpolateVector`
body in `src/AnmVmScript.cpp` through `AnmVectorInterpolation.hpp`, replacing
the unresolved `StepEnemyFrameVector` declaration. All 105 affected accepted
owners passed their complete cold replay. It joins a real provider,
without creating another implementation of target **0x004065D0..0x004068DE /
783B**. Japanese TH12.8 v1.00a and VC10 RTM `/O2 /Ob1 /Oy- /GL` remain the
only target/compiler. Complete attested target review:
`.analysis/enemy-frame-vector-review.txt` (nine call sites, no external
interior entries, complete RET, CC-separated neighbors, no owned tables).
The linked frontier `anm-vm-transition-vector3-linked` declares all four
fields: timer Increment at 25, time-scale address at 74, double 3 at 415,
and easing at 671. The old normal-COFF frontier's stale void symbol is also
corrected; neither recipe confers exact credit.

The target rounds the timer ratio to float before computing its Hermite
basis. Each scaled vector, subtraction and partial vector sum also rounds
its three components to float. The old flattened scalar expressions did not
preserve all these boundaries. The shared implementation uses the existing
`IbVec3` value operators and the existing complete ANM easing body. The
by-value timer setter helper captures duration before lazy initialization;
mode 7 alone selects the initial vector on expiration. Nonpositive duration
still executes mode logic, including additive mode 7 and accelerating mode 17.

A first POD `ZunVec3` operation experiment generated **969B**, a 0x6C frame,
security-cookie code and nine address fields, versus the target's 0x4C frame
and four fields. Reusing the maintained non-POD `IbVec3` type instead yields
**741/783B**, EDI interpolator / EBX output, frame **0x4C**, and exactly the
four field identities. This supports a vector class hypothesis; it does not
settle the original type or hidden-result ABI. The logical output-pointer
interface remains provisional. Private sources/observations:
`.analysis/enemy-vector-AnmVmScript-pod.cpp`,
`.analysis/enemy-vector-frame-initial.{json,asm}`,
`.analysis/enemy-vector-frame-class.{json,asm}`.

The real provider emits the enemy frame as **4452/4609B** with all 135 field
identities, ESI data receiver and the existing 0x54 frame. Its first three
call-field offsets remain 161/183/192; later instruction scheduling and
owned extents still differ. The composer remains 276/300B and the pair
provider 577/607B in this context. Equal field counts are not exactness.
The ANM provider retains `/Ob1` explicitly in both enemy contexts, including
the math-primary recipe; no compiler profile was changed to chase sizes.

An unadopted private vector experiment snapshots the initial `IbVec3` by
value in modes 7/17. It emits **777/783B**, still with four fields and the
0x4C frame, but does not close the complete owner. Target mode 7 snapshots
initial components through integer moves; the experiment still has different
x87 operand order and output-copy scheduling. Source and observations:
`.analysis/enemy-vector-AnmVmScript-snapshot.cpp`,
`.analysis/enemy-vector-snapshot.{json,asm}`. Do not promote its size to exact
credit or replace the maintained source merely to match the length.

Two pair-expiration trials also remain unadopted. Calling the real
`ZunTimer::SetCurrent(duration)` emits 539B with an extra call instead of the
target's inlined initialization. A natural inline by-value setter remains
577B, identical to the maintained size; it does not restore the target's
repeated duration stack store. Evidence:
`.analysis/enemy-frame-pair-{setcurrent,inline-setter}.{cpp,json,asm}` and
matching build logs. No timer profile or shared timer source was altered.

Affected accepted consumers are derived from current recursive quoted-input
contracts, not from a historical total:
`.analysis/enemy-vector-affected-before.json` and
`.analysis/enemy-vector-affected-units.json`. They select **105 exact owners /
29 contexts**; the two enemy contexts and the large ANM update frontier are
separate. Replay outputs use `.analysis/enemy-vector-replay-UNIT.{json,err}`;
the serial producer log is `.analysis/enemy-vector-affected-replay.log`.

Further unadopted value-snapshot experiments retain the current vector before
mode 7/17 updates. The vector grows to 777B; using member duration reads and
typed vector assignments then emits 780B. The latter recovers the repeated
duration store and time-scale field at target offset 74, but component copy
scheduling, x87 operand order and result stores still differ. The pair snapshot
emits 597/607B. These are explanatory source hypotheses, not exact matches.
Evidence: `.analysis/enemy-vector-{snapshot,member-snapshot}.{json,asm}`,
`enemy-vector-member-snapshot-diff.txt`, corresponding `AnmVmScript-*.cpp`
trials, and `.analysis/enemy-pair-mode-snapshots.{cpp,json,asm}`. The maintained
vector remains the 741B candidate with four fields, target EDI/EBX private
registers and target 0x4C frame; the maintained pair remains 577B.

## Enemy damage collector: three stack arguments, not four (2026-12-01)

The logical damage declaration used by `EnemyFrameData::Update` had an extra
position parameter and the wrong cleanup convention. Complete Japanese
TH12.8 v1.00a target review of **0x0043FBF0..0x0043FFAE / 959B** shows only
three incoming stack parameters: position at EBP+8, two-component hitbox size
at EBP+0xC, optional special-hit output at EBP+0x10. Both the early return at
0x0043FC20 and final return at 0x0043FFAC use **RET 0xC**. The sole caller at
0x0041659B pushes exactly those three pointers, in reverse order, and performs
no caller cleanup. There is no fourth position argument or incoming register
receiver in the complete callee. This supports the natural three-argument
`__stdcall` interface; it is not a register-forcing experiment.

Evidence: `.analysis/enemy-frame-damage-review.txt` (complete attested owner,
no external interior entries, CC-separated following owner), and the retained
caller instructions at 0x0041658A..0x004165A0 in
`.analysis/ecl-large-enemy-calc-caller.txt`. The collector body remains
unmapped, with no new exact credit. Only the enemy frame header/caller and
its reviewed call-field symbol need this repair; the shared vector source,
ANM exact consumers and ECL runner context are unaffected.

For future provider reconstruction: the early return compares player globals
at +0xF84 and +0xF80 before touching the optional output. The first scan has
256 entries at player+0xFA8, stride 0x78, followed by a cap of 160. The second
scan has 2000 entries based at player+0x8EDC, also stride 0x78. It handles
axis-aligned/rotated boxes and a circular path, updates each entry's damage
budget, ORs special-output bit 2, and caps accumulated damage at 2000. It also
has gameplay gauge/score and sound side effects; the collector must not be
replaced with a geometry-only helper. These observations are provider design
notes, not a reconstructed implementation or runtime evidence.

### Vector value-return trial and damage-area layouts (2026-12-01)

A private `IbVec3 InterpolateVector(transition)` trial changes both real ANM
and enemy call sites, while reusing verified unchanged support objects.
It emits **780/783B**, the target's EDI/EBX and 0x4C frame, and four fields.
The expiration paths now have the target's component-copy scheduling;
mode 7/17 operand order, epilogue placement and Hermite scheduling still
prevent an exact claim. The enemy owner is 4454/4609B with 135 fields.
Changing the order of the natural vector additions and Hermite products emits
778B; retaining float `t` in the Hermite expressions emits 780B. Neither
closes the owner. All three remain unadopted; the maintained interface stays
unchanged during the accepted-consumer replay. Private input directories:
`.analysis/enemy-vector-value{,-order,-float}/`; observations and diagnostic
diffs use matching `enemy-vector-value{,-order,-float}` prefixes. The float
trial reused the `build/wip/EnemyVectorValue` artifact directory; the earlier
780B trial's separate JSON/ASM and source inputs are retained. These trials
are diagnostic reuse, not canonical cold exact evidence.

The complete collector/shot decompilation is retained privately in
`.analysis/enemy-damage-provider-decompile.txt`; it is provisional. In
particular its unused `this` and pointer-valued damage results are wrong
inferences, and the gauge sound calls should reuse the existing exact
`SoundManager::PlaySfx` global-owner model rather than the stale ECX value.
The damage-area loop's 0x78-byte record has radius +0, angle +8, width/height
+0x10/+0x14, position +0x18, a timer view at +0x4C, damage +0x60, damage used
+0x64, budget +0x68, interval +0x6C, special flag +0x70 and flags +0x74.
These are target access/layout observations, not original class names.

The **563B** shot collision owner at **0x0043EB20..0x0043ED52** was also
completely reviewed in `.analysis/enemy-damage-shot-review.txt`: no external
interior references, one caller and RET 4. It receives the shot in EDI,
minimum bounds in EAX, maximum bounds in EDX and the position on the stack.
Those are private LTCG registers, not a reason to encode register hints.
The indirect definition callback at shot-definition +0x30 is different:
the target explicitly sets ECX to the player, EDX to the shot and pushes the
position before CALL EAX (0x0043EC01..0x0043EC10), supporting a three-argument
fastcall callback hypothesis. Shot state, animation changes and damage side
effects must be reconstructed together with the geometric test.

For the separate Ending wait frontier, reading the real support contribution
confirms `EclGetKeyHoldFrames` is already the same 26B instruction body as
its attested target in `.analysis/ending-wait-hold-callee-review.txt`, with
only address relocations differing. It receives the bit in ECX, returns in
EAX and leaves EDX untouched. The target caller's EDI wait-count allocation
therefore does not justify inventing a clobber or changing that provider's
ABI/profile; remaining allocation/lifetimes belong to the caller context.

### Typed interpolation view and real damage providers (2026-12-01)

The strongest private vector trial now emits the complete **783/783B owner**,
292 instructions and all four target field positions **25/74/415/671**.
It uses the existing `TransitionStep<IbVec3>` member layout, a natural value
return and named vector temporaries. It still has 57 normalized ordinary
instruction differences, including mode-17 operand order and ESI restoration;
this is not exact evidence or an adopted interface. Inputs/observations:
`.analysis/enemy-vector-value-typed/` and
`.analysis/enemy-vector-value-typed.{json,asm}`; its code diff retains the full
owned extent. Direct expression returns instead emit 751B and lose target
float temporary stores/integer result copies. Calling the unchanged real
`TransitionStep<IbVec3>::Step()` from both ANM and enemy callers emits 783B
with further scheduling differences. These are retained under
`enemy-vector-value-direct` and `enemy-vector-member` prefixes. The maintained
shared helper remains 741B after its 105-owner replay passed.

A complete **private** natural-C++ draft now joins the 959B damage collector
and 563B shot-hit body to the existing frame context:
`.analysis/enemy-frame-damage-provider.cpp`. It reuses the real
`PrTimer::IsTickMultiple`, `GuiGamePosition::ToScreen`, `AnmHelpers` and
`SoundManager` implementations, and the existing `CbmAddPower` declaration.
The 152B power owner is already represented by an unmapped draft in tracked
`src/CleanBatchM.cpp`; do not add another copy. Its complete target review is
`.analysis/enemy-damage-notify-review.txt`. The popup interface issue recorded
in the older OpusWave table remains unresolved.

The first damage draft emits 916/959B and 550/563B. Replacing decompiler-style
`<=` conjunctions with the target's strict ordered exclusion tests and putting
the circle branch after the box branches gives 914/959B. Target FNSTSW tests
at 0x0043FD8F, 0x0043FD92 and 0x0043FEF9..0x0043FEFC let unordered operands
continue to the hit path; a conjunction of `<=` rejects them. This is a real
semantic distinction established statically, not a runtime/fuzz claim.

The shot target first rounds **all four** XY bounds to float before any
collision checks. The first draft rounded only Y; the corrected draft uses
real `IbVec2` low/high values. With real `AnmResource.cpp` joined, the current
private collector/shot extents are **914/959B and 551/563B**. Every owner is
fully decoded; target field inventories are retained in
`.analysis/enemy-damage-target-field-inventory.json` (19/16/9 fields for
collector/shot/power). Equal counts are insufficient: the collector still
introduces a double -0.5 literal absent from the target and lacks one gauge
reload. Its frame alignment and pointer lifetimes also differ. No artificial
global-address escape was introduced to recover that reload.

Producers/observations use `enemy-damage-provider-{initial,predicates,resource,
rounded}` prefixes, with build scripts/logs in `.analysis/` and artifact families
in `build/wip/EnemyFrameDamage*`. The linked timer emits 30/33B in this context;
the source's exactness in another context does not confer credit here. The GUI
projection remains 35B with three fields, but is a support, not an accepted
primary owner in this diagnostic. The enemy frame itself remains 4452B after
joining these bodies. The draft is not yet a maintained source mapping or a
canonical cold unit; these private incremental results grant no exact credit.

The private vector-base inheritance hypothesis also emits 783B, but increases
the normalized ordinary instruction differences from 57 to 64; it is not
adopted. It adds no padding or calling-convention annotation. Inputs and
observations are `.analysis/enemy-vector-derived/` and matching `-derived`
JSON/ASM/diff/build-log files. The current closest explanatory trial remains
the typed whole-interpolator view with named local return values, not the
base-class variation or direct-expression return.

The shared-vector integration's final canonical replay passed **105 accepted
owners / 10,501 owned bytes / 29 cold contexts**, with zero differences in
all complete-owner results and their exhaustive fields. The retained selection
and per-unit result files are the `enemy-vector-affected-*` and
`enemy-vector-replay-UNIT.{json,err}` families described above. The final log
ends `passed 105 affected accepted owners`. This retains existing credit;
it adds no exact function or byte. The two enemy contexts and the separate
ANM update context were also cold-built, and all five relevant frontier
selectors correctly reject their complete owned lengths. The shared-field
identity/addend count observations are
`.analysis/enemy-vector-final-field-counts.json`. The already-built Ending
interpreter was compared without another build: it remains 1696B/88 fields,
rejecting first field placement 610 versus 609. Its current report is
`.analysis/enemy-vector-ending-current-code-diff.txt`; the full tail stays
in scope. No tool, compiler profile, ECL source, exact ledger or progress total
changed, and the preexisting dirty probe and 186 untracked drafts remain.


## Damage providers in the real enemy caller context

Target: original JP TH128 v1.00a; compiler: VC10 RTM `/GL`. The complete
959B collector at 0x0043FBF0 and 563B shot-hit owner at 0x0043EB20 now have
maintained natural source in `src/EnemyFrameDamage.cpp`. They remain linked
frontiers. The collector has three stack parameters and `RET 12`; the shot
member's private target inputs are shot EDI, minimum EAX, maximum EDX and
enemy position on the stack (`RET 4`). The indirect callback uses player ECX,
shot EDX and the stack position parameter, represented as a three-argument
`__fastcall` function pointer.

The canonical contracts cover the whole target extents and all **19/16**
fields. The four collector gauge references bind `g_Ow9Game + 0xAC`, not a
new overlapping global. The recipes join the real timer, GUI projection, ANM
helper, ANM resource and sound providers with their original per-source
profiles. `CbmAddPower` remains a declared external boundary; the existing
unmapped body in `src/CleanBatchM.cpp` is not duplicated. The same bodies
are joined into both enemy frame contexts. No shared ANM source or accepted
owner's compilation context changes, so the previous 105-owner replay is
not repeated.

Full attested reviews: `.analysis/enemy-frame-damage-review.txt` and
`.analysis/enemy-damage-shot-review.txt`; target field inventory:
`.analysis/enemy-damage-target-field-inventory.json`. The earlier private
measurements and failures above are historical, not canonical acceptance.

Two further private vector-operator hypotheses were rejected: passing the
addition RHS by value emits **827/783B**, and returning a named local from
`IbVec3::operator+` emits **787/783B** with more ordinary instruction
differences. Sources, build logs and JSON/ASM/diffs use
`.analysis/enemy-vector-rhs-value*` and `enemy-vector-operator-local*`.
Neither changes the maintained operator or earns exact credit.

The shot target splits its final negative-Y rejection across the type-2 and
other-type paths (0x0043EBC3..0x0043EBFB), while the current natural source
folds it into one check. Its early amount local is also stack-resident from
the entry; the candidate reuses an argument slot later. These are unresolved
source/context clues, not permission to insert redundant branches or dummy
storage. The timer's current 30B emission specializes `% 4`; restoring its
generic 33B target requires evidence for real consumers or ownership, not
an artificial variable-modulus caller.

The canonical cold integration completed all **three contexts / five selectors**.
Collector **914/959B** has 19 decoded fields but a missing gauge reference
and an extra negative-half literal. Shot **551/563B**, enemy frame
**4452/4609B**, composer **276/300B** and pair **577/607B** have the complete
16/135/2/4 symbol/addend identity counts. Every whole-owner comparison rejects
its extent; `matches.csv` is unchanged. Producer/check logs and exhaustive
field diagnostics are `.analysis/enemy-damage-canonical-{build,check}.log`
and `.analysis/enemy-damage-canonical-fields.json`; full observations use
`enemy-damage-canonical-{owner,frame,math}.{json,asm}`. The support-only ANM
update in these contexts is 13208B; the maintained ANM update frontier
remains its separate canonical context's 13628B candidate.

Target 0x0043FE68..0x0043FE6D and 0x0043FEA3..0x0043FEA8 negate loaded
width/height before multiplying by the positive half constant. A private
trial writes `(double)(-area->width)` / height rather than negating after
the double conversion. It removes the absent-target negative-half literal,
but the complete collector shrinks to **898/959B and 18/19 fields**, still
missing the fourth gauge reference. No exact improvement is proved, so it
is retained as an unadopted expression/context hypothesis. Inputs, builder,
producer and observations use `.analysis/enemy-damage-negate-float*`; its
artifact family is `build/wip/EnemyDamageNegateFloat`.


## The generic damage timer also serves the options menu

For the same JP v1.00a / VC10 RTM scope, a full attested review confirms
0x0043E2A0 is **33B**, receives the timer in ECX and a stack modulus, uses
signed `IDIV`, and ends in `RET 4`. It has no external interior references.
The discovered direct references are exactly the two shot sites at
0x0043EC41 / 0x0043EC5A and the options site at **0x00446AF6**. Evidence:
`.analysis/enemy-damage-timer-review.txt` and its attested producer log.

The latter site pushes **0x3C**, takes the timer address at owner +0x2B4,
and plays sound 2 on a successful tick while the selected option is 1. The
full owner is **0x00446950..0x00446CAF (864B)**: 842B through the final
return, two filler bytes, then five owned DWORD switch destinations at
0x00446C9C. The real caller is 0x00445AD5 inside 0x00445770 (1180B).
Evidence: `.analysis/enemy-damage-options-code.txt`,
`enemy-damage-options-tail.txt`, and their successful attested logs. Table
entries refer back into the code; they do not create independent interior
entry owners. Initial `review_span` attempts started mid-instruction or
linearly decoded the table and failed; their `enemy-damage-timer-other-*`
outputs are incomplete diagnostics, superseded by the split code/data review.

This is a real second modulus consumer, so the shot-only `% 4` specialization
is an incomplete linked-context hypothesis. It does not yet prove a particular
TU partition or settle the remaining shot source shape. An existing preserved
untracked `TitleScoreWave` draft has this menu logic and period-60 call.
Review its logical providers and reuse actual maintained APIs before using
it in a bounded private real-caller experiment; do not add a fake modulus
use, preserve a register artificially, or change compiler flags to force a
generic body. No maintained source, ledger, compiler input or exact credit
changes in this investigation; it needs diff review only.


## Real menu consumer restores the generic timer; enemy animation is a member

Target: original JP TH128 v1.00a; compiler: pinned VC10 RTM `/GL`, original
per-source profiles. A bounded private context joins the complete options
menu's period-60 timer call to the shot's period-4 calls. The resulting
`PrTimer::IsTickMultiple` is **33/33B, all bytes equal** to the complete
attested target review. This is a support observation, not new primary-owner
exact credit. Shot becomes **555/563B** with all 16 fields; collector, frame,
composer and pair remain 914/4452/276/577B in that private context. Evidence:
`.analysis/enemy-damage-menu-timer-byte-check.json`, `enemy-damage-menu.*`
and `enemy-damage-menu-build.log`; artifacts `build/wip/EnemyDamageMenu`.

The private menu body is **848/864B, 59 decoded fields**. It reuses real menu
cursor, state-reset, sound, ANM resource and manager implementations under
their existing profiles; the large highlight method remains an unresolved
logical member. The preserved `TitleScoreWave` draft wrongly breaks after
case 0; target 0x00446950 falls through into case 1. Only the private
`enemy-damage-menu/TitleOptions.cpp` corrects that draft. The untracked
original remains untouched. The additional dispatch decompilation in
`.analysis/title-options-dispatch-hypothesis.txt` is provisional; full code
and owned-table evidence remains the split review recorded above.

Moving the shot amount initialization to entry leaves **555B**. Separating
the four overlap rejection statements emits **531B**, farther from the
complete owner. Both remain private (`enemy-damage-shot-{amount,early}*`).
The full target/candidate instruction diagnostic uses attested review bytes,
not decompiler output: `.analysis/enemy-damage-shot-menu-diff.txt`. Other
remaining differences include the specialized generic CreateVm arguments,
clipping layout, and temporary-to-VM projection copy. Do not expose a hidden
result parameter or invent register clobbers to remove those copies.

The 162B owner at **0x0041F520..0x0041F5C1** has resource ECX, position EAX,
hidden `AnmId` result at EBP+8, script at +0xC and state at +0x10; it ends in
`RET 12`. Its sole real caller at 0x004169B6 pushes the hidden result before
loading those resource/position registers. A free-function body instead
returns a scalar ID in EAX and emits **152B**; that interface hypothesis is
wrong for the observed complete caller/callee contract. A natural resource
member supplies the hidden return without an explicit output argument.
Class spelling is still provisional.

The maintained partial view is `EnemyFrameAnimationResource` in
`src/EnemyFrameAnimation.hpp`, with the actual body in `src/EnemyFrame.cpp`.
It enters Supervisor section 9, increments resource +0x130, allocates the
VM, conditionally assigns script state, sets state flag 2, copies the main
position, calls real **BindVmAtPosition** (not BindVmScript), registers at
the world tail, copies the ID, then leaves the critical section. The old
free-function declaration is removed. The complete target has **11 fields**
(8 DIR32 / 3 REL32); Supervisor fields bind its typed singleton plus
0x598/0x8F0/0x941. Full evidence: `.analysis/enemy-frame-create-animation-review.txt`
and the existing real caller review in `ecl-large-enemy-calc-caller.txt`.

A direct local ID initialization emits **153B** and forwards the hidden
result into the registration call. Separate declaration/assignment retains
the target ID-copy boundary and emits **160/162B**, with all 11 field
identity/addend counts but different positions and ordinary instructions.
Explicit float component copies also emit 160B but introduce x87 loads/stores
where the target preserves bits through integer moves, so the maintained
source retains the genuine struct copy. The separate ID-field expression
adds no improvement. Private sources/builders/complete comparisons use the
`enemy-frame-create-animation-{member,assigned,idfield,struct-assigned}*`
families. The remaining two-byte difference includes the target VM-in-EAX
move before BindVmAtPosition; the joined candidate binding body uses ESI.
This is an unresolved real-caller/ownership issue, not a reason to add a
register annotation.

The canonical cold integration completed **three contexts / six owners**.
The creator remains **160/162B, 11/11 field identity/addend counts**; its
positions and ordinary instructions differ. Other candidate extents remain
4452/276/577/914/551B, with 135/2/4/19/16 fields. The collector still has
the missing gauge reference and extra negative-half literal. Every strict
whole-owner comparison rejects. Producer, summary and exhaustive diagnostics
are `.analysis/enemy-animation-canonical-{build,check}.log` and
`enemy-animation-canonical-fields.json`; per-unit strict outputs use
`enemy-animation-canonical-UNIT.{json,err}`. The changed-input selection in
`.analysis/enemy-animation-affected-units.json` contains only those six
frontiers; no accepted context or shared ANM source/header changed. Thus
no repeat of the prior 105 accepted-owner replay is needed. `matches.csv`
is untouched; new source presence supplies no exact credit.


## Binding callers and unresolved ID value construction

The complete attested reference query finds two BindVmAtPosition sites:
**0x0041F585** in the maintained 162B creator and **0x0046718D** in generic
CreateVm. The latter binding path disappears when a private context
specializes all flags to zero, leaving a different single-caller private VM
register allocation. This explains the next ownership question; it does not
authorize a register hint. Evidence: `.analysis/enemy-animation-bind-create-xrefs.txt`.
Its CreateVm half was capped at 100 references; the successful
`.analysis/enemy-animation-create-all-xrefs.txt` query raises the bound and
returns **128 discovered direct references without truncation**.

One cached complete enemy-extension review already proves a different real
state: **0x00418CA1** passes **state 9, flags 0**, with position enemy+0x34
and decoded script index. Evidence: `.analysis/enemy-ecl-hook-large-code.txt`,
0x00418C72..0x00418CA6. Thus the state-23-only context is incomplete. This
site supplies no evidence for nonzero flags; their actual users/ownership
remain unproved. Do not assume that one must exist just to stop constant
propagation.

The 39B title helper at **0x00444DE0..0x00444E06** passes null position,
state 23, flags 0 and script equal to its menu slot, then stores the returned
ID at owner+0x2C8+4*slot. Its eight discovered references belong to four
callers. Full review: `.analysis/enemy-animation-create-small-callers.txt`.
The other requested addresses in that query were not the intended starts;
they supply no new exact or caller credit. The corrected full reviews of
0x00407A70 and 0x00407E90 are `enemy-animation-create-early-callers.txt`.

The latter **26B** owner clears the position argument, takes flags 0, passes
its incoming script/state values, writes the supplied ID buffer through
CreateVm, and returns that same buffer. No incoming reference is discovered.
This may be an ID constructor or a value factory; its body alone does not
establish which. In particular, a non-POD ID value can also explain a hidden
result for a free function. The maintained resource member is a natural ABI
hypothesis, not proof of the original class relationship. Keep the shared
POD `AnmId` declaration unchanged until real construction/copy evidence
settles it. A bounded private value-factory experiment may use a meaningful
value constructor and full real caller; do not add an empty constructor only
to manipulate ABI, or mix inconsistent class definitions across TUs.

These target investigations change only knowledge. No compiler input or
ledger changed after the completed three-context cold integration; diff
review is sufficient for this checkpoint.


## Exact registered gradient callback with the corrected threshold

Original Japanese TH128 v1.00a / pinned VC10 RTM `/GL`: the complete
**193B** owner at **0x00456D90..0x00456E50** now passes all **nine**
DIR32/REL32 fields and ordinary bytes with **zero differences**. The new
canonical unit is `screen-gradient-on-calc`, source `src/ScreenGradient.cpp`,
using the already-declared `Ow10GradientCalc(void *)` fastcall callback.
Full target review: `.analysis/fade-threshold-owner-review.txt`; cold producer
and exact result: `.analysis/screen-gradient-canonical-build.log` and
`screen-gradient-canonical.result.json`.

Its two target data references, 0x0045740F and 0x00457434, are the real
`Ow10ScreenEffect::Start` registrations for types 6/7. The new probe exercises
that Start implementation with six dynamic parameters and the real Chain
provider. Each support retains its existing compiler profile. The old
`zc2-fade-on-calc` unit is replaced; its historical result is not modified.
The legacy ZeroCallMedium2 source/probe remain outside this new context.
No accepted input was changed, so only the new four-TU context was cold-built.
Start emits 352/400B as a support here and receives no credit from this
context; its existing exact 400B context is unchanged.

The lower bound is double widened from binary32 **0.99f**, bits
`3FEFAE1480000000`, not binary64 0.99. The upper bound remains float 1.01.
All five literal payloads (128, 0.125, the two bounds and double 1) were
independently read through attested Ghidra and checked in the cold PE:
`.analysis/screen-gradient-target-constants.txt` and
`screen-gradient-canonical-constant-check.json`. This closes the earlier
constant-identity withdrawal for this physical owner.

The first direct callback candidate had the correct 193B extent and every
field position, but reversed the two x87 slow-add operands. A meaningful
local float snapshot of the speed followed by addition to currentF recovers
the target load order. Flattening the view or merely reversing the addition
source operands did not change those four bytes. An ordinary inline member
helper remained outlined, leaving a 10B callback, and was rejected. Private
inputs/logs use `.analysis/screen-gradient*`; none uses forced inlining,
volatile access, register annotations or changed compiler flags.

One authored function / **193B** is restored: canonical totals become
**1534 exact / 121396B**, including **1500 authored / 120022B**. Source
mappings remain 1673; authored source frontiers decrease to 137. This is
complete-function exact codegen evidence, not native product/runtime closure.


## Bounded ID, Ending and natural timer experiments

For the same JP v1.00a / VC10 RTM `/GL` scope, a meaningful four-byte
`EnemyAnimationId` constructor was tested with the actual enemy caller. Its
body performs the full observed allocation/binding/registration work; no
empty constructor or explicit hidden output parameter is used. It reaches
**160/162B**, all 11 field identity/addend counts, but neither field positions
nor ordinary bytes match. It does not settle the constructor/factory/member
hypothesis and is not adopted. Inputs, builder and complete diagnostic:
`.analysis/enemy-animation-id-constructor/`,
`enemy-animation-id-constructor-build.py`,
`enemy-animation-id-constructor-complete.json`. The actual shared ID type
and maintained resource-member candidate remain unchanged.

The prepared Ending `arguments[0]` view was compiled with a consistent
private probe definition. It emits exactly the same **1696B / 88 fields** as
the maintained interpreter: first field mismatch 610 versus 609 and 23
ordinary diagnostic blocks. The full owned 72B relocated tail stays in
scope. Inputs/artifacts are `.analysis/ending-args-view/` and
`build/wip/EndingArgumentsView`; producer/diff are
`ending-args-view-build.log` / `ending-args-view-diff.txt`. The updated private
diagnostic reads the retained attested code span. No header/source change
is adopted and no unchanged exact image-loading owner is replayed.

A shared timer repair was investigated privately before committing to its
large affected scope. Both comparisons now use `(double)0.99f`. Add's
forced volatile field aliases and the probe's unused global address escape
are removed. The ordinary float-local Add merges its paths to **81/97B**,
three fields / one conversion call. Explicit double arithmetic in the fast
path restores two conversion calls but emits **103/97B**, four fields: the
compiler rounds via the parameter slot and then copies to currentF, whereas
target rounds directly through currentF. Neither Add version is adopted.
The independent Increment is **88/88B**, with the four field positions and
all ordinary bytes matching; it has no new canonical credit.

Complete target review: `.analysis/zun-timer-natural-repair-target-review.txt`.
Private sources are `zun-timer-natural/ZunTimerCommonTail.cpp` (81B Add)
and `ZunTimerDoubleFast.cpp` (103B Add). A subsequent ordinary inline
conversion helper taking `const float &` also emits **103/97B**, with the
same parameter-slot rounding and four fields; reference qualification does
not recover the target storage sequence. It is not adopted. Snapshot:
`ZunTimerReferenceRead.cpp`; producer: `zun-timer-natural-reference-read-build.log`;
current observations: `zun-timer-natural-observations.{json,asm}`. The private
current `ZunTimer.cpp` is this reference-helper variant. Earlier producers/observations use `zun-timer-natural-{build.log,common-tail-
observations.*,double-fast-build.log,double-fast-observations.*}`. Shared
ZunTimer source/probe/recipes are not edited. A real repair reaches **182
retained exact owners / 20,703B / 42 contexts**, before frontier consumers;
selection lists are `zun-timer-repair-{accepted,all}-scope.json`. Recover the
natural storage/conversion model before running that affected scope. The
independent gradient closure above needs only its own new context.

## Enemy and scene share the real rectangle and strip-copy providers

Original JP TH128 v1.00a / pinned VC10 RTM `/GL`: enemy frame call
**0x00416E53** targets the existing **0x00412550 / 303B** rectangle setter,
not a separate implementation. [SceneMesh.hpp](../src/SceneMesh.hpp) now
shares that physical view with the enemy caller. Its EAX receiver is recovered
naturally when the real setter body is linked; the former opaque member
received the mesh in ECX. Original class/TU ownership remains provisional.
The setter's final call is the already-maintained **0x00412700 / 131B**
`Ow1CopyStripPairs`; its duplicated `SceneMesh::CopyPairs` body is removed.
Target evidence: `.analysis/scene-calc-callees-review.txt` and the caller
in `ecl-large-enemy-calc-caller.txt` at 0x00416E16/0x00416E53.

The scene-only canonical rectangle still emits **303B**, with all **six**
field positions, identities and addends replayed successfully. Its **12**
ordinary differences remain at offsets 230..234 and 259..265, the two x87
coordinate additions. It stays a frontier. Its real copy support emits
**131B**, no fields, and equals all target bytes independently read through
attested Ghidra: `scene-mesh-copy-target-bytes.{txt,log}` and
`enemy-scene-mesh-canonical-copy-check.json` (all four canonical contexts).
This support check gives no new exact
credit; the copy owner already has a separate accepted context.

Only **eight frontier selectors / four contexts** consume the changed inputs;
no accepted owner changes. All three enemy recipes now include the real
SceneCalc/Rng/OpusWave01 providers, retaining each provider's existing `/Ob1`
profile even in the math-primary context. `SceneFlash.hpp`, shared timer and
ANM implementations are unchanged. Scope: `enemy-scene-mesh-affected-units.json`;
producer/comparisons: `enemy-scene-mesh-canonical-{build,check}.log` and
`enemy-scene-mesh-canonical-fields.json`. The two-root private diagnostic
uses `enemy-scene-mesh/` and `build/wip/EnemySceneMesh`.

Complete comparisons reject all eight owners. Maintained extents are frame
**4454/4609B**, composer **276/300B**, pair **577/607B**, creator **160/162B**,
collector **914/959B**, shot **551/563B**, Scene Calc **1834/1831B** and
rectangle **303/303B**. All complete field identity/addend counts agree
except the collector's already-known missing gauge and extra negative-half
reference. Matching counts do not settle offsets or ordinary bytes. Canonical
ledgers and exact totals remain unchanged: **1534 / 121396B**.

A natural `CoreFloat3` position snapshot before the rectangle call restores
its three-coordinate copy but emits **4477/4609B**, 135 fields and a 0x54
frame. The temporary occupies different stack slots; enclosing only that
call in a smaller scope changes neither the extent nor the frame. Both
trials remain unadopted. Inputs: `enemy-mesh-position-snapshot/`; producers
and complete PDB/field observations use `enemy-mesh-position-{snapshot,scoped}-*`.
Do not add inert copies or register constraints to force the target slots.

The next unresolved death provider is now fully reviewed at
**0x00417370..0x004174E0 / 369B**:
`.analysis/enemy-death-provider-review.{txt,log}`. Target ESI is the whole
ECL/enemy base; it processes optional sound/animation, drops and the capped
+300 gauge award, optionally resets/runs a death subroutine, invokes the
callback at +0x11BC, then returns **1** on every path. The frame caller still
tests its result. Preserve that observation when investigating TU/optimization
boundaries; do not replace the provider with a constant-return stub.

## Death-provider dependencies, constants and float rounding

JP TH128 v1.00a / VC10 RTM `/GL`: the 369B death owner depends on the
**228B** world-position animation creator at 0x00407EC0, **431B** counted-drop
emitter at 0x004148E0 and **834B** item creator at 0x004293D0. The separate
primary/count-drop wrapper at 0x004148A0 owns **53B**. Complete attested
reviews: `.analysis/enemy-death-callees-review.{txt,log}` and
`enemy-death-drop-shapes.{txt,log}`. These are target observations; source
class names and TU boundaries remain provisional.

The observed launch constants are **-(float pi/2)** and **2.2f**, not 1.5f.
The eight-byte read at 0x004A6B10 contains `BFC90FDB` and `400CCCCD`.
Other literals include widened float pi/half-pi, binary64 0.25 and the
unsigned random conversion factors 2^-31 / 2^-32. Evidence:
`enemy-death-constants.{txt,log}`. The initial private 1.5f source is retained
as `enemy-death-provider/EnemyDeathInitialSpeed15.cpp`, is rejected and has
no exact credit.

The emitter processes counts 0..8 as item kinds 1..9, then clears all ten
counts. The polar routine at 0x0041F7C0 writes only X/Y with FSINCOS and
separate radii; it does not initialize Z. The radial multiplier is
`0.5 + random * 0.5`: DC C9 multiplies ST1 by ST0, leaving the loaded 0.5
at ST0 before FADDP. The earlier opposite interpretation was incorrect.
Z is subsequently translated from zero. Random signed
values, their pi products and the final angle argument each round to float;
the jitter's pi product must round before multiplication by 0.25.

Private source experiments use `enemy-death-provider/`, with complete
observations in `enemy-death-{initial,joined-drops,polar-position,generic}-*`.
Joining the real emitter naturally recovers ESI for the death receiver.
A meaningful polar-position constructor hypothesis removes the extra GS
check present with a separate POD position local; that trial emits
**412/431B**, with all **25** decoded fields. Three immediate RNG-object
addresses are fields too; the emitter's exhaustive target count is 25.
This trial still lacks the separately rounded jitter product and is not
adopted unchanged.

With only the death caller, the world creator specializes state to four:
**223/228B**, RET8. An ordinary generic API probe preserves the state test
and RET12, giving **226/228B**, 14 fields; the binder consumes ESI rather
than target EAX, and the local frame differs. The generic wrapper is
**56/53B**, four fields. Death becomes **374/369B**, 17/18 fields: the
post-sound ice-gauge reload is absent. Its caller also folds tests of the
known constant return, producing **4441/4609B**. These are compiler
observations, not exact claims or settled original optimization boundaries.
No volatile access, artificial escape, register annotation or changed
compiler profile was introduced to restore those instructions.

The maintained source now combines the four real providers in
[EnemyDeath.cpp](../src/EnemyDeath.cpp), with the physical views in
[EnemyDeath.hpp](../src/EnemyDeath.hpp). Units: `enemy-finish-death`,
`enemy-world-animation-create`, `enemy-drop-emit`, `enemy-drop-emit-all`.
The final emitter explicitly rounds the jitter's pi product; it emits
**418/431B**, 25 fields. The other new canonical extents are **374/369B**,
**226/228B** and **56/53B**, respectively. These four source mappings cover
**1081 target bytes** and confer no exact credit.

All **ten complete owners / four affected contexts** were cold-built and
strictly rejected: `.analysis/enemy-death-canonical-{build,check}.log` and
`enemy-death-canonical-fields.json`. Scope:
`enemy-death-affected-units.json`; all previously accepted contracts remain
unchanged. The frame primary is now **4441/4609B**, 135 fields; composer,
pair, animation creator, collector and shot remain **276/577/160/914/551B**.
Their original per-source profiles are retained, including `/GL` everywhere
and `/Ob1` on the new provider/probe in the math-primary context. Neither the
independent SceneCalc context nor the 105-owner ANM replay was rebuilt.

All **14 distinct numeric literal payloads** agree with independent attested
reads and the candidate PE: `enemy-death-more-constants.{txt,log}` and
`enemy-death-canonical-literals.json`, together with the earlier constants
read. One binding remains unavailable: widened float pi is pooled into
unnamed candidate data, without the expected public `__real` MAP name.
Its two field payloads match, but payload equality does not authenticate a
public symbol or data owner. The emitter therefore has two unbound manifest
symbol references as well as differing code. No alias or Oracle exception
was introduced to manufacture a binding.

Changing only ownership to `EnemyDeathDropArea::Emit/EmitAll` gives the same
**418B / 56B** and field counts. That hypothesis is not adopted; original
member/free-function ownership remains unproved. Private inputs, producer
and complete observations: `enemy-death-area/`, `enemy-death-area-build.log`,
`enemy-death-area-observations.{json,asm}`. The 834B item provider already has
a complete target review and supplies additional real world-animation/binder
call sites, making it the next useful dependency to reconstruct.

Canonical totals remain **1534 exact / 121396B**; source mappings become
**1677**, including **1641** with authored origin and **141** authored
frontiers. This adds source/dependency knowledge, not exact or native-product
closure.

## Item pools expose the real binder context and a reset flag error

JP TH128 v1.00a / VC10 RTM `/GL`: complete **834B** owner at
0x004293D0 has two distinct allocation paths. Ordinary items scan **600**
0xA40-byte slots from manager+0x14, convert kind 1 to kind 2 and return the
one-past pointer on exhaustion. Kind 9 uses **100** slots from +0x18AA14;
it increments +0x1CAB1C before testing occupancy and advances the signed
cursor at +0x1CAB18 modulo 100 even when occupied. Its value category uses
the old cursor with signed %4/%8/%16/%32 at post-increment counts
256/512/1024. The gap between ordinary scan end +0x180614 and the special
pool is left unknown, not asserted to be more ordinary slots.

Target evidence is the complete item section of
`.analysis/enemy-death-callees-review.txt`. X bounds are **-192f / +192f**,
independently read in `enemy-item-limits.{txt,log}`. Both VM resets, both
script bindings (kind+232 and kind+252), sampling word 0x1010, optional
state-23/script-104 effect, sound 0x32 and opaque-white color belong to this
owner. The special path leaves occupied items unchanged apart from manager
count/cursor advancement. Its velocity helper at 0x00429970 remains an
external two-float FSINCOS provider.

The first complete private source emits **945/834B**, all **16** decoded
fields, in `build/wip/EnemyItemProvider`. Joining the real existing AnmVm
reset changes the binder's input back to target EAX. The world creator
becomes **228B**, all 14 field offsets/identities/addends and 227 ordinary
bytes agree; the sole difference is the frame allocation byte at +5
(**0x0C versus 0x10**). The earlier animation creator becomes **162B** but
still has **30 ordinary differences** across its complete owner. These are
private diagnostics, not accepted exact claims. Inputs/producer:
`enemy-item-provider/`, `enemy-item-provider-build.log`; complete observations
and comparisons: `enemy-item-provider-observations.{json,asm}` and
`enemy-item-provider-exact-diagnostic.json`.

The complete **345B** reset review in `enemy-item-reset-review.{txt,log}`
exposes a semantic error in the existing source: after clearing the VM,
target writes the timer at +0x70's previous/current/currentF fields but never
sets its +0x80 flags word. Existing `timer070.controlFlags = 0x40` instead
sets raw bit **0x80**, because bit zero is the separate initialized flag.
The target's 0x40 belongs to **VM stateFlags at +0x4B4**. The minimal repair
removes only the wrong timer assignment; memset already leaves its flags
zero. The separate stateFlags assignment is retained.

A private full-reset spelling with complete identity-matrix stores and
member resets reaches **345B** but differs at **237 ordinary bytes**; it is
not adopted. An ordinary direct AnmId initialization experiment reduces the
world creator to **221/228B**, so it is also unadopted. Retained inputs/logs:
`enemy-item-reset-repair/`, `enemy-item-reset-repair-build.log`,
`enemy-item-reset-complete-diagnostic.json`, and `enemy-item-id-initialize*`.
Neither stack padding nor register annotations were used to erase the
remaining one-byte frame difference.

The shared reset repair reaches **103 preexisting units / 38 contexts**,
including **50 retained exact owners / 7199B**. With the new item dependency,
the bounded replay selects **114 units / 43 contexts**. Selector lists are
`enemy-item-reset-previous-units.json`, `enemy-item-reset-retained-exact.json`
and `enemy-item-affected-units.json`; the running producer/comparator is
`enemy-item-replay.py`, logging to `enemy-item-replay.log`. This source change
requires those shared consumers; it is not a full-game replay. No new exact
credit is claimed while that replay is pending.


## Direct enemy collision results and precision boundaries

JP TH128 v1.00a / VC10 RTM `/GL`: circle **0x0043C570 / 232B** and
oriented box **0x0043C660 / 644B** return **0, 1 or 2**, despite the current
frame declaration returning void. Attested complete code, following bytes
and references: `.analysis/enemy-collision-provider-review.{txt,log}`.
The common hit callback is **0x0043D0C0 / 691B**, one stack player pointer,
RET4; its full review is `enemy-collision-hit-review.{txt,log}`. Source
class names and TU ownership remain provisional.

The circle takes position in EAX and one radius stack argument, RET4. Its
squared distance rounds to float after adding the two squared coordinate
differences; the individual differences are not first stored as floats.
The hit threshold is the sum of squared enemy/player radii. Outside it, the
graze expansion is max(enemy radius / 2.5, 40), with the divided radius
rounded to float. The player radius plus expansion is squared without an
intervening float store. Constants are independently read in
`enemy-collision-circle-constants.{txt,log}`: binary64 2.5 and binary32 40.
Equality is outside the tested region; preserve the observed unordered
comparison behavior too.

Both owners guard the GUI's +0x5A1C flag, player states 2/4/3 and player
+0x438EC bit 1 before calling the real hit handler. Circle returns 1 for
an otherwise valid hit when positive +0x438DC protection suppresses the
handler; box returns 0 in that case. Box rotates by negative angle with the
actual CI sine/cosine callees. The enemy interval is X=[0,length],
Y=[-width/2,width/2], not centered in both axes. Its outer player extents
are 16 times the +0xF34/+0xF38 values; inner extents use those values directly.
Outer-only overlap returns 2. The canonical frame declarations now correctly
return int. Recursive contracts establish that only the previously completed
five enemy contexts consume that header, so this does not change inputs of
the remaining reset replay.

The first standalone private circle source (`enemy-circle-provider/`) shows
why temporary precision needs review: named float coordinate differences
introduce stores absent from the target. Its current experiment uses explicit
double differences/products and one float distance boundary; it emits
**226/232B**, five fields, in the private pair context. The box emits
**551/644B**, eight versus seven target fields; a separately folded negative
half constant is extra. Complete PDB/code/field observations are retained in
`enemy-collision-pair-observations.{json,asm}`. Probe-only LTCG register/cleanup
choices do not settle the ABI in the real frame context. No source mapping or exact credit is
claimed for these private trials.

Both complete source providers are now maintained in `src/EnemyCollision.cpp`,
with ordinary API probes in `probes/enemy-collision-context.cpp`. The canonical
source additionally snapshots the initial player radius and computes the box's
negative half-width from its existing positive half-width. The target's hit
callback remains an actual external declaration, not a substitute body.
The new canonical context in `build/match-linked/EnemyCollision` emits
**220/232B / five fields** and **556/644B / seven fields**, respectively.
Both official comparisons reject the complete owned size. Whole PDB/code/field
observations use `enemy-collision-canonical-observations.{json,asm}`; the
producer and strict rejection logs use `enemy-collision-canonical-*`.
The circle snapshot changes shape-pointer scheduling to EDX and eliminates
one target reload; its returns also use caller cleanup. Register allocation
and real call contexts remain open. No exact credit is claimed. The new
source and header reach **13 owners / six contexts**, selected in
`enemy-collision-affected-units.json`. The queued final enemy replay covers
that scope, reusing the collision context only after checking its current
receipt. It replaces the first five contexts' superseded radial inputs;
the separate 103 reset consumers keep their original running replay.

Tracking validates **1680 source mappings / 144 authored frontiers**, with
**1534 exact / 121396B** unchanged. These item/collision mappings are pending
source checkpoints until the required retained exact verification completes.


The additional real circle caller **0x00408640 / 1804B** checks EAX==1 at
0x00408814 and 0x00408AA4, after passing position in EAX and one radius stack
slot. The caller relies on callee cleanup. Complete instruction evidence:
`enemy-collision-caller-code.{txt,log}`; the owned extent comprises **1781B
code + three alignment bytes + a 20B five-entry jump table** at 0x00408D38.
Its table is independently read in `enemy-collision-caller-table.{txt,log}`.
The initial `review_span` query failed when it tried to decode that owned
array as instructions; retain the failure log and do not truncate the owner
at RET. The caller decompilation is a provisional hypothesis in
`enemy-collision-callers-hypothesis.txt`, not exact evidence.

A bounded private source-ABI trial uses ordinary `__fastcall` declarations
with a copy of the real frame caller and the same compiler profiles. It
recovers target EAX position and RET4/RET12, emitting **226/232B** and
**570/644B**. Shape-pointer scheduling/reload and ordinary code still differ;
it does not settle original declarations and is unadopted. Inputs, producer
and whole observations use `enemy-collision-fastcall/`,
`enemy-collision-fastcall-build.log` and
`enemy-collision-fastcall-observations.{json,asm}`. Canonical declarations
remain cdecl frontiers, with their differing emitted cleanup recorded above.

The next private trial changes the initial radius snapshot to float and
uses existing TH128-style sinf/cosf APIs. Circle becomes **234/232B**;
box becomes **582/644B**, retaining seven fields. The float API wrappers
restore the target's extra float load/store after each trig call. This is
compiler/source-shape evidence, not proof of the complete original source.
The typed IbVec2 bounds experiment materializes the four bounds but emits
**529/644B** and changes rotation ordering. Both are unadopted; retain
`enemy-collision-float-math*` and `enemy-collision-vectors*`. No flag sweep,
forced register, artificial clobber or padding was introduced. Further
natural progress should use real caller/geometry ownership evidence, rather
than erase these differences by adding inert operations.


## World-frame byte survives natural ownership and type trials

JP TH128 v1.00a / VC10 RTM `/GL /Ob1`: the **228B** world creator still
has all **14 fields** and exactly one differing byte, frame allocation at
+5 (0x0C versus 0x10). Three bounded natural trials leave the same complete
comparison: a three-coordinate value constructor, a section-index RAII lock
whose destructor unlocks after copying the result, and an independent LTCG
TU containing the unchanged creator body. Inputs, producers and full owned
comparisons use `enemy-world-value-position*`, `enemy-world-lock-lifetime*`
and `enemy-world-separate-unit*`. Neither shared headers nor profiles changed.
These results reject those explanations for the unused four frame bytes;
they do not justify padding or dummy locals. Original TU/late optimization
context remains unresolved.

A consistent private AnmId value-type model rebuilds every participating TU
against copied headers. Default-zero plus unsigned-value constructors require
replacing seven aggregate initializers with ordinary constructor calls.
The initial default-only attempt correctly fails C2552 on old aggregates;
its inputs/log remain in `enemy-world-id-type*`. The complete model in
`enemy-world-id-constructors*` emits **234/228B** for the world creator and
**168/162B** for the resource creator. It adds a result-buffer zero store
before registration, absent from the target. It is unadopted; the shared
AnmId definition remains unchanged.

The adjacent 26B factory at 0x00407E90 supports considering an ID-constructor
ownership model. A separate world-ID constructor with real death/item callers
emits **228B / 14 fields**, but still allocates 0x0C and moves the final
Supervisor flag test after the ID copy. The target tests before copying.
Complete observations and explicit field-position rejection:
`enemy-world-id-constructor-observations.{json,asm}` and
`enemy-world-id-constructor-diagnostic.json`. Its class/TU inputs and producer
are retained in `enemy-world-id-constructor*`; it is unadopted. Equal length
and neighboring helper names do not settle ownership.

The emitter's unnamed widened-pi references now have a more precise producer
observation: in the retained collision context both point to 0x00411040,
`.rdata+0x40`, bytes `00000060fb210940`. The enclosing PDB contribution is
**24B at .rdata+0x38**, owned by **`* CIL *`**, with no object name. Neither
public nor actual static MAP symbols names the literal. Evidence:
`enemy-item-anonymous-pi-owner.json`. A neighboring object's public name is
not an ownership anchor for this pool; no alias or Oracle exception was added.

## Real player hit reaction and collision member ABI

JP TH128 v1.00a / VC10 RTM `/GL /Ob1`: the complete **691B** owner at
0x0043D0C0 sets player state 4, creates script 83, creates **32** script-84
world effects, assigns their positions, resets the +0xF80 timer, conditionally
queues sound 2, sets the +0x438D8 protection timer to current **6 / previous 5**,
binds player animation script 0, then applies the card bonus/flag branches.
There is no life-count write in this owner. Target code/references:
`enemy-collision-hit-review.{txt,log}`. The protection float is independently
read as **6.0f / 40C00000** in `enemy-hit-timer-constant.{txt,log}`.

The card branch tests active bit 0 and +0x28 current time. At time >=60 it
clears the bonus and bits 1/2/6; earlier, a nonzero +0x3C gate sets bit 6.
The world/UI ID lookup returns immediately on a match and skips ID zero.
These are target observations, not a claim about later life-loss behavior.

The first real hit source emits **696/691B**, all **27 fields**. The isolated
context specializes the first generic CreateVm's state/flags to zero and
removes two target stack arguments; the hand-written lookup also introduced
an extra null test before falling through to the UI list. An ordinary generic
CreateVm API probe retains all observed input parameters, while a small inline
early-return lookup uses the existing AnmManager search logic. The revised
source emits **691B**, with all 27 field identities/types/addends and all four
numeric payloads equal. The first six field positions still differ. Full
replay records **152 differing bytes**: 139 in the first 160B and 13 in the
final bonus/epilogue block; the middle **465B** agrees after field replay.
That interior agreement grants no exact credit. Inputs/producers:
`enemy-hit-provider*`, `enemy-hit-lookup*`; complete diagnostic:
`enemy-hit-lookup-complete-diagnostic.json`, exhaustive contract:
`enemy-hit-contract.json`. The probe's initial incomplete AnmId include failure
and corrected bounded resume remain in their separate logs.

A coherent private Player member model recompiles all participating TUs
against the same partial player layout. It naturally specializes the circle
and box receiver to the existing player global, retaining position EAX and
**RET4 / RET12**. The hit member retains the target player stack parameter and
RET4. No explicit fastcall hint, dummy clobber or changed profile is needed.
Whole private extents are **226/232B**, **570/644B** and **691/691B**; field
counts are **5/7/27**. The hit still has the same 152-byte complete difference.
Evidence: `enemy-player-members/`, `enemy-player-members-build.log`,
`enemy-player-members-observations.{json,asm}` and
`enemy-player-members-hit-diagnostic.json`. Original class naming is still
provisional; this is a compatible physical/member model, not proof of names.

That member model and full hit body are now maintained in
`src/EnemyCollision.cpp`, with the shared partial layout in `src/EnemyFrame.hpp`.
The old +0xF78 damageMode name becomes state. The frame and ordinary API probes
call the actual members; the generic CreateVm probe preserves its full input
interface. New unit `enemy-collision-apply-hit` covers all **691B / 27 fields**.
No exact row was added. Tracking/progress now derive **1681 mappings / 145
authored frontiers**, with **1534 exact / 121396B** unchanged.

The final member/header/source scope is **14 owners / six linked contexts**,
recorded in `enemy-hit-affected-units.json`. It is disjoint from the original
**103 reset consumers / 38 contexts** already being replayed. The final enemy
queue cold-built all six changed contexts, replacing the earlier free-function
inputs without reusing their old collision receipt. The AnmId/global timer
inputs stayed fixed. Final results and canonical emissions follow below.


## Complete bounded reset and enemy member replay

JP TH128 v1.00a / VC10 RTM: the shared reset repair completed its **103 existing
consumers / 38 contexts**, including **50 retained exact owners / 7199B**, with
zero retained rejections. Commit `a4dbb82` contains only removal of the wrong
timer flags assignment. Original replay `enemy-item-replay.py` completed
**114 comparisons / 43 contexts**; its first 11 enemy owners used superseded
inputs and remain historical. Final `enemy-item-radial-replay.py` cold-built
**14 current enemy owners / six contexts**; all completed with nonexact
rejection, no new exact candidate and no infrastructure failure. Replacing
those 11 superseded enemy results yields **117 owners / 44 contexts** of
final affected coverage. No full-game replay was run.

Evidence under `.analysis/`: `enemy-item-replay-results.json` and matching log;
`enemy-item-radial-replay-results.json`, matching log, per-owner `.json/.err`;
`enemy-item-final-<first-unit>-observations.{json,asm}` for all six current
linked contexts. The 14-unit scope is `enemy-hit-affected-units.json`, disjoint
from `enemy-item-reset-previous-units.json`'s 103 existing consumers.

Final primary-context emissions (candidate/target B; decoded field count):
frame **4438/4609; 135**, compose **276/300; 2**, frame-animation creator
**162/162; 11**, pair **577/607; 4**, collector **914/959; 19**, shot
**563/563; 16**, death **375/369; 17** (target 18), world creator
**228/228; 14**, emitter **419/431; 25**, all-drops **55/53; 4**, item
**945/834; 16**, circle **226/232; 5**, box **570/644; 7**, hit **691/691; 27**.
Equal sizes remain nonexact. The generic CreateVm API probe prevents the
prior state/flags argument elimination; shot now reaches 563B, but its
complete comparison rejects differing field positions.

Fresh whole-owner diagnostics confirm world **one differing byte at +5**
and frame-animation **30 differing bytes**, with all 14/11 fields replayed.
`enemy-item-final-{death,frame}-exact-diagnostic.json` records both; these are
private diagnostics, never acceptance receipts. Shot rejection is
`enemy-item-final-shot-diagnostic.json`. The maintained hit still has all
27 identity/type/addend counts and four literal payloads equal, but **152
full replay differences** and six differing field positions:
`enemy-hit-canonical-complete-diagnostic.json`. No match row changed;
**1534 exact / 121396B** remains the canonical total. The native product is
not closed by these linked-family frontiers.


## Stored rectangle bounds and centered player collision owner

JP TH128 v1.00a / VC10 RTM `/GL /Ob1`: the complete **350B** owner at
0x0043C410 compares a centered enemy rectangle against player bounds at
**+0xF1C/+0xF20** (minimum X/Y) and **+0xF28/+0xF2C** (maximum X/Y).
It halves incoming size components in extended precision, then rounds each
computed boundary to float. Four direct references come from the reviewed
1804B owner at 0x00408640. Target size is in EAX, position in EDX, global
player in ECX, plain RET. Source member ownership is a hypothesis, not
original naming evidence.

If the initial rectangles miss, this owner replaces the enemy bounds with
a **fixed +/-24** square around its position and retries overlap for return
2. It does not add 24 to enemy half-size. Initial overlap passes the common
GUI/state/flag guards and returns 1 even if positive protection suppresses
the hit reaction. Equality stays inside the range; ordered rejection tests
preserve target unordered behavior. Full target instructions, complete
extents, no interior references, adjacent bytes and incoming references:
`.analysis/enemy-collision-rectangle-callers-review.{txt,log}`.

The separate **660B** owner at 0x0043CB30 has the same trig/float boundaries
as the existing 644B rotation owner, but both enemy axes are centered:
**X=[-length/2,+length/2], Y=[-width/2,+width/2]**. The 644B owner instead
uses X=[0,length]. Outer player extents are 16 times its +0xF34/+0xF38
values; inner checks use those values directly. Outer-only overlap returns
2; positive protection returns 0. The complete target keeps its player in
ESI and position in EAX, then cleans three float stack arguments. No incoming
reference was found by the full function query; original retention and class
ownership remain open. Do not replace its explicit receiver with the global
merely because other collision owners specialize that way.

The fixed-square literal is independently read as binary64 **24.0**, bytes
`0000000000003840`; half is binary64 0.5. Evidence:
`enemy-collision-rectangle-constants.{txt,log}`. Exhaustive fields decoded
from the cached attested instruction extents are **5** for rectangle and
**6** for centered box, in `enemy-rectangle-target-fields.json`.
Maintained source/API probes and complete frontier recipes now cover both
owners; the partial Player view names only the four newly observed bounds,
leaving +0xF24/+0xF30 unknown. Current affected scope is **16 frontier owners /
six contexts**, `enemy-rectangle-affected-units.json`. Compilation/comparison
is pending; no exact row changes.

An ordinary inline `CollisionShape::Radius()` accessor was tested before
this source join. It leaves the existing circle **226B / five fields** and
its complete raw code SHA unchanged from the canonical member context.
It therefore does not explain the target's shape reload after FNSTSW; the
hypothesis is unadopted. The retained canonical support receipt was checked
before compiling only the changed private TU and relinking with the same
profiles. Inputs/producer/whole observations:
`enemy-circle-accessor/`, `enemy-circle-accessor-build.py`, matching build log,
and `enemy-circle-accessor-observations.{json,asm}`. No flags, forced loads or
register annotations were introduced.


## Rectangle zero-difference candidate from real bounds lifetimes

JP TH128 v1.00a / VC10 RTM `/GL /Ob1`: the 350B rectangle owner now has a
**private full-extent zero-difference candidate**, all **five** field
positions/identities/types/addends and both literal payloads equal. This
is not yet canonical exact credit; the maintained inputs are undergoing
cold comparison in six affected contexts.

Initial scalar bounds emit **330/350B**, five fields, but reuse one float
stack slot and keep size in ESI across comparisons. Two ordinary `IbVec2`
values for minimum/maximum restore the target **16B** frame, complete bound
stores before comparisons and **size EAX / position EDX**. Comparing stored
player bounds on the left also restores target operand order. That source
emits **338B**: the first GUI failure's shared zero-return block is emitted
before the hit path, unlike the target's final zero return. Those private
inputs/producer/complete observations are `enemy-rectangle-vector-bounds*`.

A normal conditional hit branch, graze `else` branch and final `return 0`
produce **350B** with all ordinary bytes equal after the five address fields
are replayed. No artificial memory access, padding, ABI hint or profile
change is involved. Whole-owner evidence:
`enemy-rectangle-shared-zero-observations.{json,asm}` and
`enemy-rectangle-shared-zero-diagnostic.json`; source/producer/log share the
same prefix. The diagnostic explicitly remains `accepted_exact: false`.
Both independently read target constants, half and 24.0, match actual
candidate data bytes. Source class names remain provisional.

The centered box's target locals also show repeated 12B spacing between
XY values. A bounded existing-ZunVec3 experiment leaves Z untouched but
emits **526/660B**, still with an extra negative-half field; it does not
recover the target stack layout. Reusing positive halves for negation in
that experiment gives **514B / six fields**. These vector sources are
unadopted (`enemy-centered-three-vectors*`, `enemy-rectangle-vector-bounds*`).
The simpler maintained scalar body with derived negative halves emits
**527/660B / six fields** in the final private context. This removes the
spurious negative-half pool identity; it does not settle the missing float
copy boundaries or aligned frame.

The first canonical compile failed because the new IbVec2 declaration lacked
its direct `InterpBatch1.hpp` include. Failure is preserved in
`enemy-rectangle-collision-build.log`; the corrected complete build is
`enemy-rectangle-collision-resume.log`. No failed build received a receipt.
That earlier scalar-source result and inputs remain separate as
`enemy-rectangle-initial-*`. After adopting the zero candidate and derived
negative halves, `enemy-rectangle-replay.py` cold-builds all **six contexts /
16 owners**; no old collision receipt is reused. Source/header inputs stay
fixed until completion. Exact remains **1534 / 121396B** while it runs.


## Real graze reward exposes global-view alias differences

JP TH128 v1.00a / VC10 RTM `/GL /Ob1`: the complete **163B** owner at
0x0043E090 increments the +0x80 graze counter up to **99,999,999**, awards
**100** ice gauge capped at 10,000, queues threshold sounds 0x4A/0x49,
creates a state-23/script-175 world effect at the supplied position, then
queues pan sound **0x2C** using position X. Position is in EDI; the return
has no stack cleanup. All **11** fields and the post-first-sound gauge reload
belong to this extent. Direct references are 0x00408883/0x00408B67 in the
1804B bullet-state owner and 0x0042BF60. Full attested target evidence:
`player-collision-remaining-review.{txt,log}`. The same query reviews the
561B laser collision owner; the neighboring 737B owner has 731 Ghidra body
addresses in three ranges, so its six physical gap bytes must not be cropped.
No source/extent claim was made for those other owners.

A bounded private reward body accesses the graze counter through the current
physical game-state view at **g_Ow9Game +0x80**, keeping the existing named
+0xAC gauge member and real Sound/World-Create providers. It emits **163B**,
all **11 field identities/types/addends**, but early ESI save/restore and
field positions differ. Its full 163B replay has **73 byte differences**;
`player-graze-provider-diagnostic.json` explicitly remains nonaccepted.
Source/root/producer/log/whole observations: `player-graze-provider*`.
No new canonical source or exact row is derived from this equal length.

Reusing the existing independent `g_Pr4B4D40` declaration instead, although
bound to the same target counter address, emits **166/163B / ten fields**,
loses the gauge reload and changes position from EDI to EBX. This trial is
`player-graze-existing-counter*`; complete size rejection is retained in its
separate diagnostic. The compiler treats distinct source global objects
differently from a field inside the game-state view. This is evidence to
investigate original object ownership, not permission to arbitrarily merge
or split globals merely to recover a reload.

The real new consumer also changes support code generation: game-view reward
context gives death **368/369B / all 18 fields** and collector **909/959B /
20 fields**; independent-counter context gives death **370B / 17 fields**
and collector **910B / 19 fields**. These are complete support-context
observations, not their maintained primary-owner measurements and not exact
claims. In particular, equal collector field counts can still hide an extra
negative-half identity and a missing gauge reference. Header/global ownership
is not settled; shared definitions and the active 16-owner canonical replay
remain unchanged. No dummy address escape, barrier or profile change was used.


## Accepted complete 350B player rectangle collision

JP TH128 v1.00a / pinned VC10 RTM `/GL /Ob1`: **0x0043C410 / 350B** is now
canonical exact, unit `enemy-collision-rectangle`, maintained in
`src/EnemyCollision.cpp`. Final cold primary-TU PDB ownership, all **five**
reviewed fields and every byte pass the linked Oracle. Actual candidate
binary64 **0.5 / 24.0** bytes equal the independently attested target reads.
Accepted evidence: `.analysis/enemy-rectangle-accepted.result.json`; original
cold comparison: `enemy-rectangle-replay-enemy-collision-rectangle.json`;
complete literal/full-byte cross-check: `enemy-rectangle-canonical-literals.json`.
There is no cropped extent, masked score, injected padding or register hint.

The final affected comparison completed **16 owners / six cold contexts**:
rectangle exact, **15** expected owned-size, field-position or ordinary-byte
rejections. Both COFF and linked recursive contracts establish that scope,
with no preexisting accepted owner. All six final receipts verify. Scope,
producer and results: `enemy-rectangle-{affected-units,all-kinds-scope}.json`,
`enemy-rectangle-replay.py`, matching log/results and per-owner `.json/.err`.
All six complete PDB/code/field dumps are
`enemy-rectangle-final-<first-unit>-observations.{json,asm}`. No full-game or
unchanged prior reset replay was run.

Other primary-context measurements stay as recorded in the earlier final
member replay; the newly maintained centered box is **527/660B / six fields**,
not exact. In particular world remains 228B / one differing frame byte,
frame-animation remains 162B / 30 differences, and shot remains 563B with
rejected field positions. Private graze-context support emissions are separate
observations and do not replace those primary measurements.

Tracking/progress now derive **1683 mappings / 146 authored frontiers**,
**1535 exact / 121746B**, including **1501 authored / 120372B**. Only the new
350B rectangle enters matches.csv. The diagnostic linked family still does
not prove native product closure or original class/TU ownership. Knowledge
checkpoints `08aeed7` and `6b92b22` retain the target facts and rejected shapes
that led to this natural bounds/branch model.


## Game-state users and unchanged graze ownership trials

JP TH128 v1.00a / VC10 RTM `/GL /Ob1`: target users associate the graze
counter **0x004B4D40** with startup and replay state, while gauge
**0x004B4D6C** has the observed reward/threshold consumers. Complete bounded
references for base 0x004B4CC0 and both fields are
`.analysis/player-graze-state-users.{txt,log}`. Startup owner 0x00425E60
writes gauge 10000 at 0x00425F02 and counter zero at 0x00425F79; owner
0x00426430 passes base **0x004B4CC0 in EDI** to the play-time method at
0x00427420. Full target bodies: `player-graze-game-state-review.{txt,log}`.
These observations support reusing the existing startup physical view;
they do not settle original C++ global-object ownership.

Using `StartupGameState::field080/field0AC` through the current game-state
base gives the same private **163B / 11 identities / 73 byte differences**
as the raw field pointer. A three-coordinate position member model also
leaves the same full comparison and is unadopted. Inputs/producers/full
observations and diagnostics use `player-graze-state-view*` and
`player-graze-position-member*`. The maintained reward uses the existing
startup view and the simpler free function, with no shared declaration
changes. The previously observed independent-counter 166B/ten-field result
remains separate; do not merge/split globals simply to change alias effects.

## Complete bullet frame state machine and owned table

JP TH128 v1.00a / pinned VC10 RTM `/GL /Ob1`: owner **0x00408640 / 1804B**
is represented in `src/BulletFrame.cpp/.hpp`. Its full extent is **1781B code,
three alignment bytes and a five-DWORD jump table** at 0x00408D38. Complete
attested bytes are `bullet-frame-whole-bytes.{txt,log}`; earlier instruction,
reference and table reviews are `enemy-collision-caller-*`. All **63** target
fields are declared in `bullet-frame-update`, including the table-base
address and five local case destinations. No physical tail is cropped.

The physical bullet view holds two existing AnmVms at **+8/+0x4F0**, position
at **+0x9D8**, velocity at **+0x9E4**, hitbox at **+0x9F8**, state at **+0xA2A**,
scale transition at **+0x1154**, and age/lifetime timers at **+0x1184/+0x1198**.
Bullet +0x430 is the first VM's **anmFileEntry**, supplying sprite dimensions;
+0x438 is that VM's **integerVariables[0]**, signaling the spawn transition.
These offsets agree with the independently reconstructed VM layout. This is
a physical view, not a new allocation-size or original-class-name claim.

State 1 runs ex-motion steps until their summed repeat request is zero,
then full motion and player collision. State 2 moves by a half-step, tests
collision after age >=8, and enters state 1 immediately if the VM integer
register is nonzero: that transition can therefore move **1.5 steps** during
one update. A state-2 hit interrupts both VMs when the shadow flag is active;
the active-state hit interrupts the first VM. State 3 takes a dying half-step.
State 4 joins the common tail without motion. State 5 waits while age <3,
creates the cancel effect when age==3, and joins half motion from age >=3.
Cooldown can decrement inside each ex loop and again at the common tail;
that apparent repetition is in the target, not a reason to simplify it.

The common tail applies wrap/bounds rules, decrements bounds grace, updates
the first VM and optionally the second, and resets/removes the bullet if
bounds or first-VM completion require it. Player detection uses the real
rectangle/circle members, and graze uses the real 163B reward source. Cancel
motion uses **velocity * timeScale rounded to float, then *10.0 rounded to
float**, with duration 30/mode 6. The timeout step is **-1.0f**, not +1.
The running lifetime timer does no lazy initialization; its lower threshold
is widened **0.99f**, upper is **1.01f**. Independent target payloads:
`bullet-frame-constants.{txt,log}` and
`bullet-frame-countdown-constant.{txt,log}`. The initial positive-countdown
draft is retained separately in `bullet-frame-initial/` and was corrected
before canonical compilation or source acceptance.

Known ANM, sound, collision, interrupt, effect-motion and bullet-motion
providers are joined with their existing per-source profiles. Nine ex-motion
interfaces and the scalar interpolation boundary remain unjoined. The scalar
body already exists internally in AnmVmScript.cpp; exposing its real shared
ownership remains separate work. Ordinary source declarations are retained;
no fabricated register ABI, provider body or fixed return fills those gaps.

The first helper-oriented private body emits **1116B / 47 fields** because
large helpers remain outlined. Direct per-state operations then emit
**1900B / 65 fields**, exposing extra GS checks, outlined interrupt wrappers,
a repeated dispatcher call and two missing effect-reference argument fields.
Using real three-coordinate value construction, direct interrupt calls and
the target's do/while repeat structure gives **1864B / 63 fields**. Its
inventory matches **57 external identity/type/addend counts** plus six local
fields, without proving field offsets or local destination offsets. A
broader API-root proposal in `bullet-frame-value-api-source/` was not used;
the maintained bullet probe calls only Update.

Direct timer scale reads and float/double vector-scalar overloads give
**1812/1804B / 63 fields** privately. Unlike the preceding 1864B variant,
its inventory does **not** match: two TimeScale references are missing and
two float-vector helper calls remain outlined. It still has an aligned
**0x30** frame versus target's unaligned 0x20, and unresolved call
conventions/copy scheduling. Rechecked identities/types/addends are in
`bullet-frame-scalar-types-final-inventory.json`; the preceding variant's
inventory must not be carried forward to this different source shape.
No exact credit is claimed. Source-shape snapshots, build logs and full
PDB/code/field observations are `bullet-frame-{initial,helper,state-body,
value-api,scalar-types}*`. The first method's cookie was removed through
meaningful vector value construction; compiler profiles were unchanged.

New source mappings/recipes select only **two new owners / two linked
contexts**: `bullet-frame-update` and `player-graze-register`. The completed
cold producer is `bullet-frame-replay.py`; log/results share that prefix.
The complete primary owner for bullet is **1744/1804B / 61 fields**, rejected
on size. Its inventory additionally lacks two CamPos address arguments, while
the two outlined vector helper calls remain. The support bullet in graze's
context emits 1684B; neither support nor private measurements replace primary
Oracle evidence. Final full observations are
`bullet-frame-final-<unit>-observations.{json,asm}`; rechecked inventories are
`bullet-frame-*-final-inventory.json`.

Graze's primary context is **163B / 11 fields**, rejected on field positions;
full private diagnostic `bullet-frame-final-graze-diagnostic.json` confirms
11 identity/type/addend counts and **73 complete-extent byte differences**.
Both rejection .err files are retained. Both new receipts and the old rectangle
receipt verify, and all **1706** preexisting recipes are unchanged. All-kind
scope is `bullet-frame-all-kinds-scope.json`; no existing accepted source
context consumes the six new source/header/probe files. No full-game replay
was run. Source ledgers now describe **1685 mappings / 148 authored frontiers**,
with **1535 exact / 121746B** unchanged. Native product closure remains open.

## Bullet ex-step semantics and a rejected interior-reference hypothesis

JP TH128 v1.00a target / VC10 context: complete entry review
`bullet-ex-entry-review.{txt,log}` covers **116B at 0x0040AB10** and
**158B at 0x0040ADF0**. No source mapping or exact claim is added here.
The first method receives the bullet in EDX; the second receives it in EAX
and saves it in ESI. These are observations, not source ABI annotations.

Flag 1 clears itself with XOR and returns one when timer current at +0xD60
is greater than 16. Otherwise it constructs a temporary speed increment
`float(5.0 - (double)timer.currentF * 5.0 * 0.0625)`, adds the base speed,
sets XY velocity from heading and that rounded speed, increments the timer
at +0xD5C and returns zero. The `DC C9` multiply changes ST1, leaving the
5.0 value in ST0; reading it as ST0 multiplication produces the wrong
formula. Both literal payloads are directly read at **0x004A6808 / 5.0**
and **0x004A6848 / 0.0625** in `bullet-ex-entry-bytes.{txt,log}` and decoded
in `bullet-ex-entry-constants.json`. The extra speed is 5 at currentF zero
and zero at currentF 16; integer current 17 takes the clear/repeat path.

Flag 8 clears bit 8 and returns one when current at +0xDF0 reaches duration
at +0xE20. Otherwise heading becomes AddAngles(heading,
float(angularVelocity at +0xE04 * TimeScale)); speed adds acceleration at
+0xE00 times TimeScale, XY velocity is rebuilt, timer at +0xDEC increments,
and it returns zero. Both methods call **0x0040D110**, whose complete 32B
read contains FSINCOS, writes X/Y only, and returns with RET 8. Existing
ZunTimer::Increment remains a separate known nonexact dependency; no shared
repair or fabricated polar implementation is introduced by this review.

Ghidra reports a READ from **0x0040AA5A to 0x0040AB14**, inside flag 1.
That is not evidence for a valid second entry. Full predecessor review
`bullet-ex-predecessor-review.{txt,log}` establishes unsigned **index <=6**
before JMP [index*4 + **0x0040AAF4**]. Its seven DWORD slots occupy
**0x0040AAF4..0x0040AB0F**; 0x0040AB14 would require index 8, which the guard
rejects. The predecessor's existing **384B** ledger extent correctly keeps
355B code, one alignment byte and the 28B table. No boundary or database
mutation is needed. Keep this generated-reference hypothesis separate from
the actual indexed load and its guard.

## Real ex-step sources, math visibility and the polar frontier

JP TH128 v1.00a / pinned VC10 RTM `/GL /Ob1`: the natural ex-step trial
represents the complete 116B initial-speed owner and 158B angular owner.
It refines the existing bullet's unknown region with timers at +0xD5C and
+0xDEC, acceleration/angular velocity at +0xE00/+0xE04 and duration +0xE20.
Existing later offsets stay unchanged. No register ABI annotation, padding,
barrier, volatile field or new compiler switch is used.

With the real **normal-COFF** AddAngles provider and an unjoined polar
boundary, the two methods emit **119/116B** and **158/158B**. The latter has
all five identity/type/addend counts but **44 full replay byte differences**:
its returned heading goes through an extra stack rounding store and is then
kept on the x87 stack across speed arithmetic. Input/producer/full evidence:
`bullet-ex-source/BulletFrameEx.initial.cpp`, `bullet-ex-private-build.py`,
`bullet-ex-private-observations.{json,asm}` and matching family observations.
The diagnostic refuses unequal complete extents; it never crops 119 to 116.

Joining a real natural C++ cos/sin polar body together with **LTCG** AngleMath
changes the methods to **117/116B** and **156/158B**. The scalar math return
now lands directly in heading as in the target, but the polar receiver uses
ESI and both ex owners retain their bullet in EDI. The polar body itself is
**34/32B**, with two intrinsic math calls instead of target FSINCOS. Full
inputs, producer and observations are `bullet-ex-source/BulletFrameEx.cpp`,
`bullet-ex-providers-build.py` and `bullet-ex-providers-*`. This remains a
failed provider reconstruction; it is not adopted as a matching callee and
none of these near sizes enters the exact ledger.

Keeping the original unjoined polar interface while joining real LTCG
AngleMath yields **119/116B** and **158/158B / five fields / zero full replay
byte differences** privately. Field positions and identities also agree.
The Math `/GL /Ob1` profile already exists in ANM linked contexts; this is a
real provider-visibility hypothesis, not a compiler-switch search or a
changed ABI. `bullet-ex-angle-build.py` / `bullet-ex-angle-observations.*`
retain the isolated result. The original target's 32B polar body is still
unreconstructed, as is the correct shared Increment threshold; the complete
caller comparison does not settle either provider or native product closure.

Maintained `src/BulletFrameEx.cpp` joins the two real ex methods into the
bullet caller, with ordinary declarations for the polar boundary. Four
owners / three cold contexts are selected by both artifact kinds in
`bullet-ex-{affected-units,all-kinds-scope}.json`; no preexisting accepted
owner consumes the changed inputs. `bullet-ex-replay.py` is the serial cold
producer, with matching log/results and per-owner rejection/result files.
The private zero-difference result is not yet an accepted match while that
canonical replay is running.

## Canonical 158B angular step and bounded turn-mode trials

JP TH128 v1.00a / pinned VC10 RTM `/GL /Ob1`: complete **158B** owner
at **0x0040ADF0** is now exact in `bullet-ex-angular-acceleration`, source
`src/BulletFrameEx.cpp`. The primary-TU MAP/PDB owner and every one of its
five DIR32/REL32 fields pass with **zero ordinary byte differences**.
Canonical acceptance: `bullet-ex-angular-accepted.result.json`; cold producer
`bullet-ex-replay.py`, complete log/results and per-owner `.json/.err` files
share its prefix. This accepts a caller with its real declared polar boundary,
not the unadopted 34B cos/sin provider or the incorrect shared timer literal.
The existing bullet Update probe alone roots the bullet; no artificial ex
API root, function-pointer escape or register convention was added.

The cold affected replay completes **four owners / three contexts**: this
one pass, initial-speed 119/116B rejection, Update 1744/1804B rejection, and
graze's 163B field-position rejection. Graze's separate complete diagnostic
still finds 11 identities/types/addends and 73 byte differences. Both
artifact-kind contracts in `bullet-ex-{affected-units,all-kinds-scope}.json`
select these four and no preexisting accepted owner. All three current cold
receipts and the unchanged rectangle receipt verify. Complete final code,
PDB and fields are `bullet-ex-final-<first-unit>-{methods,family}.*`;
graze diagnostic is `bullet-ex-final-graze-diagnostic.json`. No broad replay
was run. All preexisting recipes except the two affected frontier caller
contexts are unchanged.

Ledgers/progress become **1536 exact / 121904B**, including **1502 authored /
120530B**, **1687 mappings / 149 authored frontiers**. The partial bullet view
names the observed initial/angular timers, acceleration and duration while
preserving all existing offsets. Native product closure remains open.

The next three modes are fully reviewed in `bullet-ex-modes-review*`:
0x0040AE90 / 433B, 0x0040B050 / 427B, 0x0040B200 / 453B, all contiguous
with no reported external interior reference. On period expiry they play the
configured sound, increment turn count, choose relative/absolute/player-aimed
heading, optionally add aim from position +0x10D8, restore configured speed,
and lazily reset the timer at +0xE34. The final turn rebuilds XY velocity,
clears ex bit 0x10 and requests another dispatcher iteration. Between turns
speed is `speed - currentF * speed / duration`; the running timer has the
observed widened 0.99f / float 1.01 thresholds. No source mapping is added yet.

Private `bullet-turn-source/` plus `bullet-turn-private-build.py` joins real
OpusWave07 without its old probe. Initial complete sizes/field sets already
agree: **433B / nine fields / 18 differences**, **427B / nine / 18**, and
**453B / eleven / 19**. Resetting current before previous recovers ten bytes
in each, leaving **8 / 8 / 9 differences** in `bullet-turn-refined-*`.
Compound slow addition and a meaningful float speed snapshot leave the same
result (`bullet-turn-speed-snapshot-*`); the earlier gradient snapshot finding
does not transfer to this different compiler context. No source is adopted.

One/two remaining bytes are player-angle argument EAX instead of target ECX;
the other seven are the slow-tick x87 operand order. The fully attested
`bullet-turn-player-angle-users*` lists 16 direct references, no reported
pointer reference. Its call convention cannot be recovered by introducing an
unused address escape. The existing Ow7 probe contains such a store; it was
not reused in these trials. Also keep `::AddAngles` explicit if including
OpusWave07.hpp: that header's legacy namespaced declaration would hide the
real global AngleMath function and bind a different source symbol. These are
unresolved provider/context facts, not new exact claims or edits to old results.

The same complete target query reviews **347B at 0x0040B550**, the flag-40
reflection/count owner. It calls known left/right wall providers and the
unjoined bottom-wall helper at 0x0040B4F0, optionally changes speed and counts
successful reflections. It remains unimplemented; boundary constants and the
bottom helper need direct review before source adoption.

## Reflection source shapes and directly verified boundary constants

JP TH128 v1.00a / pinned VC10 RTM `/GL /Ob1`: private complete comparisons
now give **81B / one field / zero differences** for the bottom-wall owner
at **0x0040B4F0**, and **347B / nine fields / zero differences** for the
reflection step at **0x0040B550**. These are not ledger credit while canonical
cold comparison is pending. Maintained proposal: `src/BulletFrameBounce.cpp`.
Full target review is `bullet-turn-angle-bottom-review*` and
`bullet-ex-modes-review*`; private full diagnostics are
`bullet-bounce-radius-observations.{json,asm}` and its producer/build log.
The existing angular step still compares 158B / five fields / zero differences
in this joined private context (`bullet-bounce-radius-ex-observations.*`).

The bottom wall tests y >=448. When bounce mask 0x10 is clear, it negates
heading and mirrors position as **448 - y + 448**, retaining the target's
floating operation order; replacing that with 896 - y is not the observed
source shape. With mask 0x10 set it still returns one without moving or
turning. Its one literal is binary64 448, not a float comparison constant.

The reflection step first tests point bounds, then handles top, bottom,
right and left in that order. Multiple contacts count **once per update**;
mask 0x10 still permits reporting/counting contacts. It optionally replaces
speed only when the configured float is greater than **-990.0**, rebuilds
XY velocity, plays sound on a reported contact and clears ex bit 0x40 when
the count reaches its limit. Inside the playfield it returns before this
completion check. Do not simplify those seemingly unusual boundary rules.

Attested `bullet-bounce-constants.{txt,log}` independently reads binary64
**-990 at 0x004A6718**, **448 at 0x004A6600**, **192 at 0x004A65D8** and
**-192 at 0x004A6608**; decoded payloads are `bullet-bounce-constants.json`.
The first full source reused real sprite bounds with width/height zero.
That emits **357/347B / ten fields**: a zero-times-half operation and its
extra 0.5 reference survive precise floating evaluation. A natural single
radius point-bounds predicate removes that different operation and gives the
complete 347B result. No arithmetic padding, compiler switch, register hint
or assembly is introduced. Preserve `bullet-bounce-{initial,radius}-*` as
separate failed/successful source-shape observations.

Only six owners / four cold contexts consume the changed physical header
and new source. Both artifact-kind contracts are recorded in
`bullet-bounce-{affected-units,all-kinds-scope}.json`. Exactly one preexisting
exact owner is affected: the 158B angular step. The serial producer is
`bullet-bounce-replay.py`, with matching log/results and per-owner files.
Executable inputs stay fixed through all four builds and comparisons.

Additional turn-mode trials remain unadopted. Direct owner-field timer code
still gives **8 / 8 / 9** ordinary differences; a whole-tick speed snapshot
increases all three full extents by **6B** and is rejected on size. An existing
EgfVec3 const-member player-angle hypothesis, joined with a real body, still
uses argument EAX and leaves the same caller differences; that direct-return
provider emits **102/108B**. It does not settle original API ownership.
Inputs/producers/full observations use `bullet-turn-{direct-timer,member-angle,
tick-snapshot}*`. No address escape, ABI annotation or changed profile rescues
those candidates; the old Ow7 source and exact context stay unchanged.

## Operator handoff, verified reflection and withdrawn epsilon claims (2026-12-02)

The operator ended the reconstruction goal and requested code/document
cleanup and handoff. The unfinished typed vector-return trial was terminated;
`bullet-path-value-interrupted.txt` records that it has no completed result.
No new reconstruction or broad replay is part of this cleanup.

Complete frozen-input `bullet-bounce-replay.py` finished six owners / four
contexts: bottom **81B exact / one field**, reflection **347B exact / nine
fields**, and retained angular **158B exact / five fields**. The initial,
frame and graze owners retain explicit rejection results. All four current
receipts and the unchanged rectangle receipt verify. All four literal payloads
agree with attested reads and original PE data (`bullet-bounce-canonical-literals.json`).
Only the two new reflection owners enter matches.csv.

Independent target data at 0x004A6818 is **3F1A36E2E0000000**, widened
0.0001f. Four prior OpusWave18 units incorrectly bind it as
**3F1A36E2EB1C432D**, binary64 0.0001. Actual compiler/target bytes in
`epsilon-withdrawal-audit.json` prove the mismatch. The 231B + 231B laser
moves and 317B + 273B bullet acceleration claims are withdrawn (**1052B**).
Their source and recipe still need the repair and complete **17-owner /
seven-context** comparison in `epsilon-affected-units.json`; no historical
result was rewritten. Literal-symbol/address replay alone did not prove the
payload. Check real data bytes before restoring these claims.

Canonical totals after +428B new reflection and -1052B unsupported claims:
**1534 exact / 121280B**, including **1500 authored / 119906B**, **1689 source
mappings / 153 authored frontiers**. Seven claims / 1258B remain withdrawn
including timer Add/Increment and SaSinF. Gradient 193B remains restored in
its real callback context. Current state is in RE_HANDOFF.md and PROGRESS.md.

The 409B path trial is 379B with direct atan2 or a const double local,
and **385B** with atan2f and the corrected widened epsilon. No owned-size
match exists. The typed TransitionStep<IbVec3> return trial was interrupted
before observation. The 1038B flag-100 review needed a separate complete
512-instruction export (`bullet-ex-flag100-full-code.txt`); the earlier review
truncates after 250 instructions. Keep its GS cookie and imported normalize
call. Neither owner has a new maintained source mapping.

## Repairing the OpusWave18 epsilon payload (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: the four accelerated laser/bullet steps
need `(double)0.0001f`, preserving the target's binary32 rounding before
widening. Binary64 `0.0001` is a different value. The source now uses that
natural conversion and all four recipes bind `__real@3f1a36e2e0000000` at
0x004A6818. Fresh attested bytes (`epsilon-repair-target.txt`) and the cold
linked literal payloads agree: `000000e0e2361a3f`.

The first cold context compares all six complete primary owners successfully:
25B rewind, 57B fade, 231B + 231B laser steps and 317B + 273B bullet steps,
including all fields. `epsilon-repair-literals-ow18-timer-rewind.json` also
checks the five literal uses against the original PE. This source checkpoint
keeps the four repaired units as frontiers until their complete affected
scope finishes. Input closure independently confirms **17 owners / seven
contexts**, listed in `epsilon-repair-groups.json`; the serial producer is
`epsilon-repair-replay.py`, with log, per-owner results and literal checks
under the same `.analysis/epsilon-repair-*` prefix. No whole-game replay or
compiler/profile change is involved.


## Completed epsilon recovery and corrected atan wrapper (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: the affected epsilon replay completed
**17 owners / seven cold contexts**. Four repaired owners and ten retained
owners pass their complete PDB extents and every field; the three prior
frontiers still reject. All seven receipts verify. All **21 literal uses**
compared against the original PE agree, including the fresh attested epsilon
read. Diagnostic sizes/fields are unchanged: Bullet update **1744/1804B /
61/63 fields**, graze **163/163B / 11 identities / different field positions**,
and initial speed **119/116B / four identities**. Evidence:
`.analysis/epsilon-repair-{replay.log,results.json,frontiers.json}` and the
per-context literal files. The four **1052B** epsilon claims are restored.

The former `SaSinF` wrapper is now correctly named **SaAtanF** and calls
`atan` in source; the recipe binds **__CIatan**, not __CIsin, at 0x0048FBE0.
A bounded scan of pinned `libcmt.lib` finds `_atan_.obj`'s 282B section
uniquely at 0x0048FBA0, with __CIatan at +0x40. This archive identity
diagnostic does not grant exact credit. The attested complete **21B** wrapper
loads a float, calls that entry, rounds through its float argument slot and
returns with RET 4; no external interior references are present. Its cold
canonical comparison then proves the full 21B owner and one call field.
All **11 affected owners / one context** pass. Evidence is
`.analysis/atan-wrapper-{target-review.txt,crt-identity.json,replay.log,results.json}`.
Its existing compiler-generated exclusion remains; no authored credit is
added for this wrapper.

Canonical totals are **1539 exact / 122353B**, including **1504 authored /
120958B**, with **1689 mappings / 149 authored frontiers**. Only the two timer
claims / 185B remain withdrawn. Profiles, ABI declarations and TU LTCG
ownership are unchanged; native product closure and runtime proof remain open.

## Completed typed-vector path trial; helper size is insufficient (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: the previously interrupted
`bullet-path-value-build.py` now completes, reusing the freshly verified
BulletFrameBounce support objects and compiling the private caller/view plus
unchanged maintained TransitionSteps source. The full path owner at
0x0040B7D0 is **386/409B**, with five provisional field identities. It remains
rejected on complete size; the C-style output candidate's 385B result is a
separate failure. The typed interpolator binding is a hypothesis, not a
proved target API. Evidence is `.analysis/bullet-path-value-{resumed-build.log,
functions.json,observations.json}`; no private bytes/source enter the ledger.

The typed member provider itself emits **783B**, with all four target fields
at **25/74/415/671**. A complete diagnostic replay of the same unchanged
member in this session's current canonical TransitionSteps context still
finds **200 ordinary byte differences**, first at **+0xA3**, against target
0x004065D0. `transition-step-vec3-initial-comparison.{json,asm}` retains that
result with explicit `accepted_exact = false`; the owner remains mapped to
the independent AnmVmScript frontier. No source ownership was reassigned.

Fresh attested target code covers all **783B / 292 instructions**, equals
the original PE, and ends at 0x004068DE. Use
`transition-step-vec3-target-full-code.txt` and `-target-coverage.json`;
`-target-review.txt` intentionally retains the ordinary 250-instruction
query's truncated code alongside its boundary/reference observations.
The first difference lies in mode 7: target loads end.x at +0xA3 between
the integer start.x and start.y loads; the generic member copies all three
start components first and initially loads the local start.x operand.
ESI restoration and later operand scheduling also remain different.

The earlier free-function typed-return trial is already documented under
"Typed interpolation view and real damage providers": **783B / 57 normalized
instruction differences** (a different metric from the 200 byte offsets).
Its source and diff were selectively restored from the verified local archive
into `.analysis/restored/.analysis/enemy-vector-value-typed/` and the matching
`-diff.txt`. Compare those retained inputs before repeating generic member
or inheritance trials. No compiler-profile, ABI annotation or shared-source
change is justified by matching 783B and four field positions alone.

## Vector addition spelling does not explain member scheduling (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: two bounded private four-TU contexts retain
`/GL /O2 /Ob1 /Oy-` and the ordinary TransitionSteps two-input probe. Only
private copies of IbVec3::operator+ differ. Sequential x/y/z result assignment
instead of constructor arguments, and a separate rhs-first addition spelling,
each produce the same complete **783B / four-field** vector member. Both
retain **200 target byte differences**, and **zero ordinary byte differences
from the unchanged generic-member baseline** after excluding its four address
fields. The integer control remains **335B / six fields / zero target byte
differences** in both private images; it acquires no new canonical credit.

Inputs, cold producers and full-owner observations are
`.analysis/vector-{sequential,rhs-first}/`, corresponding `-build.py` / build
logs and `-observations.json`; images are `build/wip/VectorSequential` and
`VectorRhsFirst`. The shared sources and accepted receipts are unchanged.
These failures rule out those two ordinary operator spellings in this context;
they do not settle the original vector API or compiler scheduling generally.
Next compare the retained typed free-function shape in a small context before
changing the shared ANM helper or any of its accepted callers.

## Small typed free-function context reaches 26 vector-helper byte differences (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: extracting the retained typed free-function
body into a private primary TU, with real two-input callers and the unchanged
TransitionSteps/OpusWave18/timer sources, emits the complete **783B** owner
with four fields at **25/74/415/671**. Its full diagnostic replay has **41
ordinary byte differences**, first +0xF2; mode 7 now agrees. This changes both
API shape and the calling/TU context, so it does not independently prove which
change explains the scheduling. All profiles retain /GL /O2 /Ob1 /Oy-.

Using the target's mode-17 operand ordering, `start = cur + vel1` and
`vel1 = vel1 + end`, reduces that full-owner difference count to **26**.
Remaining offsets are **272,273,277,278,286,287,289,290,291,292,293,294,295,297,
327,330,336,339,746,747,751,752,762,763,768,769**. They cover mode-17 Y/Z x87
addition order, start/output store scheduling, and the final linear result's
Y/Z addition order. Reversing the final vector addition spelling in a separate
cold private context leaves **26 differences**; that spelling is not a fix.
All three private free-function images' binary64 3.0 payloads agree with the
original PE (`vector-free-literals.json`). No constant or code bytes are patched.

Evidence is `.analysis/vector-free-{small,mode17,final-order}/`, matching
`-build.py` / build logs / `-observations.json`; mode17 additionally has
`vector-free-mode17-diff.txt`. The existing shared AnmVmScript owner, accepted
sources, recipes, ledgers and receipts remain unchanged. These are complete
private diagnostic replays, not canonical acceptance. The older 57 normalized
instruction differences remain a different metric; current progress is measured
as replayed byte offsets over all 783B. Next work from the preserved mode17
candidate and the full 292-instruction target export, before changing any
shared source or rebuilding its consumers.

## Vector result lifetime and copy-add trial (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM, same five-TU small /GL context: naming the
mode-17 result, storing it into start and returning that local leaves the
complete **783B / four-field / 26-byte-difference** result unchanged.
`.analysis/vector-free-named-result/`, its producer, observations and diff
retain the failed lifetime hypothesis. A private consistent header copy with
operator+ implemented by copying *this and invoking a natural componentwise
operator+= expands the full owner to **899B**, with four fields and complete
decoding. It is rejected on full owned size, not compared as a cropped 783B
slice. Evidence is `.analysis/vector-copy-add-*` and `build/wip/VectorCopyAdd`.
The initial duplicate private/canonical pragma-once template inclusion failed
compilation; its log is retained separately. The corrected private context
uses one consistent header definition and completes the cold link.

These experiments do not replace the 26-difference mode17 candidate. No
shared source, exact ledger, compiler profile or accepted consumer changed.

## Exact player shot height/sound callback and adjacent callback scope (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: **0x004401E0..0x00440202 / 35B** is now
`th128::ClearShotHeightAndPlayHit`, in PlayerShotHitSound.cpp. It clears the
shot's float height at +0x6C, plays sound ID 21 with global player x at +0xECC,
and returns zero. The attested definition at **0x004B1CB0** has its +0x30
callback slot at **0x004B1CE0**, containing 0x004401E0. The complete damage
caller at **0x0043EC01..0x0043EC10** loads global player into ECX, shot into
EDX, pushes the position pointer and calls definition +0x30. Together with
RET 4, this establishes the three-argument fastcall callback; unused ECX and
position parameters are genuine interface parameters, not invented clobbers.
Partial class/field names remain reconstruction names.

The canonical four-TU context uses the real SoundManager body and existing
sound probe, plus an actually exercised callback slot. No shared source or
compiler profile changes. Complete primary-TU ownership, 35 owned bytes and
the exhaustive **DIR32 +3 / REL32 +26** field set pass with zero differences.
The real call is SoundManager::PlaySfxWithPan at 0x004584A0; linking a made-up
fastcall sound declaration is unnecessary. Target span/caller/table evidence
is `.analysis/player-small-callback-span.txt`, `player-shot-hit-caller-review.txt`
and `player-shot-hit-definition-data.txt`. Cold canonical producer log/result:
`player-shot-hit-sound-canonical-{build.log,comparison.json}`. No previous
exact unit consumes the new inputs; no whole-game replay was needed.

The adjacent Bullet callback at **0x004091A0..0x004091C7 / 40B** was also
completely span-reviewed. If pointer 0x004B8954 is nonzero and bits 0 or 2
of its +0x60 word are set, it returns 1; otherwise it calls 0x00408D50 with
the incoming ECX manager moved into ESI. The database's function at
0x004091BE is only the tail of this reviewed 40B owner, with no external
interior reference. Keep that entire scope; no new source/exact credit is
assigned to the callback or its unjoined provider here. Evidence:
`.analysis/bullet-small-callback-span.txt`. The unreferenced 0x0043E210 angle
wrapper also remains unmapped; its hidden output/float-wrapper origin needs
separate review before treating it as authored source.

Canonical totals: **1540 exact / 122388B**, including **1505 authored /
120993B**, **1690 mappings / 149 authored frontiers**. The vector helper's
26-difference private candidate is retained independently.

## Pi/two-pi literal identity invalidates ten earlier claims (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: fresh attested data reads and original PE
bytes at **0x004A6580 / 0x004A6578** are **400921FB60000000 /
401921FB60000000**, widened binary32 pi/two-pi. A fresh canonical-profile
normal COFF build of unchanged AngleMath.cpp emits **400921FB54442D18 /
401921FB54442D18** for _kPi/_kTwoPi instead. Those are different data values,
even where exhaustive relocation replay gives identical code bytes.

The bounded manifest audit finds 21 owners referencing these two addresses.
Ten prior exact claims / **1486B** are withdrawn: normalize-angle **144B**,
add-angles **153B**, shortest-angle-difference **99B**,
core-math-shortest-angle-diff2 **99B**, ow5-angle-diff **99B**,
ow7-bullet-reflect-left/right **108B each**, ow16-rand-angle **66B**, and
ow17-start-ring-effect-red/green **306B / 304B**. Seven retained exact owners
already name the correct widened bit patterns; their code is not re-replayed
by this audit. The remaining four selectors were frontiers already. The
negative-pi field names in these manifests already use the widened bits.

Private evidence: `.analysis/angle-constant-identity-read.{txt,log}`,
`angle-constant-audit-build.log`, `angle-constant-compiler-audit.json` and
`angle-constant-invalid-claims.json`. Historical results are unchanged.
Only status/recipe frontier metadata and ledgers change at this checkpoint;
source remains unchanged until its affected cold comparisons can run.
The six source/support dependency sets are saved in
`angle-constant-affected-by-source.json` (union **162 owners / 31 contexts**).
This direct-source closure is a starting scope, not a recursive-header claim.
CoreMath / OpusWave05 / OpusWave16 / OpusWave17 give four smaller repair
contexts; shared AngleMath and OpusWave07 are separate larger scopes.

Canonical totals after withdrawal: **1530 exact / 120902B**, including
**1495 authored / 119507B**, **1690 mappings / 159 authored frontiers**.
Together with timer Add/Increment, twelve claims / 1671B remain withdrawn.
The new 35B shot callback and independent codegen claims for callers of angle
helpers are retained; their call identity does not prove the callee's data.

## Five pi claims restored with actual widened literals (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: CoreMath, OpusWave05, OpusWave16 and
OpusWave17 now explicitly widen `3.1415927f` / `6.2831855f` to double.
The five real-symbol bindings use **400921FB60000000 / 401921FB60000000**.
All **19 affected complete owners / four cold contexts** pass; recursive
quoted-input closure agrees with the selected source/support scope. All
**26 literal uses** agree with original PE data, and all four receipts are
current. Full source profiles and LTCG ownership are unchanged.

Restored claims / **874B**: core-math-shortest-angle-diff2 and ow5-angle-diff
**99B each**, ow16-rand-angle **66B**, ring red/green **306B / 304B**.
Private producer, groups, complete per-owner results and payloads use the
`.analysis/angle-small-repair-*` prefix. No historical result was altered.
AngleMath (three claims / 396B) and OpusWave07 (two / 216B) remain frontiers
with unchanged source. Their combined direct source/support scope is
**143 owners / 27 contexts**, saved in `angle-constant-remaining-scope.json`;
verify recursive closure before changing them, and combine their overlapping
Bullet contexts in one repair replay. Timer Add/Increment are separate.

Current totals: **1535 exact / 121776B**, **1500 authored / 120381B**,
**1690 mappings / 154 authored frontiers**. Seven claims / 797B remain
withdrawn. This is data-identity repair, not new runtime/product closure.

## Four more exact shot callbacks, with real VM receiver context (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: the definition at 0x004B1CB0 has five
callback slots +0x2C..+0x3C. Complete attested neighborhood/per-owner spans,
existing reviewed boundaries, adjacent padding and external references cover:

- **0x0043FFB0 / 11B**, tracked target pointer/ID reset at shot +0x54/+0x64.
- **0x004401E0 / 35B**, the previously exact height/SFX callback, retained.
- **0x00440360 / 11B**, second tracked-target reset body.
- **0x004404A0 / 5B**, genuine zero-return callback; the complete target body
  has no state update or hidden tail, so this is not a placeholder stub.
- **0x004405F0 / 68B**, signed definition byte +0x1C indexes a player option
  (stride 0xE4, primaryVm at player +0x8780 + index*0xE4). It resolves the real
  AnmId through AnmManager, normalizes VM floatVariables[0] (+0x440) twice,
  writes shot velocity.y (+0x30), and returns zero.

The five source signatures have player ECX, shot EDX and one stack callback
argument with RET 4. Unused argument meaning and original class names remain
provisional outside the separately reviewed +0x30 hit call. Physical player,
shot and definition views reuse the existing PlayerOption/AnmId layout;
there is no register declaration or ABI spoofing.

The first private six-TU context produced **62/68B / three fields** for the
last callback. Both NormalizeAngle calls were present; the missing field was
the caller's global AnmManager load. All GetVmById calls in that context used
the same global receiver, allowing LTCG receiver specialization. Adding a
real GetVmById operation on an independently supplied manager, with its result
consumed by the probe, restores the real EDX receiver and the target **68B /
four fields**. This is a supported public API call, not a clobber, barrier,
unused address escape or forced calling convention. The existing reset/hit
callbacks remain fastcall because their live definition-table slots require it.

Canonical cold construction uses the actual SoundManager, AnmManager and
AngleMath bodies and unchanged per-TU /GL profiles. All **five complete
primary-TU owners / 130B / six exhaustive fields** pass. Only the affected
family context is replayed; the existing 35B owner is retained, and four new
owners add **95B**. Evidence: `.analysis/shot-callback-neighborhood-span.txt`,
`shot-callback-small-{a,b,c}.txt`, `shot-callback-family-{initial,general}-observations.json`
and `shot-family-canonical-*`. The initial incomplete AnmId include-order
failure is retained separately; no shared header was edited to work around it.

The source/header expansion adds five consumers to the next AngleMath repair
scope: the current union for AngleMath/OpusWave07 is **148 owners / 28 contexts**,
regenerated in `angle-constant-remaining-scope.json`. The earlier 143/27 scope
was corrected from the saved union before this expansion. These caller matches
do not restore NormalizeAngle's independently withdrawn constant identity.

Current totals: **1539 exact / 121871B**, including **1504 authored / 120476B**,
**1694 mappings / 154 authored frontiers**. Five pi claims / 612B and two timer
claims / 185B remain withdrawn. The vector helper stays at 26 private differences.

## Remaining pi repair: core codegen passes, dependency replay in flight (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: explicitly widening `3.1415927f` and
`6.2831855f` in AngleMath.cpp produces the complete **144B / 153B / 99B**
normal-COFF owners with zero differences, including exhaustive relocations.
The actual _kPi/_kTwoPi data and negative-pi literal uses agree with the
original PE; this closes the earlier constant-payload counterexample for
these newly built objects, without rewriting historical evidence.

The source edits (including the two OpusWave07 reflection pi expressions)
and two real-symbol binding edits remain uncommitted at this intermediate
knowledge checkpoint. All five repaired selectors stay frontier. Recursive
input closure confirms exactly **148 owners / 28 contexts**, with overlapping
contexts built once. Serial producer `.analysis/angle-remaining-replay.py`
records complete results per owner and successful-owner literal payloads in
`angle-remaining-{results,literals}.json`, with the running log in
`angle-remaining-replay.log`. The three core passes do not yet authorize
restoration: finish the full affected scope and check the retained owners
before accepting the source checkpoint. No whole-game replay is involved.

## Timer assignment-expression trial without volatile accesses (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM, private canonical-profile two-TU context:
a plain `current = (int)(currentF += value)` Add implementation, with the
widened 0.99f threshold and no volatile accesses, reinterpret casts or source
noinline annotations, still produces **103/97B / four fields**. Its complete owner is
rejected on size; no cropped comparison is used. This assignment-expression
shape does not solve the earlier natural Add mismatch.

The same source's Increment retains **88/88B / four fields /
zero complete-replay byte differences**, with both 0.99f/1.01f threshold
payloads checked against the original PE. This is private diagnostic evidence
only: no shared timer source, recipe or exact claim changes while the pi
consumer replay is in flight. Inputs/producer/results:
`.analysis/zun-timer-assignment/`, `zun-timer-assignment-build.py`, build log
and `zun-timer-assignment-observations.json`. Finish the pi scope before a
shared timer change, and batch any timer source cleanup into its complete
known-consumer comparison rather than invalidating the live pi receipts.

## Remaining pi owners restored after the complete consumer replay (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: **all five remaining pi claims / 612B**
are restored with explicit binary32-to-double widening. The complete
normal-COFF owners NormalizeAngle **144B**, AddAngles **153B** and
ShortestAngleDifference **99B** pass with their exhaustive relocations and
actual _kPi/_kTwoPi data. The two /GL wall reflections **108B each** pass
with __real@400921fb60000000, all fields and their complete PDB contributions.

The full recursive affected scope completed **148 owners / 28 cold contexts**:
**83 retained exact passes, five repaired passes, 60 frontier rejections**.
No other frontier becomes exact. All **29 literal uses** in successful owners
have actual candidate/target payload equality; coverage was checked against
all relevant declared fields, including repeated uses. All 28 build receipts
verify. Per-TU profiles, /GL ownership and normal support choices are retained.
The changed sources are only AngleMath.cpp and OpusWave07.cpp; overlapping
contexts were built once, rather than replaying the whole game.

Evidence is `.analysis/angle-remaining-{groups,results,literals}.json`,
`angle-remaining-replay.log` and each owner JSON/error result. The three
Bullet/Player frontiers retain complete diagnostics: frame **1744/1804B /
61/63 fields**, graze **163/163B / 11 identities / wrong positions**, and
initial speed **119/116B / four identities**. Their current observations are
`angle-remaining-frontier-diagnostics.json`; historical epsilon/bounce results
were not overwritten.

The literal fix matters beyond naming an address: an input equal to binary32
pi is equal to the target's upper threshold, whereas it exceeds the old full
binary64 pi threshold and enters the positive wrap branch. The unchanged
negative bound already had the widened magnitude. This is a static consequence
of the attested data and compared condition, not a runtime-Oracle claim.

All ten pi claims / 1486B withdrawn by the audit have now been restored across
the two bounded repair scopes. Current canonical totals: **1544 exact /
122483B**, including **1509 authored / 121088B**, **1694 mappings / 149 authored
frontiers**. Only timer Add/Increment / **185B** remain withdrawn. Product
closure, original TU ownership, runtime validation and the 26-difference
private vector helper remain separate open work.


## Named real-literal binding audit and game-thread multiplier withdrawal (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: the 27B owner at **0x00427710**
multiplies its input by **100.0**, not 1000.0. The original PE constant at
0x004A6590 is **4059000000000000**. The existing source and recipe named
1000.0 (`__real@408f400000000000`), so its historical code-field replay did
not establish the identity of that data. The exact claim is withdrawn pending
repair and the complete affected comparison. Historical results are unchanged.

A bounded audit compared all **553** manifest fields named `_real@...` or
`__real@...` with their original PE payloads, including **294** fields in
then-accepted units. This owner is the only additional accepted mismatch;
the other two mismatches are the already-withdrawn timer thresholds. This
checks declared literal payload identity, not arbitrary named data or whole
product closure. Evidence: `.analysis/all-real-literal-binding-audit.json`; the fresh attested
`.analysis/gt-scale-original-read.txt` confirms both the literal and complete
27B body plus following padding.
The changed source/header/probe closure is **49 owners / five contexts**
(`.analysis/gt-scale-affected-groups.json`).

The fully local-header timer trial removes the inherited Increment noinline
declaration as well as source annotations and the unused probe address escape.
Increment still has **88B / four fields / zero diagnostic differences**;
ordinary separate Add assignments still emit **103/97B / four fields**, with
parameter-slot rounding. No timer source change or exact credit is adopted.
The earlier assignment trial actually inherited the maintained header's
Increment declaration; its source-only annotation removal did not prove that
annotation absent from the whole context. Evidence: `.analysis/zun-timer-direct-*`
and `.analysis/zun-timer-direct/`. Next timer work must address storage/conversion
semantics rather than repeat assignment spelling trials.


## Game-thread multiplier restored with complete consumer closure (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: **GtSet1CMul100 at 0x00427710 is exact
again**, after correcting the source multiplier to binary64 100.0 and naming
the source/API/recipe accordingly. The full **27B** primary-TU contribution,
DIR32 at +8 and FTOL2_SSE call at +13 match. The compiled real constant
`__real@4059000000000000` contains **0000000000005940**, equal to original
0x004A6590. The fresh attested read also covers the complete target body and
following padding (`.analysis/gt-scale-original-read.txt`).

The complete recursive source/header/probe scope is **49 owners / five cold
contexts**: **44 retained exact passes, one restored pass, four frontier
rejections**. All five receipts verify against current inputs; profiles and
LTCG TU ownership are unchanged. Full frontier observations remain separate:
frame 1221/1227B (94/94 fields), scene exit 166/168B (19/19), destruction
entry 18/20B (2/2), startup 1422/1467B (144/152). These are complete PDB
contributions, not cropped matches. All four decode completely and remain
unaccepted. No whole-game replay or tool change was needed.

Evidence: `.analysis/gt-scale-repair-{groups,results,literals}.json`,
`gt-scale-repair-replay.py`, its terminal log, per-owner JSON/error files and
`gt-scale-frontier-diagnostics.json`. A new bounded named-real check covers
all **553 fields / 294 accepted fields** and finds no accepted mismatch;
only the two withdrawn timer thresholds remain inconsistent
(`.analysis/all-real-literal-binding-repaired-audit.json`). Canonical totals
return to **1544 exact / 122483B**, **1509 authored / 121088B**. Historical
results and withdrawal evidence remain unchanged.


## Game-thread factory exact through actual thread shutdown (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: **CreateGameThread at 0x00426910 is
109B exact**, including all **eight** address fields. It allocates 0x78B,
inlines the existing constructor, calls Config::ResetDefaults and memset,
clears the first input-repeat array item at 0x004D59E8, invokes D3D9
EvictManagedResources, sets frame flags bit 4 and replayMode +0x74, stores
frame global 0x004B8954 and launches startup entry 0x00426420. Source:
[GameThreadFactory.cpp](../src/GameThreadFactory.cpp). Fresh complete target
and reference evidence: `.analysis/game-shutdown-current-span.txt`; all six
incoming direct calls hit the entry, with no factory interior reference and
three following INT3 bytes before 0x00426980.

The initial natural factory is **107/109B**: the loader proc takes ESI and
the result stays EDI. Linking the actual ThreadInf::Stop restores loader
proc EDI and result ESI, giving 109B. The scalar input-state view still
moves the zero store past vtable loads; using the existing `g_DwwKeyRepeat[0]`
array view restores their observed order. This is an actual existing input
array, with no fabricated address escape, volatile access, alignment storage,
barrier or register hint. Private complete comparisons:
`.analysis/game-thread-factory-{first,real-stop,array}-diff.txt`.

The loader now aliases actual ThreadInf instead of maintaining a second
partial class. Its typed startEntry/running/stopRequested fields replace
proc/f10/f0c; the simplified probe Stop (100ms one-shot wait) is removed in
favor of the maintained 200ms wait/retry/CloseHandle implementation. Its
canonical **126B / sixteen fields** remain exact, with the call now bound
to actual ThreadInf::Stop at 0x0046ACF0. An independent supplied ThreadInf
receiver exercises the real generic operation in the factory probe.

The complete recursive affected scope is **two owners / two cold contexts**,
with **235B / 24 fields** exact and both receipts current. The factory
six-TU context uses ordinary O2 constructor inlining, preserves /Ob1 for
GuiLaserWave and CleanSmallWaveA, and keeps ThreadInf's existing ordinary
O2 profile. All TUs retain /GL. No other existing exact source context
consumes the changed loader header/source/probe. Producer/results:
`.analysis/loader-factory-canonical.py`, its terminal log and per-owner
JSON/error files; scope: `loader-factory-final-scope.json`.

The source explicitly casts the maintained zero-argument startup entry to
the launcher's thread-start pointer type. The exact comparison establishes
the address supplied to the launcher; the original C++ pointer bridge and
runtime ABI closure remain unproved, as for the existing startup entry.
Canonical totals: **1545 exact / 122592B**, **1510 authored / 121197B**,
**1695 mappings / 149 authored frontiers**. The 1233B shutdown body and
20B self-deletion wrapper remain open; the latter's manual cleanup emits
18B and does not justify unused stack storage.


## Complete game-thread shutdown source and owned-field inventory (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: the complete **1233B** shutdown at
0x00426430 now has a maintained natural C++ candidate,
[GameThreadShutdown.cpp](../src/GameThreadShutdown.cpp), and a nonexact
`game-thread-shutdown` recipe. It has three observed entry calls, no
external interior reference and a contiguous RET 4 extent. Fresh evidence:
`.analysis/game-shutdown-current-span.txt`; full relevant callee interfaces:
`game-shutdown-opaque-interfaces.txt`. Ghidra's extraout-ECX arguments are
ignored; the source uses observed object pointers and established APIs.

The target contains **124 fields: 79 DIR32 and 45 REL32**. The original PE
has no base-relocation records, so its absolute-address operands were reviewed
alongside the complete decoded call inventory; using only PE relocations
would miss all 79 absolute fields. Reviewed bindings:
`.analysis/game-shutdown-reviewed-linkages.json` and the canonical recipe.
No code bytes, physical tail or address field is cropped from comparison.

The source expresses both full disposal and retry retention: scene modes
10/11 ensure a pause VM at (384,392), mode 12 sets retention bit 2, modes
4/16 position it at (480,392), and mode 14 caps metadata +0x68 at 9 and sets
bits 8/1 as observed. Full disposal conditionally destroys replay, then both
scene owners, pause, GUI, player, bullets, item pool, lasers and sound-test
state. Retry cleans the GUI, transfers the retained scene pointer, disables
pause/bullet/replay chains and zeroes the item pool. Both paths then handle
enemy retention, dispose remaining managers, cut the frame's chains, clear
the frame global, issue the conditional BGM command, stop buffers and set
the clear colour/readiness state. Callee implementations remain independently
classified; this source presence is not runtime or exact credit.

The first private POD-vector trial emits **1255/1233B**, with a GS cookie.
It also used the incorrectly decoded X literal 192; that source is retained
as failed evidence and never accepted. The fresh data read proves 384.0f,
392.0f and 480.0f (`game-shutdown-literals.txt`). Using the existing IbVec3
constructor gives the target's ordinary **0x10 frame without a GS cookie**;
no compiler switch, volatile access, padding or register hint is changed.

The first canonical candidate is **1228B / 123 fields**. A genuine generic
SoundManager command call restores the omitted singleton receiver and
constant filename: **1240B / 125 fields**, containing all target identities
and one extra LeaveCriticalSection IAT field. A generic CreateVm call with
its result consumed gives **1242B / 125 fields**; that alone does not recover
the API: the nested pause helper is 103/79B with GS, whereas its existing
full-family context is exact. These rejected hypotheses are separate complete
contributions, not cropped matches. All nine declared real/string payload
uses agree with the target in the canonical observations.

Joining the six missing real providers from the already-established
PauseVmCreation family restores its nested helper's **79/79B diagnostic
shape** and gives the shutdown **1238/1233B / 125 fields**. The shutdown's
0x10 frame agrees, all target field identities are present, and the only
extra identity is LeaveCriticalSection IAT 0x0049A08C: the candidate loads it
twice instead of retaining one load. Field positions, zero-register lifetime
(EDI versus target ESI), mode-branch placement, BGM argument selection and
final byte-flag promotion still differ. The size delta alone is not a measure
of byte equality. The complete canonical comparator rejects the contribution;
no shutdown or additional helper credit is claimed.

A subsequent natural pauseVm field-reference trial emits the identical full
1238B function hash and the same 125 fields. Reference spelling does not
recover the target's retained slot address; do not repeat that hypothesis.
The final source/probe/recipe, 24-TU context and receipt are current. Profiles
of added AnmManager, AnmVmScript, MotherCallbacks, Chain, ThreadInf and
CleanBatchC come from the established PauseVmCreation context. Existing
profiles, including EHsc owners and the ordinary O2 SupervisorTime exception,
are unchanged. All 24 TUs retain /GL.

Evidence prefixes: `.analysis/game-shutdown-{natural,typed-first,generic-sound,
generic-vm,pause-closure,field-reference}-*`; final complete observations and
nine literal checks are `game-shutdown-field-reference-fields{,-literals}.json`.
The maintained source/header/probe affect **one new owner / one context**
(`game-shutdown-final-scope.json`); no old exact unit was replayed. Current
canonical totals stay **1545 exact / 122592B**, **1510 authored / 121197B**;
source presence increases to **1696 mappings / 150 authored frontiers**.


## Shutdown reaches full extent with reviewed ABI and tail types (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: ShutdownGameThread now has the complete
**1233/1233B** extent, but remains nonexact with **125/124 fields** and
ordinary register/control-flow differences. The strict comparator rejects
its exhaustive field inventory. All target identities are retained plus one
extra LeaveCriticalSection IAT field; all nine real/string payload uses agree.

A relevant provider mismatch was isolated first: the full linked CbcChainCut
body is 125B but swaps chain/entry between ECX/EDX. A genuine independent
direct call with unknown chain/entry does not prevent that private convention;
the parent remains 1238B. Its old probe uses a volatile function pointer;
that constraint is not copied. A fresh attested query records **59 direct
call references** and no registered address-taking reference
(`.analysis/game-shutdown-chain-cut-xrefs.txt`). The known independent
ECX-chain/EDX-entry boundary is the same one already used by the exact Ending
owner. Leaving this separately owned provider outside the caller link restores
the caller ABI without changing declarations, compiler flags or the provider's
own /GL ownership. Other real dependencies remain in the **23-TU** context;
original mixed ownership and native shared-product closure are still unproved.
This is a cold caller context, not a same-primary-object relink control.

The remaining tail had a ternary producing SETNE/add-three instead of target
branch pushes. Two ordinary EnqueueBgmCommand branches restore PUSH 4/3.
A const char view of the actual flags byte restores byte load/mask and signed
promotion; it is an object-representation read, with no volatile access or
compiler barrier. Together these source corrections give the target extent.
The chosen registers still differ; size equality grants no exact credit.

Evidence: `.analysis/game-shutdown-{generic-chain,chain-boundary,tail-types}-*`;
`game-shutdown-tail-types-fields.json` includes the complete current owner and
all fields, with a separate nine-use literal check. The full-provider recipe
and receipt are retained in `game-shutdown-full-provider-chain-generic-*.json`.
The new generic chain probe operation was not retained after its rejected
hypothesis. Existing source mappings/exact counts are unchanged.


## Shutdown disposal and member-destructor models rejected (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: two further natural lifetime models do
not remove the remaining shutdown differences. Neither is adopted.

An inline typed helper that captures a pointer, tests it, explicitly calls
its destructor and then ::operator delete replaces the thirteen delete
expressions. Unlike the useful Ending destroy-entry correction, this parent
remains **1233B / 125 fields**: all target identities plus the extra
LeaveCriticalSection IAT field. The register/field-position mismatch persists.
The helper is reverted, not retained as an extra source abstraction. Failed
source: `.analysis/game-shutdown-explicit-disposal-source.cpp`; full owned
observations, literal checks and rejection use `game-shutdown-explicit-disposal-*`.

A separate private model expresses the entire cleanup as an ordinary,
unannotated C++ member destructor over the same FrameThreadState layout.
All compiler profiles and the reviewed Chain-cut boundary are retained.
VC10 naturally puts this on the stack: the body reads [EBP+8] at +0x3C4
and ends with RET 4, while remaining **1233B / 125 fields**, with all target
identities and the same extra import. All nine real/string uses still agree.
Thus RET 4 alone does not identify a free stdcall cleanup versus a privatized
member destructor. Changing the shared Frame class is not justified by this
observation. Private inputs/producer: `.analysis/game-shutdown-destructor/`
and `game-shutdown-destructor-build.py`; full observations:
`game-shutdown-destructor-complete-fields.json` and its literal file; diff:
`game-shutdown-destructor-diff.txt`. This is diagnostic evidence, not a new
canonical source mapping or exact claim.

The maintained source and recipe are restored exactly to checkpoint 239fdb8.
Their complete comparison remains the earlier `game-shutdown-tail-types-*`
result; no historical result is overwritten. The ignored canonical cache
still contains the discarded disposal build, so its receipt is stale after
the source restoration. Rebuild this one owner before the next canonical
comparison, preferably with the next qualified source hypothesis. No compiler
or receipt-refresh run is needed for this knowledge-only checkpoint; existing
exact owners and all counts remain unchanged.

## Complete score-save and encoder frontiers (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: the real shutdown/Mother score-save
callee now has a complete maintained reconstruction at **0x00443040,
839B**, together with its **0x00469B20, 274B** block encoder. Both remain
frontiers; no exact credit is added. The canonical units are `score-save`
and `score-encrypt-blocks`, each with five /GL TUs and the existing ordinary
O2 FileSystem/GameErrorContext profiles. Existing providers and shared
headers are unchanged. The old untracked TitleScoreWave/CryptoFileWave drafts
remain untouched; their relevant algorithms were extracted into the narrow
ScorePersistence/ScoreCipher sources with real providers and corrected data.

The [complete attested save span](../.analysis/score-save-full-span.txt)
contains two direct entry calls, no external interior reference and nine
following INT3 bytes. Its whole owner contains **39 fields: 27 DIR32 and
12 REL32**. The stripped PE base-relocation table does not enumerate its
absolute fields. The [attested transform review](../.analysis/score-save-transforms.txt)
confirms three encoder entry calls, no interior entry, its full 274B body,
and three CRT calls. Reviewed inventories/bindings are
`score-save-target-all-fields.json`, `score-save-reviewed-linkages.json`
and `score-cipher-reviewed-linkages.json` under `.analysis/`.

Save copies the 24B file header into a 2MiB staging buffer. It appends only
route blocks tagged 0x5243, writing the route index at +0xC and a byte sum at
+4 over +8..+0x66B. It then appends the 0x947C card block (sum length 0x9474)
and the 0x42C status block (sum length 0x424). VC10 unrolls these byte sums
into four lanes with 0x199, 0x251D and 0x109 iterations. The existing loader
view's `checksum4` header member is actually written with packedSize+24 here;
the save-side physical view names it fileSize4 without changing that shared
header. The final ADD 0x414 folds the status size and header subtraction;
it does not imply a smaller status record.

Compression at 0x00450560 remains an independently reviewed opaque boundary:
three stack arguments (data, uncompressed length, packed-length pointer),
pointer result and RET 0xC. The full 762B compressor is not reconstructed.
Save encrypts the packed buffer with key 0xAC, step 0x35, block 0x10 and
limit equal to packed size. The maintained encoder naturally produces the
target's **AL key / five stack arguments / RET 0x14** interface in the real
caller context. It allocates/copies min(size,limit), adjusts the processed
size by odd-byte/tail rules, and emits reverse alternating bytes in two
passes per block. A non-runnable generic operation supplies independent
arguments; no volatile/address-escape/register shim or fake helper is used.

FileSystem::WriteStream and CloseStream inline naturally into Save; the
real OpenWriteStream and GameErrorContext::Fatal remain out of line at
185B and 193B in this context. The filename at 0x004A3BA4 is the full
15B `scoreth128.dat` string including NUL. The 38B CP932 failure format at
0x004A3C8C is `error : スコアファイルが書き込めない\n` plus NUL, rather than
the old draft's English placeholder. Both entire compiler string payloads
are checked against the original PE. App-data/game-directory addresses are
0x004D3999/0x004D4999. The failure path deliberately retains the target's
working-directory behavior.

The retained direct-loop Save is **826/839B**, with all **39 target field
identities**; register/position differences begin at the route traversal.
The retained encoder is **271/274B**, with all three call identities; its
initialization/AL interface now agrees, while loop block-length loads,
end-pointer storage and their scheduling still differ. Whole PDB
contributions and all fields are decoded, and the strict canonical Oracle
rejects both extents. Evidence: [canonical log](../.analysis/score-persistence-canonical.log),
`score-persistence-final-{score-save,score-encrypt-blocks}.json` and
`score-persistence-final-scope.json`. These are complete rejections, not
cropped matches. Native closure and runtime behavior remain unproved.

Useful failed models are retained privately. The older key-first Zc10
implementation produces a CL-key/extra EAX-size interface in this caller;
a data,size,key source signature with the reviewed encoder algorithm
recovers AL without an ABI annotation. Moving the destination pointer before
the allocation gives a natural early failure return and reduces encoder
287B to 280B; initializing its source cursor before the null check changes
stores but stays 280B. Advancing the source cursor at block entry gives the
retained 271B. The target still stores the block end separately and copies
it to the next-iteration cursor at the bottom; recovering that source
lifetime is the next encoder question. Evidence uses `score-cipher-*`
source/diff files under `.analysis/`.

For Save, byte-array versus typed physical route views both remain
826B with direct loops after the encoder interface repair. Calling the real
CscScoreBuf::CalcChecksum under its unchanged /Ob1 profile keeps three
calls: **671B / 43 fields**, not the target's inlined sums. A local ordinary
shared checksum routine instead inlines to **844B / 39 fields**, with a
0x1C frame and changed early return/register allocation. Neither helper
model is adopted. See `score-save-real-checksum-*` and
`score-save-local-checksum-*`; complete field diagnostics accompany both.
Do not repeat these models or change the exact checksum provider's profile
without new target evidence.

## Encoder loop lifetime models rejected (2026-12-02)

Historical failed models: the later “Score block encoder recovered” section
records the canonical 274B recovery using the newly exact TH128 decryptor's
mirrored cursor state. The failures below remain unchanged.

TH128 Japanese v1.00a / VC10 RTM / the same five-TU encoder context:
independent scoped `for` counters with a nonnull outer allocation branch
give 291/274B. Restoring the observed early failure return gives 280/274B,
with three fully decoded call fields and the correct identities. Computing
both pass counts before the first loop gives 315/274B, again with all three
identities, and increases register pressure. These are complete failed
models; none is adopted. Source/build/diffs and full field observations for
the latter two are in `.analysis/score-cipher-loop/`. The maintained
271B encoder and both canonical score receipts remain unchanged. Do not
repeat guard/counter-scope/precomputed-count variants without new evidence.

## LZSS recursive node deletion: 79B exact (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: **LsLzssDeleteNode, 0x00450CD0,
79B**, is exact in canonical unit `lzss-delete-node`. The cold three-TU
context has the new erase owner, a direct generic operation and the real
LzssStreamHelpers implementation. Existing source/headers/profiles and
legacy probe caches are unchanged; no old exact consumers need rebuilding.
All four absolute fields and three external control-transfer fields replay
with zero byte differences over the complete primary-TU PDB contribution.
The self-recursive displacement remains an ordinary compared instruction.

The [attested tree review](../.analysis/score-compression-tree-review.txt)
shows one external entry call plus self recursion, no external interior
entry and one INT3 after the terminal tail jump. Both the compression call
at 0x004507B8 and the recursive call put the node index in **ECX**, with no
stack argument. An ordinary cdecl model is 87B with a stack parameter;
the accurately declared `__fastcall` interface recovers the whole 79B body.
The called Contract/Find/Replace functions remain real implementations and
supply their private ESI/EDX, EAX and EAX/EDX interfaces naturally under /GL.
No register hint, dummy operation, address escape or fake helper is added.

Deletion returns immediately for a detached node, contracts a missing-child
node, or finds its predecessor, recursively deletes it and tail-calls node
replacement. The shared `g_LsTree[0x2001]` physical view covers the target's
8192-slot window plus sentinel node. Evidence: [canonical result](../.analysis/lzss-erase/canonical-result.json),
its build log/receipt in `build/match-linked/LzssTreeErase`, and the private
87B diagnostic `.analysis/lzss-erase/diff.txt`. This adds exactly **one
79B authored claim**; it does not prove a runnable compressed-save product.

The next compression owner is the complete **0x00450560..0x00450859,
762B** span. Its Ghidra body omits 12 physical alignment bytes; the new
[full contiguous review](../.analysis/score-compression-full-span.txt) retains
them. AddString (567B), Contract (80B), Replace (134B), FindNext (49B) and
now Delete (79B) already have exact owners. The reset stores also identify
shared tree fields: 0x004D0AB0 is sentinel[0x2000].right, while
0x004B8AB4/+4/+8 are node[1].parent/left/right. They must not become
independent data allocations in a future shared native product. The 762B
compressor itself remains an opaque boundary in the score context; no source
or exact credit for it is claimed yet.

## Complete LZSS compressor and tree-capacity repair (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: `src/ScoreCompression.cpp` now covers the
whole **0x00450560..0x00450859, 762B** compressor. Canonical `score-compress`
is a complete **773/762B frontier**, with **30/30 field identities** and a
0x28 frame. The strict Oracle rejects its complete contribution size; no
exact credit is added. All **25 DIR32 / five REL32** fields, including the
physical alignment bytes omitted by Ghidra's sparse body, are retained.
Evidence: [contiguous attested span](../.analysis/score-compression-full-span.txt),
[canonical scope log](../.analysis/score-compression/canonical.log),
[full final fields](../.analysis/score-compression/final-fields.json) and
`final-diff.txt` / `final-scope.json` in `.analysis/score-compression/`.

The source allocates twice the input length, clears an 8KiB history and
8193-node tree, fills up to 18 lookahead bytes and seeds the sentinel/root.
Lengths <=2 emit a one-bit literal tag and eight data bits. Longer matches
emit a zero tag, 13-bit position and four-bit length-minus-three. Each
consumed byte deletes the expired node, reads a replacement or shrinks the
lookahead, wraps the position modulo 8192 and calls the real AddString when
lookahead remains. Position zero is passed through to that helper, whose
existing early return preserves the reserved end-marker position. The end
is a zero tag plus 13 zero bits; the target returns the completed-byte count
without an extra partial-byte flush. Allocation failure leaves the output
length untouched, as in the complete target control flow.

The bit writer retains byte source expressions inside its bit loop: target
literal emission repeatedly reads the history byte. Copying the value before
the loop changes that data flow. A small local expression macro preserves
it while still folding the constant-zero terminator. The bounded byte reader
returns EOF only after the input limit; 0xFF is an ordinary byte. No target
instructions, padding, dummy storage, register hints or address escapes are
used.

The actual caller inlines one deletion level, Contract and FindNext, while
retaining calls to recursive Delete, Replace and AddString. Keeping erase's
inherited /Ob1 yields **581B / 14 fields**. Ordinary O2 erase with the
LzssStreamHelpers O2 replacement instead over-inlines replacement, yielding
**923B / 41 fields**. Reusing the real PbgWave replacement under its existing
/Ob1 profile recovers **765B / 30 fields** and the target's partial inlining.
Erase now uses ordinary O2 in both its owner and compressor contexts; its
whole **79B / seven-field** canonical comparison remains exact with the real
PbgWave replacement. The old three-TU erase result is historical; current
four-TU evidence is `canonical-lzss-delete-node.json` in the directory above.
This narrows a useful linked context, not the original TU partition.

PbgWave's tree declaration and its legacy probe definition incorrectly used
4098 nodes. The target clear loop writes **8193 nodes**, and AddString uses
sentinel index 0x2000. Both declarations now use **0x2001**, consistent with
the existing LzssStreamHelpers/BigZeroCall2 views. The complete affected
comparison covers **six owners / three contexts**: all four PbgWave claims
and the 79B delete claim remain exact; the new compressor is explicitly
rejected. Contract/Find/AddString/Replace implementations retain their established
source/profiles; erase changes its replacement provider and allows ordinary
O2 inlining. Separate tree/window symbol aliases still do not establish shared
native data ownership or a runnable product.

Useful failed source models are private and receive no credit. A const-ref
bit template gives **784B / 30 fields** and leaves extra operations in the
constant-zero terminator. An expression bit loop restores 765B; moving token
count assignment earlier stays 765B. A tail-tested consumption counter gives
757B; replacing the bounded reader with an expression does not improve it.
Separate fill/available counters with either a for loop or guarded countdown
give 773B. The retained form keeps those source roles explicit and uses the
observed guarded countdown. Deferring count capture until after emission
stays 773B. Sources, build logs, whole disassemblies and complete field
observations use the corresponding names under `.analysis/score-compression/`.
Do not repeat these guard/counter/reader spellings without new evidence.

The remaining differences include a long-lived EDI zero before allocation,
input-pointer and initial-fill scheduling, and swapped match-position/count
stack slots. The target uses EBX as the early zero and retains the input
cursor in EDI during fill. Inspect real score/replay caller context and
reader/writer object evidence next; no cropped match is permitted. The two
existing score-save/encoder receipts remain current and still use the
reviewed opaque compressor boundary. A private real-save linked context can
exercise the maintained body without changing those canonical recipes.

### Real Save context does not change compressor codegen

The subsequent private **ten-TU** context includes real SaveMotherScores,
FileSystem, GameErrorContext, EncryptScoreBlocks and all maintained tree
providers. It still gives compressor **773B / 30 fields**, Save **826B**,
encoder **271B** and erase **79B**. The entire 773B compressor is identical
to the six-TU canonical candidate after replaying every one of its 30
reviewed address fields, including call identities. This is equality between
two compiler candidates, not equality with the 762B original, and grants no
exact credit. No canonical score recipe or source input changes for this
experiment. Thus simply adding this actual Save caller does not explain the
remaining register lifetime/slot differences. Do not repeat it without new
source or caller evidence. Private producer/result: `real-save-build.py`,
`real-save-build.log`, `real-save-diff.txt`, `real-save-fields.json` and
`real-save-normalized.json` under `.analysis/score-compression/`.

## LZSS compressor recovered: 762B exact (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: **th128::CompressScoreData,
0x00450560, 762B**, now passes canonical `score-compress`: one complete
primary-TU PDB contribution, **25 DIR32 / five REL32 fields**, and zero
byte differences, including all 12 physical alignment bytes. The six-TU
context, per-provider profiles, /GL ownership, entry and reviewed bindings
are unchanged. Only ScoreCompression.cpp changes; the declared consumer
scope is this one canonical owner/context. Evidence: [canonical result](../.analysis/score-compression-legacy-shape/canonical-result.json)
and `canonical-build.log` / current `build/match-linked/ScoreCompression`
receipt. This adds **one authored claim / 762B**.

The read-only TH10 `src/Lzss.cpp` supplied a source-organization hypothesis:
unsigned scalar bit cache and dictionary head, direct bit-writing macros,
explicit bounded byte reads and a shared ordinary loop index. Every size,
address, interface and acceptance result above is TH128-local; no adjacent
compiler/profile or exact result is used. This coherent model removes the
extra early EDI zero, retains the input cursor in EDI and matches the target's
stack slots, branches and alignment. It replaces the borrowed-state inline
helpers and separate counter model of the historical 773B frontier. No
register hint, dummy clobber, forced inline annotation or padding is added.
The combined matching model does not isolate one spelling as the sole cause.

Both signed and unsigned output-length pointer variants produce complete
762B/30-field zero-difference private replays. Thus those observations do
not distinguish the original pointee signedness. The maintained unsigned
interface is retained, avoiding changes/replays to Save/encoder consumers;
the canonical proof uses that unchanged interface. Private hypotheses and
full observations live in `.analysis/score-compression-legacy-shape/`:
`signed-source.cpp`, `private-full-replay.json`,
`unsigned-output-full-replay.json`. Their `accepted_exact=false` markers
remain historical compiler diagnostics; acceptance comes from the canonical
receipt/source/target-bound result above.

The old source, recipe and receipt are retained as `baseline773-*` snapshots
in that private directory. The earlier 773B/five-retained-claim results and
ten-TU real-Save comparison are not rewritten. Native shared data/product
closure remains a later claim. The natural next target is the adjacent 443B
decoder; its inherited unused `g_ProbeDecoder` address escape is still an
unproved hypothesis and must not supply new acceptance credit without target
evidence or a natural replacement context.


## LZSS decoder recovered without address escape: 443B exact (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: **Pbg::DecompressLzss,
0x00450860..0x00450A1A, 443B**, now passes canonical `lzss-decompress`.
The complete primary-TU PDB contribution and **one REL32 / three DIR32**
fields replay with zero byte differences. Evidence:
[canonical result](../.analysis/lzss-decoder-scalar/canonical-lzss-decompress.json),
`canonical.log` / `canonical-results.json`, and the current
`build/match-linked/LzssInArchive` receipt. This adds **one authored claim /
443B**. Profiles, /GL ownership, entry and public declaration are unchanged.

A coherent scalar/macro model replaces the borrowed-state force-inline bit
helper: unsigned cached byte, bit accumulator/mask and dictionary head,
ordinary match loop, direct fetch/bit/write macros. It naturally produces
four stack parameters and **RET 16**, including the original cached-mask
spill into the dead fourth argument slot. The inherited unused global
`g_ProbeDecoder` pointer is removed, rather than used to preserve convention.
The read-only TH10 `src/Decompress.cpp` supplies a source hypothesis only;
the target, ABI, fields, compiler and acceptance are TH128-local. This
combined observation does not identify any single spelling as the sole cause.

The target's **8192-byte history at 0x004D0AB8** persists across calls;
each call starts its write cursor at one. Literals use flag one and eight
bits; references use flag zero, thirteen offset bits and four length bits
plus three. Offset zero terminates. A missing destination is malloc'd at
the supplied output size, with NULL returned on allocation failure. The
terminal alignment loop only shifts the bit mask until 0x80 or zero; it
does not fetch/discard more input. This tail differs from the adjacent-game
hypothesis and is retained from the complete TH128 span. The exact fields
are malloc at **+28**, history at **+188/+382/+390**, all zero addend.

The fresh attested query
`.analysis/lzss-decoder-current-full-span.txt` covers all 443B and the next
five INT3 bytes. It finds four registered direct entry calls (archive
ReadEntry/ReadHeader, replay loader, score loader), no registered entry data
reference and no external interior reference. These observations did not
establish the old unused pointer escape. The private no-escape scalar model
also gives 443B/four fields, explicitly `accepted_exact=false`; it is kept
separate from canonical acceptance. Baseline source/probe/unit snapshots and
old-source diagnostic logs remain under `.analysis/lzss-decoder-scalar/`.

The complete affected scope is **ten owners / three five-TU contexts**:
archive entry constructor/destructor, Close, Archive destructor, Open and
ParseArchiveDirectory all remain exact; decoder becomes exact; ReadHeader,
ReadEntry and DecryptBlocks remain rejected. DebugLog keeps its existing
normal-COFF provider role; all LTCG owners retain /GL. The compressor's
separate context has no changed input and was not replayed.

The related frontier field recipes needed repair: ReadHeader's old fourteen
entries and ReadEntry's eleven entries referred to unrelated code/tables;
DecryptBlocks had an empty list. Full attested target spans now bind their
actual **14 / 12 / 3 fields**, including every call and each key-table member
addend. No historical result is edited and these repairs add no exact credit.
[Complete current field observations](../.analysis/lzss-decoder-scalar/frontier-fields.json)
cover the entire candidate PDB contributions and target field inventories:

| Owner | Candidate / target | Remaining observation |
| --- | --- | --- |
| ReadHeader, 0x0044F9A0 | **396 / 384B** | **14 / 14** field identities; offsets and register lifetimes differ. |
| ReadEntry, 0x0044F7D0 | **323 / 328B** | **11 / 12** identities; separate key.step load at addend one is absent. |
| DecryptBlocks, 0x00469A00 | **273 / 274B** | **3 / 3** CRT calls; free is at candidate +254 versus target +255. |

The small decrypt mismatch is a useful next source investigation. Its AL key
and five stack arguments are original observations, separate from the score
encoder at 0x00469B20. Exact local codegen does not establish native shared
history ownership, executable closure or runtime behavior.


## Archive block decryptor recovered: 274B exact (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: **DecryptBlocks,
0x00469A00..0x00469B11, 274B**, now passes canonical `decrypt-blocks`:
complete primary-TU PDB contribution, all **three REL32 CRT call fields**,
zero byte differences. Evidence:
[canonical result](../.analysis/decrypt-blocks-scalar/canonical-decrypt-blocks.json),
`canonical.log` / `canonical-results.json`, and the current
`build/match-linked/BlockCipherInArchive` receipt. This adds **one authored
claim / 274B**. The public declaration, five-TU profiles, /GL owners and
existing normal-COFF DebugLog provider are unchanged.

The natural matching model initializes copy length before tail calculation,
reuses the actual output cursor for both backward byte passes, retains the
block-end pointer, and shares an ordinary loop index. At the block boundary
it updates **size, output cursor, limit**, in that source order. The compiler
then keeps the live block end in the original slot and reproduces the target
loop layout/alignment naturally. There is no inserted padding, assembly,
register hint, unused address escape or ABI change. The read-only TH10
FileSystem decryptor supplied a cursor/end hypothesis only; all addresses,
codegen, conventions, extent and acceptance here are TH128-local.

The target still uses signed size/block arithmetic, a short-tail exemption,
two reverse interleaved output passes and an incrementing byte XOR key.
Its key enters in **AL**, with **five stack arguments / RET 20** after VC10
LTCG. Copy length lives in [ebp-4] before allocation and that slot later holds
the real block end; the temporary allocation remains separately live until
free. The three exact call fields are **malloc +72**, **memcpy +115** and
**free +255**, each with zero addend. Source presence or an independently
matching nominal declaration would not establish this private convention.

[Fresh complete-span review](../.analysis/decrypt-blocks-current-full-span.txt)
decodes all 274B, with **one common return**, six registered direct entry
call sites across four callers (archive entry, replay, score and archive
header), no registered external interior reference, and 14 following INT3
bytes. The old boundary note claiming two returns is corrected; the extent
is unchanged. Complete target flow is kept apart from provisional Ghidra names.

The old source yields 273B. A coherent in-place-cursor model with length
initialized first gives 274B and all three field positions, but **11 bytes**
still differ at the loop bookkeeping/free register. Moving cursor restoration
before both count updates gives **16 differing bytes**. Placing it between
size and limit updates gives the complete zero-difference private replay.
These three full sources/field inventories/diffs are retained as
`in-place-cursor-*`, `cursor-first-*` and `cursor-middle-*` under
`.analysis/decrypt-blocks-scalar/`; their `accepted_exact=false` markers remain.
Only the subsequent cold canonical comparison supplies exact credit. Baseline
source/unit/receipt snapshots are retained; no historical result is edited.

The complete affected comparison covers **ten owners / three contexts**.
Seven existing exact owners remain exact: six archive lifecycle/directory
owners plus the **443B decoder**. Current decoder evidence is
`canonical-lzss-decompress.json` under this experiment directory. The two
remaining archive frontiers stay rejected; their full target/candidate
fields are in [remaining-frontier-fields.json](../.analysis/decrypt-blocks-scalar/remaining-frontier-fields.json):
ReadHeader **396/384B, 14/14 identities**, ReadEntry **323/328B, 11/12**, missing
the separate key.step (+1) load. The compressor's separate context has no
changed input and is not rebuilt. Native shared data/product closure and
runtime comparisons remain separate work.

ReadHeader's actual packed-buffer/listing-offset lifetimes and cleanup flow
are a useful next investigation. The score encoder at 0x00469B20 is a
separate **271/274B** frontier; decryptor exactness does not restore it.


## Archive header: six natural models rejected (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: **Archive::ReadHeader,
0x0044F9A0..0x0044FB1F, 384B**, remains a frontier. Maintained source stays
**396B / fourteen fields**. No source, recipe, exact ledger, compiler profile
or canonical artifact is changed by these private experiments; totals stay
**1549 exact / 124150B**. Full sources, build/relink commands, PDB contribution
observations and complete normalized listings/diffs are retained under
`.analysis/archive-header-natural/`. None receives exact credit.

[Fresh complete-span review](../.analysis/archive-header-next-full-span.txt)
covers all 384B and its neighbors: three RET 4 exits, one registered direct
entry call at **0x0044F631**, no registered external interior reference, and
the adjacent directory parser at 0x0044FB20. The boundary note's old callx2
count is superseded by this query. The existing ESI receiver, stack filename,
0x1C /GS frame and fourteen target fields remain correct. The open-mode
literal is independently read through attested Ghidra:
[open-mode-bytes.txt](../.analysis/archive-header-natural/open-mode-bytes.txt)
confirms the complete two-byte `r`/NUL payload at **0x004A4880**; private PE
literal payloads are checked too.

| Source model | Complete candidate | Observation |
| --- | --- | --- |
| Flat negative guards / shared cleanup | **392B / 14 fields** | Moves success to the tail; still retains offset in EDI. |
| Capture packed size before GetSize/Seek | **394B / 14** | Loads/unmasks size early; EDI holds size, EBX offset, packed pointer spills. |
| Split GetSize and offset subtraction | **396B / 14** | Retains the baseline offset/packed-pointer register roles. |
| Use header[2] directly without a snapshot | **393B / 14** | Shrinks frame to 0x18 and reloads size; does not match. |
| Flat guards with positive final success check | **396B / 14** | Reproduces the split-offset normalized listing completely. |
| Assign offset inside the Seek argument | **396B / 14** | Reproduces the split-offset normalized listing completely. |

The corresponding prefixes are `flat-cleanup`, `cached-packed-size`,
`split-offset`, `direct-header-size`, `positive-success`, `seek-assignment`.
The first experiment cold-builds all five TUs; subsequent experiments compile
only the changed private primary and relink its frozen providers. All preserve
/GL and the existing normal DebugLog provider. Each comparison covers the whole
candidate contribution and all fields, with `accepted_exact=false`; differing
extents are rejected before canonical replay, never cropped.

The target retains packed size in **EBX**, packed allocation in **EDI**, and
listing offset at **[ebp-0x1C]**. EBX then becomes the decoded listing pointer.
The baseline instead retains offset in EDI, packed allocation in EBX, and a
separate packed-size snapshot on the stack. Removing the snapshot in this
model loses a physical frame word and does not recover the target; changing
cleanup/assignment spelling alone also does not settle these lifetimes.
Do not repeat the six models without new dataflow evidence.

[Consumer-context callee observations](../.analysis/archive-header-natural/callee-context-observations.json)
verify the entire **274B decryptor / three fields** and **443B decoder / four
fields** inside the unchanged canonical PbgArchive link: both give zero
normalized byte differences with their complete attested targets. These are
support-module diagnostics (`accepted_exact=false`), not new primary-owner
acceptance. Different callee bodies therefore do not explain this baseline
header mismatch. Canonical receipts remain untouched and current.

A useful next investigation is the adjacent **328B ReadEntry**: the target
has a found-entry block immediately after its lookup, whereas the current
323B candidate places it after the common error path and computes a shared
base for two separate key-byte loads. Review its whole span before trying a
natural lookup/helper organization. Header literal validation and knowledge alone add no exact bytes.


## Archive entry frontier: full 328B and twelve field identities (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: **Archive::ReadEntry,
0x0044F7D0..0x0044F917**, now has a complete **328/328B** candidate with all
**12/12 field identities**. It remains **nonexact**: four early relocation
positions differ, and the whole normalized comparison has **166 byte
differences**. No cropped prefix, similarity score or source presence earns
credit; totals remain **1549 exact / 124150B**. Evidence:
[complete field/extent comparison](../.analysis/archive-entry-natural/remaining-frontier-fields.json),
`canonical-pbg-archive-read-entry.err`, `canonical-results.json` and
`canonical.log` under `.analysis/archive-entry-natural/`.

The natural maintained source computes filename length before initializing
its cursor/checksum, reduces the byte checksum in place, directly accesses
the four cipher-table fields, and assigns the result separately in the
compressed/uncompressed branches. No helper, label, profile, ABI declaration,
forced-inline annotation or padding is added. Codec/stream provider sources
and per-TU profiles are unchanged; every LTCG owner retains /GL. These
operations improve target state and addressing, without claiming the original source spelling is known.

A correction to the earlier interpretation matters: the old 323B candidate
already performed **both byte loads**. It first formed the table-element
address with LEA, then loaded key and step through that base. Its eleven
fields therefore lacked an independent **absolute +1 relocation**, not the
step-byte read itself. Direct field expressions recover all four absolute
member fields at **+0/+1/+4/+8**, including the target's indexed addressing.
The earlier field inventories and results remain untouched; the claim that
the byte loads were merged is withdrawn.

Eight field positions now also agree; the four moved fields are:

| Field | Target offset | Candidate offset |
| --- | ---: | ---: |
| malloc call | 90 | 130 |
| error-message address | 153 | 71 |
| DebugPrint call | 158 | 76 |
| error-path free call | 171 | 89 |

The target puts its found-entry block immediately after lookup, and the
common error block between data reading and decoding. The candidate places
the error block before the found block. Entry/size register roles and some
later registers also differ. Equal complete extents and exhaustive identity
counts therefore still fail the canonical field-position gate.

[Fresh complete-span review](../.analysis/archive-entry-next-full-span.txt)
decodes all 328B: three RET 12 exits, two registered direct entry calls
(**0x00469D06 / 0x004503CA**), no registered external interior reference, and
eight following INT3 bytes. The nearby 53B standalone lookup has the same
search algorithm; that supports a helper hypothesis, not original inline
ownership. [Error-message bytes](../.analysis/archive-entry-natural/error-message-bytes.txt)
verify all **18 bytes**, including CR/LF/NUL, at **0x004A478C**.
`literal-identities.json` additionally verifies complete payloads in the
canonical PE (18-byte error message and two-byte open mode).

Private full-source models/observations remain in this directory:
`lookup-direct-fields` and `found-label` give identical **327B / 12 fields**;
`length-before-checksum` also gives 327B with different register roles;
`branch-result` and `length-before-cursor` give **329B / 12**;
`reduced-checksum` gives the maintained **328B / 12** frontier;
`read-decode-phases` produces its identical normalized listing. The first
model cold-builds five TUs; subsequent trials rebuild only the private primary
and reuse frozen providers. All private results remain `accepted_exact=false`.
The unneeded helpers/labels are not adopted. Do not repeat these models
without new dataflow evidence.

The complete affected cold comparison covers **ten owners / three contexts**:
eight previous exact claims remain exact (six archive lifecycle/directory
owners, 274B decryptor and 443B decoder). ReadHeader remains **396/384B /
14 identities** and is rejected; ReadEntry is rejected as above. Current
codec evidence is `canonical-decrypt-blocks.json` and
`canonical-lzss-decompress.json` in this directory. All three receipts are
current; no unrelated replay, match-ledger addition or progress regeneration
is needed. Native data/product closure remains separate.

A useful next source hypothesis is the **TH128-local exact decryptor's**
retained block end, reused backward cursor, and size/cursor/limit update order
applied to the separate 271/274B score encoder. Read its earlier 291/280/315B
failed loop models first; this local compiler evidence justifies a new
candidate, not a repeat of the old loop/count spellings.


## Score block encoder recovered: 274B exact (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: **th128::EncryptScoreBlocks,
0x00469B20..0x00469C31, 274B**, now passes canonical `score-encrypt-blocks`:
one complete primary-TU PDB contribution, all **three REL32 fields**, and
zero byte differences. Evidence:
[canonical result](../.analysis/score-encoder-mirror/canonical-score-encrypt-blocks.json),
`canonical.log` / `canonical-results.json`, and the current
`build/match-linked/ScoreCipher` receipt. This adds **one authored claim /
274B**. Both five-TU score contexts, their per-TU profiles, /GL ownership,
entry, public declaration and reviewed bindings are unchanged.

The source hypothesis comes from the **TH128-local exact 274B decryptor**,
not an adjacent-game compiler. The encoder mirrors its actual cursor/end
roles: retain the block end, reuse the input cursor for both backward passes,
share an ordinary loop index, then update **size, input cursor, limit** in
that source order. The destination cursor remains forward. The first private
mirror model already gives complete 274B/three-field zero-difference replay;
`mirror-cursor-fields.json` remains `accepted_exact=false`, separate from
subsequent canonical acceptance. No source byte patch, padding, register hint,
address escape, force-inline annotation or ABI shim is used.

The original early allocation-failure return is retained: return the input
buffer, rather than the decryptor's common-exit form. The target naturally
uses **AL for the key, five stack arguments and RET 20**. Copy length occupies
[ebp-4] before allocation; the same slot later retains the real block end.
The next-iteration cursor is restored at [ebp-8] at the loop bottom, replacing
the old 271B frontier's early advance/separate backward pointer. This coherent
model also reproduces the internal alignment instruction naturally. It does
not isolate a single source spelling as the unique original implementation.

The exact fields are **malloc +69 -> 0x00472F6F**, **memcpy +119 ->
0x00486FA0**, **free +255 -> 0x0047290C**, all REL32, width four and zero
addend. [Fresh full-span review](../.analysis/score-encoder-current-full-span.txt)
decodes all 274B, two RET 20 exits, three registered direct entry sites
(**0x00443240 / 0x00441A1E / 0x00441A32**), no registered external interior
reference, and fourteen following INT3 bytes. The boundary ledger now records
this complete observation. Baseline 271B source/unit/receipt snapshots remain
under `.analysis/score-encoder-mirror/`; the older 291/280/315B loop failures
are not edited or repeated.

The complete affected cold comparison is **two owners / two five-TU contexts**:
encoder becomes exact; Save remains rejected at **826/839B**. The full Save
contribution still has all **39/39 identities**, with **740 normalized byte
differences** including the differing extents; it earns no credit. Both full
literal payloads remain equal: the 15B score filename and 38B CP932 failure
format, including terminators. [Affected-scope evidence](../.analysis/score-encoder-mirror/affected-scope.json)
and `affected-score-save.json` include complete ownership, every field and
those literal checks. The raw whole-owner `save-diff.txt` is diagnostic only;
its relocated addresses are not byte-acceptance evidence.

Only ScoreCipher.cpp changes. The unchanged archive and compressor contexts
are not replayed; no native product/runtime closure is claimed. Current
canonical totals are **1550 exact / 124424B**, including **1515 authored /
123029B**; authored mapped frontiers fall to **149**.

Next inspect Save's route traversal. In the target the induction cursor is
anchored at the route-index field (+0xC), whereas the maintained named route
pointer is anchored at the record start. The new whole-owner diff shows the
first route-lifetime differences after header copy. A direct array-field /
iterator hypothesis is now useful; first inspect the earlier byte-array and
typed-view failures. Do not repeat the old checksum-helper/profile trials.


## Score Save route cursor recovered; fixed reductions remain (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: **th128::SaveMotherScores,
0x00443040..0x00443386, 839B** now has a maintained **841B / 39-field**
frontier whose route-loop instruction shape matches the target. This earns
**no exact credit**. Direct `sf->routes8[i]` field accesses replace the
named route-record pointer; all arithmetic, byte ranges, copied extents,
interfaces, profiles and /GL ownership remain unchanged. The compiler now
anchors the EAX induction cursor at route index +0xC and uses EDX for the
route counter, as in the target. The 0x20 frame remains natural.

The complete affected comparison covers **two owners / two five-TU contexts**.
Canonical `score-save` rejects the 841B contribution; **score-encrypt-blocks
retains its complete 274B exact result and all three REL32 fields**.
[Canonical results](../.analysis/score-save-route/canonical-results.json),
`canonical.log`, `canonical-score-encrypt-blocks.json` and
[complete affected diagnostics](../.analysis/score-save-route/affected-scope.json)
record the outcome. Both current linked receipts verify. The Save diagnostic
uses the entire actual PDB contribution, every decoded field and the union
of candidate/target lengths; it does not slice a target-sized prefix.

Save has all **27 DIR32 + 12 REL32** identities, with no missing/extra field
identities. The full score filename **15B** and CP932 failure format **38B**
equal original PE data, including terminators. Full normalized byte
differences fall **740 -> 437**, including extent differences. These are
frontier diagnostics, not canonical acceptance or a two-byte-difference
claim. The exact ledgers and progress totals remain unchanged at **1550 /
124424B**, including **1515 authored / 123029B**, with **149 authored frontiers**.

The [complete normalized instruction diff](../.analysis/score-save-route/direct-array-diff.txt)
now leaves only the later-exit displacement different before the fixed
card block at target +0xFB. The card loop's partial-sum slot assignments and
final reduction register/order differ. The status loop itself agrees, but
its reduction at target +0x1A1 uses live ESI in the original; the candidate
loads an EDX temporary and takes two more bytes. Later code/field positions
therefore shift by two bytes. These observations do not settle the original
source type, inlining boundary or TU partition.

Eight bounded private models used frozen supports, recompiling only the
changed primary TU and relinking serially under the existing one-CPU/nice-10
wrapper. Each has its complete source, field inventory, normalized listing
and diff under `.analysis/score-save-route/`; none supplies exact credit:

| Model / evidence prefix | Complete bytes / fields | Full normalized differences | Finding |
| --- | --- | --- | --- |
| `direct-array` | 841 / 39 | 437 | Maintained route improvement. |
| `shared-checksum-state` | 841 / 39 | 437 | Reusing ordinary sum/cursor/index locals leaves identical normalized code. |
| `fixed-block-helper` | 844 / 39 | 746 | Helper only for card/status changes frame to 0x1C and loses route agreement. |
| `fixed-block-cursor` | 841 / 39 | 459 | Advancing cursor/countdown loop improves card reduction but changes both fixed-block address biases. |
| `fixed-block-record-range` | 844 / 39 | 746 | Record-start range [8, sizeof(record)) generates the helper's same normalized code. |
| `fixed-block-field-reduction` | 1032 / 40 | 894 | Summing into actual checksum fields expands code and adds a WriteFile IAT field. |
| `signed-fixed-sums` | 841 / 39 | 437 | Bounded signed card/status sums generate identical code; signedness remains unresolved. |
| `fixed-block-data-member` | 841 / 39 | 437 | Local sums over typed data members generate identical code. |

The [fresh attested target review](../.analysis/score-save-route-current-full-span.txt)
decodes all 839B, two registered direct entry calls at **0x00426443 /
0x0043336F**, no registered external interior reference, and nine following
INT3 bytes before the one-byte RET at 0x00443390. Original target/compiler
identity remains pinned. Baseline source, two unit recipes and receipts are
saved under `baseline-*`; historical observations are untouched.

Next inspect card/status reduction dataflow in `direct-array-diff.txt`
against the maintained source before proposing another model. Repeating
shared locals, signed sums, direct data members, pointer countdowns,
record-start bounds or the tested helper forms adds no evidence. Do not
hand-unroll compiler partial sums or add register hints/clobbers. A qualified
Save change needs only these two score contexts and the complete comparisons.
The unchanged archive/compressor/shutdown contexts are not replayed; this
checkpoint does not establish native product or runtime closure.


## Current real compressor context leaves Save unchanged (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: linking maintained Save to the newly exact
**762B compressor / 274B encoder** and real tree providers leaves its complete
**841B / 39-field** frontier unchanged. The entire normalized instruction
listing equals the current five-TU candidate, with **437** full normalized
byte differences from the 839B original and both full literals equal.
The real-provider context does not recover the fixed-block reductions.

This is a new private **ten-TU** experiment; the earlier ten-TU observation
used the former 773B compressor / 271B encoder and 826B Save. The new producer
combines the established score and compression source sets, retaining each
existing per-TU profile and /GL. Save is the primary object. It adds no source
shim, ABI annotation, compiler flag or canonical recipe. Heavy compilation
and linking remain serial under the existing one-CPU/nice-10 wrappers.

| Complete contribution | Bytes | Fields | Full normalized differences |
| --- | --- | --- | --- |
| SaveMotherScores | 841 / 839 | 39 / 39 identities | 437 |
| CompressScoreData | 762 / 762 | 30 / 30, positions equal | 0 |
| EncryptScoreBlocks | 274 / 274 | 3 / 3, positions equal | 0 |
| LsLzssDeleteNode | 79 / 79 | 7 / 7, positions equal | 0 |

Every actual field is resolved through the existing reviewed symbol/addend
bindings; no missing/extra identities remain. All bytes of each full PDB
contribution are compared, including physical alignment. The three support
contributions have their own MAP/PDB object identities; they are private
diagnostics rather than primary-owner canonical acceptance. All four results
explicitly retain `accepted_exact=false`. This experiment grants no new
exact credit, original TU ownership or native product/runtime closure.
The unresolved data anchors and overlapping shared tree aliases remain open.

Evidence: [results](../.analysis/score-save-real-context/results.json),
`build.py`, `build.log`, `inputs.json`, `observe.py` and per-owner
`*-fields.json` / `*-asm.txt` / `*-diff.txt` under the same directory.
The input record preserves source hashes, profiles, entry and reviewed unit
settings. Existing canonical sources, recipes, receipts and counts are
unchanged. Do not repeat this completed experiment without changed executable
inputs.

Two additional bounded source hypotheses under `.analysis/score-save-route/`
also reproduce the maintained 841B/39-field code exactly after normalization:
**single-append-offset** removes the redundant destination cursor and uses
`buf + outPos` for route copies; **fixed-block-sizeof-index** uses size_t
indices and sizeof-derived fixed-block bounds. The compiler synthesizes the
same route destination induction variable from a single offset, so its
physical presence does not prove an independent source cursor. These models
are not adopted. Their complete sources, build logs, field inventories and
instruction diffs are retained; no unchanged canonical context is replayed.


## Save checksum member and endpoint models rejected (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: three further private Save models fail the
complete **839B / 39-field** comparison. The maintained direct-array **841B**
frontier, every canonical recipe, the exact checksum provider and all exact
claims remain unchanged. Each model reuses frozen supports, compiling only
its private primary TU under Save's established profile and relinking serially.

| Evidence prefix under `.analysis/score-save-route/` | Complete Save bytes / fields | Full normalized differences | Finding |
| --- | --- | --- | --- |
| `fixed-block-member-template` | 841 / 39 | 437 | Fixed-size physical record templates with ordinary inline checksum members generate the maintained normalized code exactly. |
| `fixed-block-end-cursor` | 763 / 40 | 756 | A pointer-to-record-end stopping condition changes the frame/code shape and adds a WriteFile IAT field at 0x0049A0AC. |
| `same-tu-real-checksum` | 844 / 39 | 767 | The actual CscScoreBuf member algorithm collocated with Save inlines but does not recover the target. |

All three retain both full target string payloads. Every actual field is
resolved against the reviewed symbols/addends and the whole actual PDB
contribution is compared, including excess/missing bytes. The end-cursor
model has one extra field identity; the other two retain all 39 identities.
These are explicit rejections, not near-exact acceptance. Complete sources,
build logs, field inventories, normalized listings and diffs have the prefixes
above; the maintained source is not replaced by any of them.

The same-TU experiment copies the already maintained
`CscScoreBuf::CalcChecksum(int)` body into its private TU, calls it for all
three records and retains Save's existing flags. It does not add inline,
noinline, register, barrier or calling-convention annotations, and does not
change `src/CleanSmallWaveC.cpp` or its canonical profile. Its separately
emitted checksum contribution is **80B**, versus the original **82B**:
**zero fields / 25 full byte differences**, including the differing extents.
The private body receives length in **EAX** and uses plain RET; the original
reads length at **[EBP+8]** and uses **RET 4**, with this in ECX. The common
loop, which sums two bytes per iteration, agrees, but the entry schedule, physical NOP
and exit differ. This does not isolate a compiler flag or prove the original
TU partition. The member's canonical 82B result remains separate and unchanged.

Evidence: `same-tu-real-checksum-body-fields.json`,
`same-tu-real-checksum-body-diff.txt` and the strict private size rejection in
`same-tu-real-checksum-callee.json`. These retain `accepted_exact=false`.
The [fresh attested checksum span](../.analysis/score-save-checksum-current-span.txt)
decodes **0x00442820..0x00442871 / 82B**, no registered external interior
reference, fourteen following INT3 bytes, and exactly three registered entry
references, all direct calls in the score loader at **0x00442F1F /
0x00442F66 / 0x00442FA8**. There is no registered entry data reference.
The query log records the full original mapped-text attestation.

Next review those real loader call sites and their length/receiver constraints
before another member/TU experiment. The private method's register interface
must not be repaired with an ABI annotation, artificial function-pointer
escape or profile roulette. The current direct loops remain the best Save
frontier. No unchanged canonical owner is replayed for these private failures
or this knowledge-only checkpoint; exact counts remain **1550 / 124424B**.


## Real score-loader callers still specialize checksum length (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: connecting the actual score loader to the
read-only checksum implementation does **not** preserve the original stack
length interface. In this private seven-TU context the loader differs in
exactly **three opcode bytes**, while the checksum remains **80/82B**.
The known real direct callers alone therefore do not explain the original
ABI or recover Save. No canonical source/profile or accepted claim changes.

The [fresh full loader review](../.analysis/score-loader-checksum-current-span.txt)
decodes **0x00442E80..0x00443039 / 442B**, both RET 4 exits, no registered
external interior reference, six following INT3 bytes and one registered
entry call at **0x00442D4F**. Each checksum call has an ordinary ECX receiver
and one pushed total record length:

| Original call site | Length pushed | Receiver |
| --- | --- | --- |
| 0x00442F1F | 0x66C | ECX = current record pointer in EBX |
| 0x00442F66 | 0x947C | ECX = current record pointer in EBX |
| 0x00442FA8 | 0x42C | ECX = current record pointer in EBX |

The experimental primary source defines the already declared
`RswChunkHeader::Checksum(int) const` using the maintained byte-sum algorithm
and calls it from Save. Actual `ReplayScoreWave.cpp` and its existing probe
join the five-TU Save context; each TU keeps its established profile and /GL.
The checksum's real loader calls remain out of line under that caller's
existing /Ob1 profile. No new ABI annotation, pointer escape, noinline/inline
hint or synthetic clobber is introduced. The canonical CscScoreBuf provider
and all original maintained sources remain untouched.

| Complete private contribution | Bytes / target | Fields / target | Full normalized differences |
| --- | --- | --- | --- |
| SaveMotherScores | 844 / 839 | 39 / 39 identities | 746 |
| RswScoreFile::LoadAndParse | 442 / 442 | 9 / 9, positions equal | 3 |
| RswChunkHeader::Checksum | 80 / 82 | 0 / 0 | 25 |
| EncryptScoreBlocks | 274 / 274 | 3 / 3, positions equal | 0 |

All actual fields resolve through the existing reviewed symbol/addend
bindings, with no missing/extra identities; the full filename/error strings
remain equal. The loader's differences are precisely **+152 / +223 / +289**:
**0x68 PUSH immediate -> 0xB8 MOV EAX, immediate**, with the same constants,
ECX receiver and every call-field position. Its remaining complete bytes
agree. The method receives length in EAX and uses plain RET, as in the
previous same-TU experiment. Save's entire normalized instruction listing
equals the earlier `fixed-block-helper` candidate; member typing and these
additional callers do not recover the fixed reductions.

[Results](../.analysis/score-checksum-real-callers/results.json), `build.py`,
`build.log`, `inputs.json`, `observe.py` and per-owner field/listing/diff files
under that directory retain complete actual PDB extents and comparisons over
the union of actual/target lengths. Save and the method are primary owners;
the loader and encoder have their own recorded support-object identities.
All explicitly remain `accepted_exact=false`. These are private rejections,
not new canonical acceptance or native product closure. Do not repeat this
joined context without changed executable evidence; source spelling and
caller count alone do not settle the original TU or interprocedural boundary.


## Replay block allocator recovered: 137B exact and real node result (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: **CbbReplayMgr::AllocStageBlock,
0x00442630..0x004426B8, 137B**, now passes the canonical linked Oracle over
its complete primary-TU PDB contribution and both reviewed REL32 fields,
with **zero byte differences**. This adds **one authored claim / 137B**.
Proof: [complete canonical result](../.analysis/replay-append/final-cbb-replay-alloc-stage-block.json),
[five-owner results](../.analysis/replay-append/final-results.json),
`final-canonical.log` and the current CleanBatchB linked receipt.

The target allocates a **0x18B0** replay block, clears it, sets the input
cursor at +0x1518 and FPS cursor at +0x18A0, binds its embedded node at
+0x18A4 to the block, traverses the stage list at manager **+0x64 / stride
12**, appends the node and increments count **+0x134**. It returns that node
in **EAX**. The result is a real interface requirement: in the
[complete 1257B initialization caller](../.analysis/replay-append-initialize-caller-current-span.txt),
the call at **0x004409BE** uses EBX for the receiver and EDI for stage, then
**0x004409C5 stores EAX at manager +0x130**. The implementation must not be
declared void to fit an isolated comparison.

The [fresh complete allocator review](../.analysis/replay-append-current-span.txt)
decodes all 137B, four registered direct entry calls (**0x004409BE /
0x004412D9 / 0x004416F1 / 0x004420E9**), no registered external interior
reference, no registered entry data reference and seven following INT3 bytes.
Every target field is reviewed and replayed, including call identity:

| Offset | Type / width / addend | Original target |
| --- | --- | --- |
| +7 | REL32 / 4 / 0 | operator new, 0x0047296C |
| +29 | REL32 / 4 / 0 | memset, 0x0047BB30 |

The maintained allocator body already returns the node. The source change
is only `src/CleanBatchB.hpp`: add an ordinary `CbbListNode::Initialize`
operation that sets data and clears both links, then use it in the replay
block constructor. It recovers the target's cleanup/store/zero schedule.
The natural EBX receiver, EDI stage and EAX result arise under the established
context; no ABI declaration, register hint, barrier, address escape, padding,
force-inline/noinline annotation or compiler-profile change is added.
Equality does not prove the original helper name or method split; this
initializer receives no separate target claim.

The complete affected scope is **five owners / one two-TU context**, retaining
the source, probe, entry, /GL ownership and existing per-unit profiles.
The four earlier exact owners **cbb-wave-read / cbb-stage-load /
cbb-score-mgr-ctor / cbb-replay-menu-ctor** all retain complete passes; the
new allocator becomes exact. Only CleanBatchB.cpp and its existing probe
include the changed header. No unchanged PlayerReplayHelpers, score,
archive, compressor or shutdown context is replayed. Their unrelated shared
data and native closure questions remain open.

Useful failed observations remain immutable under `.analysis/replay-append/`:

| Model | Complete bytes / target | Fields | Full normalized differences |
| --- | --- | --- | --- |
| Existing Pr void-returning body | 161 / 137 | 2 identities, positions differ | 145; also fails the original result interface |
| Existing node-returning Cbb baseline | 137 / 137 | 2 positions equal | 17, all at +39..+55 |
| Typed 900 six-byte input records | 137 / 137 | 2 positions equal | 17; entire normalized code equals baseline |
| Declaration-order cursor initialization | 137 / 137 | 2 positions equal | 17; entire normalized code equals baseline |
| Ordinary node initialization method | 137 / 137 | 2 positions equal | 0 privately, then complete canonical acceptance above |

The private source/header/probe snapshots and `inputs.json` records preserve
all changed executable inputs and comparison settings. Baseline unit recipes,
header and linked receipt are saved as `baseline-*`. The original baseline
mismatch and private `accepted_exact=false` results are not edited into passes;
the five new `final-*` canonical results supply acceptance. The Pr model is
not entered as a second source mapping for the same original owner.

The exact and source ledgers now generate **1551 exact / 124561B**, including
**1516 authored / 123166B**, with **1701 source mappings / 149 authored
frontiers**. Tracking validation passes with the original target required.
Next inspect the unmapped **384B** recording caller at **0x00442090** and its
use of this node-returning allocator. These exact functions do not establish
native product closure, runtime behavior or original array bounds/type names.


## Replay stage preparation reconstructed: complete 384B frontier (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: **th128::PrepareFrameReplay,
0x00442090..0x0044220F**, now has a maintained implementation in
`src/ReplayStageReset.cpp`. Its complete candidate is **384/384B**, with
all **18 DIR32 / four REL32** identities and **21 normalized byte differences**.
The related **PrPlayerExact::SetFixedPos**, **0x004408E0..0x0044094D**, is also
mapped as a complete **110/110B / two-identity / 25-difference frontier**.
Both strict canonical comparisons reject their field positions. Neither
enters matches.csv or adds exact credit.

The [full stage preparation review](../.analysis/replay-record-frame-current-span.txt)
decodes all 384B, both RET exits, two registered entry calls, no registered
external interior reference and adjacent executable code at 0x00442210.
The existing GameThreadFrame.hpp declaration supplies the actual API name.
In the [complete 1227B frame caller review](../.analysis/replay-stage-prepare-callers-current-span.txt),
both **0x00426ACA / 0x00426C4B** calls have no consumed result: the next code
either overwrites EAX or calls memset before reading it. The natural void,
no-argument interface is retained without an ABI annotation.

The function enables three replay chain elements by setting flag 2. In
recording mode it frees the current stage's chunks, installs the real node
returned by the 137B allocator, conditionally snapshots stage/game fields,
saves player fixed coordinates and focus, and resets the frame counter.
In playback mode it restores the saved player position/focus, sets manager
+0x14 on stage 3, resets input/FPS cursors and clears slot state. Other modes
still clear the frame counter. The duplicate counter store in recording mode
is retained naturally. The physical fields are reused from existing TH128
views; original names/types beyond the observed accesses remain hypotheses.

The new canonical context contains **five TUs**: the new implementation and
operation probe, plus actual PlayerReplayHelpers, CleanBatchB and OpusWave02
providers. The primary/probe retain the established sibling replay-initializer
profile; each provider retains its existing /GL profile. The probe supplies
runtime manager, game state, player, stage, position, guard and gauge inputs
and exercises genuine provider operations. No dummy clobber, artificial
address escape, inline/noinline hint or profile roulette is introduced.

All four direct call fields retain their original positions, width four,
zero addend and reviewed identities:

| Offset | Target |
| --- | --- |
| +79 | FreeStageChunks, 0x00442740 |
| +90 | node-returning AllocStageBlock, 0x00442630 |
| +123 | GetRank, 0x004271C0 |
| +302 | SetFixedPos, 0x004408E0 |

The stripped original's linked-field scan alone reports only those four
relative calls. The **18 absolute operands** are independently reviewed from
the attested span and pinned Capstone instruction offsets, including the
immediate gauge receiver address and every game-state addend. They are not
omitted because the PE base-relocation table lacks them. The new manifest
binds all 22 fields.

The remaining 21 byte differences lie in **+94..+104** and **+256..+266**.
The candidate hoists the guard CMP ahead of the current-node store, moving
its DIR32 field from original **+102** to **+96**. In the recording epilogue
it interleaves POP EDI/ESI with the focus/counter stores; the target performs
the stores first. Every other field position agrees. An explicit early-return
model generates the same complete normalized code. No barriers, volatile
fields, register hints, inert padding or code patches are used to change it.

Canonical producer/results: `.analysis/replay-stage-reset/canonical.py`,
`canonical.log`, [strict outcomes](../.analysis/replay-stage-reset/canonical-results.json),
and [complete diagnostics](../.analysis/replay-stage-reset/canonical-observations/results.json).
The diagnostics verify the current receipt, decode complete actual PDB
contributions and compare the union of full candidate/target extents after
resolving every actual field. In this new caller context the real support
bodies remain **93B/one field**, **137B/two fields** and **151B/two fields**
with zero differences. Those support observations remain `accepted_exact=false`;
their existing canonical claims and original contexts are unchanged.

The [complete 110B position-setter review](../.analysis/replay-restore-player-current-span.txt)
has one registered entry call at **0x004421BD**, no registered external
interior reference and two following INT3 bytes. ECX supplies the two fixed
coordinates. The function restores player +0xED8/+0xEDC, converts them into
float +0xECC/+0xED0, leaves Z untouched and writes eight reset values of 1
at +0x8888 through +0x8EC4 with stride 0xE4. Its two fields are the player
global **+1 -> 0x004B8A80** and double scale **+30 -> 0x004A65F0**.
The [whole scale review](../.analysis/replay-restore-scale-reviewed.txt) and
compiled payload agree on binary64 **0.0078125**, bits **3F80000000000000**.

The existing source in PlayerReplayHelpers.cpp produces a complete 110B body
and both identities, but hoists FILD/the scale load before the second
coordinate store and moves the reset constant. Its scale field is **+24**,
not +30, giving 25 full normalized differences. Private whole-vector copy
and division by 128.0 models both generate the baseline's identical complete
normalized code and equal full 8B scale payload. Sources, inputs, build logs,
field inventories and diffs remain under `.analysis/replay-restore-player/`.
The shared source is untouched; its current known change scope is **76 owners
/ 12 contexts**, so those failed private models trigger no consumer replay.

Only the new five-TU context is cold-built; the setter's unchanged, valid
two-TU receipt supplies its canonical rejection. Existing shared source/header
inputs, profiles, exact claims and frame caller recipe remain unchanged.
No broad CI, runtime matrix or whole-game cold replay is run. Tracking now
records **1703 source mappings / 151 authored frontiers**, while exact totals
remain **1551 / 124561B**, including **1516 authored / 123166B**. Native
product closure and runtime behavior remain open. Inspect the saved two-region
stage diff and the setter's copy/conversion/reset operations before a new
source grouping or type hypothesis; do not repeat the rejected models.


## Replay player position restored: 110B exact (2026-12-02)

TH128 Japanese v1.00a / VC10 RTM: **PrPlayerExact::SetFixedPos,
0x004408E0..0x0044094D**, matches the complete **110B** primary-TU PDB
contribution and both DIR32 fields, with zero differences. The fields are
**+1 -> g_PrPlayer, 0x004B8A80**, and **+30 -> binary64 1/128,
0x004A65F0**, width four and addend zero. The entire eight-byte scale payload
is equal: bits **3F80000000000000**. The existing ECX position-pointer / plain
RET interface is recovered naturally without an ABI or profile change.

The useful source distinction is the XY fixed-to-float conversion operation.
An ordinary static `ConvertReplayPositionXY(PrVec3 *, const PrIVec2 *)` computes
only X/Y and preserves Z. Calling it after the two fixed-coordinate stores
recovers the target's FILD/scale-load order and early option-reset constant.
The conversion is inlined naturally: the resulting owner still has exactly
the two reviewed data fields and no new call field. The eight reset stores
remain in the existing loop. No barrier, register hint, forced inlining,
volatile access, dummy clobber or profile change is used. This compiler
observation establishes exact codegen in the declared context; it does not
settle the original source spelling or TU partition.

Private whole-vector assignment and division by 128.0 both retained the old
110B/two-field/25-difference body. Grouping conversion and option reset gives
zero differences; removing the separate reset helper also gives zero, so
only the meaningful coordinate conversion is adopted. Full sources, input
hashes, logs, field inventories, whole literal and normalized diffs remain in
`.analysis/replay-restore-player/`. The canonical setter result is
[PrPlayerExact_SetFixedPos.json](../.analysis/replay-restore-player/canonical/PrPlayerExact_SetFixedPos.json).

The complete affected scope is **76 owners / 12 linked contexts**: the 53-owner
Pr family, EnemyFrame/Math/Damage/Death/Item/Collision, BulletFrame/Graze/Ex/Bounce,
and replay preparation. Each context is cold-built once, serially on one CPU
at low priority, with all existing profiles and normal/LTCG ownership retained.
All **56 prior exact** owners pass their strict canonical comparisons; the
setter supplies the sole new exact. The **20 initial frontiers** have complete
actual PDB extents and every observed field inventoried, including BulletFrame's
five-entry physical tail table. Unbound fields in three rejected owners remain
explicit rather than receiving invented target bindings. Available unchanged
frontier baselines have identical whole replayed bodies except the setter.

Producer/results: [affected replay log](../.analysis/replay-restore-player/affected-replay.log),
[canonical outcomes](../.analysis/replay-restore-player/canonical/results.json),
and [complete frontier inventories](../.analysis/replay-restore-player/affected-frontiers.json).
Some old frontier artifacts were absent before this change; that baseline
limitation is recorded separately in `baseline-available-affected-frontiers.json`.
Current receipts and complete new comparisons are available for every affected
context. No historical result is rewritten.

In the rebuilt real five-TU caller context, the setter is also **110B / two
fields / zero differences**, and the whole scale payload agrees. FreeStageChunks
**93B**, AllocStageBlock **137B** and GetRank **151B** retain full zero-difference
diagnostics. The caller remains exactly the previous **384B / 22 identities /
21-difference frontier**, with the guard field at +96 rather than +102 and the
recording epilogue schedule still different. These support diagnostics in
[stage-context/results.json](../.analysis/replay-restore-player/stage-context/results.json)
add no separate canonical credit. The next bounded source hypothesis belongs
to this isolated caller; do not repeat the failed copy/division/early-return
models or rebuild unchanged score/archive contexts.

The ledgers now record **1552 exact / 124671B**, including **1517 authored /
123276B**, with **1703 source mappings / 150 authored frontiers**. Native
product closure and runtime behavior remain open. Only affected contexts were
replayed; no whole-game cold replay or broad CI was run.


## Replay preparation grouping limits (2026-12-02)

TH128 JP v1.00a / VC10 RTM: three ordinary operation-grouping models do not
improve the **384B PrepareFrameReplay** frontier. Inputs, frozen-provider
object hashes, complete actual primary contributions, every field and normalized
listings are under `.analysis/replay-stage-grouping/`; all results are private.

- `game-snapshot`: extracting the guarded game-state capture leaves a real
  extra helper call. The primary owner is **277/384B, 13/22 fields**, with ten
  original identities absent and one unbound helper call. It is rejected;
  helper bytes are not borrowed into the primary extent.
- `player-state`: the smaller coordinate/focus/counter capture inlines, but
  the complete normalized **384B / 22-field / 21-difference** listing equals
  the maintained baseline.
- `reset-blocks`: grouping FreeStageChunks, allocation and node installation
  also inlines and produces that identical complete baseline listing.

All four real providers retain complete **110B / 93B / 137B / 151B**
zero-difference diagnostics in all three experiments, including the setter's
whole 8B scale payload. No profile, ABI declaration or forced inlining changes.
The maintained source, canonical receipt and exact ledgers are unchanged; no
consumer replay or progress refresh is needed for recording these failures.
Do not repeat these groupings or the earlier equivalent early-return model.
Continue with the adjacent, already-declared **RibReplayMgr::LoadReplay,
0x00441E20..0x0044200D (494B)**; its fresh complete span is
`.analysis/replay-loader-natural/full-span.txt` (five entry calls, no registered
external interior reference, two following INT3 bytes). Its decompiler output
is provisional and omits AL cipher keys; use the attested instructions.


## Replay loader reconstructed: complete 494B frontier (2026-12-02)

TH128 JP v1.00a / VC10 RTM: **RibReplayMgr::LoadReplay,
0x00441E20..0x0044200D**, now has maintained source in `src/ReplayLoad.cpp`.
The complete candidate is **495/494B, 25/25 identities, 321 normalized byte
differences**. Strict `rib-replay-load` rejects the complete owner size;
there is no new exact credit. The [current five-TU receipt](../build/match-linked/ReplayLoad/linked.receipt.json)
and [complete private observations](../.analysis/replay-loader-natural/first-observations/results.json)
cover all actual bytes and all seven DIR32 / eighteen REL32 fields. The whole
10B `replay/%s` format equals the attested target payload at 0x004A3998.

The [fresh complete span](../.analysis/replay-loader-natural/full-span.txt)
has five registered entry calls, no registered external interior reference and
two following INT3 bytes. The source keeps the existing member declaration;
original EBX receiver, ECX filename and plain RET are natural LTCG observations.
The two explicit return values are -1/0. Ghidra's void return and omitted AL
cipher keys are incorrect hypotheses: the instructions set AL to **0x5E/0x7D**
with steps **0xE7/0x36**, block sizes **0x800/0x80** and packed-size limits.

The loader copies the filename to manager +0x3B4. Normal disk replay changes
to app-data, formats the replay path, checks existence/stream-open, reads the
0x24 header and validates magic/version. The flag-0x20 embedded path trusts its
header and points inside that allocation. Both paths allocate unpacked data
at manager +0x39C, decrypt twice, decompress and set data-header +0x1C. Stage
traversal begins at unpacked +0x70, reads signed stage indices, installs the
three slot pointers, places the second buffer after frameCount*6 bytes and
advances by 0x90+dataSize. Stage counts >=17 use six; negative counts skip
the loop. Only the separately allocated disk packed buffer is freed here.
Both success and failure restore the game directory. Existing partial physical
views are reused; filename capacity and original type/TU names remain unproved.

The new context uses the established replay-initializer profile, real
FileSystem/DecryptBlocks/LZSS providers under their existing /GL profiles, and
a probe with runtime settings and genuine loader/provider operations. It adds
no address escape, register/inline hint, artificial callee or compiler-profile
change. Debug logging remains its declared opaque boundary. The six observed
provider bodies retain complete zero-difference diagnostics: **274B/3 fields**,
**443B/4**, **145B/14**, **185B/17**, **77B/4** and **49B/6**. These private
support results do not add canonical credit or prove native product closure.
No existing shared source/header or old canonical recipe changes.

The remaining differences are the normal-file success/error block order and
OpenPath's calling convention in this linked context. The [full original
OpenPath review](../.analysis/replay-loader-natural/open-path-full-span.txt)
confirms three stack arguments and RET 12 at 0x00469C40. With the real /GL body
here, C2 passes the filename in EAX, emitting MOV EAX,ESI where the target
pushes ESI; the extra byte shifts subsequent fields and bytes. This is not a
one-byte-difference claim. Visibility/ABI ownership remains unresolved.

Two rejected private models remain under `.analysis/replay-loader-natural/`:
`joined-error-boundary` reuses the existing reviewed RswLoadFile boundary,
producing **494B/25 fields/66 differences**, but its opaque out-size address
increases the frame to 0x10C from target 0x108; the error block still differs.
`read-packed-label` with real FileSystem produces the first candidate's
identical complete 495B listing. Neither is adopted. Do not force the ABI
with an unreferenced function pointer, change provider ownership/flags, reuse
stack slots manually or add dummy operations. Investigate actual caller or
address-use evidence before another interprocedural model.

The initial raw-backed-only field extraction missed three BSS directory
operands. Virtual-section membership and the attested instructions recover
all 25; they are present in the canonical manifest. Current strict rejection:
`.analysis/replay-loader-natural/canonical-result.err`. The initial source,
receipt, failed models, full inventories and logs are preserved separately.
Tracking now records **1704 source mappings / 151 authored frontiers**;
exact totals remain **1552 / 124671B**, including **1517 authored / 123276B**.
Only this new context and bounded private experiments are built, serially on
one CPU at low priority. Existing source inputs need no consumer replay.


## Replay loader recovered: 494B exact with shared reader binding (2026-12-02)

TH128 JP v1.00a / VC10 RTM: **RibReplayMgr::LoadReplay,
0x00441E20..0x0044200D**, now matches its complete **494B** primary-TU PDB
contribution, all **seven DIR32 / eighteen REL32** fields and every owned byte.
The whole **10B** replay path format also agrees. Strict acceptance is
[canonical-result.json](../.analysis/replay-loader-callers/canonical-result.json);
[current full diagnostics](../.analysis/replay-loader-callers/canonical-observations/results.json)
verify the receipt and retain six real provider bodies at zero differences.
This adds only the loader's 494B; no dependent body or runtime closure is credited.

Two natural source/context distinctions resolve the former frontier. A plain
`IsReplayHeaderValid` checks magic and version separately and returns bool.
It inlines without a hint and restores the target's complete normal-file
validation, CloseStream and error-return order. Separate tests left directly
in the caller instead emit a 495B/25-field/306-difference body; the helper gives
495B/25 fields/258 differences, with remaining shifts starting at OpenPath.
The maintained loader keeps its real FileSystem call and ordinary local size.

The existing **RswLoadFile** and **FileSystem::OpenPath** views both name target
**0x00469C40**, whose complete attested body reads three stack arguments and
returns with RET 12. The probe's ordinary linker alternate-name binding now
resolves these names to the same real /GL implementation. It is consumed by
the actual `RswScoreFile` constructor from ReplayScoreWave.cpp, exposed through
a genuine placement-construction operation. That source retains its existing
/GL /Ob1 profile. No unused function pointer, normal-COFF substitution, dummy
callee/clobber, volatile access, register hint or forced inlining is added.

This real second interface preserves the public stack ABI while the loader's
direct FileSystem call retains body visibility. C2 can naturally reuse the
size/packed local storage, leaving the original **0x108** frame. Moving the
loader itself through the alternate interface also binds the real body, but
emits **494B/25 fields/two differences**: frame 0x10C and its out-size address.
It is rejected and unadopted; no manual union, pointer pun or stack overlap is
used. The actual separate consumer is necessary in the accepted context.

[real-api-binding.json](../.analysis/replay-loader-callers/canonical-observations/real-api-binding.json)
checks that both public names and both real callers resolve to one executable
entry, with no Rsw data anchor, and all implementation returns are RET 12.
In this context OpenPath is **496/445B** and the score constructor **185/172B**;
these bodies are not new exact claims. The binding establishes current native
call identity/ABI, not original symbol names, original TU partition or product
closure. Existing public API declarations and per-TU compiler profiles remain
unchanged.

The six-TU accepted context contains the loader, probe, FileSystem, block
cipher, LZSS and ReplayScoreWave. Complete support diagnostics remain
**274B/3 fields, 443B/4, 145B/14, 185B/17, 77B/4 and 49B/6**, all zero.
Only **rib-replay-load** consumes the changed source/probe; other canonical
inputs are unchanged. It is cold-built once after adopting the private positive;
no wider Pr/score/archive or whole-game replay is run.

The private eleven-TU model joined SceneStdLoading, HelpInf, GuiResources,
EndingInitialization, AnmLoading and AnmTextureLoading under their existing
profiles, with real operations. Its full 495B listing equals the original
321-difference frontier, and all six support diagnostics remain zero. More
callers alone do not explain this ABI choice; do not repeat that context.
The read-only initialized-image address census also finds no retained literal
VA for OpenPath/OpenReadStream/ReadStream; the known 0x00442010 callback is
found at 0x00440BCC as a positive control. No literal pointer to these three
entries remains in the scanned image; this does not settle optimized-away or
computed uses or original TU ownership.
The census and exact attestation wrapper stay private under
`.analysis/replay-openpath-visibility/`; the first scan's extra synthetic TDB
block is excluded in the bounded image-only result.

Sources, input and frozen-object hashes, full extents/fields, failed models
and build logs remain under `.analysis/replay-loader-callers/`. The canonical
ledgers now record **1553 exact / 125165B**, including **1518 authored /
123770B**, with **1704 source mappings / 150 authored frontiers**. Native
product/runtime closure remains open. The next bounded target is the real
public OpenPath body: it now has the correct ABI in a genuine shared context,
but its remaining 496/445B source differences still need target-local review.


## OpenPath caller visibility and distinct release loggers (2026-12-02)

TH128 JP v1.00a / VC10 RTM: the next **FileSystem::OpenPath** investigation
must distinguish archive-call visibility and logger identity before assigning
its **496/445B** discrepancy to local source spelling. The 494B replay loader
is already exact; this observation adds no exact claim and changes no source.
The complete previously attested target is
[open-path-full-span.txt](../.analysis/replay-loader-natural/open-path-full-span.txt),
**0x00469C40..0x00469DFC, 445B**. Its public stack ABI is established by the
accepted loader's genuine shared-reader context, not by an unused address
escape. The original null-allocation branches at 0x00469CF7 / 0x00469D6F
must be preserved.

At the archive call, the original pushes destination, name and the archive
pointer, then calls **0x0044F7D0** at 0x00469D06. The archive source mapping
records an LTCG all-stack receiver/name/destination call with RET 12. The
current real OpenPath candidate instead passes the receiver in ECX through
the default member declaration; its context lacks `PbgArchive.cpp`.
A private model with the real archive body and genuine dynamic ReadEntry/Open
operations is therefore the next useful visibility experiment. This does not
justify manually changing the declaration to an incorrect calling convention
or assuming the model will remove the whole 51B discrepancy.

Before joining these sources, resolve a concrete name collision:

| Target | Current source/recipe identity |
| --- | --- |
| **0x0046C320**, FileSystem release logger | FileSystem calls `DebugPrint`, and its stream recipes bind that name here. The existing distinct `DebugLog46C320` declaration/body is in `CoreMath.hpp/.cpp`, unit `core-math-debug-log-46c320`. |
| **0x0044FD30**, archive release logger | `PbgArchive.cpp` calls `DebugPrint`; its canonical archive recipes bind that name here. `DebugLog.hpp/.cpp`, unit `debug-print`, already names this function. |
| **0x00468130**, Chain logger | Separate `ChainDebugLog`; not the FileSystem logger. |

Both former logger targets are distinct one-byte release bodies. The current
recipes can describe them in separate contexts, but one C++ symbol cannot
represent both identities in a joined context. Review
[FileSystem.cpp](../src/FileSystem.cpp),
[PbgArchive.cpp](../src/PbgArchive.cpp),
[CoreMath.hpp](../src/CoreMath.hpp) and
[match-units.toml](../config/match-units.toml). Reuse the existing distinct
FileSystem logger identity in a private model first. A later maintained fix
must update the affected symbol bindings and compare complete FileSystem
owners and known shared consumers; it is not a prose-only correction.

The interrupted private setup is retained in
[open-path-natural/](../.analysis/open-path-natural/): copied FileSystem source,
probe operations 9/10, four complete string literals with their query log,
and a seven-TU unit draft. **It has not been built or compared**, and
`unit.json` has empty linkages. No compiler was left running for this setup.
The genuine archive support is intended to retain its existing profile;
other profiles are copied unchanged from the accepted loader context. Do not treat this draft as
a canonical recipe or reuse a historical receipt as a pass.

The original directory walk reuses a register first for an entry pointer,
then for its size. A plain entry-size lookup helper returning int is an
untested source hypothesis, not a result. Complete OpenPath fields and any
physical tail still need review before acceptance. The operator switched to
handoff/storage cleanup at this point, so no speculative implementation or
new replay was undertaken.

## OpenPath shared exits reduce the complete candidate to 442B (2026-12-02)

TH128 JP v1.00a / VC10 RTM: joining the genuine archive implementation and
separating the two release logger names resolves the private model's receiver
visibility question. `ReadEntry` naturally receives receiver, name and
destination on the stack; OpenPath pushes all three before its call. Its C++
member declaration remains unchanged. The decorated member symbol alone does
not describe the ABI selected by LTCG.

The seven-TU private model uses a FileSystem snapshot calling the existing
`DebugLog46C320` identity, while genuine `PbgArchive.cpp` retains `DebugPrint`
for 0x0044FD30. No logger body is added to this diagnostic link. This joined
baseline still produces **496/445B**, so archive visibility alone does not
recover OpenPath. Its initial diagnostic has unresolved derived addresses;
no normalized difference count is claimed for that baseline.

A natural directory-size helper returns the found entry's size or zero. Its
inlined lookup recovers the target's EDI result and out-of-line found block.
Sharing one `DWORD fileSize` between archive lookup and `ReadFile` restores
the single local slot. Sharing the successful buffer/leave path removes the
duplicate successful unlock tail. The complete source trials are retained in
[the private summary](../.analysis/open-path-natural/trial-summary.json):

| Model | Full candidate / target | Decoded address fields | Normalized byte differences |
| --- | --- | --- | --- |
| Helper, shared size and successful exit | 451 / 445B | 35 | 275 |
| Common failure label as well | 442 / 445B | 34 | 243 |
| Explicit success/failure labels | 442 / 445B | 34 | 243 |
| Separate branch-local buffer lifetimes | 480 / 445B | 38 | 280 |
| Join only external-file failures | 442 / 445B | 34 | 243 |

All five normalized diagnostics resolve every decoded address field, compare
complete PDB contributions, and retain both allocation-null branches. They
remain `accepted_exact=false`; these are diagnostic address normalizations,
not canonical acceptance recipes. The first three models were cold-built;
later trials recompiled the private primary and relinked frozen support
objects. [The relink input record](../.analysis/open-path-natural/relink-inputs.json)
retains source and support-object hashes for the final trial.

The 451B model keeps 0x8000 in EBX from entry through CreateFile failure and
emits an extra lock-flag test there. Joining failures removes that reuse and
recovers the target's opening immediate TEST and delayed register saves.
The 442B models then hoist the path load into ESI before the external/archive
branch; the target loads ESI only for the archive path and EDI for the external
path. They keep the allocated buffer in ESI and handle in EDI, reversing the
target's roles and losing the external path's three-byte load. The successful
unlock/return differs accordingly. See the complete
[final diff](../.analysis/open-path-natural/external-failure-diff.txt) and
[field observations](../.analysis/open-path-natural/external-failure-observations.json).

Next investigate the path/result lifetimes and common-exit dataflow in this
442B model. Repeating label placement alone is unlikely to help: three such
forms emitted the same candidate. Keep the existing per-TU profiles and member
ABI. Maintained FileSystem source, recipes and exact ledgers were untouched;
the logger-name fix still needs affected-consumer replay when adopted there.

## FileSystem logger separated; OpenPath lookup and exit hypotheses (2026-12-02)

TH128 JP v1.00a / VC10 RTM: FileSystem now uses the existing
`DebugLog46C320` declaration from `CoreMath.hpp` for target **0x0046C320**.
Its seven canonical logger fields were renamed without changing their target,
addend or offset. `PbgArchive.cpp` retains `DebugPrint` for **0x0044FD30**.
The one-byte release bodies have different target identities even though they
have the same bytes. This resolves the FileSystem/archive symbol collision
before a joined implementation is considered. `JoystickMerge.cpp` still has
a separate old `DebugPrint` binding to 0x0046C320; it is outside this change.

The affected exact scope is the seven FileSystem owners and 21 exact consumers,
**28 claims / 11 contexts**. The selected units and complete replay log are
[affected-exact.txt](../.analysis/open-path-refine/affected-exact.txt) and
[logger-scoped-replay.log](../.analysis/open-path-refine/logger-scoped-replay.log).
All 28 complete, receipt-bound canonical comparisons pass with zero byte
differences after cold builds of those 11 contexts. No new exact claim is
made here.

The retained private joined model uses genuine archive ReadEntry/Open
operations, the real replay loader and the score constructor. It produces
the original all-stack archive receiver/name/destination call naturally,
with **ReadEntry 328B** and **LoadReplay 494B** contributions. These private
sizes alone do not establish exactness. A plain entry-size helper with an
early size return also reproduces the target's entry-pointer-to-size register
reuse, unlike the initial inline loop with an initially zero size.

Complete private OpenPath diagnostics, all against the **445B** target:

| Natural source model | Bytes | Normalized differences |
| --- | --- | --- |
| Shared success, individual early failure returns | 451 | 275 |
| Shared success/failure labels | 442 | 243 |
| Shared success, only missing external file uses a failure label | 451 | 275 |
| Shared success, archive failures use a common label | 455 | 393 |

The last two experiments and their source/log/diff records are under
[open-path-refine/](../.analysis/open-path-refine/). The 451B model retains an
extra flag-mask live range and a split failure test; the 442B model hoists the
path load and uses different result/handle registers. Neither is accepted.
Keep both actual malloc-null branches and the original basename fallback.
Do not add register constraints or change profiles to compensate.

The entry-size operation is already reconstructed separately as
`th128::PbwArchive::GetEntrySize`, target **0x0044F920 / 51B**, canonical unit
`pbw-archive-get-entry-size` in `PbgWave.cpp`. Its layout and directory walk
agree with the Pbg archive view. A private model calls the equivalent ordinary
`Pbg::Archive` member across the archive TU; this is a caller-visibility
hypothesis, not another mapping or new credit for the existing getter.

That member experiment is now measured. With an ordinary out-of-line member
under the preserved archive `/GL /Ob1` profile, OpenPath is **396/445B** and
retains an extra call to the 51B getter. Defining the same member inline in the
private header restores the directory walk but yields **442/445B / 243
normalized differences**, identical to the static-helper shared-failure model.
Thus moving the getter to a member does not settle the remaining path-load,
result-register and handle-register differences. The private snapshots are
`out-of-line-*`, `inline-observations.json` and `inline-diff.txt`; their logs
are `member-build.log` and `member-inline-build.log`. No maintained archive
header or getter mapping changed. Factoring the entire archive lane into an
ordinary helper leaves it out of line and reduces the public OpenPath body to
300B; that incomplete inlining model is also rejected (`archive-helper-*`).


## Vector arithmetic interface and in-place recurrence limits (2026-12-02)

TH128 JP v1.00a / VC10 RTM: a consistent private copy of the small five-TU
free-function context reproduces the retained **783B / four fields / 26 byte
differences** vector baseline at 0x004065D0. All thirteen source/header inputs
are copied through one include graph, including the nested probe sources.
The profiles remain unchanged, with /GL and one available CPU affinity.

Replacing only IbVec3's member addition with an ordinary non-member
`operator+(const IbVec3&, const IbVec3&)` still emits the full **783B** owner
with all four field positions, but increases the difference count to **41**.
This interface change affects scheduling, but it does not explain the target.
The previous member interface remains the stronger candidate in this context.

Keeping member addition and expressing only mode 17 as `cur += vel1`,
`start = cur`, `vel1 += end` emits a complete **750B** owner. Its four fields
and full decoding do not rescue the missing 33 bytes: the complete-owner
comparison rejects its size. Do not compare a shortened target span. This
ordinary in-place recurrence removes vector temporaries retained by the target.
The private integer control remains **335B / six fields / zero differences**
after exhaustive field replay; the complete eight-byte binary64 3.0 payload
also agrees with the target. Neither diagnostic adds canonical exact credit.

Sources, per-model input hashes, cold build logs and observations are under
[vector-free-operator/](../.analysis/vector-free-operator/), with the compact
results in `summary.json`. `baseline-source.cpp` and
`baseline-InterpBatch1.hpp` retain the 26-difference source; the non-member
header and in-place source/header have separate snapshots. The current image
is the rejected 750B trial. No maintained interpolation source, recipe or
accepted consumer changed. Next retain the named vector temporaries and
investigate mode-17 result copying separately from the final linear Y/Z adds;
do not replace the shared operator with either rejected interface.


## ASCII layer and immediate-format owners mapped with full frontiers (2026-12-02)

TH128 JP v1.00a / VC10 RTM: the existing natural implementations in
`AsciiInfCore.cpp` now map the previously unnamed **DrawLayer,
0x00401970..0x00401AC3 / 340B**, and **DrawFormattedNow,
0x00402610..0x00402774 / 357B**. No executable source changed in this checkpoint.
Fresh direct Ghidra span reviews decode both complete owners, their following
padding and all registered entry references, with no external interior refs.
DrawLayer has three registered direct callers and two RET 8 exits;
DrawFormattedNow has one direct caller, ESI receiver, EDI position and a cdecl
format/varargs tail. The boundary and origin ledgers already review these rows.

New canonical frontier recipes `ascii-draw-layer` and
`ascii-draw-formatted-now` retain the existing two-TU AsciiInfCore context and
profiles. Their complete target inventories contain **17 DIR32 / six REL32**
and **two DIR32 / three REL32** fields. Every Supervisor field uses the
existing mini-view base **0x004D2E68**, including its device +8 and viewport
addends; it is not the different full Supervisor base 0x004D2E60.

The cold canonical family emits **318/340B / 25 candidate fields / 307 full
normalized byte differences** for DrawLayer and **358/357B / five fields /
82 differences** for DrawFormattedNow. No field remains unresolved. DrawLayer
adds two supervisor-base identity uses; DrawFormattedNow retains all five
identities. Both strict comparisons reject the complete owner sizes. Their
existing **26 exact owners** pass full canonical comparison against this same
cold family; no unchanged family is cold-replayed. Counts and generated
progress record the two source mappings, without adding exact credit.

The formatting difference is concrete: maintained source clears the local
entry's timer flag before vsprintf, whereas the target clears it after the
call. The source also calls an opaque DrawEntry with ECX receiver and one
stack entry; the target pushes receiver and entry. A private three-TU model
moves entry initialization after formatting and joins a natural member body
adapted from the preserved AsciiDrawString draft, without its old probe stubs.
It emits **357B / five fields / 83 differences**, with DrawEntry **2324/2296B**
and DrawLayer **332/340B**. Initialization ordering improves, but the real
member selects ESI receiver / EBX entry, changes the caller's saved registers,
and still fails complete equality. This joined model is not adopted, and
neither an ABI annotation nor a synthetic register escape is added.

Evidence is under [ascii-unmapped-update/](../.analysis/ascii-unmapped-update/):
`draw-layer-span.txt`, `formatted-now-span.txt`, `reviewed-units.json`,
`canonical-observations.json`, the two strict `.err` rejections and
`retained-exact.json`. `baseline-formatted-*`, `joined-unit.json`, private
source copies and `formatted-{observations.json,diff.txt}` retain the joined
trial. Next inspect DrawEntry's genuine API and address uses, plus the real
viewport/flush providers, before changing the mapped callers' shared context.
The untracked AsciiDrawString draft and its probe remain untouched.

## ASCII camera and renderer interfaces corrected (2026-12-02)

TH128 JP v1.00a / VC10 RTM: the ASCII viewport address is the physical
`SceneRenderCamera`, not the Supervisor receiver. Target 0x004351F0 already
has the maintained `SceneRenderCamera::Apply3DView` implementation and a
reviewed 0x118 layout with D3D viewport at +0xCC. Target 0x0045EF60 likewise
has the real `AnmManager::FlushSpriteBatch` implementation. AsciiInfCore now
calls these interfaces through its existing partial views, including its
indexed viewport setter. No calling-convention annotation was added.

The canonical AsciiInfCore family joins both genuine providers under their
existing /GL /O2 /Ob1 /Oy- profiles. DrawLayer improves **318 -> 339B**, against
340B. Its **23 field identities** now all agree: the two extra Supervisor-base
uses disappear. Full normalized differences fall **307 -> 252**. The remaining
loop cursor is entry +0x128 instead of the target's entry base; DrawEntry still
has an opaque ECX/stack call instead of the target's two stack arguments, and
register-save/indirect-call scheduling differs. The one-byte size gap is not
a one-byte mismatch. DrawFormattedNow remains **358/357B / five fields /
82 differences**; its local timer construction order remains open.

The complete affected scope is **31 units / three cold contexts**, including
**28 existing exact owners / 1755B**, all retained with zero differences.
The GameThreadFrame frontier remains **1221/1227B**, with all **94 field
identities**, no unresolved field, and **179 full normalized differences**.
No exact row or progress total changes. Sources and comparison settings for
the original camera/renderer families are unchanged; those families are not
cold-replayed. Selection, strict results, full frontier field observations
and diffs are in [ascii-provider-join/](../.analysis/ascii-provider-join/):
`affected.json`, `affected-results.json`, `replay.log`,
`canonical-observations.json` and `frame-frontier-fields.json`.

A fresh DrawEntry review preserves the full **2296B** extent at
0x00401AD0..0x004023C7: **2204B code** through RET 8 at 0x00402369, followed by
**92B of two jump tables**, then eight INT3 bytes before 0x004023D0. The tables
start at **0x0040236C / eleven entries** and **0x00402398 / twelve entries**;
all 23 pointers resolve to instruction starts inside this owner. Code-only
review reports those table-to-code references as external to its shorter
query range; they are internal to the full owner. The two registered entry
calls are 0x00401A46 and 0x00402762.

`review_span` cannot decode the table tail as instructions. The retained
failed full-range query is followed by an attested instruction-range review
and an attested raw read covering all tables and following padding.
`draw-entry-table-review.json` checks their targets against the complete
instruction-start set. This is a split review of one 2296B owner, not a
2204B acceptance extent. Any future provider comparison must replay both
dispatch-table address operands and all 23 local DIR32 table entries, as well
as its other fields. Next recover DrawEntry's real dependency visibility and
API without introducing an artificial pointer escape or register clobber.

## Archive resource opener: base initialization recovers the 130B owner (2026-12-02)

TH128 JP v1.00a / VC10 RTM: `Pbg::Archive::OpenMemory`,
**0x0044F6A0..0x0044F721 / 130B**, is now **canonical exact**, with all
**one DIR32 / five REL32** identities and zero byte differences. The cold
receipt-bound `pbg-archive-open-memory` comparison covers its complete public
primary-TU contribution. All **54 existing affected exact claims** also retain
complete passes: **55 units / 17 artifact families** in this scoped replay.
The ledgers now include this additional authored owner.

The finding is constructor ownership: the memory-stream base initializes
`size`, `cursor` and `data` to zero, then the resource subclass writes its
vtable. The natural source is
`MemFile() : size(0), cursor(NULL), data(NULL) {}` and an empty
`ResourceFile()` constructor. Clearing the inherited fields in the derived
constructor body instead emits the same 130B owner with the vtable store
before the field stores, giving **13 normalized differences**. Calling only
`MemFile()` in the derived initializer list emits **115B** and, in this measured
VC10 model, does **not** initialize those buffer fields. It is not an
acceptable substitute for the explicit base initialization.

The original closes the archive, news a 16B resource stream, reads its THA1
header through the real archive implementation, malloc-copies the filename
and closes on failure. Its private EAX archive / EBX filename interface and
AL result arise from ordinary C++ under the preserved archive `/GL /Ob1`
profile. Both RET exits and the following fourteen INT3 bytes are reviewed;
there are no registered entry or external interior references. The original
class and TU names remain provisional.

The class interface was checked before canonical adoption. The base table
at **0x004A491C** has eight entries; the resource table at **0x004A4964** has
nine. Slot 8 points to **0x00450F00 / 47B**, which opens a path through the
read/size helpers at 0x00450380 / 0x00450450, assigns data/size/cursor and
returns whether data is nonnull. It has **RET 8**, not a one-argument
ReadWhole interface. `PbgResourceFile.hpp` retains a meaningful two-argument
`OpenFromPath` declaration; the original overload/inheritance relationship
is still provisional. Neither that 47B body nor vtable data ownership gets
new exact credit from the archive opener.

Evidence:

- [open-memory-span.txt](../.analysis/archive-small-current/open-memory-span.txt),
  [resource-vtable.txt](../.analysis/archive-small-current/resource-vtable.txt),
  [memory-vtable.txt](../.analysis/archive-small-current/memory-vtable.txt) and
  [memory-read-whole-span.txt](../.analysis/archive-small-current/memory-read-whole-span.txt)
  are direct attested target reviews; the last filename predates the corrected
  interface interpretation.
- [reviewed-interface-result.json](../.analysis/archive-memory-natural/reviewed-interface-result.json)
  is the complete private 130B zero-difference result after that interface
  correction. Older zero-difference code diagnostics used an unreviewed slot-8
  declaration and are superseded, not canonical acceptance.
- [affected-canonical.txt](../.analysis/archive-memory-natural/affected-canonical.txt)
  selects the **54 existing exact claims plus the new owner / 17 artifact
  families** affected by the shared base constructor and archive source.
  [canonical-replay.log](../.analysis/archive-memory-natural/canonical-replay.log)
  records their serial cold build and comparisons; the parsed
  `canonical-results.json` contains all 55 exact results, and
  `canonical-result.json` selects the new 130B owner. Unrelated units are not
  replayed.

The resource Open body itself, **0x004511D0 / 173B**, remains a separate
unmapped frontier. The complete target review is
[resource-open-span.txt](../.analysis/archive-small-current/resource-open-span.txt).
It calls virtual Close, FindResourceA with RCDATA type 10, LoadResource,
LockResource, SizeofResource, malloc and memcpy, updates the stream cursor,
and calls **FreeResource**. Its LockResource failure passes the null pointer
to FreeResource; every exit returns byte 1. The older PbgWave `UnlockResource`
spelling expands to an empty SDK macro and does not reproduce these calls.
The natural private 173B models retain all eight identities but place the last
two fields eighteen bytes early: **47 fully normalized differences** in
`resource-file-natural/ordered-exits-observations.json`. Shared-goto cleanup
emits 155B; a bool-interface control also emits 155B; a bounded normal-COFF
control using the adjacent File/MemFile profile retains the 173B mismatch.
An ordinary inline CloseOnFailure member also retains 173B, the same eight
field positions and 47 differences (`cleanup-helper-observations.json`).
Existing LTCG owners keep /GL. Do not promote these resource-body trials or
repeat these cleanup/profile changes to compensate for the remaining block
ordering.


## Glyph drawing maintained with real providers and all physical fields (2026-12-02)

TH128 JP v1.00a / VC10 RTM: `AsciiInfCore::DrawEntry` at **0x00401AD0** now has
an independent maintained implementation in `AsciiEntryDrawing.cpp` and the
canonical frontier `ascii-draw-entry`. The full **2296B** target remains 2204B
of code plus 92B of jump tables. The source implements font/sprite selection,
alignment, per-font advances, newlines/spaces, shadow/main passes and position
updates through ordinary typed views. It uses the real width, sprite binding,
corner-builder and sprite-submission interfaces. The preserved untracked
AsciiDrawString source/header/probe are not modified or staged.

The target inventory has **71 DIR32 / twelve REL32** fields: 25 local fields
(two dispatch addresses and 23 table entries), plus 58 external occurrences.
The cold eight-TU family produces **2352/2296B**, also 83 fields. Every actual
field is enumerated; all 58 external identities correspond, and all **36
floating literal uses** have equal payloads. Local destinations remain part
of the comparison rather than being masked or replaced with original targets.
Full normalized comparison has **2161 differing byte offsets** over the union
of complete extents. The strict canonical comparator rejects the full size.
The candidate keeps the receiver in ESI, one entry argument on the stack and
RET 4, with an aligned 0x28 frame; the target has two stack arguments, RET 8
and an unaligned 0x20 frame. No calling-convention or register hint is added.

Two genuine support controls retain their complete codegen in this family:
**BindSprite 98B / zero fields** and **AsciiMeasureStringWidth 440B / nineteen
fields**, with zero byte differences, matching field positions and matching
constant payloads. These are support diagnostics and add no canonical credit.
The new family leaves existing exact contexts and executable inputs unchanged;
no old cohort is cold-replayed.

A private probe with real runtime output pointers and sprite-submission flags
changes the corner builder **834 -> 923B** and submission **1632 -> 1704B**;
the DrawEntry contribution retains 2352B / 83 fields and the same normalized
instruction diff. Both remain different from the 1209B / 1532B target providers. This
rules out fixed global corner outputs as a sufficient explanation for the
parent's ABI/frame gap. The probe exercises genuine operations and contains
no function-address escape, dummy clobber or behavioral test matrix.

Evidence is [ascii-entry-real/](../.analysis/ascii-entry-real/):
`maintained-unit.json`, `maintained-build.log`, `maintained-observations.json`,
`maintained-controls.json`, `canonical.err`, the 83-field `reviewed-unit.json`
and `literals.json`. `fixed-outputs-*` and `runtime-outputs-*` retain the
private visibility controls. The maintained cold receipt verifies; its
source/profile contract is the registered canonical context. Next inspect
corner-builder/submission source gaps and the parent's floating temporary
lifetimes. Do not reinstate the old Sleep/volatile probe definitions to obtain
register allocation.

## Mounted archive/disk path family recovered: 506B exact (2026-12-02)

TH128 JP v1.00a / VC10 RTM: three new owners in
`src/PbgArchivePaths.cpp` are canonical exact, **506B** in total:

| Owner | Complete target span | Exhaustive fields |
| --- | --- | --- |
| `Pbg::ReadFromPath` | 0x00450380..0x0045044F / 208B | six DIR32 / five REL32 |
| `Pbg::GetPathSize` | 0x00450450..0x0045054A / 251B | six DIR32 / four REL32 |
| `Pbg::ResourceFile::OpenFromPath` | 0x00450F00..0x00450F2E / 47B | two REL32 |

A single cold seven-TU family retains the real archive, File,
`Zc12FindDatEntry`, cipher and LZSS bodies. All three complete public
primary-TU contributions pass zero-difference canonical replay. Read and size
include the authenticated owner-qualified compiler EH-handler address fields;
this does not credit the separately owned generated handler code or data.
The new units are `pbg-read-from-path`, `pbg-get-path-size` and
`pbg-resource-open-from-path`, output `build/match-linked/ArchivePaths`.
Only this new family was replayed: existing headers and prior accepted contexts
were not changed by this implementation addition.

The real lookup at 0x00450270 returns an archive-shaped object with
entries/count/name/file at +0/+4/+8/+12. Its legacy `Zc12DatEntry` name is
misleading: directory-entry names are at +0, whereas this lookup compares the
archive name at +8. The reconstruction uses the reviewed compatible view;
registry capacity and original type/overload names remain provisional.
Ordinary free-function declarations acquire ECX path arguments naturally
through /GL with the genuine producer bodies; no calling-convention escape
or synthetic clobber is needed.

A found archive owns read and size results even on failure. The basename is
the suffix after the first slash. ReadEntry receives null destination; a
missing entry produces zero size rather than disk fallback. Only a missing
archive constructs a real stack File, calls Open in `r` mode and reads
ReadWhole(GetSize()) or returns GetSize(). Open's result is intentionally
ignored, and the File destructor closes its handle. The 47B virtual opener
sets data, size and cursor, then returns byte data-nonnull; its second stack
argument is unused. Both target table references and RET 8 were reviewed.

The first private model had exact 47B / 208B owners and a complete
251B / ten-field / nine-difference size owner. The remaining differences were
its filename-selection block orientation. The natural positive condition
`separator != NULL ? separator + 1 : path` makes all three owners exact.
An explicit local name variable instead grew the size owner to **273B**;
that model was rejected, not cropped. Keep the common helper and profiles.
The File TU is visible under /GL in this new context so its trivial size and
destructor operations inline while real Open/ReadWhole calls remain; this
does not establish the original TU partition or convert existing normal-COFF
File claims.

Target reviews are
[path-read-span.txt](../.analysis/archive-small-current/path-read-span.txt),
[path-size-span.txt](../.analysis/archive-small-current/path-size-span.txt) and
[memory-read-whole-span.txt](../.analysis/archive-small-current/memory-read-whole-span.txt)
(the last filename predates the corrected slot-8 interpretation).
[archive-path-natural/](../.analysis/archive-path-natural/) retains
`baseline-ArchivePaths.cpp`, `baseline-results.json`, the rejected
`explicit-name-*` model, `positive-separator-results.json`, per-owner private
units and source/probe/profile snapshots. Canonical evidence is
`canonical-replay.log`, `canonical-results.json` and the three
`pbg-*-canonical.json` results. All extents and fields pass without adding
credit for provider sizes, vtable ownership or native product closure.

## Resource Open maintained as a complete frontier; interface cleanup rejected (2026-12-02)

TH128 JP v1.00a / VC10 RTM: `Pbg::ResourceFile::Open` at
**0x004511D0..0x0045127C / 173B** now has maintained source in
`PbgResourceFile.cpp` and canonical frontier unit `pbg-resource-open`.
Its cold complete public contribution is **173B**, with all **six DIR32 /
two REL32** identities and **47 fully normalized differences**. The strict
Oracle rejects exhaustive field positions: memcpy and the final FreeResource
are at +126/+142 instead of target +144/+160. No exact credit was added.

The source preserves the actual RCDATA type 10 lookup, virtual Close calls,
resource-to-malloc copy, stream field updates, FreeResource calls and byte-1
returns on all exits. In particular, LockResource failure passes null to
FreeResource. The mode argument is unused; the virtual ABI retains RET 8.
The new two-TU context uses real stream construction and virtual Open, with
no shared header changes or replay of unrelated accepted families.

Two qualified interface controls did not explain the remaining layout:

- An ordinary inline cleanup helper taking `IFile*`, used by the common
  nested failure exit, remains 173B with the same eight field positions.
- Sending the three early failures through that same interface helper still
  gives the previous **172B** early-return layout, with the first import at
  +24 rather than +25. The separate LockResource failure retains its own
  release and close.

A genuine eight-TU caller model also joins the accepted path family, real
archive/File/FindDatEntry providers, cipher and decoder. The early-return
resource body remains **172B** there. Caller visibility therefore does not
resolve that form's prologue and field differences. Existing /GL ownership
and profiles were retained; these observations do not select a normal-COFF
original TU.

Evidence is under [resource-interface-close/](../.analysis/resource-interface-close/):
`nested-source.cpp`, `nested-result.json`, `early-result.json`, their build
logs, `canonical-build.log`, the strict `canonical-error.txt` rejection and
`canonical-observations.json` (complete owner, all fields, no unresolved
identity). [resource-open-callers/](../.analysis/resource-open-callers/)
retains the genuine caller unit, source, build log and `early-result.json`.
The prior exact families are unchanged. Next investigate the source control
flow responsible for the error block preceding the copy block; repeating
member/base cleanup wrappers or the early-return visibility model is not a
new hypothesis.

## ANM corner callee cleanup recovers two sprite wrappers (2026-12-02)

TH128 JP v1.00a / VC10 RTM: the mode-0 and mode-2/3 corner builders clean up
their remaining stack arguments. Their reviewed target bodies end in
**RET 8** and **RET 4**. The ordinary `__stdcall` declarations let `/GL`
choose the observed private register arguments while retaining that cleanup.
The previous cdecl declarations left an extra three-byte stack adjustment
in each drawing wrapper.

With the natural vector-value corner implementation and genuine providers,
`AnmDrawLeaf::PixelAlignedSprite` (**0x0045F5D0 / 52B**) and
`AnmDrawLeaf::UnrotatedSprite` (**0x0045FA10 / 55B**) both pass complete cold
linked comparison: public primary-TU PDB ownership, all six address fields
per owner, and zero byte differences. The target review includes both full
extents, adjacent padding and references; neither has an external interior
entry. Evidence is in `.analysis/anm-view-stdcall/wrappers-target.txt` and
`early-results.json`. The earlier private eight-TU control is retained in
`unit.json`, `inputs.json` and `wrapper-observations.json`.

The shared header's 179 prior claims and the two new wrappers subsequently
passed all 45 cold families. The source and both ledger promotions are now
adopted; the detailed note below records that complete scope. The
corner builders themselves remain frontiers: mode 2/3 reaches its complete
1020B size with 46 ordinary byte differences in the private joined context.
Swapping the first parent-vector operands reduces that to 42, without
resolving the x87 ordering. Keep the consistent natural vector expression
while investigating the original vector/operator form.

## Archive slot mounting recovered: 37B exact; resource cleanup coalescing (2026-12-02)

TH128 JP v1.00a / VC10 RTM: `Pbg::OpenArchiveSlot`,
**0x00450350..0x00450374 / 37B**, is canonical exact. One new six-TU family
uses the real registry, Archive, cipher and decoder bodies; its complete public
primary-TU contribution and **three DIR32 / one REL32** fields replay with zero
differences. Unit `pbg-open-archive-slot`, output
`build/match-linked/ArchiveSlot`; no existing executable input changed.

The original indexes the 16B registry at **0x004D3830** using the count at
**0x004B8AA0**, calls Archive::Open at 0x0044F5F0, increments that count only
on success and returns a byte boolean. Ordinary C++ acquires the private EBX
filename / EAX archive call naturally with the genuine callee body. There is
no target bounds guard; the existing registry declaration's 32 elements do
not establish original capacity. The full target has two RET exits, no
registered entry/interior references and eleven following INT3 bytes.

Evidence: [neighbor-50350.txt](../.analysis/resource-nested-label/neighbor-50350.txt),
[archive-slot-natural/](../.analysis/archive-slot-natural/) `unit.json`, source
and probe snapshots, `private-result.json`, `canonical-replay.log` and
`canonical-result.json`. A second neighbor review, `neighbor-f5b0.txt`,
identifies 0x0044F5B0 as an ANM script/callback wrapper, not registry
initialization. Its adjacency provides no capacity or TU evidence.

Two further natural resource-Open error-flow models are rejected. Placing a
shared error label inside the malloc-null branch, and a single-iteration
loop using break for common failures, each emit **155B** with the same eight
identities. The compiler coalesces the LockResource-failure Close/return and
common Close/return into one exit, removing the target's additional 18B
copy. The maintained 173B / 47-difference frontier is unchanged; neither
shorter model is cropped or promoted. Inputs, logs and complete PDB/field
observations are in [resource-nested-label/](../.analysis/resource-nested-label/):
`label-source.cpp`, `label-result.json`, current loop source and
`loop-result.json`. These resolve those two source-shape hypotheses; another
error label or break-loop spelling is not a new trial.

## Paired ANM XY rotation helpers recover 108 exact bytes (2026-12-02)

TH128 JP v1.00a / VC10 RTM: **0x0045FA50** and **0x0045FA90** are complete
**54B** XY rotation/translation helpers. Both write
`x * cosine - y * sine + centerX` and
`x * sine + y * cosine + centerY` through the output pointer. The reviewed
physical convention is output **EAX**, six scalar float arguments on the
stack, and **RET 24**. Each full prologue-to-return extent has adjacent
padding, no known incoming reference and no external interior entry.

The two ordinary `SetRotatedAnmViewPoint` overloads in `AnmViewPoint.cpp`
produce **54B / zero raw differences** each under the existing VC10 `/GL`
profile. Canonical units `anm-view-point-rotate-2d` and
`anm-view-point-rotate-xy` use one new two-TU family, `AnmViewPoint`.
Complete public primary-TU PDB ownership and exhaustive field replay pass;
neither owner contains an address field. No existing executable input changes
for this family, so its two owners are the affected cold scope.

The target bodies are identical and unreferenced. Assigning the first to a
2D output and the second to XY fields of a 3D output is a reconstruction
choice; the original types, overload relationship and TU remain unresolved.

Evidence: `.analysis/anm-view-typed/adjacent-vector-helpers.txt`,
`.analysis/anm-view-rotate-point/canonical-2d-result.json`,
`canonical-xy-result.json`, and
`build/match-linked/AnmViewPoint/linked.receipt.json`.

## GDI font recreation recovered: 72B exact with the real VC10 string (2026-12-02)

TH128 JP v1.00a / VC10 RTM: `GdiFont::Recreate`,
**0x00451600..0x00451647 / 72B**, is canonical exact. The new two-TU family
`gdi-font-recreate`, output `build/match-linked/GdiFont`, reproduces the whole
public primary-TU contribution and both import fields with zero differences.
It changes no earlier executable input, so only this new family was replayed.
Evidence: `.analysis/thread-inline-natural/font-span.txt`,
`font-canonical-replay.log` and `font-canonical-result.json`.

The method receives its object in ESI naturally under `/GL`. It releases an
existing handle through **DeleteObject (IAT 0x0049A030)**, clears the handle,
selects the SSO or heap-backed face string, then calls **CreateFontA (IAT
0x0049A034)** and stores the returned handle. Height/width are +8/+4 and
weight is +0x28. The pitch/family argument is `DEFAULT_PITCH | FF_MODERN`
(0x30), with `DEFAULT_CHARSET` (1) and zero rotation/style/quality arguments.
This is a complete method claim, not font-object lifetime or product closure.

The source uses genuine `std::string` in [GdiFont.hpp](../src/GdiFont.hpp).
Pinned VC10 release `std::string` occupies **28B**, not 24B: its `<xstring>`
`_String_val` stores `_Alval` after the buffer, length and capacity fields.
Consequently the previously modeled +0x24 font gap belongs to the string's
allocator storage, and weight follows at +0x28 without a separate field.
The first private model added that gap twice: its complete 72B owner and two
fields matched except for the weight displacement (+0x2C versus +0x28).
Removing the duplicate field gives canonical zero. The maintained header
asserts the compiler's string size and the two reviewed member offsets.
No existing manual font view or its accepted destructor/release context was
changed. The adjacent constructor and name setter remain open.

Two bounded negative controls are also retained without exact credit:

- `.analysis/memfile-seek-natural/`: a single result variable with guarded
  successful cases emits **129B**, not the complete 107B MemFile::Seek.
  It does not solve the previously documented ESI save/exit placement.
- `.analysis/thread-inline-natural/pixel-{baseline-result,result}.json`:
  the standalone alpha-gated RGB accumulation helper at **0x00451970 / 30B**
  produces a complete 30B owner with no fields but **23 differences**.
  Both ordinary cdecl argument-order models retain count in ESI and use
  volatile color temporaries; the target receives count in EDX and saves ESI
  for color scratch. No forced ABI or register annotation was adopted, and
  these private models did not alter TextTexture or any accepted input.

## ANM quad rollback recovers the unreferenced 17B owner (2026-12-02)

TH128 JP v1.00a / VC10 RTM: **0x0045F0F0..0x0045F100** undoes one quad
reservation. It decrements the batch count at **+0x4E96EC** and moves the
vertex cursor at **+0x8696F0** back **six 28B vertices**. The adjacent exact
allocator at 0x0045F0D0 performs the inverse update.

`UndoAnmQuadAllocation` uses the real `AnmManager` fields and typed vertex
pointer arithmetic. Its ordinary `__stdcall` API naturally receives the
manager in EAX under `/GL`. Canonical unit `anm-undo-quad-allocation` passes
one new two-TU cold family: complete **17B** public primary-TU PDB owner,
no address fields, and **zero raw byte differences**. Existing source and
headers are unchanged, so no previous accepted family needs replay.

Ghidra has no database function at this address. The explicit span review
covers the complete DEC/ADD/RET sequence and both padding boundaries;
there is no known incoming or external interior reference. Evidence:
`.analysis/anm-view-typed/view-leading-helper-span.txt` and
`.analysis/anm-quad-undo/canonical-result.json`.

## Real font lifetime and the complete 901B text frontier (2026-12-02)

TH128 JP v1.00a / VC10 RTM: **GdiFont::~GdiFont, 0x00451590 / 56B**, now
passes canonical comparison using the genuine `std::string` member and its
compiler-generated destruction. It replaces the old `LsGdiFont` manual view
for this same target address; **no new exact function or byte credit** is
added. The handle release plus member destruction produces the full target
56B with both DeleteObject/operator-delete identities and zero differences.
`gdi-font-recreate` retains its full **72B** match after adding the constructor,
name setter and destructor to the source and lifecycle probe.

The complete affected exact scope is **six owners in two build families**:
those two font methods and all four existing TextImageHelpers claims. Every
one passed its complete cold comparison, including all fields. The new
TextImage method declaration has only two existing direct consumers, the
helper TU and its probe; no unchanged family was replayed. Evidence:
[six-owner cold replay](../.analysis/gdi-font-construction/canonical-exact-scope.log),
[destructor result](../.analysis/gdi-font-construction/canonical-destructor-result.json),
and [recreation result](../.analysis/gdi-font-construction/canonical-recreate-result.json).
The retired `LsGdiFont_dtor` recipe was removed after the replacement passed;
its old source, the other LzssStreamHelpers owners and historical results
remain unchanged.

Four complete target owners, **901B** combined, now have maintained frontier
recipes and source mappings. None adds exact credit:

| Canonical unit | Target | Full candidate | Fields |
| --- | --- | ---: | ---: |
| `gdi-font-constructor` | 0x00451520 / 112B | 114B | 4 |
| `gdi-font-set-face` | 0x004515D0 / 43B | 44B | 1 |
| `text-image-draw-font-height` | 0x00451E50 / 273B | 284B | 9 |
| `text-image-draw-outlined` | 0x00451F70 / 473B | 543B | 9 |

Cold construction and complete primary-TU ownership/field observations:
[cold frontier construction](../.analysis/gdi-font-construction/canonical-frontier-build.log)
and [complete candidate observations](../.analysis/gdi-font-construction/canonical-frontiers.json). All **23 field identities** resolve, including
the exact owner-qualified EH handlers and full CP932 face literal. Strict
comparison rejects every full owner for size; no cropped comparison or
relocation-masked percentage is an acceptance result.

The constructor first default-constructs its 28B string, then sets handle and
width to zero, weight to **600**, height to **16**, and face to the 13-byte
CP932 spelling of **ＭＳ ゴシック** at 0x004A49A4. The name setter performs
inline strlen and calls the same `std::string::assign(ptr,length)` provider,
0x00453210. Target constructor/setter use that provider's ECX receiver and
ESI length. The candidate provider takes ESI/EDI, requiring an extra save in
each caller. Adding the genuine existing StlStringBatch context did not
change 114B/44B and is not retained in the canonical family.

An attested lower-level distinction narrows the next question: target
`assign(string,pos,count)` at **0x00452E50 / 152B** calls the separate
`_Grow` at **0x004531C0 / 68B**. The candidate's 216B instantiation inlines
that growth body. This puts visibility/inlining of `_Grow` next; it does not
settle the original TU partition or flags. Evidence: `assign-review.txt`,
`assign-self-review.txt`, `assign-candidate.txt` and
`assign-self-candidate.txt` in the same analysis directory.

The height wrapper creates a real stack font, resets width/height, creates
its GDI handle, delegates outlined drawing, and destroys the font after
saving the boolean result. Target instruction review contains all three
inlined lifetime bodies. `/Ob1` left calls and a 106B wrapper; default `/O2`
for this caller and GdiFont provider yields the required inline shape. The
separate TextImage provider retains its previously accepted profile. A
private alternative that gave that provider `/EHsc` produced 277B; aligning
it with the existing profile gives the canonical 284B, so the smaller private
result was not promoted. No /GL owner was converted or ABI forced.

The HFONT drawing entry uses six optional outline rectangles and one
foreground rectangle. All existing expressions agree with the full target
review, including the duplicated `(x+2,y)` outline pass. The complete
candidate adds `AND ESP,-8` and uses ESP-relative locals; target uses an
unaligned EBP frame of 0x90 bytes. This frame difference remains unresolved;
no padding, alignment annotation, dummy clobber or behavioral fix was added.
Source: [GdiFont.cpp](../src/GdiFont.cpp),
[TextImageFonts.cpp](../src/TextImageFonts.cpp),
[TextImageHelpers.cpp](../src/TextImageHelpers.cpp).
Runtime and native product closure remain open.

## Font/string visibility and RECT initialization controls rejected (2026-12-02)

TH128 JP v1.00a / VC10 RTM: neither of two bounded source-context controls
improves the maintained font/text frontiers. No accepted input, ledger or
compiler profile changed; these notes require diff review only.

- An `extern template class std::basic_string<char>` declaration plus a
  separate genuine explicit-instantiation `/GL` TU leaves the used inline
  `assign` instantiations owned by the font's primary object. Constructor,
  setter and `assign(ptr,len)` remain **114B / 44B / 199B**; the string-copy
  assignment remains **216B** with its growth body inline. This model did
  not actually move those helpers to the new provider. Do not repeat it as
  an opaque-provider experiment. [Complete ownership observations](../.analysis/gdi-string-instantiation/functions.json).
- Replacing all seven drawing `RECT` aggregate initializers with explicit
  `left/top/right/bottom` assignments preserves the entire **543B** candidate,
  all nine field positions, and **zero differences between the normalized
  complete candidates**. The extra eight-byte ESP alignment remains. This
  is candidate equivalence, not a target match.
  [Full observation](../.analysis/gdi-rect-members/observation.json),
  [candidate equivalence](../.analysis/gdi-rect-members/candidate-equivalence.json).

## D3D clock thread recovered: 441B exact with the real elapsed-time provider (2026-12-02)

TH128 JP v1.00a / VC10 RTM: **D3DThreadInf::RunClock,
0x00451340..0x004514E6 / 423B**, and **D3DClockEntry,
0x004514F0..0x00451501 / 18B**, are canonical exact, **441B** combined.
One new three-TU family, output `build/match-linked/D3DClock`, compares both
complete public primary-TU PDB contributions and all **39 fields** with zero
differences: 37 DIR32 fields in the worker, then one REL32 and one DIR32 in
the entry. Canonical units are `d3d-clock-run` and `d3d-clock-entry`.
[Cold replay](../.analysis/d3d-worker-natural/canonical-replay.log),
[complete results](../.analysis/d3d-worker-natural/canonical-results.json),
[worker target review](../.analysis/d3d-worker-natural/run-review.txt),
[entry target review](../.analysis/d3d-worker-natural/entry-span.txt).
No existing executable input changed, so no unchanged accepted family was
replayed. The source uses the real, unchanged `SupervisorTime.cpp` with its
existing default `/O2 /Oy- /GL` profile; its GetElapsedSeconds body inlines
into the worker. The standalone helper in this new context earns no credit.

The worker directly uses the singleton at **0x004B4D80**. Its reviewed state
fields are flags **+0x20**, elapsed **+0x24**, previous **+0x2C**, next tick
**+0x34**, and tick counter **+0x4C**. The packed derived-class header is a
partial state view, not a constructor/vtable or native object closure claim.
It sets flag mask 2, polls elapsed time under Supervisor critical section
**index 5**, and resets the next threshold if the clock regresses. Polling
continues until current time is strictly greater than the threshold; then
it advances the threshold by **1/60 second** until caught up, increments the
counter once, and sleeps **13ms**. Stop mask 1 is tested before this polling
cycle and after Sleep, preserving the target's two-loop structure. The full
8B period constant matches the attested value at **0x004A66D0**.

The entry calls the worker, writes **one** to the singleton's
`ThreadInf::stopRequested` field at **+0x0C / 0x004B4D8C**, and returns zero.
Its final instruction is a plain **RET**. The existing StartWorker owner has
two reviewed address immediates bound to 0x004514F0; the new probe returns
that actual callable entry address, preserving the observed escape.
Future native joining must review the old opaque `CsdWorkerProc(void*)`
declaration against this body rather than assuming RET 4 from that type.
The callback boundary/bytes do not establish the original source typedef.

Two failed source models explain the successful shape:

- An instance method retained an ESI receiver and gave **388/423B**, with a
  **25/18B** entry. Target code has no receiver input and directly addresses
  the singleton. A natural static worker with explicit singleton accesses
  gives **425B** and the complete **18B** entry instead.
- That 425B worker differs only in one floating comparison's instruction
  shape: `now < previous` loads the memory operand onto x87, then uses
  `FCOMP`/`TEST AH,0x41`. The equivalent **`previous > now`** form gives the
  target's `FCOM [previous]`/`TEST AH,5`, removes two bytes, and passes the
  complete 423B/37-field comparison. No register hint, barrier, padding,
  instruction embedding or forced calling convention was introduced.

Sources and full private controls are in
[src/D3DThreadInf.cpp](../src/D3DThreadInf.cpp),
[src/D3DThreadInf.hpp](../src/D3DThreadInf.hpp),
`.analysis/d3d-worker-natural/instance-*` and `left-now-*`.
The original static/member source declaration and broader TU ownership remain
hypotheses; the complete target-bound codegen claim above is reproducible.

## Natural ANM corner values and callee cleanup recover 107 exact bytes (2026-12-02)

TH128 JP v1.00a / VC10 RTM: `AnmVmView.cpp` replaces 24 `volatile` scalar
locals with ordinary vector-value sums and component updates. Each anchor
branch recomputes its center; the parent condition is checked again after
writing the corners. These operations reproduce the target's observable
loads and float materialization without compiler barriers.

The mode-0 and mode-2/3 APIs now use ordinary `__stdcall`. Their target
**RET 8 / RET 4** cleanup survives `/GL` register promotion and removes the
extra caller stack adjustment. `PixelAlignedSprite` (**0x0045F5D0 / 52B**)
and `UnrotatedSprite` (**0x0045FA10 / 55B**) are exact over their full public
primary-TU PDB contributions and all six address fields each. The complete
affected replay passes **181 units / 45 cold families**, retaining all
**179 prior claims** and exhaustively replaying **835 address fields**.
All 45 receipts also match the final executable inputs; no late accepted
header consumer was missing from that scope.

The corner builders remain frontiers. Their reviewed recipes now declare
all target fields: mode 0 has the half literal at +101 and `floor` calls at
+334/+590; mode 2/3 has the half literal at +94. Canonical mode 2/3 reaches
**1020B / 46 ordinary differences**. Mode 0 reaches **1201/1209B** in the
real ANM context, which naturally emits the target's 64-byte stack alignment;
the two-TU probe alone emits 1101B. DrawEntry is now **2356/2296B**, with all
83 address fields resolved and 2144 complete normalized byte differences.

The best next source model is private `anm-view-parent-getter`: a small
inline parent-position getter and chained Y-anchor stores yield complete
**1209B / 44 differences** and **1020B / 34 differences** in the genuine
AnmCore context. Both residuals are x87 operand-order differences. Returning
vector fields individually worsens the combined mode-0 result to 76;
changing the vector inheritance model alone leaves 56 mode-2/3 differences.
Encapsulating the whole corner translation is not inlined under `/Ob1` and
introduces four calls per owner (774B/628B); do not force it with attributes
or a profile change. Keep the getter control for a future complete match.

Evidence: `.analysis/anm-view-stdcall/canonical-results.json`,
`canonical-replay.log`, `wrappers-target.txt`, `late-results.json`,
`.analysis/anm-view-typed/canonical-frontier-results.json`,
`canonical-ascii-observations.json`, `parent-getter-observations.json`,
`chain-fields-observations.json` and `corner-translation-observations.json`.

## D3D thread lifetime recovered with the real base class: 534B exact scope (2026-12-02)

TH128 JP v1.00a / VC10 RTM: the complete D3D clock/lifetime family now passes
**five owners / 534B / 51 fields**, cold-built once from five `/GL` TUs.
[Cold construction](../.analysis/d3d-thread-lifetime/canonical-build.log),
[strict comparisons](../.analysis/d3d-thread-lifetime/canonical-comparisons.log),
[complete results](../.analysis/d3d-thread-lifetime/canonical-results.json).
Only the changed D3D family was replayed. ThreadInf/SupervisorTime source
inputs remain unchanged; the retired manual initializer's other consumers
need no replay.

| Owner | Target | Fields | Credit |
| --- | --- | ---: | --- |
| `D3DThreadInf::D3DThreadInf` | 0x00451280 / 38B | 7 | Replaces `LsInit4B4D80` for the same extent |
| `DestroyD3DThreadInPlace` | 0x004512B0 / 16B | 2 | New ordinary destruction entry |
| scalar deleting destructor | 0x004512C0 / 39B | 3 | New compiler-generated exact owner, excluded from authored totals |
| `D3DThreadInf::RunClock` | 0x00451340 / 423B | 37 | Retained |
| `D3DClockEntry` | 0x004514F0 / 18B | 2 | Retained |

Net exact growth is **55B / two owners**, including **39B** with the existing
compiler-generated origin. The constructor migration adds no duplicate
credit. Its real ThreadInf base initializes handle/thread ID/stop/running;
the derived constructor stores the genuine D3D vtable at **0x004A49A0**.
The global `g_D3DThread` now has real C++ construction, vtable emission and
exit destruction in this diagnostic context. Unknown state fields and full
native product closure remain open.

The attested **0x004512B0..0x004512E6 / 55B** review contains two separate
entries: the first 16B ends in RET, then the 39B deleting owner starts at
0x004512C0. The vtable data reference at 0x004A49A0 points to the second
entry. Both write the **ThreadInf base vtable (0x004A6050)** and call real
**Stop (0x0046ACF0)**; the deleting form tests `flags & 1`, calls operator
delete (0x004729EC), returns the object pointer and uses RET 4.
[Complete target review](../.analysis/d3d-thread-lifetime/lifetime-target.txt).
Thus 0x004512B0 was a destruction body, not a second constructor.

Natural empty derived constructor/destructor definitions, the global
singleton and genuine `ThreadInf.cpp` already reproduce the 38B constructor,
39B deleting owner and prior 441B clock pair exactly. The ordinary virtual
destructor emitted a complete 16B body with **two differences**: ECX input
and an ECX-based vtable store, versus target EAX input and an ESI-based store.
Removing a direct qualified-destructor probe call did not change those two
bytes; retain `qualified-*` and `virtual-only-*` in the analysis directory.

A natural **in-place destruction free entry**, calling
`object->D3DThreadInf::~D3DThreadInf()`, emits the complete target 16B and both
fields without annotations, barriers, register hints or ABI changes. Its
original source entry's member/free-function identity remains provisional;
its complete codegen is independently exact. The virtual deleting interface
keeps its normal compiler-generated ABI. The new probe exercises this entry
and virtual deletion and returns the actual global object's address.
[Full private controls](../.analysis/d3d-thread-lifetime/in-place-results.json).

The already-recorded CRT path still directly calls the stored thread entry
then terminates through `_endthreadex`/ExitThread. It permits the observed
plain RET path without a subsequent normal return depending on ESP; the
original C++ callback type bridge remains unrecovered. The old StartWorker
context stays external here; no incompatible callback cast or adapter was
introduced to obtain its bytes.

## ANM corner value controls and rotated-wrapper ABI (2026-12-02)

TH128 Japanese v1.00a, pinned VC10 RTM with unchanged per-TU /GL profiles.

Two further corner-source controls do not improve the earlier parent-getter
frontier: a scalar-add helper emits full Mode0 **1209B / 44 differences**
and Mode23 **1020B / 36 differences**; consistently typed derived corner
outputs emit **1209B / 53** and **1020B / 34**. Keep the earlier **44/34**
model. Evidence: `.analysis/anm-view-scalar-add/`,
`.analysis/anm-view-typed-corners/` and their observations in
`.analysis/anm-view-typed/`.

Mode1's complete 623B target ends in RET 4 and contains FSINCOS without an
external call. A private consistent stdcall control across the actual three
source callers reduces both rotated wrappers from 51B to their target 48B,
but leaves **31 ordinary differences** in each and changes field offsets.
The target passes three corner pointers in EBX/ESI/EDI and one on the stack;
the candidate passes all four on the stack and preserves the VM in ESI
across its trigonometric calls. Retain the current frontier until the real
body and register convention agree. Full target and diagnostic evidence:
`.analysis/anm-view-typed/mode1-target.txt` and
`.analysis/anm-mode1-cleanup/wrappers-target.txt`, `observations.json` and
`anm-sprite-rotated-diff.txt`.

## ANM draw-position constructor recovers the remaining X addition (2026-12-02)

`GetAnmVmDrawPosition`, **0x004630F0 / 108B**, uses two rounded three-float
vector sums: secondary + position, then alternate. A local vector value
class derived from the existing `ZunVec3` POD, with an ordinary three-float
constructor, recovers the target's X load/add order. The prior aggregate
return already matched every other byte but reversed the memory operands
at +0x34..+0x3B. Earlier plain value-construction and operator spellings did
not resolve those eight differences; the constructed derived value does.
This source representation does not establish the original class hierarchy.

The complete direct Ghidra review finds one 108B range, no external interior
entries, four calls from the draw dispatcher, and a plain RET. In this LTCG
context the VM is in ECX and the hidden three-float result is in EAX. There
are no linked fields. Target evidence:
`.analysis/anm-mode1-cleanup/position-target.txt`; private owner comparison:
`.analysis/anm-position-value/result.json`. Canonical adoption retains all
157 prior affected claims: **158 complete owners / 31 cold families / 718
fields**, zero differences. The current receipts and exhaustive consumer
scope were checked after the final family. Evidence in the same directory:
`canonical-scope.json`, `canonical-results.json`, `canonical-replay.log` and
`final-audit.txt`. No unchanged family was replayed.

## TextImage surface copies recovered: 448B exact in the real font context (2026-12-02)

TH128 JP v1.00a / VC10 RTM: **CopyFromSurface,
0x00452150..0x0045222F / 224B**, and **CopyToSurface,
0x00452230..0x0045230F / 224B**, are canonical exact, **448B** combined.
The new `text-image-copy-from-surface` and `text-image-copy-to-surface` units
reuse the existing four-TU `TextImageFontDraw` context and its established
per-TU profiles. Both complete public primary-TU contributions, physical
loop alignment and all **eight fields** replay with zero differences.
[Target review](../.analysis/text-surface-copy/target-review.txt),
[cold replay](../.analysis/text-surface-copy/canonical-replay.log),
[complete results](../.analysis/text-surface-copy/canonical-results.json).
No source, header or profile changed. Only the two new owners were cold
replayed; unchanged accepted contexts were not rebuilt.

Both methods receive image in ESI and surface in ECX in this linked context.
The target COM calls use GetDesc/LockRect/UnlockRect at vtable offsets
**0x30/0x34/0x38**. Each full owner has the cookie field at **+7**, two
security-check calls at **+43/+216**, and memcpy at **+167**. The latter binds
to **0x00486FA0**. FromSurface checks bitmap, takes a readonly lock, ignores
the lock result, and copies image-pitch bytes per signed-height row only
when formats match. ToSurface checks bitmap and LockRect != D3D_OK before
copying. A successful lock always reaches UnlockRect and returns true even
when the formats differ. No error handling or bounds clamp was added.

The original broad helper probe directly calls these two methods and emits
**220B / 223B**, reserving 0x50 stack bytes; target reserves 0x4C. The existing
real font context has no such direct copy calls and emits both complete
**224B** owners with the target's frame, return scheduling and loop padding.
The target review has no registered entry references for either method;
this result establishes a matching context, not the original call graph or
TU partition. The complete source already existed and needed no spelling
or ABI changes.

A single `/Zp4` control, motivated by the nearby packed clock-state data,
left the broad-probe candidates at **220B / 223B** and did not explain their
frames. It is rejected; no packing flag was adopted.
[Control observations](../.analysis/text-surface-copy/pack4-observations.json).
The same target review covers the adjacent 645B blend owner. Its row strides
subtract the number of columns actually visited, which is zero for a
nonpositive width; the earlier source subtracts the formal width instead.
That is a source/data-flow question for the next bounded comparison.

## TextImage blend row-count semantics and a complete 645B frontier (2026-12-02)

TH128 JP v1.00a / VC10 RTM: **AlphaBlendToSurface,
0x00452310..0x00452594 / 645B**, now has a maintained source mapping and
`text-image-alpha-blend` frontier recipe in the established four-TU font
context. It receives image in ECX, x in EDX and surface/y/width/height on
the stack, ending RET 16. This is a complete unreferenced owner with eleven
following INT3 bytes and no registered external interior entry.
[Attested target review](../.analysis/text-surface-copy/target-review.txt).

The three pixel-format loops advance each row by pitch minus **actual
visited columns**, not pitch minus formal width. A nonpositive width visits
zero columns. Target +0xD5 zeroes the 4444 count before its signed guard;
+0x19B zeroes the 1555 count; +0x1F3 does the same for 8888. The source now
keeps each loop's column variable in scope for row advancement. This fixes
the prior negative-width behavior without a clamp or new branch. Explicit
integer channel values in the 8888 path also recover the target's inner
pixel instruction shape. The genuine unsigned-byte storage and arithmetic
remain intact; alpha is not written in this path.

The 4444 path intentionally writes the green high nibble before reading the
blue low nibble from that same destination byte. Keep its observed rounding
and alpha formula, including the `(dst[1] >> 2) & 0x3C` term. A successful
lock followed by a format mismatch unlocks and returns true. An unsupported
matching format returns false before UnlockRect, as in the target. No
additional error handling was introduced.

Bounded controls, all using the existing profiles, are retained privately:

- Original unused font-context body: **651B**, different private argument
  allocation and row-stride data flow.
- Actual-column loop fix alone: **651B**, now the target argument allocation,
  but different pixel temporaries and register lifetimes.
- Actual columns plus explicit 8888 channel values: **645B**, all three field
  positions/identities agree, but the complete strict comparison still has
  **217 byte differences**. This is the maintained frontier, with no exact
  credit. Remaining differences include the 4444 arithmetic scheduling and
  local lifetimes; equal size does not establish equivalence.
- A byte-pointer/compound-expression hypothesis, informed by read-only TH11
  source, emits **669B** under TH128's VC10 context; rejected. TH11 is not
  target evidence. Reordering the pitch declaration and the 4444 sums emits
  **647B** and is also rejected.

Private complete observations and differences are under
`.analysis/text-surface-copy/{visited,channels,byte-channels,flow}-*`.

The changed source's complete affected accepted scope passed fresh cold
replay: **six owners / 732B / 13 fields in two families**, including the new
copy pair. The known height-wrapper consumer was rebuilt as a third family;
its complete 284B owner and the outlined-draw 543B owner retain all nine
resolved identities apiece, including the genuine CIL EH handler. Both
remain rejected by strict complete-size comparison. The maintained blend's
canonical full 645B replay confirms the same 217 differences as the private
control. No unchanged GdiFont or other accepted context was rebuilt.
[Affected cold replay](../.analysis/text-surface-copy/affected-exact-replay.log),
[all nine complete comparisons/observations](../.analysis/text-surface-copy/affected-results.json).

## TextImage follow-up controls before handoff (2026-12-02)

TH128 JP v1.00a / VC10 RTM, `AlphaBlendToSurface` target **645B**:
the maintained canonical frontier stays **645B / 217 differences**. The
following private controls were launched before the operator requested
handoff cleanup. The last in-flight build then finished; no further build
was started. None was adopted into source, recipes or the exact ledger.

| Private model | Complete owner | Finding |
| --- | ---: | --- |
| `SharedCounters.cpp` | 645B | Common row/column variables recover several target stack slots; full private comparison still has 209 differences and three fields. |
| `BytePack.cpp` | 645B | A byte-sized intermediate before the green shift produces the identical owner hash as the maintained channel-value model. It does not change the code. |
| `SharedPitch.cpp` | 647B | Common counters plus source/pixel/destination-pitch declaration order recover the target frame slots and non-4444 instruction sequence. The 4444 arithmetic and physical branch/loop alignment still differ; strict full-size acceptance fails. |
| `GreenUpdate.cpp` | 647B | An explicit incremental green update produces the identical owner hash as `SharedPitch.cpp`; it adds no improvement. |

Sources, unit JSONs, complete owner/field observations and instruction diffs
remain in `.analysis/text-blend-natural/`. Start with
`sharedpitch-diff.txt` and `handoff-observations.json`. Its fields are at
+7/+52/+637, whereas the target's last check field is +635; never crop two
bytes or normalize away loop alignment. Some generated WIP binaries have
since been archived; the observations and sources remain directly available.
The 647B model is useful evidence for expression/data lifetimes, not an
accepted replacement for the maintained 645B frontier. No profile changed.

A separate `review 0x004516A0` query returned **no database function**. That
query did not decode or review the provisional 5B inventory span; it does
not establish absence of an entry, its jump destination or destructor
identity. A future investigation must use attested `review_span` on the
explicit range before drawing those conclusions. No reconstruction or
exact claim was made for that address during this handoff.

## Bullet-pool update and calc callback (2026-12-03)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: `BulletPoolFrame::Update`
(0x00408D50, 281B, six fields) and `Ow22BulletCalc` (0x004091A0, 40B, two
fields) match complete linked extents. The update includes nine bytes of
loop alignment omitted by the sparse Ghidra body. The database labels the
callback's last ten bytes as a separate entry; startup takes the address of
the full callback. The callback takes its ordinary fastcall argument in ECX
and LTCG lowers the call to the pool member to an ESI receiver.
[Target spans and constants](../.analysis/bullet-pool-frame/),
[update](../.analysis/bullet-pool-frame/bullet-pool-update.canonical.json),
[calc](../.analysis/bullet-pool-frame/bullet-pool-calc.canonical.json).

The key source shape was an ascending slot count **and** a separately
advanced entry pointer. VC10 lowers it to a decrement while scheduling the
biased timer pointer before the count store. An explicit countdown retained
12 mismatches in that setup; indexed array traversal emitted 275B and a
sentinel-pointer comparison emitted 269B. For the scaled tick, update the
float member with `+=` and then convert that member to `int`. This matches
the original x87 load/add order and rounded float value. Reversing the
operands of a float temporary did not. No shared timer code changed.

The loop skips empty slots, optionally calls the real individual-bullet
update, rebuilds six ordered lists, and increments the active count and age.
Slot 2000 is the allocation sentinel, not a normal iteration. The
individual update and original lifetime/frame TU partition remain open;
this is not a native product-closure claim.

The selective cold run rebuilt five families and checked eight owners. The
five exact owners (two added, three retained) total 907B and 23 linked fields.
The three existing frontiers still reject: individual update 1744/1804B,
initial-speed 119/116B, and player graze 163B with a field-position mismatch.
[Complete affected results](../.analysis/bullet-pool-frame/canonical-results.json).

## Bullet draw callback and full-list renderer (2026-12-03)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: `Ow22BulletDraw` at
0x004091D0 matches its full 29B and both linked fields. It returns 1 when the
game-thread bit 2 is set, otherwise tail-jumps to the real full-list renderer.
The callback receives the pool in ECX; the compiler passes it to the renderer
in EAX. The selective cold replay also preserves the 281B update and 40B calc
callback after the draw member declaration was added to their shared header.
[Cold replay](../.analysis/bullet-pool-draw/canonical-replay.log).

`BulletPoolFrame::Draw` enters the frontier at **416/416B**, with the 14
expected field identities. Its last two fields are one byte early (candidate
+365 and +374, target +366 and +375), so strict comparison rejects it. Each
layer draws a visible shadow before the main VM, translates the secondary
position, optionally applies heading + pi/2, and applies a uniform secondary
scale when bullet flag 0x40 is set. Keep the six alignment bytes omitted by
the sparse Ghidra body as well as the decoded instructions.
[Full renderer comparison](../.analysis/bullet-pool-draw/canonical-renderer.json).

With only constant-global manager callers, LTCG elides the manager argument
from the real `AnmVm::Draw`. Adding the real `AnmManager::DrawVmGroup` caller
with a dynamic receiver recovers the stack argument. Using one outlined
bullet-VM helper left a 289B candidate; duplicating the shadow and main flows
and sharing only the inline setters recovers the target's two call sites.
The remaining differences include the head-pointer spill and angle/scale
x87 scheduling. Direct angle assignment followed by the dirty-bit store
emitted 402B, not a match. Do not crop or mask these differences. `AnmVm::Draw`
and the single-layer renderer at 0x00409010 are distinct unresolved owners.

## Interpolator global velocity copies (2026-12-03)

TH128 JP v1.00a / VC10 RTM `/O2 /Oy- /GL`: `EmInterp2D::SetVel0Global`
(0x0041ED90) and `SetVel1Global` (0x0041EDB0) match their complete 19B
owners. Each has two DIR32 fields at +2/+11, to the same global at
0x004D2E60 with addends 0 and 4. Seven paired calls in the enemy script
dispatcher reach these entries separately; neither has an interior entry.
[Target review](../.analysis/nearby-leaves/reviews.txt),
[affected replay](../.analysis/nearby-leaves/interp-replay.log).

The target alternates load and store for each component. Existing aggregate
assignment reads both components before storing; scalar float assignment
has the right order and field offsets but uses x87 (eight byte differences).
Two component-wise representation copies retain the float layout and recover
the target's integer loads/stores without float conversion. This does not
identify the original source spelling or make the dispatcher exact.
The cold replay passed all 34 affected exact owners (1,244B, 33 fields) in
three families; the separate debug-menu Update frontier remains 1201/1228B.

## Enemy script operand forwarding (2026-12-03)

TH128 JP v1.00a / VC10 RTM `/O2 /Oy- /GL`: `ReadEnemyIntArg` at
0x0041E0C0 matches all 16B. The wrapper loads the enemy VM at +0x3F7C, then
its active context at +4. The only address field is the REL32 at +11 to the
real `EclRunContext::GetIntArg` (0x0046FED0). A normal C++ helper with index
first gives the observed EAX enemy / ECX index in the linked context; the
first enemy-first form had a different register allocation. No explicit
register convention was added.
[Target review](../.analysis/nearby-leaves/reviews.txt),
[initial cold replay](../.analysis/nearby-leaves/enemy-script-arg-canonical.log).

The companion `ReadEnemyFloatArg` at 0x0041E110 matches its complete 14B and
REL32 at +10. Unlike the integer wrapper's call and return, the float wrapper
keeps the index in ECX and tail-jumps with the active context in EAX to the real
`EclRunContext::GetFloatArg` at 0x0046FF70. The shared family rebuild preserves
both complete wrapper comparisons; it does not replace either provider's
separate canonical match.
[Both wrappers](../.analysis/nearby-leaves/enemy-script-both-canonical.log).

`ReadEnemyFloatArgPtr` at 0x0041E120 also matches its complete 98B. The
parameter mask gates lookup: an immediate yields null; a nonnegative float
converts to a byte offset in the active frame stack; a negative one converts
to an ID for the VM's virtual float-pointer resolver. Two REL32 calls at
+50/+78 bind to `__ftol2_sse` (0x0048FAC0). This destination path does not
use the float value getter's stack-pop case.
[Target](../.analysis/nearby-leaves/args-followup.txt),
[three-owner cold replay](../.analysis/nearby-leaves/enemy-script-dest-canonical.log).

The adjacent integer destination helper at 0x0041E0D0 returns null for an
immediate operand, otherwise resolves a stack byte offset or a virtual enemy
variable pointer. A private positive-mask model emits 61B with two ordinary
differences (+35/+37): the two address adds are reversed. Plain addition
reassociation, a named offset, and the existing stack-base spelling did not
change that order. Direct forwarding to `GetIntArg0Ptr` emitted 58B. None of
these pointer variants was added to the ledgers.
[Near comparison](../.analysis/nearby-leaves/pointer-positive-mask/args-pointer-result.json).

## Nearest eligible enemy search (2026-12-03)

TH128 JP v1.00a / VC10 RTM `/O2 /Oy- /GL`: `EmEnemyMgr::FindNearest`
(0x0041E210..0x0041E288) matches all 121B and the DIR32 at +8 to
`g_EmEnemyMgr` (0x004B8948). It walks the +0xB8 list, excludes flags
0x21 and 0x18000000, and updates the result only on a strictly smaller
squared distance. The initial threshold is the squared radius.
[Target review](../.analysis/nearby-leaves/args-tail.txt),
[complete comparison](../.analysis/nearby-leaves/nearest-canonical.json).

A single squared-distance expression leaves the coordinate differences in
x87 until the sum is stored. The old two float locals materialize extra
rounding and emit 133B; explicit double locals still emit 129B. The new
source recovers the target's 121B without changing the toolchain profile.
Cold replay passed all 35 affected exact owners in three families;
debug-menu Update remains a frontier.
[Replay](../.analysis/nearby-leaves/nearest-replay.log).

The same cold family emits a 4B `EmInterp2D::SetMode` candidate, but its
receiver/value are EAX/ECX rather than ECX/EAX at 0x0041ED60. That span has no
known caller and remains unaccepted.
[Attested span](../.analysis/nearby-leaves/interp-mode-span.txt).

## Menu cursor clamp setter (2026-12-03)

TH128 JP v1.00a / VC10 RTM `/O2 /Oy- /GL`: `EffCursorMini::ClampSet`
(0x00411CE0) matches all 33B with no linked fields. Zero count accepts the
requested index unchanged; nonzero count clamps at either end. The nine
reviewed calls pass the cursor in EDX and the requested index in ECX. Calls
include a dynamic selection saved separately and the name-entry index 0x5A.
[Target span and xrefs](../.analysis/cursor-set/callers.txt),
[call sites](../.analysis/cursor-set/other-calls.txt),
[canonical result](../.analysis/cursor-set/canonical.json).

Caching count in a working local and decrementing it for the upper bound
recovers EAX as the count/result register, including the separate zero-count
return path. The old body, early assignment-returns without the local, and
simple reversal of the count guard all emit 30B. Neither the ABI spelling nor
the established probe had to change.

The shared source's cold replay passed **61 exact owners / 2814B / 163
fields** in nine affected families. Debug-menu Update (1201/1228B) and the
game-thread frame (1221/1227B) remain frontiers.
[Scope and replay](../.analysis/cursor-set/affected-replay.log).

## Enemy squared distance and state-field setter (2026-12-03)

TH128 JP v1.00a / VC10 RTM `/O2 /Oy- /GL`: `EmVec2DistSq` at 0x0041EF40
matches all 32B and `EmField5C::Set5C` at 0x0041EFC0 matches all 16B; neither
has linked fields. The squared-distance span is unreferenced but is bounded by
adjacent, complete owners. The state setter has a direct caller at 0x0041BF0C.
[Attested span](../.analysis/enemy-vector-leaves/spans.txt),
[cold replay](../.analysis/enemy-vector-leaves/affected-replay.log).

As in nearest-enemy search, one squared-distance expression avoids rounding
the coordinate differences separately. The opposite subtraction direction
kept the 32B size but changed four instruction bytes. The setter compares
against the old value, stores the new value in either case, and clears +0x64
only on change. Branch-local assignments let VC10 keep the comparison flags
across the common store; a saved boolean emitted 21B.

The adjacent norm at 0x0041EF70 remains private: 43/52B with the scalar
arithmetic and `__CIsqrt` call but no aligned frame. The `sqrtf`, widened
`sqrt`, and named-double controls all produced that 43B result. Do not add an
alignment hint to bridge it. The shared-source replay passed **37 exact
owners / 1413B / 34 fields** in three families; debug-menu Update remains a
frontier.

## ASCII layer-1 draw and viewport restoration (2026-12-03)

TH128 JP v1.00a / VC10 RTM `/O2 /Oy- /GL`: the maintained
`AsciiInfCore::DrawLayer1` at 0x00402590 matches its complete **104B** and all
11 linked fields in the existing `AsciiInfCore` family. It flushes sprites,
draws layer 1, flushes again, applies camera slot 1, submits its D3D viewport,
and records the viewport index. The DIR32 address fields use the existing
Supervisor view base and independently reviewed member addends.
[Target review](../.analysis/ascii-chain-entry/callee.txt),
[canonical comparison](../.analysis/ascii-chain-entry/draw-layer1.canonical.json).

No source or context changed to accept the helper. The 7B chain entry at
0x004015D0 passes ECX on the stack to that helper and returns its result;
startup stores the callback at 0x004011D0. The historical member
`OnDraw0` candidate inlines the helper and emits 97B. A separate
`DrawAsciiLayer1` with the real ChainCallback signature is exact under
VC10 RTM `/Ob1` for both the callback and its real layer-1 provider.
Keeping the provider at default `/Ob2` still inlined it. The provider's
earlier 104B match remains in its unchanged canonical family.
[Callback span](../.analysis/ascii-chain-entry/target.txt),
[initial callback replay](../.analysis/ascii-chain-entry/callback.canonical.log).

The calc entry at 0x004015A0 matches all **29B** in the joint
`AsciiChainCallbacks` family. It preserves the receiver across the real
style reset and popup update, then increments the frame count at +0x1C890
and returns 1. Both calls are exhaustively replayed (+6 to 0x00402D70 and
+12 to 0x00402890). The same cold link preserves the 7B draw entry; their
providers remain in their independent families. Matching the calc entry
does not make the 360B popup update exact.
[Calc target](../.analysis/leaf-next-review.txt),
[joint replay](../.analysis/ascii-chain-entry/callbacks.canonical.log).

## ASCII singleton release (2026-12-03)

TH128 JP v1.00a / VC10 RTM: `ReleaseAsciiInf` at 0x00401560 matches its
complete 28B and three linked fields. It retains the nullable singleton in
ESI, calls the existing ASCII destructor owner (`EbcMainMgr::~EbcMainMgr` at
0x004012A0) with a stack receiver, and cdecl `operator delete` frees the same
pointer. The destructor, not this wrapper, clears the singleton. The bounded
release owner has no registered incoming or interior reference.
[Target](../.analysis/ascii-leaf-span.txt),
[cold replay](../.analysis/ascii-release/canonical-replay.log).

The source uses explicit destruction of the non-null object and then raw
operator delete, not a handcrafted deleting destructor. The linked family
includes the maintained destructor body at its existing `/GL /EHsc` profile
without the historical synthetic destructor probe. This does not migrate
its separate 583B canonical owner or settle the 18B helper at 0x00401540.

## ASCII layer-zero origin and callback (2026-12-03)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: 0x004015C0 is an authored
ASCII draw-chain callback, not a CRT task wait. Startup stores its address
at 0x0040117F and registers draw priority 0x4A; the callback passes layer 0
and the receiver to the game `AsciiInfCore::DrawLayer` at 0x00401970. The
previous archive classification matched nine bytes with its only call
field masked (0/1 REL32 bindings verified); that mapping was incorrect.
[Span and registration ref](../.analysis/ascii-startup/layer-zero-span.txt),
[startup review](../.analysis/ascii-chain-entry/callee.txt).

The 9B `DrawAsciiLayer0` matches the full owner including REL32 +4. The
three-owner cold replay also retains both other reconstructed ASCII chain
callbacks in the same family. No library byte or unresolved provider was
counted as part of the callback's owner.
[Cold replay](../.analysis/ascii-startup/layer-zero-canonical.log).

The layer-2 entry at 0x004015E0 is registered in the same startup at
0x0040122A (draw priority 0x37). The `ascii-on-draw2` recipe now uses the
real `DrawAsciiLayer2(void *)` ChainCallback instead of the older member
context. Its 14B and the call to `DrawLayer(2)` remain exact; this is a
migration, not additional byte credit. All four callbacks cold-replay
in one family. [Replay](../.analysis/ascii-startup/callbacks-canonical.log).

## ASCII startup and resource-side sprite binding (2026-12-03)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: the 482B owner at
0x004010B0 loads slot 2 (`ascii.anm`), registers one calc and three draw
callbacks, and resets/binds the two embedded VMs with sprite IDs 0 and 0x62.
All 21 address fields, including the four callback operands, match.
The two string payloads at 0x004A1EB0 and 0x004A1EBC were separately
compared against the linked literals through their NULs.
[Target extent and calls](../.analysis/ascii-chain-entry/callee.txt),
[resource bytes](../.analysis/ascii-startup/resources.txt),
[cold replay](../.analysis/ascii-startup/startup-canonical.log).

Set each element's callback and argument before updating its flags. With
local VM pointers and the resource kept across each reset, the free
`Zc8AnmSetSprite` and VM-member `BindAnmFile` contexts both emit 482B but
swap the EAX/EDX argument setup before both sprite calls. A resource-member
`SetSprite(vm, id)` reproduces the schedule naturally, unlike the modeled
VM-member `SetSprite` (479B, stack sprite index). The scoped resource view
does not replace the existing 396B canonical sprite owner or certify the
345B VM reset.

## ASCII factory and generated scalar delete (2026-12-03)

TH128 JP v1.00a / VC10 RTM: the 69B factory at 0x004014F0 matches all five
call fields. It allocates a 0x1C8A8-byte ASCII manager, calls its initializer
and deletes a non-null object if initialization fails. The target vtable
at 0x004A1F3C contains `GetStructSize` at 0x00402A50, not a virtual
destructor; the virtual-destructor control emitted an indirect delete.

The source's ordinary nonvirtual `delete ascii` also emits the exact
unreferenced 18B scalar deleting destructor at 0x00401540. This is a
compiler-generated owner, not another authored function. Linking the
ordinary COFF `AnmVm` constructor keeps the caller's private receiver in
ESI; the all-LTCG VM context took 71B because it borrowed EDI. The 482B
startup still matches in its separate LTCG reset context. This checkpoint
does not migrate either existing canonical constructor/destructor recipe.
[Factory](../.analysis/ascii-startup/factory-span.txt),
[vtable](../.analysis/ascii-startup/vtable.txt),
[factory/helper cold replay](../.analysis/ascii-startup/factory/factory-canonical.log),
[startup recheck](../.analysis/ascii-startup/factory/startup-review.log).

## Supervisor viewport selection (2026-12-03)

TH128 JP v1.00a / VC10 RTM: the existing `AsciiSupervisorMini::SetViewport`
matches the full 62B at 0x00402C60 without changing source or its linked
context. LTCG keeps supervisor in ESI and index in EBX. The owner caches
the selected 0x118-byte slot, calls the camera transform at 0x004351F0
(REL32 +23), passes the cached slot's viewport at +0xCC to D3D, then
updates the index. The target has a direct caller at 0x00418144.
[Span](../.analysis/ascii-startup/nearby-leaves.txt),
[cold replay](../.analysis/ascii-startup/viewport-canonical.log).
The camera callee remains a frontier.

## Outlined ASCII calc body (2026-12-03)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: the 25B owner at
0x00401580 matches with a direct typed caller. LTCG selects a private ESI
receiver without ABI annotations. It resets the style, updates popups,
and adds the success value (1) to the frame count. The separately exact
29B entry at 0x004015A0 is the one registered in the chain; the 25B owner
has no reviewed incoming reference. The original source relationship
between the two is not proven, and the popup updater remains inexact.
[Span](../.analysis/ascii-startup/calc-body-span.txt),
[cold replay](../.analysis/ascii-startup/calc-body-canonical.log).

## Reset and bind an ANM sprite (2026-12-03)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: the 34B owner at
0x00403000 matches as an ordinary C++ member with a typed caller. LTCG
passes VM in EAX, resource in EDI and the sprite index on the stack.
The method resets the VM, assigns the resource at +0x42C, and returns
the resource-side sprite binding result. Neither incoming nor interior
references were found in the reviewed target span. The reset callee
at 0x00402EA0 remains a frontier; in this family it emits 191B against
345B in the target. The caller's exactness does not extend to that body.
[Target](../.analysis/anm-reset-bind/target.txt),
[cold replay](../.analysis/anm-reset-bind/canonical.log).

## Player array constructor iterator (2026-12-03)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL /EHsc`: the full 32B
owner at 0x00403160, including the physical 4B loop-alignment instruction,
is the compiler-generated `??_H` vector constructor iterator. The
player constructor calls it twice per group, passing a different element
constructor for each array of seven 8B elements. The cold recipe uses two
real C++ array members, not a handwritten loop. This adds exact bytes
but removes a misclassified entry from the authored denominator.
[Target](../.analysis/anm-reset-bind/vector-iterator.txt),
[caller](../.analysis/anm-reset-bind/vector-caller.txt),
[cold replay](../.analysis/anm-reset-bind/player-storage/iterator-canonical.log).

The caller at 0x0043A400 remains a frontier. The candidate is also 284B,
but emits an extra exception-state update before the third VM constructor
and different alignment around the two timer-array loops. Equal total
length does not establish the caller. Both empty element constructors
are separately exact in the same typed construction context. The only
reviewed address references to 0x004030C0 and 0x0043E430 are the two
iterator arguments at 0x0043A48D and 0x0043A4A1. The first replaces the
old `AsciiRet0::Self` mapping at the same address; only the second adds
3B of credit.
[A](../.analysis/anm-reset-bind/player-storage/a-span.txt),
[B](../.analysis/anm-reset-bind/player-storage/b-span.txt),
[cold replay](../.analysis/anm-reset-bind/player-storage/items-canonical.log).

## GUI dialog VM presence check (2026-12-03)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: the 49B owner at
0x0043A3C0 tests the active dialog at GUI +0x5A1C and its VM ID at +0x6C.
It clears a stale ID and returns 0 for either a missing dialog or a failed
lookup. A local `AnmId` value puts the argument in EAX before the stack
push; passing the member directly uses ECX. The zero-result branch before
the success return also lets VC10 reuse EAX to clear the ID instead of
emitting a 32-bit immediate store. Both globals and the shared
`AnmManager::GetVmById` call are accounted for.
[Target](../.analysis/anm-reset-bind/player-storage/setup-span.txt),
[cold replay](../.analysis/anm-reset-bind/dialog-vm/canonical.log).

### VM reset and player construction frontiers

The 345B VM reset explicitly restores identity-matrix zeroes, transition
durations, both linked-list sentinels, and state bits after clearing the
whole VM. A field-complete candidate with an inline matrix helper reaches
345B with the same local frame and pre-`memset` saves, but the reloads,
flag and timer stores still differ. No source or ledger change to the
reset owner. [Target](../.analysis/anm-reset-bind/reset-target.txt),
[inline trial](../.analysis/anm-reset-bind/reset-inline.log).

The target player constructor's EH descriptor has three unwind actions;
the third cleans the VM at +0x9E4 via the existing VM destructor at
0x00403090. Replacing inheritance with a VM member in the candidate
storage wrapper does not change the emitted 284B constructor. Do not
remove a real destructor to drop the extra state update.
[EH thunk](../.analysis/anm-reset-bind/player-storage/eh-thunk.txt),
[descriptor bytes](../.analysis/anm-reset-bind/player-storage/eh-data.txt),
[composition trial](../.analysis/anm-reset-bind/player-storage/composition/owner.asm).

## Player integer option coordinate arithmetic (2026-12-03)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: the five owners at
0x0043E2F0, 0x0043E330, 0x0043E350, 0x0043E370 and 0x0043E3C0
match 127B in total. The existing value-returning assignment still
matches in the shared caller family. These are signed pair operations:
in-place addition followed by a value return, pure subtraction,
scalar multiplication, componentwise truncating division by 100, and
pure addition. The nearby older `PrIVec2` output-pointer shapes were
not used as ABI evidence.

Natural value returns let LTCG choose the hidden result independently for
each method (EAX for the binary operators; ECX for division, which returns
the result pointer in EAX). No declared address fields or reviewed target
references to the five spans. Original class name and inlining relationships
remain unknown. [Span](../.analysis/player-orbit-leaves/target.txt),
[six-owner cold replay](../.analysis/player-orbit-leaves/canonical.log).

The 16B owner at 0x0043E4F0 also matches as an ordinary member returning
`AnmId` by value. Player +0x8864 is options at +0x87B4 plus the
primary VM at +0xB0; index stride is 0xE4. The older `ReadOpt54`
output-pointer view is not the ABI proof. LTCG gives EAX the result slot,
EDX the player, and ECX the index without ABI annotations.
[Cold replay](../.analysis/player-orbit-leaves/numeric/vm-canonical.log).

The adjacent 0x0043E210/0x0043E440 angle helpers narrow the CRT
`__CIatan2` result to float in an aligned frame. Natural direct
`atan2f` candidates for the value-object and scalar returns emit 28/24B
against 35/31B, respectively. They remain uncredited.
[Trial](../.analysis/player-orbit-leaves/numeric/c-float.log).

The 31B float-to-fixed helper at 0x0043E240 scales each component by
binary64 128.0 then truncates via the ordinary `__ftol2_sse` conversions.
An output-first C++ reference helper yields the target's EDI output and
ESI input; the VM-independent member and input-first controls picked the
reverse allocation. The value-return control emitted 33B and a final
result-pointer move absent from the target. Exact full-extent replay
binds the scale and both CRT call sites.
[Constant](../.analysis/player-orbit-leaves/numeric/scale-constant.txt),
[cold replay](../.analysis/player-orbit-leaves/numeric/fixed-canonical.log).

Three 8B owners at 0x0043DC00, 0x0043DD10 and 0x0043DF10 call the
corresponding wrapped-orbit, orbit and focus updates then return status
zero. Their typed wrappers preserve the LTO receiver naturally and
match each direct call identity. No registered incoming references were
found; their original dispatch role is not proven. The wrapped-orbit
and orbit providers remain frontier owners.
[Target](../.analysis/player-orbit-leaves/orbit-neighbors.txt),
[cold replay](../.analysis/player-orbit-leaves/dispatch/canonical.log).

## Menu cursor step and comparison helpers (2026-12-03)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: the 16B and 18B
owners at 0x00439E50 and 0x00439E60 forward positive or negated steps to
the same `MenuCursor::Move` at 0x0046A970. LTCG naturally receives the
delta in EAX and cursor on the stack before calling the EAX-receiver Move.
The already exact Move source and recipe are unchanged.

The 17B owners at 0x00439E10, 0x00439E30 and 0x0043A050 implement
not-equal, signed less-than and equal on the first word. They match in
the same typed cursor view; grouping those unreferenced comparisons
with the two step operators is a source hypothesis, not xref evidence.
All five owners (85B) and both linked calls replay with zero differences.
[Target](../.analysis/player-orbit-leaves/menu/target.txt),
[cold replay](../.analysis/player-orbit-leaves/menu/canonical.log).

## Distinguishing the CRT time wrappers (2026-12-03)

TH128 JP v1.00a / VC10 RTM `libcmt.lib`: 0x004738DF is
`__localtime64` from `loctim64.obj`; 0x0047B9CD is `__gmtime64`
from `gmtime64.obj`. After masking calls, both 39B bodies collide
with `__localtime32` from `localtim.obj`. Both call
`___getgmtimebuf` first, so checking that field alone cannot identify
either wrapper. The second calls bind to `__localtime64_s` (0x00473657)
and `__gmtime64_s` (0x0047B794). Full coverage including both REL32 fields
matches the corresponding pinned archive members. This corrects library
identity without adding authored exact credit.
[Local](../.analysis/time-forwarders/localtime-callee.txt),
[UTC](../.analysis/time-forwarders/gmtime-callee.txt),
[archive replay](../.analysis/time-forwarders/verified-archive.txt).

The two separate 10B forwarders at 0x0043A040 and 0x0043A170 match
through the normal VC10 `localtime` and `time` declarations. Their
single linked calls bind to `__localtime64` and `__time64`,
respectively, with a private EAX timestamp pointer. Their original
source spelling (including possible inline CRT header ownership)
is unresolved; the reproduced bodies do not count the CRT callees.
[Target](../.analysis/player-orbit-leaves/player-menu-calls.txt),
[cold replay](../.analysis/time-forwarders/canonical.log).

## Menu UI animation creation (2026-12-03)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: the 181B owner at
0x0043A0B0 matches all eleven linked fields. Under supervisor lock 9 it
increments the resource count, allocates a VM, sets bit 1 and zeroes
position, binds the script, and registers at the UI list tail. It clears
VM mode bits 0xC0 and returns the ID by value. There are ten reviewed
incoming calls and no external interior references.

Initializing the returned `AnmId` from the registration's `.id`
before clearing the flags reproduces the result-storage and unlock order.
Reading an integer first and wrapping it after the flag update also emitted
181B, but picked ESI rather than EDI for the destination and moved the
second lock-test field. The resource view keeps the ordinary source
member and does not credit the allocation or registration callees.
[Target](../.analysis/time-forwarders/menu-vm/target.txt),
[cold replay](../.analysis/time-forwarders/menu-vm/canonical.log).

## Depth-write and render-state helpers (2026-12-03)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: 0x00434AF0 and
0x00434B30 are 54B peers of the existing fog helpers. The device is at
+8 and the cached `D3DRS_ZWRITEENABLE` value at +0x994 (after fog at
+0x990). They return `D3D_OK` without a flush when the cached state
already agrees; otherwise they flush the sprite batch, update the cache
and return the device result. The generic 45B helper at 0x00434B70
flushes and forwards the supplied state and value, without touching the cache.

With only singleton callers LTCG specializes the flush receiver away
(46/46/37B). Including a real dynamic-manager flush in the same family
preserves ESI for the flush and yields 54/54/45B with both linked fields
per owner. The existing fog and flush recipes were not changed.
[Target](../.analysis/menu-leaves/target.txt),
[cold replay](../.analysis/menu-leaves/canonical.log).

The UI-tail registration callee remains 118B in the new menu family
against 124B at 0x00466E60. The target tests the stored sequence after
incrementing it; the candidate uses the increment's flags and a
constant store on wrap. The inline append, sequence and ID-assignment
controls still emit 118B. Keep this separate from the caller's proof.
[Target](../.analysis/anm-list-register/target.txt),
[menu build](../.analysis/anm-list-register/menu-context.asm),
[inline trials](../.analysis/anm-list-register/list-probe.log).

## Loading-screen thread stop (2026-12-03)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: the 14B entry at
0x00434D30 takes the embedded loader thread at receiver +0x7F0 and calls
`ThreadInf::Stop` at 0x0046ACF0. In the loading-screen view, this is
consistent with the documented Supervisor thread at +0x7F8. The
remaining source above the thread is opaque; no incoming reference to
this wrapper was found. Full owned extent and the linked call match.
[Target](../.analysis/loader-neighbors/target.txt),
[cold replay](../.analysis/loader-neighbors/stop-canonical.log).

## Supervisor critical-section lifecycle (2026-12-03)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: both 45B entries
at 0x00435030 and 0x00435060 toggle bit 0x8000 before walking twelve
0x18-byte sections. Their IAT slots identify `InitializeCriticalSection`
and `DeleteCriticalSection` respectively. The view's flags and array at
+0x590/+0x810 agree with Supervisor +0x598/+0x818 relative to its
earlier base.

An indexed C++ loop strength-reduces to an ESI pointer and EDI countdown
and reproduces the physical two-byte loop alignment. The pointer/count
control also emitted 45B but swapped ESI and EDI; the do-while pointer
form also matched the observed allocation. The earlier Supervisor layouts
and consumers are unchanged.
[Spans](../.analysis/supervisor-leaves/target.txt),
[IAT](../.analysis/supervisor-leaves/iat.txt),
[cold replay](../.analysis/supervisor-leaves/canonical.log).

## Aliasing-safe vector cross product (2026-12-03)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: the 74B entry at
0x00435E70 matches a natural three-component cross product. Compute
into a local vector before assigning to the output so it can alias an
input. LTCG places output in EAX, left in EDX, and right in ECX. The
target has no reviewed incoming or interior references and no linked
fields. This verifies codegen, not whether the source came from
`D3DXVec3Cross` in a header or a game vector helper; the origin stays
under review and is not counted as authored.
[Target](../.analysis/supervisor-leaves/vector-cross.txt),
[cold replay](../.analysis/supervisor-leaves/cross/canonical.log).

## Scene mesh VM peer (2026-12-03)

TH128 JP v1.00a / VC10 RTM `/O2 /Ob1 /Oy- /GL`: 0x00435C70 matches
all 168B and five linked fields. Unlike the adjacent 166B factory
(script 82/state 29), this calls script 85/state 30 and writes the row
count and strip flags before testing whether the count exceeds two.
For a short strip it still clears the mode bits in the fallback branch.
Both paths allocate two vertices per row; only the long strip runs
the per-vertex Z/RHW/color initialization.

The local typed ID reproduces EBX result storage and EDI rows. The
existing 166B recipe is unchanged; the original relationship between
the two source classes is not proven.
[Target](../.analysis/supervisor-leaves/mesh-peer/target.txt),
[cold replay](../.analysis/supervisor-leaves/mesh-peer/canonical.log).

### Loading-screen lifecycle follow-up

The two 267B startup bodies at 0x00434D40 and 0x00434EB0 have the same
instructions and address bindings after moving REL32 fields. They create
scripts 0–2 in state 23 and copy the supplied position into resolvable
VMs. Capturing each creation into an explicit local `AnmId` recovers
the stack-slot reads. Separate globals still emitted 264B and kept
the third ID in EBX. With the contiguous array, VC10 reloads it and
matches all thirteen linked fields per owner. Two independently emitted
bodies pass in one cold family; a shared inline implementation instead
emitted one body and two 5B jumps. The original source relationship
is unresolved, so neither entry is treated as the other's address alias.
[Spans](../.analysis/loader-neighbors/target.txt)
and [peer](../.analysis/loader-neighbors/variants.txt),
[separate-global trial](../.analysis/loader-neighbors/scalar-Start.asm),
[cold replay](../.analysis/loader-neighbors/twins-canonical.log).

The 92B cancel entry at 0x00434FC0 sends interrupt 2 then clears three
VM IDs and sets state 2, while the existing Finish owner sends interrupt
1 and uses state 0. VC10 schedules the state store too early when the
IDs are declared as separate globals; helper boundaries and source
reordering did not change that. Declaring the observed contiguous IDs
as an array lets the indexed clear unroll into the required order.
The complete 92B and eleven address fields now match, including the
array addends 4 and 8. The Finish recipe is unchanged.
[Separate-global control](../.analysis/loader-neighbors/cancel/base.asm),
[cold replay](../.analysis/loader-neighbors/cancel/canonical.log).

## Supervisor retail trace (2026-12-03)

The 1B owner at 0x004360F0 matches a disabled variadic trace in pinned
VC10 RTM `/GL`. Its callers provide the screenshot filename and the
`scene %d -> %d` transition arguments. This maps the already named
`ScreenshotDebugLog` in the screenshot recipe to an actual owner;
that caller's link inputs were not changed.
[Target and callers](../.analysis/supervisor-camera-setup/trace-body.txt),
[cold replay](../.analysis/supervisor-camera-setup/trace-canonical.log).

## Supervisor scene transition: two target jump tables (2026-12-03)

TH128 JP v1.00a, 0x004358E0–0x00435BB2 (723B, inclusive).
The first table starts at 0x00435B4C and indexes new scene IDs 0–17.
For new scene 4, the second switch uses old scene minus one to index
15 bytes at 0x00435BA4, then indexes four destinations at 0x00435B94.
The sole direct caller supplies the receiver in EAX. Default completion
returns 1; the two exit paths return 4 and 5. Both call the outlined
critical-section release with index 5; the ordinary tail releases inline.

A private VC10 RTM `/GL /Ob1` candidate with nested switches emits all
723B, but keeps the receiver in ESI and only saves EDI in the replay
restart case. The target saves both at entry, keeps the receiver in EDI
and uses ESI for the replay flag. The first exit loads 4 directly instead
of deriving it from the lock index. Same size is not exact evidence;
the three table references and all 22 table destinations also need
strict replay. The candidate used the real lock/stage-info provider but
not the complete lifetime/factory family.
[Span](../.analysis/supervisor-camera-setup/target.txt),
[tables](../.analysis/supervisor-camera-setup/tables.txt),
[candidate](../.analysis/supervisor-camera-setup/candidate.asm).

## Camera cross-product operand control (2026-12-03)

TH128 JP v1.00a, VC10 RTM `/GL /Ob1`, 0x004351F0, 375B and fourteen
fields. Reversing the right.y subtrahend operands or spelling the
temporary as component stores gives the same four ordinary differences
as the maintained source (offsets 0x118, 0x119, 0x11B, 0x11C).
The pointer-output helper instead changes the initial target.x addition
and the right.x product. Reversing the written target.x sum did not
change that result; vector sum helpers returning by value widened the
owner to 411B. No shared source or exact ledger changed.
[Diagnostics](../.analysis/scene-camera-operand/).

## Global loader in-place destruction

TH128 JP v1.00a, 0x00433630. Calling the qualified `ThreadInf` destructor
on `g_FrameLoader` with the real VC10 RTM `/GL` provider restores the base
vtable and calls `Stop`. The complete primary owner (23B, four fields)
replays exactly. No incoming reference was found. The same destruction
sequence at 0x00499B40 is the referenced `atexit` callback from
0x00499990. This does not prove the origin of the unreferenced copy, so
0x00433630 is withheld from authored totals. The callback and initializer
are not credited by this comparison.
[Target](../.analysis/mother-scene-frame/nearby.txt),
[initializer](../.analysis/mother-scene-frame/loader-init.txt),
[other copy](../.analysis/mother-scene-frame/loader-dtor-neighbors.txt),
[comparison](../.analysis/mother-scene-frame/loader-lifetime-exact.log).

## Supervisor chain calc: window mode and private dispatcher call

TH128 JP v1.00a, 0x00433650: the complete 169B fastcall callback and all
eleven linked fields match in pinned VC10 RTM `/GL /Ob1`. A flag bit
followed by a two-bit window mode reproduces the original packed update.
Returning the dispatcher result on the non-1 path reproduces the
zero-displacement conditional branch and ordinary return. With only the
fixed unlock index visible, the dispatcher specialized the call context
and the callback lost its EAX receiver move (167B). Retaining the real
general-index unlock in the probe restores the 169B shape without a
calling-convention override.

The prior sound queue draft is retained verbatim as a real support
provider, not replaced by an empty function or awarded exact credit.
The actual replay emits a 1324B sound update and a 723B scene dispatcher;
neither matches its own target. The older chain registration recipe
still uses its historical interface and was not modified.
[Target](../.analysis/mother-scene-frame/caller.txt),
[cold replay](../.analysis/mother-scene-frame/calc-canonical.log).
