#include "OpusWave16.hpp"

namespace th128 {

unsigned int __stdcall Ow16RandBelow(Rng *rng, unsigned int n) {
    return rng->GetU32() % n;
}

float Ow16RandAngle() {
    return (float)(Ow16RandSigned() * (double)3.1415927f);
}

int __fastcall Ow16RandomizeSpin(void *owner, Ow16Spinner *spinner, int arg) {
    spinner->spin = Ow16RandSigned() * 0.002f;
    return 0;
}

} // namespace th128
