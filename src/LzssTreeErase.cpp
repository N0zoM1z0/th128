#include "LzssTreeErase.hpp"
#include "LzssStreamHelpers.hpp"
#include "PbgWave.hpp"

void __fastcall LsLzssDeleteNode(int node) {
    if (g_LsTree[node].parent == 0)
        return;
    if (g_LsTree[node].right == 0) {
        LsLzssContractNode(node, g_LsTree[node].left);
    } else if (g_LsTree[node].left == 0) {
        LsLzssContractNode(node, g_LsTree[node].right);
    } else {
        int next = LsLzssFindNextNode(node);
        LsLzssDeleteNode(next);
        th128::PbwLzssReplaceNode(node, next);
    }
}
