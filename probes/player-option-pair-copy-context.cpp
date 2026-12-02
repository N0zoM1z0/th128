#include "../src/PlayerOptionPairCopy.hpp"
extern "C" void __stdcall PlayerOptionPairCopyProbe(
    th128::PlayerOptionPairCopy *a, th128::PlayerOptionPairCopy *b,
    const th128::PlayerOptionPairCopy *sourceA, const th128::PlayerOptionPairCopy *sourceB,
    th128::PlayerOptionPairCopy *outA, th128::PlayerOptionPairCopy *outB)
{
    th128::PlayerOptionPairCopy first = (*a = *sourceA);
    th128::PlayerOptionPairCopy second = (*b = *sourceB);
    outA->x = first.x;
    outA->y = first.y;
    outB->x = second.x;
    outB->y = second.y;
}
