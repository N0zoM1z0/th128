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
`src/AnmVmScript.cpp`. The cold owner is **13,604 B** with all **460/460**
fields and **116 + 4** table destinations at their target offsets. The
strict comparison still reports **four ordinary byte differences**,
all in opcodes 107 and 93. `transition-step-int` in the same context passes.

```bash
scripts/repo-python scripts/compare-linked-function.py --unit anm-vm-update-frame
```

Preserve the matching wait snapshot (`+0x190..+0x1D9`) and mode-9 ring
(`+0x2D93..+0x301A`). The `vm` view on both copy operands and `this` on
its following integer setter keep the snapshot's scratch registers.
The earlier positioned opcode wins (**113, 60, 94, 67, 84, 101, 83**)
are indexed in the [knowledge base](KNOWLEDGE_BASE.md#the-anm-opcode-plateau-depends-on-c2s-local-register-cursor).

Opcodes **81** (restore) and **39** (taken comparison) now match in
place. Sharing the sequential advance in **75** restores the rewind's
ESI/EDX reload. The `vm` view on the world X update preserves its load/add
order. Assign the resume cursor directly before setting the active flag:
C2 schedules the address add, flag OR, and cursor store in target order.
All 13 changed bytes now match in place, and **63** is clean under the
hold projection.
[Cold delta and projected residuals](../.analysis/anm-update-roi/wait-active-replay.log).

The hold now matches at `+0xEA1..+0xF05` without any projection. Move the
69 dispatch entry together with 81 and 28–39 after the rewind case in
source; moving 69 alone displaces the marker scan. Completion at `+0x53F`
and rewind at `+0xE66` match in place, and the callback epilogue gains the
byte at `+0x32CB`.
[Cold proof](../.analysis/anm-update-roi/wait-dispatch-group-cold-proof.log).

**Preserve the now-matching geometry.** The seed entry, positive count
check and arc loop remain aligned. Reuse the seed's count snapshot for
both segment conversion and the output bound. With `AngleMath.cpp`
visible to LTCG in this link family, that keeps the early count load and
EBX cursor. The ring uses an explicit position base, and VC10 pools its
float-rounded literal with `kTwoPi` at the original target address.
[Cold/warm proof](../.analysis/anm-update-roi/arc-roles-cold-proof.log).

**Remaining: script scratch registers.** Opcode 107's byte mode at
`+0x17D8/+0x17DA` is allocated locally, after 60's. Opcode 93's 32-bit mode
at `+0x1845/+0x1850` is chosen globally, with equal costs for ECX, EDX,
and EBX. A paired local-allocation probe gets all four mode registers
right without changing the call ABI: publish 93's mode before its captured
origin, and bit-copy 107's Y endpoint. The latter replaces the required
x87 transfer with an integer copy, leaving ten different bytes within 107.
Keep it as a diagnostic, not a source fix. Find a natural allocation path
with the target's x87 transfers intact.
[Read-only allocation trace](../.analysis/anm-update-roi/opcode-copy-y-local-trace.log) ·
[Complete diagnostic](../.analysis/anm-update-roi/scale-scroll-local-pair-proof.log).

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
contexts** with a cold primary build and receipt-bound private relinks.
[Scoped replay](../.analysis/anm-update-roi/arc-roles-replay-audit.log) ·
[Frontier peers](../.analysis/anm-update-roi/arc-roles-peers.log).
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
