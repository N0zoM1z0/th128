#pragma once

#include "Chain.hpp"
#include "ThreadInf.hpp"
#include <stdlib.h>

namespace th128 {

struct MotherVmStorage {
    unsigned char unknown000[0x4AC];
    void *extraData;
    unsigned char unknown4B0[0x38];

    ~MotherVmStorage() {
        if (extraData != NULL)
            free(extraData);
        extraData = NULL;
    }
};

struct MotherScoreState {
    void *fileData;
    void *decodedData;

    ~MotherScoreState() {
        if (fileData != NULL) {
            free(fileData);
            fileData = NULL;
        }
        if (decodedData != NULL) {
            free(decodedData);
            decodedData = NULL;
        }
    }
};

struct MotherTextState;

struct MotherLifecycle {
    unsigned char unknown00[8];
    ChainElem *calcElem;
    ChainElem *drawElem;
    ThreadInf thread;
    unsigned char unknown2C[4];
    MotherVmStorage vm;
    unsigned char unknown518[0x14];

    ~MotherLifecycle();
};

extern MotherLifecycle *g_MotherLifecycle;
extern MotherTextState *g_MotherTextState;
extern MotherScoreState *g_MotherScoreState;
void __stdcall DestroyMotherTextState(MotherTextState *state);
int SaveMotherScores();

} // namespace th128
