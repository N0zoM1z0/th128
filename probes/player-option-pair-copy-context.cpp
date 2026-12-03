#include "../src/PlayerOptionPairCopy.hpp"

using th128::PlayerOptionPairCopy;

extern "C" void __stdcall PlayerOptionMathProbe(PlayerOptionPairCopy &dst, const PlayerOptionPairCopy &a,
    const PlayerOptionPairCopy &b, int factor, PlayerOptionPairCopy *results)
{
    const PlayerOptionPairCopy assigned = dst = a;
    const PlayerOptionPairCopy accumulated = dst += b;
    const PlayerOptionPairCopy difference = a - b;
    const PlayerOptionPairCopy scaled = b * factor;
    const PlayerOptionPairCopy unscaled = a.UnscalePercent();
    const PlayerOptionPairCopy sum = a + b;

    results[0].x = assigned.x;
    results[0].y = assigned.y;
    results[1].x = accumulated.x;
    results[1].y = accumulated.y;
    results[2].x = difference.x;
    results[2].y = difference.y;
    results[3].x = scaled.x;
    results[3].y = scaled.y;
    results[4].x = unscaled.x;
    results[4].y = unscaled.y;
    results[5].x = sum.x;
    results[5].y = sum.y;
}
