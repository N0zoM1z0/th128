#include "BlockCipher.hpp"

#include <stdlib.h>
#include <string.h>

unsigned char *__stdcall DecryptBlocks(unsigned char *data, int size, unsigned char key,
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
    if (temp != NULL)
    {
        size -= (size & 1) + tail;
        memcpy(temp, data, length);
        while (size > 0 && limit > 0)
        {
            if (size < block)
            {
                block = size;
            }
            unsigned char *end = out + block;
            int i;
            out = end - 1;
            for (i = (block + 1) / 2; i > 0; --i)
            {
                *out = *in ^ key;
                key += step;
                out -= 2;
                ++in;
            }
            out = end - 2;
            for (i = block / 2; i > 0; --i)
            {
                *out = *in ^ key;
                key += step;
                out -= 2;
                ++in;
            }
            size -= block;
            out = end;
            limit -= block;
        }
        free(temp);
    }
    return data;
}
