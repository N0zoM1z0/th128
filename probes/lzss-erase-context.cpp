#include "LzssTreeErase.hpp"
#include "LzssStreamHelpers.hpp"

extern "C" int __stdcall LzssEraseProbe(int node, int replacement) {
    LsLzssDeleteNode(node);
    LsLzssContractNode(node, replacement);
    LsLzssReplaceNode(node, replacement);
    return LsLzssFindNextNode(node);
}
