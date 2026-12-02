#include "ScorePersistence.hpp"
#include "LzssStreamHelpers.hpp"
#include "LzssTreeErase.hpp"
#include "BigZeroCall2.hpp"
#include <stdlib.h>
#include <stdio.h>

namespace th128 {
namespace {
inline int ReadScoreByte(const unsigned char *start, int size, const unsigned char *&cursor) {
    if (cursor - start >= size)
        return EOF;
    return *cursor++;
}
inline void WriteScoreBit(int value, unsigned char *&cursor, int &cached, unsigned char &mask) {
    if (value)
        cached |= mask;
    mask >>= 1;
    if (mask == 0) {
        *cursor++ = (unsigned char)cached;
        cached = 0;
        mask = 0x80;
    }
}
// Evaluate the source expression for each emitted bit, as the target does.
#define WriteScoreBits(first, value, cursor, cached, mask) \
    do { \
        unsigned int scoreBit = (first); \
        while (scoreBit != 0) { \
            WriteScoreBit((value) & scoreBit, cursor, cached, mask); \
            scoreBit >>= 1; \
        } \
    } while (0)

}

unsigned char *__stdcall CompressScoreData(const unsigned char *data, int size,
                                          unsigned int *packedSize) {
    unsigned char mask = 0x80;
    int cached = 0;
    unsigned char *packed = (unsigned char *)malloc(size * 2);
    if (packed == NULL)
        return NULL;
    unsigned char *out = packed;
    const unsigned char *in = data;
    *packedSize = 0;
    LsLzssInitTree();
    int buffered;
    int position = 1;
    for (buffered = 0; buffered < 18; ++buffered) {
        int value = ReadScoreByte(data, size, in);
        if (value == EOF)
            break;
        g_LsRingBuf[buffered + 1] = (unsigned char)value;
    }
    int available = buffered;
    g_LsTree[0x2000].right = 1;
    g_LsTree[1].parent = 0x2000;
    g_LsTree[1].right = 0;
    g_LsTree[1].left = 0;
    int matchLength = 0;
    int matchPosition = 0;
    while (available > 0) {
        if (matchLength > available)
            matchLength = available;
        int count;
        if (matchLength <= 2) {
            WriteScoreBit(1, out, cached, mask);
            WriteScoreBits(0x80, g_LsRingBuf[position], out, cached, mask);
            count = 1;
        } else {
            WriteScoreBit(0, out, cached, mask);
            WriteScoreBits(0x1000, matchPosition, out, cached, mask);
            WriteScoreBits(8, matchLength - 3, out, cached, mask);
            count = matchLength;
        }
        if (count > 0) {
            do {
                int next = (position + 18) & 0x1FFF;
                LsLzssDeleteNode(next);
                int value = ReadScoreByte(data, size, in);
                if (value == EOF)
                    --available;
                else
                    g_LsRingBuf[next] = (unsigned char)value;
                position = (position + 1) & 0x1FFF;
                if (available != 0)
                    matchLength = Bz2LzssAddString(position, &matchPosition);
            } while (--count != 0);
        }
    }
    WriteScoreBit(0, out, cached, mask);
    WriteScoreBits(0x1000, 0, out, cached, mask);
    *packedSize = out - packed;
    return packed;
}
#undef WriteScoreBits
} // namespace th128
