#include "ScoreCipher.hpp"

#include <stdlib.h>
#include <string.h>

namespace th128 {

unsigned char *__stdcall EncryptScoreBlocks(unsigned char *data, int size, unsigned char key,
                                       unsigned char step, int block, int limit)
{
    int length = size;
    int tail = size % block < block / 4 ? size % block : 0;
    if (limit <= size)
    {
        length = limit;
    }
    unsigned char *out = data;
    unsigned char *temp = (unsigned char *)malloc(length);
    unsigned char *in = temp;
    if (temp == NULL)
        return data;
    size -= (size & 1) + tail;
    memcpy(temp, data, length);
    while (size > 0 && limit > 0)
    {
        if (size < block)
        {
            block = size;
        }
        unsigned char *end = in + block;
        int i;
        in = end - 1;
        for (i = (block + 1) / 2; i > 0; --i)
        {
            *out = *in ^ key;
            key += step;
            in -= 2;
            ++out;
        }
        in = end - 2;
        for (i = block / 2; i > 0; --i)
        {
            *out = *in ^ key;
            key += step;
            in -= 2;
            ++out;
        }
        size -= block;
        in = end;
        limit -= block;
    }
    free(temp);
    return data;
}

} // namespace th128
