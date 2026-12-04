# OpenPath lifetime experiments

These are private experiments for TH128 JP v1.00a / VC10 RTM, not current
acceptance evidence. The 442/445B OpenPath model was the preferred shared-exit
candidate in this comparison. Recompiling its primary with consistent
archive declarations reproduced all 34 resolved address fields and 243
normalized byte differences. This is a complete PDB contribution diagnostic,
not an exact claim. See the [knowledge entry](KNOWLEDGE_BASE.md#openpath-shared-exits-reduce-the-complete-candidate-to-442b-2026-12-02)
for its target review and the remaining ESI/EDI roles.

A new path-dataflow trial assigns both `strrchr` results back to the path
parameter, retaining a separate original path for both fallback cases. It
produces 446/445B with 375 differences and no unresolved fields. Its first
path load uses EAX rather than the target's ESI; the normalized path is stored
back to the parameter. The extra byte does not represent a nearly exact body.
The existing unchanged-input/two-local basename form remains preferable.

Both results use the original per-TU profiles and frozen genuine support
objects. Source, input hashes, complete field observations and the full diff
are retained under `.analysis/open-path-natural/` as `path-dataflow.cpp`,
`path-dataflow-consistent-{inputs,observations}.json`,
`path-dataflow-consistent-diff.txt` and `restored-442-{inputs,observations}.json`.
At the end of this trial the private working files were restored to the
442B model. Check the [handoff](RE_HANDOFF.md#storage-and-recovery) before
assuming that its generated outputs are still present.

Earlier screening trials in this continuation used a temporary archive header
with an extra inline member in only some TUs. Those trials are not qualified
source-family comparisons and should not support a member-visibility or
pointer-type conclusion. The temporary header is retained as
`unused-member-PbgArchive.hpp` and no longer shadows maintained declarations.
Only the two consistent-declaration replays above are used here. A further
member hypothesis must supply the same class definition to every affected TU.
