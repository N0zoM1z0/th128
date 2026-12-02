#include "ScorePersistence.hpp"

#include "FileSystem.hpp"
#include "GameErrorContext.hpp"
#include "MotherShutdown.hpp"
#include "ReplayScoreWave.hpp"
#include "ScoreCipher.hpp"

#include <direct.h>
#include <stdlib.h>
#include <string.h>

namespace th128 {
namespace {

// Save-side physical views; offsets and complete block sizes are target-observed.
struct ScoreHeaderView {
    unsigned int magic0;
    unsigned int fileSize4;
    unsigned short version8;
    unsigned short reservedA;
    unsigned int fieldC;
    unsigned int compSize10;
    unsigned int uncompSize14;
};

struct ScoreRouteView {
    unsigned short magic0;
    unsigned short pad2;
    unsigned int checksum4;
    unsigned int field8;
    unsigned int routeIdxC;
    unsigned char data10[0x66c - 0x10];
};

struct ScoreStatusView {
    unsigned int magic0;
    unsigned int checksum4;
    unsigned char data8[0x42c - 8];
};

struct ScoreCardView {
    unsigned int magic0;
    unsigned int checksum4;
    unsigned char data8[0x947c - 8];
};

struct ScoreFileView {
    ScoreHeaderView *header0;          // +0x00
    void *decodedData4;               // +0x04
    ScoreRouteView routes8[8];         // +0x08 (8 * 0x66c = 0x3360 -> +0x3368)
    ScoreStatusView status3368;        // +0x3368 (0x42c -> +0x3794)
    ScoreCardView spells3794;          // +0x3794 (0x947c)
};

} // namespace

int SaveMotherScores() {
    ScoreFileView *sf = reinterpret_cast<ScoreFileView *>(g_MotherScoreState);
    if (sf->header0 == NULL) {
        return -1;
    }
    unsigned char *buf = (unsigned char *)malloc(0x200000);
    *(ScoreHeaderView *)buf = *sf->header0;
    unsigned int outPos = 0x18;
    unsigned char *dst = buf + 0x18;

    for (unsigned int i = 0; i < 8; ++i) {
        if (sf->routes8[i].magic0 == 0x5243) {
            sf->routes8[i].routeIdxC = i;
            unsigned int sum = 0;
            unsigned char *p = (unsigned char *)&sf->routes8[i] + 8;
            for (int j = 0; j < 0x664; ++j) {
                sum += p[j];
            }
            sf->routes8[i].checksum4 = sum;
            memcpy(dst, &sf->routes8[i], sizeof(ScoreRouteView));
            dst += sizeof(ScoreRouteView);
            outPos += sizeof(ScoreRouteView);
        }
    }

    {
        unsigned int sum = 0;
        unsigned char *p = (unsigned char *)&sf->spells3794 + 8;
        for (int j = 0; j < 0x9474; ++j) {
            sum += p[j];
        }
        sf->spells3794.checksum4 = sum;
        memcpy(buf + outPos, &sf->spells3794, sizeof(ScoreCardView));
        outPos += sizeof(ScoreCardView);
    }

    {
        unsigned int sum = 0;
        unsigned char *p = (unsigned char *)&sf->status3368 + 8;
        for (int j = 0; j < 0x424; ++j) {
            sum += p[j];
        }
        sf->status3368.checksum4 = sum;
        memcpy(buf + outPos, &sf->status3368, sizeof(ScoreStatusView));
        outPos += sizeof(ScoreStatusView);
    }

    sf->header0->uncompSize14 = outPos - 0x18;
    unsigned char *comp = CompressScoreData(buf + 0x18, sf->header0->uncompSize14, &sf->header0->compSize10);
    sf->header0->fileSize4 = sf->header0->compSize10 + 0x18;
    EncryptScoreBlocks(comp, sf->header0->compSize10, 0xac, 0x35, 0x10, sf->header0->compSize10);

    _chdir(g_RswAppDataDir);
    if (FileSystem::OpenWriteStream("scoreth128.dat") != 0) {
        g_GameErrorContext.Fatal("error : \x83\x58\x83\x52\x83\x41\x83\x74\x83\x40\x83\x43\x83\x8b\x82\xaa\x8f\x91\x82\xab\x8d\x9e\x82\xdf\x82\xc8\x82\xa2\n");
        if (comp != NULL) {
            free(comp);
        }
        free(buf);
        return -1;
    }

    FileSystem::WriteStream(sf->header0, 0x18);
    FileSystem::WriteStream(comp, sf->header0->compSize10);
    FileSystem::CloseStream();

    if (comp != NULL) {
        free(comp);
    }
    _chdir(g_RswGameDir);
    free(buf);
    return 0;
}

} // namespace th128
