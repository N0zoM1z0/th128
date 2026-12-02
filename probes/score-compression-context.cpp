#include "ScorePersistence.hpp"
#include "BigZeroCall2.hpp"

extern "C" int __stdcall ScoreCompressionProbe(const unsigned char *data, int size,
    unsigned int *packedSize, unsigned char **packed, int node, int *match) {
    *packed = th128::CompressScoreData(data, size, packedSize);
    return Bz2LzssAddString(node, match);
}
