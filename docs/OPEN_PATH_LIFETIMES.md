# OpenPath lifetime experiments

These are private experiments for TH128 JP v1.00a / VC10 RTM, not current
acceptance evidence. The 442/445B OpenPath model was the preferred shared-exit
candidate in this comparison. Recompiling its primary with consistent
archive declarations reproduced all 34 resolved address fields and 243
normalized byte differences. This is a complete PDB contribution diagnostic,
not an exact claim. See the [knowledge entry](KNOWLEDGE_BASE.md#openpath-shared-exits-reduce-the-complete-candidate-to-442b-2026-12-02)
for its target review and the remaining ESI/EDI roles.

A later path-dataflow trial assigned both `strrchr` results back to the path
parameter, retaining a separate original path for both fallback cases. It
produced 446/445B with 375 differences and no unresolved fields. Its first
path load uses EAX rather than the target's ESI; the normalized path is stored
back to the parameter. The extra byte does not represent a nearly exact body.
The existing unchanged-input/two-local basename form remains preferable.

Both results used the original per-TU profiles and frozen genuine support
objects. The experiment wrote its source, input hashes, field observations
and full diff under `.analysis/open-path-natural/`. Those files were never
tracked and have since been removed; they are not required to resume. The 442 B model was a private control, not
the maintained `src/FileSystem.cpp`. For the current Music Room call ABI and
fresh target review, see the [knowledge entry](KNOWLEDGE_BASE.md#the-three-leaf-clamp-recovers-the-music-rooms-first-seven-calls-but-shifts-the-rest).

Earlier screening trials in this continuation used a temporary archive header
with an extra inline member in only some TUs. Those trials are not qualified
source-family comparisons and should not support a member-visibility or
pointer-type conclusion. The scratch header was named `unused-member-PbgArchive.hpp`; it is not a
maintained declaration.
Only the two consistent-declaration replays above are used here. A further
member hypothesis must supply the same class definition to every affected TU.
