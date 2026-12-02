#include "ScorePersistence.hpp"
#include "LzssStreamHelpers.hpp"
#include "LzssTreeErase.hpp"
#include "BigZeroCall2.hpp"
#include <stdlib.h>

#define LZSS_OFFSET_BITS 13
#define LZSS_LENGTH_BITS 4
#define LZSS_DICTSIZE (1 << LZSS_OFFSET_BITS)
#define LZSS_BREAKEVEN 3
#define LZSS_LOOKAHEAD_MAX ((1 << LZSS_LENGTH_BITS) + LZSS_BREAKEVEN - 1)
#define LZSS_DICTSIZE_MASK (LZSS_DICTSIZE - 1)
#define LZSS_DICTPOS_MOD(pos, amount) (((pos) + (amount)) & LZSS_DICTSIZE_MASK)

#define ENCODE_ADVANCE_WRITE_HEAD \
    outputBitMask >>= 1; \
    if (outputBitMask == 0) \
    { \
        *outputCursor++ = (unsigned char)outputBits; \
        outputBits = 0; \
        outputBitMask = 0x80; \
    }

#define ENCODE_PACK_BIT(bit) \
    if (bit) \
        outputBits |= outputBitMask; \
    ENCODE_ADVANCE_WRITE_HEAD;

#define ENCODE_PACK_BITS(bitCount, writeOneIf) \
    bitfieldMask = 1 << ((bitCount) - 1); \
    while (bitfieldMask != 0) \
    { \
        if (writeOneIf) \
            outputBits |= outputBitMask; \
        ENCODE_ADVANCE_WRITE_HEAD; \
        bitfieldMask >>= 1; \
    }

namespace th128 {

unsigned char *__stdcall CompressScoreData(const unsigned char *input, int inputSize,
                                      unsigned int *outputSize)
{
    unsigned char outputBitMask = 0x80;
    unsigned int outputBits = 0;
    unsigned char *output = (unsigned char *)malloc(inputSize * 2);
    if (output == NULL)
        return NULL;

    const unsigned char *inputCursor = input;
    unsigned char *outputCursor = output;
    *outputSize = 0;
    LsLzssInitTree();

    unsigned int dictionaryHead = 1;
    int i;
    int dictionaryValue;
    for (i = 0; i < LZSS_LOOKAHEAD_MAX; i++)
    {
        if (inputCursor - input >= inputSize)
            dictionaryValue = -1;
        else
            dictionaryValue = *inputCursor++;

        if (dictionaryValue == -1)
            break;
        g_LsRingBuf[dictionaryHead + i] = (unsigned char)dictionaryValue;
    }

    int maxMatchLength = i;
    g_LsTree[0x2000].right = dictionaryHead;
    g_LsTree[dictionaryHead].parent = 0x2000;
    g_LsTree[dictionaryHead].right = 0;
    g_LsTree[dictionaryHead].left = 0;
    int matchLength = 0;
    int matchOffset = 0;
    unsigned int bitfieldMask;

    while (maxMatchLength > 0)
    {
        if (matchLength > maxMatchLength)
            matchLength = maxMatchLength;

        int bytesToCopyToDictionary;
        if (matchLength <= 2)
        {
            bytesToCopyToDictionary = 1;
            ENCODE_PACK_BIT(1);
            ENCODE_PACK_BITS(8,
                             (bitfieldMask & g_LsRingBuf[dictionaryHead]) != 0);
        }
        else
        {
            ENCODE_PACK_BIT(0);
            ENCODE_PACK_BITS(LZSS_OFFSET_BITS,
                             (bitfieldMask & matchOffset) != 0);
            ENCODE_PACK_BITS(LZSS_LENGTH_BITS,
                             (bitfieldMask & (matchLength - LZSS_BREAKEVEN)) != 0);
            bytesToCopyToDictionary = matchLength;
        }

        for (i = 0; i < bytesToCopyToDictionary; i++)
        {
            LsLzssDeleteNode(LZSS_DICTPOS_MOD(dictionaryHead, LZSS_LOOKAHEAD_MAX));

            if (inputCursor - input >= inputSize)
                dictionaryValue = -1;
            else
                dictionaryValue = *inputCursor++;

            if (dictionaryValue == -1)
                maxMatchLength--;
            else
                g_LsRingBuf[
                    LZSS_DICTPOS_MOD(dictionaryHead, LZSS_LOOKAHEAD_MAX)] =
                    (unsigned char)dictionaryValue;

            dictionaryHead = LZSS_DICTPOS_MOD(dictionaryHead, 1);
            if (maxMatchLength != 0)
                matchLength = Bz2LzssAddString(dictionaryHead, &matchOffset);
        }
    }

    ENCODE_PACK_BIT(0);
    ENCODE_PACK_BITS(LZSS_OFFSET_BITS, false);

    *outputSize = (int)(outputCursor - output);
    return output;
}

} // namespace th128

#undef ENCODE_PACK_BITS
#undef ENCODE_PACK_BIT
#undef ENCODE_ADVANCE_WRITE_HEAD
#undef LZSS_DICTPOS_MOD
#undef LZSS_DICTSIZE_MASK
#undef LZSS_LOOKAHEAD_MAX
#undef LZSS_BREAKEVEN
#undef LZSS_DICTSIZE
#undef LZSS_LENGTH_BITS
#undef LZSS_OFFSET_BITS
