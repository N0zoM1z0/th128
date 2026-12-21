# TH128 reconstruction handoff

## Resume safely

Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md), [Oracle policy](ORACLES.md),
and [linked acceptance rules](LINKED_ORACLE.md). The target is the original
Japanese TH12.8 v1.00a at `resources/th128.exe`; the compiler is VC10 RTM.
Use the [game-local tool environment](SHARED_TOOLS.md).

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

If present, read the [local workspace handoff](../.analysis/HANDOFF.md)
**before** editing or starting a build. It identifies pending edits, active
workers, and proof still owed. A fresh clone has neither that note nor the
private target, tools, drafts, or cached images. Preserve dirty work; do not
overwrite an active cold build's inputs.

Use [the exact ledger](../config/matches.csv), [generated progress](PROGRESS.md),
and [canonical recipes](../config/match-units.toml) for current accepted status.
An exact owner, a valid local receipt, and a linked/runnable native product are
separate claims. The native Windows product has not been linked or runtime-tested.

## Active frontiers: GUI calc and dialogue executor

`gui-dialog-execute-script`: `th128::GuiDialogScriptState::ExecuteScript`
(`0x004231F0`, 6,204 B), [src/GuiDialogExecute.cpp](../src/GuiDialogExecute.cpp).
The registered VC10 `/GL` recipe positions all **322 linked fields** and
**44 table entries**. It is **not exact**: 74 ordinary differences remain
(`0x11`: 66, `0x0E`: 6, `0x15`: 2). Start with the existing receipt:

```bash
scripts/repo-python scripts/compare-linked-function.py --unit gui-dialog-execute-script
```

If the receipt is missing or stale and no build owns it, rebuild just this
recipe with `scripts/repo-python scripts/build-match-unit.py --unit gui-dialog-execute-script`.
An ordinary mismatch is expected at this frontier.

- Preserve the [portrait factory argument lanes](KNOWLEDGE_BASE.md#one-portrait-request-positions-the-registered-dialogue-owner),
  [stage-16 and ranked counters](KNOWLEDGE_BASE.md#one-score-file-snapshot-restores-both-dialogue-counter-addresses),
  shared text position/stop, early replay call, and ranked `IDIV`.
- In `0x11`, the six font-flag loads are global register choices; speaker
  indexes and the two plain-effect selectors are local picks. The [allocation
  traces](KNOWLEDGE_BASE.md#the-remaining-dialogue-text-registers-come-from-two-allocation-passes)
  and byte-neutral helper splits rule out treating all 66 bytes as one local
  scheduling issue. Compare the whole owner before retaining a source change.
- `GdGuiCalc` (`gui-calc`, [src/GuiCalc.cpp](../src/GuiCalc.cpp)) is
  **5,412/5,438 B, 85 emitted field identities, 52/87 positioned**. The
  [rejected-ring countdown](KNOWLEDGE_BASE.md#the-rejected-ring-counts-down-in-ebx-without-losing-either-clock-load)
  restores EBX for the count and positions the dialogue teardown manager
  load at `+0xC75`. Both slow-clock x87 load/add pairs still match after
  rebasing. The 102-byte center and three marker/distance windows are
  intact; the [291-byte factory sequence](KNOWLEDGE_BASE.md#a-live-target-slot-moves-all-seven-ring-factory-calls-closer)
  still matches one byte late. The pre-clamp index reload and both UI
  fallback manager reads remain unresolved. Start from
  `compare-linked-function.py --unit gui-calc`; replay changes with
  `gui-dialog-execute-script` and `gui-dialog-result-screen`.
- The [result screen](KNOWLEDGE_BASE.md#the-dialogue-result-screen-is-exact-with-a-resource-slot-snapshot),
  [menu capture](KNOWLEDGE_BASE.md#the-texture-index-snapshot-recovers-the-complete-menu-capture),
  dialogue constructor, and replay-end helper have separate exact recipes;
  they do not establish executor exactness. `StartGuiDialog` remains 169/171 B.
- `anm-text-render-sprite` is [exact with rectangle-first writers](KNOWLEDGE_BASE.md#rectangle-first-writer-declarations-recover-the-exact-sprite-renderer):
  **210 B / 9 fields**. The complete affected cold scope passed all 25 exact
  checks, including the renderer. Each writer still differs by four bytes.
  Writer and formatter edits can affect title, ending, card, and GUI links,
  not just their primary recipes.

## Title Music Room: early reset and warning path recovered

`title-music-room-update` (`0x0044E9A0`) is **2,472/2,480 B** with all 87
field identities and 40 ordered calls. The [aligned local
frame](KNOWLEDGE_BASE.md#scoped-header-and-background-ids-restore-the-music-rooms-exact-local-frame)
now matches `0x24`, but the header/background output homes and initial
cursor clamp still differ. The [parser/reset and warning
checkpoint](KNOWLEDGE_BASE.md#music-rooms-guarded-parser-and-warning-branch-recover-the-late-code-layout)
recovers rebased windows, not an exact owner. Start with
`compare-linked-function.py --unit title-music-room-update`. Preserve the
frame and state-1/reveal/warning/exit windows while isolating the early
cursor code and remaining spills. Changes to `src/TitleMusicRoom.cpp`
also affect the exact title callback, help page, option labels, key labels
and route refresh; replay those five along with the affected frontier.

## STD scene interpreter: camera writes and mesh guard recovered

`scene-script-execute` (`0x004055F0`, [source](../src/SceneScript.cpp))
is **2,912/3,056 B / 88 fields**, with both owned tables. The
[scalar camera writes](KNOWLEDGE_BASE.md#scalar-std-camera-commands-restore-the-x87-vector-writes)
match the rebased aim/up windows and first 21 B of position publication.
The [real fog packer](KNOWLEDGE_BASE.md#the-real-fog-packer-lets-the-std-interpreter-reuse-the-fog-slot)
shares the fog scratch. The [fog mode sample](KNOWLEDGE_BASE.md#a-live-command-sample-removes-the-fog-mode-reload-after-the-start-copy)
and [scalar shake reset](KNOWLEDGE_BASE.md#three-scalar-zero-stores-recover-the-std-shake-reset-arm)
reduce the incoming-aligned frame to `0xA8` (target local `0xA0`). The
81 B shake reset agrees after rebasing, including its jump destination.
The [cubic samples and mesh guard](KNOWLEDGE_BASE.md#cubic-commands-sample-their-points-before-publishing-the-transition)
recover the two command read phases and the live radius test before mesh
allocation. [Ordinary transitions](KNOWLEDGE_BASE.md#ordinary-std-camera-transitions-sample-the-endpoint-before-publishing)
now sample endpoints and bit-copy vectors in commands 3, 5 and 18.
[World-VM binding](KNOWLEDGE_BASE.md#std-world-vm-binding-tests-the-script-before-indexing-the-vm)
now tests the script number before either indexed VM access. All field
identities and fourteen linked peers retain parity. Earlier shared reset
placement and local alignment are still open; Calc already aligns itself
and enters STD via the same argument push. Start with
`compare-linked-function.py --unit scene-script-execute`. No other recipe
includes `src/SceneScript.cpp`; changes to `src/StageInterp.cpp` also affect
the shared `StageInterp` family.

## Enemy actor: constructor exact in the real spawn link

`enemy-actor-ctor` (`0x00415A70`) matches **1,091 B / 15 fields**;
`enemy-spawn` still matches **636 B / 14 fields** with the real constructor.
The [actor layout and scheduling proof](KNOWLEDGE_BASE.md#the-registered-extents-recover-the-complete-actor-constructor)
does not establish exactness of the vtable slots in this link. A separate
warm link with the real Dispatch hook bound in slot zero still emits
**7,141 B Run / 155 B scheduler**. The real float slot with the ANM RNG
callers reaches **2,348/2,392 B / 158 of 161 fields** without moving Run's
frame. Keep its separate exact recipe; the missing rank and coordinate
loads do not support adopting the warm slot body.

## ECL Run: incoming frame alignment unresolved

`ecl-run-main`, `th128::EclRunContext::Run` (`0x0046E100`, target 7,453 B),
with [the maintained scheduler context](../probes/ecl-run-caller-context.cpp).
The maintained comparison is short (**7,141 B / 180 emitted fields**).
The [real-caller math control](KNOWLEDGE_BASE.md#a-binary32-publisher-restores-the-real-ecl-math-exits-but-displaces-addition)
recovers three branch joins but regresses opcode 50 and leaves the frame
incoming-aligned. A [typed right-operand control](KNOWLEDGE_BASE.md#one-typed-right-operand-read-recovers-the-ecl-6163-push-join)
recovers those joins and the 61/63 join without losing opcode 50's route,
but still has the wrong frame and 72/73 branches. The historical aligned [tagged-reader control](KNOWLEDGE_BASE.md#a-shared-tagged-reader-recovers-the-last-ecl-branch-leaving-36-sib-bytes)
positions all 180 fields but leaves 36 SIB bytes; it is not a canonical
recipe or an exact claim. Start from `compare-linked-function.py --unit ecl-run-main`.

The [visit-packet and detached-link control](KNOWLEDGE_BASE.md#a-scheduler-visit-packet-and-detached-links-recover-all-three-call-positions)
puts `RunAllContexts` at **163 B / three positioned fields / 15 ordinary
differences** in the real EnemyActor link. It does not fix alignment in the
registered runner context. The sixth scheduler call at `0x00444714` is now
maintained in the exact **937 B / 41-field Spt Test update** (`0x004446D0`,
[`src/SptTest.cpp`](../src/SptTest.cpp)). The locally aligned caller leaves
`Run` at 7,141 B and emits a 155 B scheduler in its own link. The
`ScoreRecordView` symbol is retained for the exact `CbdCb444c90` adapter.
The worker body at `0x00444520` is still open. The separate gameplay
[`DebugMenu::Update`](../src/DebugMenu.cpp) now matches **1,228 B / 77
fields** with the [same three-leaf clamp](KNOWLEDGE_BASE.md#the-three-leaf-clamp-also-completes-the-gameplay-debugmenu-update).
`src/DebugMenu.cpp` also supports `spt-test-update`; replay that unit on
DebugMenu changes. See [caller evidence](KNOWLEDGE_BASE.md#the-spt-test-update-is-a-real-ecl-scheduler-caller).

## CardEffect Update: positioned stamp prefix, cursor latch open

`card-effect-manager-update` (`0x0040EAA0`) reaches the target's **4,540 B**,
but still has **51/177** positioned fields, all 67 direct calls in order,
and five selector arms at +13 B. The [area countdowns](KNOWLEDGE_BASE.md#the-area-countdowns-position-the-cardeffect-hud-tail)
put the final 291 B in place with nine ordinary differences. Binding the
[local stamp outputs](KNOWLEDGE_BASE.md#arm-local-id-publication-positions-the-complete-stamp-sequence)
positions all ten mask-arm calls. The first **1,075 B** have just five
ordinary differences; the entire **339 B / nine-field** bullet query span
agrees at target offsets. The next gap is the bullet cursor latch (+6 B),
followed by laser loop alignment (+7 B). The
[live Y comparison](KNOWLEDGE_BASE.md#the-center-band-test-reads-the-live-y-field)
restores both stack homes and the full **102 B / four-field** rebased
polar setup. The **478 B / 25-field** laser query now has six ordinary
differences. The registered EnemyExtension sound profile restores the
ESI argument and leaves nine ordinary differences in the **343 B /
18-field** shot window. The
**140 B / three-field** score ladder and **107 B / eight-field** gauge
lane agree at +10 B. The [rank notice](KNOWLEDGE_BASE.md#one-notice-request-recovers-the-rank-up-factory-window)
is now +16 B with six register-operand differences. The standalone gauge
provider still lacks the duplicate popup argument and frame slot. The
[badge wrap increment](KNOWLEDGE_BASE.md#the-badges-wrap-edge-increments-the-live-manager-id)
agrees after rebasing; its preceding explicit zero compare is missing.
The 192 B HUD timer tail has two ordinary x87 stack-order differences in place.

After changing `src/CardEffectUpdate.cpp`, replay the shared manager/polar
family, reciprocal `freeze-pulse-update`, and `enemy-world-animation-create`.
`SetPolar` (32 B), `FreezePulse::Update` (146 B) and the
[world animation factory](KNOWLEDGE_BASE.md#one-result-packet-restores-the-world-factorys-frame-and-id-publication)
(228 B, 14 fields) are exact. Changes to `src/FreezeMaskGrid.cpp` also need
its add/clear family (308/312 B, eight fields each).

The [paired item initialization](KNOWLEDGE_BASE.md#the-kind-pair-and-real-velocity-position-both-item-initializers)
puts `enemy-item-create` at **830/834 B / 15 of 16 positioned**. The 175 B
special initializer and 375 B ordinary initializer agree in place; the
frame and final return remain open. Keep the actual velocity provider in
the item, manager/polar and finish-death links: without it both callers pass
the item receiver in EDX instead of ECX. The manager's **55 B / five-field**
expiry lane still agrees at +12 B. Neither whole owner is exact.
The counted drop caller [`enemy-drop-emit`](KNOWLEDGE_BASE.md#the-real-item-allocator-supplies-the-counted-drop-emitters-last-frame-byte)
now matches **431 B / 25 fields**, using the real allocator and velocity
in its own link. Replay it when changing either provider.

`item-manager-calc` (`0x00428610`) now links to **2,824/2,824 B** with
**111/113** fields, 41 positioned. The
[focus mask and marker sample](KNOWLEDGE_BASE.md#a-live-focus-mask-and-marker-id-position-the-item-animation-tail)
position the 256 B VM/age span; only its two float-spill operands differ.
The two score arms still share a popup and addition. Split those while
retaining the positioned tail, the
[life/bomb reward span](KNOWLEDGE_BASE.md#one-rank-clamp-helper-restores-the-three-item-reward-arms)
and the `0x5C` frame. `src/ItemManagerCalc.cpp` edits affect its own
calc/velocity link, `enemy-item-create`, `enemy-finish-death`, and the
shared CardEffect/polar link. `src/CleanBatchM.cpp` edits also affect the
sum/string pair.

## Pause Tick: 161 fields positioned

`pause-menu-tick` (`0x00437230`) is **3,572/3,572 B**, all **180** fields,
**161 positioned**, **15/17** table destinations. The [state-2 ID snapshot](KNOWLEDGE_BASE.md#the-state-2-id-snapshot-positions-the-pause-choice-dispatch)
and both cursor borrows position the complete 1,293 B choice and
confirmation window. The `0x74` frame, nine child-result homes, and
positioned name-entry, release and help windows survive. States 6/8
still start a byte early, but state 8's counter and slot pointer setup
now agree at −1 B. The [external-ABI diagnostic](KNOWLEDGE_BASE.md#pause-ticks-replay-save-abi-accounts-for-the-displaced-name-save-tail)
positions all 180 fields with ten ordinary differences; the real save
provider still changes the argument lanes. Keep that control private.
Replay Tick and the exact reciprocal frame callback; scope-check the
result-menu and replay-file consumers.

The [result-menu confirmation and native opener context](KNOWLEDGE_BASE.md#native-result-menu-callers-and-the-done-key-branch-close-the-field-census)
recover all **177 GameOver and 144 StageClear** field identities with no
extras. GameOver is **3,232/3,324 B**, 12 positioned; the name-entry
107 B window matches at -28 B, and the 110 B resume and 73 B help
windows at -93 B. StageClear is **2,952/2,976 B**, 45 positioned, with
its `0x58` frame and entire 179 B case-`0x18` choice/child window in
place. Neither is exact.
The [replay manager destructor is exact](KNOWLEDGE_BASE.md#replay-manager-destructor-sample-the-chain-inside-the-null-guard)
(**373 B / 38 fields**) and its native profile restores the result
`ReleaseReplayManager` argument in ESI. The destructor call and replay
reload in StageClear are still displaced. The title mode-15 caller at
`0x0044DF00` is a private draft, not yet an ABI donor.
For `src/PauseResultMenu.cpp` edits, compare both owners in the shared
result link and replay the exact reciprocal frame callback.

## Ending script: image and BGM arms positioned

`ending-script-run` is **1,696/1,696 B / 88 fields / 66 positioned**, with
17/18 table destinations. The [two line ID samples](KNOWLEDGE_BASE.md#distinct-ending-line-id-samples-position-the-image-and-bgm-arms)
position the 379 B image and BGM window. Wait 5 has six displaced fields,
wait 6 starts one byte late, and the slow tick has four x87 operand byte
differences. Recheck the three Ending loaders and enemy extension dispatch
on edits to `src/EndingScript.cpp`; the two title families are warm peers.

## ANM Update: exact

`anm-vm-update-frame` (`AnmVm::Update` at `0x00459D90`) is accepted:
**13,604 B / 460 fields**, including both complete inline tables.
Preserve the [matching opcode and lifetime shapes](KNOWLEDGE_BASE.md#the-complete-anm-update-matches-with-byte-mode-decoding-in-the-duration-arms).
`enemy-extension-dispatch` and `anm-resource-create-vm` are also accepted.
Historical replay reports do not make today's cached receipts current;
check the individual recipe before rebuilding or reopening a match.

## Storage and recovery

**Never use `git clean -fdx`.** Preserve the target, game-specific `.tools/`
and `ghidra-project/`, unique source drafts, and useful private proof notes.
Canonical build outputs are caches, not the ledger. Keep live builds, active
comparison baselines, and reusable donor objects; remove superseded scratch
binaries only after recording their findings. Scratch logs, disassembly and
source drafts may remain after their EXE/MAP/PDB/OBJ files are pruned. Older
paths in the [knowledge base](KNOWLEDGE_BASE.md) and [checkpoint
notes](RE_CHECKPOINT_NOTES.md) are provenance, not build inputs. Recover a missing canonical output with its
recipe, not by copying another game's artifacts or a diagnostic link.

Scope replay by actual inputs. `replay-exact-units.py --source` selects primary
owners only; name affected linked consumers with `--unit`. Do not run an
unscoped replay for a handoff or documentation edit. For other owners, use
[the architecture map](ARCHITECTURE.md).
