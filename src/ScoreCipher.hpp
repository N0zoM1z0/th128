#pragma once

namespace th128 {

unsigned char *__stdcall EncryptScoreBlocks(unsigned char *data, int size,
    unsigned char key, unsigned char step, int blockSize, int limit);

} // namespace th128
