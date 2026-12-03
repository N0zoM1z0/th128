#include "MediumCleanWave.hpp"

#include <new>

namespace th128 {

void DestroySoundTest()
{
    McwSoundTest *test = g_McwSoundTest;
    if (test != NULL)
    {
        test->~McwSoundTest();
        ::operator delete(test);
    }
}

} // namespace th128
