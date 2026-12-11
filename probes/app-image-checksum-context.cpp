#include "../src/AppImageChecksum.hpp"

namespace th128 {
int LoadSupervisorDataArchive();
}

// Keep the real filesystem path selector live: the checksum opens the
// executable, while the data archive loader looks up its internal version file.
extern "C" int __stdcall AppImageChecksumProbe()
{
    const int checksum = th128::ReadAppImageChecksum();
    return checksum + th128::LoadSupervisorDataArchive();
}
