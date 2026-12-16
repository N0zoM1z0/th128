# TH128 reconstruction handoff

## Start here

Use [AGENTS.md](../AGENTS.md), then the [workflow](RE_WORKFLOW.md),
[Oracle policy](ORACLES.md), and [linked acceptance rules](LINKED_ORACLE.md).
The only target is original Japanese TH12.8 v1.00a (`resources/th128.exe`),
with **VC10 RTM**. [`matches.csv`](../config/matches.csv) records acceptance,
with totals in [generated progress](PROGRESS.md). The native Windows
product is not linked or runtime-validated.

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Preserve the existing edit to `probes/ecl-vm-run-context.cpp` and untracked
`src/` and `probes/` drafts. The maintained ECL caller is
`probes/ecl-run-caller-context.cpp`; do not apply an old transfer patch.
Use the [game-local Wine prefix and Ghidra project](SHARED_TOOLS.md).
Run heavy work serially; stage explicit paths and distinguish local commits
from remote state.

## ANM Update: next reconstruction frontier

`anm-vm-update-frame` is `AnmVm::Update` at `0x00459D90` in
`src/AnmVmScript.cpp`. The cold owner is **13,604 B / 460 fields**, with
**356** fields, **87/116** opcode destinations and **4/4** view destinations
at their target offsets. The strict comparison below fails on exhaustive
field layout; this is expected, not a stale receipt. `transition-step-int` in the same context passes.

```bash
scripts/repo-python scripts/compare-linked-function.py --unit anm-vm-update-frame
```

The wait snapshot (`+0x190..+0x1D9`) and mode-9 ring (`+0x2D93..+0x301A`)
now match in place. Keep the `vm` view on both timer-copy operands and the
following integer setter on `this`: that separation frees both copy scratch
registers. Widening the X rotation rate restores the displaced hold's
FLD/FMUL order. Keep the world-Z lvalue and
widened strip V sums with that change; without them the ring or arc changes.
[Hold delta](../.analysis/anm-update-roi/spin-lanes-cold-proof.log).

Opcodes **113, 60, 94, 67, 84 and 101** now match in place in the cold
frontier. The local register cursor, not global coloring, explains the
coupled changes. The gain is 112 ordinary bytes with two lost scratch
bytes in 107. The ring bytes and all field offsets and bindings are
unchanged. [Finding](KNOWLEDGE_BASE.md#the-anm-opcode-plateau-depends-on-c2s-local-register-cursor) ·
[Cold delta](../.analysis/anm-update-roi/local-plateau-replay.log).

Opcode **83** now also matches in place: publish `secondaryPosition`
before clearing `position`, and use direct ring Y assignments. The only
change to the linked owner is seven newly matching ordinary bytes.
[Cold delta](../.analysis/anm-update-roi/origin-replay.log) ·
[Remaining ranges](../.analysis/anm-update-roi/origin-projected.log).

Opcodes **81** (restore) and **39** (taken comparison) now match in
place. Publishing the wait flags before computing the resume address
changes the local allocation; sharing the sequential advance in **75**
keeps both tables full and restores the rewind's ESI/EDX reload. The `vm`
view on the world X update preserves its load/add order. The remaining
opcode-63 differences are the order of the resume-address instructions.
[Cold owner and projected residuals](../.analysis/anm-update-roi/wait-rewind-replay.log).

Two layout and register problems dominate the current comparison:

- **Hold layout.** The 100-byte hold group is at candidate `+0x538`,
  not target `+0xEA1`, shifting completion through rewind by 100 B.
  Moving that group in a diagnostic projection accounts for both tables
  and 457/460 field identities; rewind itself has no remaining projected
  byte/field/edge differences. This is not an exact match. Track the hold
  exit through C2's loop compactor rather than moving its source label.
- **Arc entry and registers.** The target enters modes 13/14 at `+0x3030`.
  Its positioned pair-loop window (`+0x31C0..+0x32B9`) has 21 ordinary byte
  differences from the EBX/ESI buffer and color exchange. The stock cursor
  ties those registers and takes ESI. An earlier flags snapshot flips the
  choice but changes the flags test and interpreter stack layout. Staging
  the buffer with the countdown moves its load to the right phase but
  swaps mode/count too and leaves the cursor in ESI. Look for the original
  live range and loop-entry shape, not more buffer-load moves.

The local [ANM resume note](../.analysis/anm-update-roi/resume.md) indexes
retained probes and failed controls. Missing ignored logs after a Git
checkout do not invalidate the documented finding or make a recipe exact.

## Accepted status versus local receipts

`enemy-extension-dispatch` was accepted at `7c4bb7c`: **18,784 B / 838
fields**, complete switch tables and zero differences. The script-first
`AnmResource::CreateVmByScript` remains exact (**364 B / 18 fields**).
The migration replay passed 508 affected exact units in 154 contexts.
The independent `MotherPauseWave` interruption was separately restored;
it is not part of that migration's closure. Do not reopen these owners
on the basis of superseded private candidates.

The latest ANM delta passed **192 affected exact comparisons across 75
contexts** with one cold primary build and receipt-bound private relinks.
[Scoped replay](../.analysis/anm-update-roi/wait-rewind-replay.log).
Only the primary canonical receipt was refreshed; 74 cached contexts
still record older `AnmVmScript.cpp` inputs. Read-only checks
of Dispatch, Card Start and the ANM factory reject stale receipts. This
is a cache condition, not a withdrawal from `config/matches.csv`. If a
fresh strict result is needed, rebuild only the selected context:

```bash
scripts/repo-python scripts/build-match-unit.py --unit UNIT
scripts/repo-python scripts/compare-linked-function.py --unit UNIT
```

For source changes, select affected exact consumers explicitly with
`replay-exact-units.py --unit …`; `--source` selects primary owners only.
Use [the architecture map](ARCHITECTURE.md) for other owners. The ANM-shared
`InterpolateVector` is still a frontier: use `anm-vm-transition-vector3-linked`,
not the older normal-COFF trial.

## Storage and recovery

**Never use `git clean -fdx`.** Preserve `resources/th128.exe`, `.tools/`,
`ghidra-project/`, source drafts, and useful `.analysis/` notes and scripts.
Canonical `build/match-linked/` and `build/match/` products are caches, not
the ledger. Rebuild a missing product from its recipe, not from another
game's prefix or a private variant. Closed ROI binaries, bulk private
replay outputs, and superseded raw tuple dumps have been pruned under
`build/wip/`. The current ANM proof baselines and small reproducible controls
are retained locally; no build or private evidence is carried by Git.
