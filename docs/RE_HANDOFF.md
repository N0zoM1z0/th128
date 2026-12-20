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

## Active frontier: GUI dialogue executor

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
  **5,412/5,438 B, 85 emitted field identities, 50/87 positioned**. The
  [ring-release fallback](KNOWLEDGE_BASE.md#the-ring-release-ui-fallback-brings-the-factory-calls-closer)
  brings factory sites closer and preserves the exact marker/distance windows.
  The separate manager reloads and dialogue teardown still differ. A change to
  Calc also affects `gui-dialog-execute-script` and `gui-dialog-result-screen`.
- The [result screen](KNOWLEDGE_BASE.md#the-dialogue-result-screen-is-exact-with-a-resource-slot-snapshot),
  [menu capture](KNOWLEDGE_BASE.md#the-texture-index-snapshot-recovers-the-complete-menu-capture),
  dialogue constructor, and replay-end helper have separate exact recipes;
  they do not establish executor exactness. `StartGuiDialog` remains 169/171 B.
- The [rectangle-first writer comparison](KNOWLEDGE_BASE.md#rectangle-first-writer-declarations-recover-the-exact-sprite-renderer)
  records the 210 B / 9 field renderer match and the four differing bytes
  in each writer. Check whether the renderer promotion has been committed in
  this checkout; if it is still local, finish the affected consumer replay
  before publishing it. Writer and formatter changes can affect title,
  ending, card, and GUI links, not just their primary recipes.

## Parked frontier: ECL Run

`ecl-run-main`, `th128::EclRunContext::Run` (`0x0046E100`, target 7,453 B),
with [the maintained real caller](../probes/ecl-run-caller-context.cpp).
The maintained comparison is short (7,141 B). The historical [tagged-reader
control](KNOWLEDGE_BASE.md#a-shared-tagged-reader-recovers-the-last-ecl-branch-leaving-36-sib-bytes)
positions all 180 fields but leaves 36 SIB bytes; it is not a canonical
recipe or an exact claim. Its scratch inputs and binaries are not required
or guaranteed to be present. Start from `compare-linked-function.py --unit ecl-run-main`,
not an old transfer patch or a fabricated caller.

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
binaries only after recording their findings. Older paths in the [knowledge
base](KNOWLEDGE_BASE.md) and [checkpoint notes](RE_CHECKPOINT_NOTES.md) are
provenance, not build inputs. Recover a missing canonical output with its
recipe, not by copying another game's artifacts or a diagnostic link.

Scope replay by actual inputs. `replay-exact-units.py --source` selects primary
owners only; name affected linked consumers with `--unit`. Do not run an
unscoped replay for a handoff or documentation edit. For other owners, use
[the architecture map](ARCHITECTURE.md).
