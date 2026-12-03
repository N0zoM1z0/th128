#include "AsciiStartup.hpp"

namespace th128 {
AsciiStartup *CreateAsciiStartup()
{
    AsciiStartup *ascii = new AsciiStartup();
    if (ascii->Initialize() != 0) {
        delete ascii;
        return 0;
    }
    return ascii;
}
}
