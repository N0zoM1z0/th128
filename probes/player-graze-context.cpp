#include "../src/PlayerGraze.hpp"
extern "C" void __stdcall PlayerGrazeProbe(const CoreFloat3 *position) {
    th128::RegisterPlayerGraze(position);
}
