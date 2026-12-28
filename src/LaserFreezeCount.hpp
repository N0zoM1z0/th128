#pragma once

#include "OpusWave20.hpp"
#include "ZunMath.hpp"
#include "ZunTimer.hpp"

namespace th128 {

// Virtual slot 10 of the line, curve and infinite lasers: count the sample
// points inside a rotated box, add them to the laser manager's count and report
// whether one of them also touches the boss.
struct LaserFreezeView {
    unsigned char unknown004[0x3C - 4];
    ZunTimer timer;                             // +0x3C
    ZunVec3 position;                           // +0x50
    unsigned char unknown05C[0x68 - 0x5C];
    float angle;                                // +0x68
    float length;                               // +0x6C
    float width;                                // +0x70
    float speed;                                // +0x74
    float trimmed;                              // +0x78
    unsigned char finished;                     // +0x7C
    unsigned char unknown07D[0x5B4 - 0x7D];
    int protectedFrames;                        // +0x5B4
};

struct LaserLineFreeze : LaserFreezeView {
    virtual int CountInBox(const ZunVec3 *center, const ZunVec3 *extent, float angle,
        int unused, int skipProtected, int *bossTouched);      // 0x0042C870
};

struct LaserInfiniteFreeze : LaserFreezeView {
    virtual int CountInBox(const ZunVec3 *center, const ZunVec3 *extent, float angle,
        int unused, int skipProtected, int *bossTouched);      // 0x0042E200
};

struct LaserCurveSample {
    ZunVec3 position;
    ZunVec3 velocity;
    float angle;
    float speed;
};

struct LaserCurveFreeze : LaserFreezeView {
    unsigned char unknown5B8[0x5E0 - 0x5B8];
    int sampleCount;                            // +0x5E0
    unsigned char unknown5E4[0x12E4 - 0x5E4];
    LaserCurveSample *samples;                            // +0x12E4

    virtual int CountInBox(const ZunVec3 *center, const ZunVec3 *extent, float angle,
        int unused, int skipProtected, int *bossTouched);      // 0x00431800
};

// Slots 8 and 9 of the curve laser cancel the samples inside a box or circle and
// keep one surviving run of samples.
// The spawn packet kept at +0x5C0 starts the surviving pieces; its curveParameter
// (+0x5E0) is the sample count.
struct LaserCurveCancel : LaserFreezeView {
    unsigned char unknown5B8[0x5C0 - 0x5B8];
    Ow20CurveState state;                       // +0x5C0
    unsigned char unknown914[0x12E4 - 0x914];
    LaserCurveSample *samples;                  // +0x12E4
    void *vertices;                             // +0x12E8
    Ow20CurveInterval intervals;                // +0x12EC

    virtual int CancelInBox(const ZunVec3 *center, const ZunVec3 *extent, float angle,
        int unused, int skipProtected);                         // 0x004313D0
    virtual int CancelInCircle(const ZunVec3 *center, float radius, int unused,
        int skipProtected);                                     // 0x00431AF0
};

// Slots 8 and 9 of the line and infinite lasers cut the canceled stretches out
// and respawn what is left as line lasers.
struct LaserInfiniteCancel : LaserFreezeView {
    int shape;                                  // +0x5B8, picks the cancel effect
    unsigned char unknown5BC[0x5E0 - 0x5BC];
    float fullLength;                           // +0x5E0
    unsigned char unknown5E4[0x610 - 0x5E4];
    int type;                                   // +0x610
    int color;                                  // +0x614
    unsigned int spawnFlags;                    // +0x618

    void FillRemainder(EnemyLaserLinePacket &shot, const ZunVec3 &origin,
        const ZunVec3 &step, float skipped);

    virtual int CancelInBox(const ZunVec3 *center, const ZunVec3 *extent, float angle,
        int unused, int skipProtected);                         // 0x0042DBA0
    virtual int CancelInCircle(const ZunVec3 *center, float radius, int unused,
        int skipProtected);                                     // 0x0042E670
};

struct LaserLineCancel : LaserFreezeView {
    int shape;                                  // +0x5B8, picks the cancel effect
    unsigned char unknown5BC[0x5C0 - 0x5BC];
    EnemyLaserLinePacket shot;                  // +0x5C0

    bool CutLeading(const ZunVec3 &step, float leading);

    virtual int CancelInBox(const ZunVec3 *center, const ZunVec3 *extent, float angle,
        int unused, int skipProtected);                         // 0x0042C180
    virtual int CancelInCircle(const ZunVec3 *center, float radius, int unused,
        int skipProtected);                                     // 0x0042CD90
};
}
