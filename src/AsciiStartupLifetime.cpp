#include "AsciiStartup.hpp"
#include "AnmManager.hpp"
#include <stdlib.h>

namespace th128 {
AsciiStartup *g_AsciiStartup;

AsciiOwnedVm::~AsciiOwnedVm()
{
    if (extraData != 0) {
        free(extraData);
    }
    extraData = 0;
}

AsciiStartup::~AsciiStartup()
{
    g_Chain->Cut(calc);
    g_Chain->Cut(draw0);
    g_Chain->Cut(draw1);
    g_Chain->Cut(draw2);
    g_AnmManager->ReleaseAnm(2);
    g_AnmManager->ReleaseAnm(0);
    g_AsciiStartup = 0;
}
}
