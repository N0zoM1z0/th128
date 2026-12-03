#include "ReplayDataHeader.hpp"
#include <string.h>

namespace th128 {

ReplayDataHeader::ReplayDataHeader()
{
    settings.ResetDefaults();
    memset(this, 0, sizeof(*this));
}

} // namespace th128
