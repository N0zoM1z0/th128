#include "ScoreCipher.hpp"

#include <stdlib.h>
#include <string.h>

namespace th128 {

unsigned char *__stdcall EncryptScoreBlocks(unsigned char *buf, int size, unsigned char key, unsigned char step, int blockSize, int limit) {
    int copySize = size;
    int rem = size % blockSize;
    rem = (rem >= blockSize / 4) ? 0 : rem;
    if (limit <= size) {
        copySize = limit;
    }
    unsigned char *dst = buf;
    unsigned char *tmp = (unsigned char *)malloc(copySize);
    unsigned char *srcBase = tmp;
    if (tmp == NULL) {
        return buf;
    }
    size -= (size & 1) + rem;
    memcpy(tmp, buf, copySize);
    while (size > 0 && limit > 0) {
        if (size < blockSize) {
            blockSize = size;
        }
        srcBase += blockSize;
        unsigned char *blockEnd = srcBase;
        unsigned char *p = blockEnd - 1;
        int n1 = (blockSize + 1) / 2;
        while (n1 > 0) {
            *dst = (unsigned char)(*p ^ key);
            key += step;
            p -= 2;
            ++dst;
            --n1;
        }
        p = blockEnd - 2;
        int n2 = blockSize / 2;
        while (n2 > 0) {
            *dst = (unsigned char)(*p ^ key);
            key += step;
            p -= 2;
            ++dst;
            --n2;
        }
        limit -= blockSize;
        size -= blockSize;
    }
    free(tmp);
    return buf;
}

} // namespace th128
