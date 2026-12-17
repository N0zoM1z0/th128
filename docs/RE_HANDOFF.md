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

## Next ROI frontier: ECL Run

After `anm-vm-update-frame`, the largest reviewed, source-present authored
owner still open is `ecl-run-main`: `th128::EclRunContext::Run` at
`0x0046E100`, 7,453 B, in `src/EclVmRun.cpp`. Keep the maintained
`probes/ecl-run-caller-context.cpp` link family; do not transfer the old
probe patch. Start by checking its current receipt and full comparison:

```bash
scripts/repo-python scripts/compare-linked-function.py --unit ecl-run-main
```

The current **7,141 B** contribution still fails the extent check. Resolve
local alignment in the real caller context and keep the 42, 54 and 61 push
families distinct. The [best-positioned private probe](KNOWLEDGE_BASE.md#three-float-comparisons-position-the-ecl-run-suffix)
uses an extra caller and positions **177/180 fields** and **63/64 DWORD
entries**. Compare it to the [separate 61 push control](KNOWLEDGE_BASE.md#a-separate-product-publisher-keeps-opcode-61s-own-push):
retain the 60/62/64 result flow while making opcode 59 enter 54 instead
of owning 61's push. The real caller still gives inherited alignment.
The maintained
[opcode 92 operand reuse](KNOWLEDGE_BASE.md#reusing-opcode-92s-decoded-pair-fixes-six-stack-layouts)
passes all 31 scoped exact consumers.

## ANM Update: exact

`AnmVm::Update` at `0x00459D90` is exact in its pinned VC10 RTM `/GL`
context: **13,604 B**, **460 fields**, **116 + 4** table entries, zero
differences. Opcode 107 copies the packed mode byte in each duration arm;
93 captures the origin before publishing mode. The `vm` references keep
the original X/Z world-offset loads and global addends. Preserve the
specialized direct calls and the positioned wait and strip paths.
[Strict comparison](../.analysis/anm-update-roi/opcode-exact-strict.log) ·
[Matching shapes and retained alternatives](KNOWLEDGE_BASE.md#the-complete-anm-update-matches-with-byte-mode-decoding-in-the-duration-arms).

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
[Scoped replay](../.analysis/anm-update-roi/opcode-exact-replay-audit.log) ·
[Frontier peers](../.analysis/anm-update-roi/opcode-exact-peers.log).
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
