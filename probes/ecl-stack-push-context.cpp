#include "../src/EclVmRun.hpp"

// The out-of-line owner has no observed incoming calls in the target.
// Exercise the general API; the interpreter only needs untagged calls here.
extern "C" int __stdcall EclPushOperand(th128::EclRunStack *stack, const void *word, char tag)
{
    return stack->Push(word, tag);
}
