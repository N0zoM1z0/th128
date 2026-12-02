#include "LzssTreeErase.hpp"
#include "LzssStreamHelpers.hpp"
#include "PbgWave.hpp"

extern "C" int __stdcall LzssEraseProbe(int node, int replacement) {
    LsLzssDeleteNode(node);
    LsLzssContractNode(node, replacement);
    th128::PbwLzssReplaceNode(node, replacement);
    return LsLzssFindNextNode(node);
}
