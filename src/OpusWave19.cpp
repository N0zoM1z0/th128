#include "OpusWave19.hpp"

namespace th128 {

int Ow19DrawOwner::RegisterDraw() {
    drawElem = g_Chain->CreateAndRegisterDrawImmediate(Ow19OwnerDraw, this, 0x43);
    return 0;
}

namespace {
inline void Ow19ResetTimer(ZunTimer &timer) {
    timer.Initialize();
    timer.currentF = 0.0f;
    timer.current = 0;
    timer.previous = -1;
}
}

int Ow19TimedPair::Register() {
    calcElem = g_Chain->CreateAndRegisterCalc(Ow19PairCalc, this, 9);
    drawElem = g_Chain->CreateAndRegisterDraw(Ow19PairDraw, this, 0x42);
    Ow19ResetTimer(timerA);
    Ow19ResetTimer(timerB);
    return 0;
}


int Ow19ReleaseFrontAnm() {
    g_AnmManager->ReleaseAnm(5);
    return 0;
}

int Ow19ReleaseBulletAnm() {
    g_AnmManager->ReleaseAnm(6);
    return 0;
}

void Ow19ReleaseSlot1Anm() {
    g_AnmManager->ReleaseAnm(1);
}

int Ow19ReleaseStageAnms() {
    g_AnmManager->ReleaseAnm(5);
    g_AnmManager->ReleaseAnm(6);
    return 0;
}

// 0x00436EB0: chain draw callback registered by Ow19TimedPair::Register.
int __fastcall Ow19PairDraw(void *arg)
{
    return Ow19DrawTimedPair(arg);
}

} // namespace th128
