#pragma once

#include "LowFpuWaveB.hpp"
#include "EnemyExtension.hpp"
#include "AnmVm.hpp"
#include <string.h>

namespace th128 {

// Zero-initialised per-type laser state block (0x354 bytes at +0x5C0).
struct Ow20LaserState {
    unsigned char data[0x354];

    Ow20LaserState() { memset(this, 0, sizeof(*this)); }
};

struct Ow20InfiniteState {
    unsigned char unknown00[0x2C];
    float speed;
    unsigned char unknown30[0x374 - 0x30];

    Ow20InfiniteState() {
        memset(this, 0, sizeof(*this));
        speed = 8.0f;
    }
};

struct Ow20AnmVm {
    unsigned char raw[0x4E8];

    Ow20AnmVm(); // 0x004031A0
};

// ---- 0x0042A5A0 / 0x0042A5E0 / 0x0042A500: laser subclass constructors ----
struct Ow20LaserOneVm : LfbLaserBase {
    Ow20LaserState state;   // +0x5C0
    Ow20AnmVm vm0;          // +0x914
    float previousWidth;   // +0xDFC
    float stripLengths[512]; // +0xE00
    float stripOffsets[512]; // +0x1600

    Ow20LaserOneVm();
    virtual void Slot00(float distance, float *point);
    virtual void Slot01();
    virtual void Slot02(int argument);
    virtual int Slot03(const void *packet);
};
struct Ow20CurveSample {
    ZunVec3 position;
    ZunVec3 velocity;
    float angle;
    float speed;
};
typedef char Ow20CurveSampleSize[sizeof(Ow20CurveSample) == 0x20 ? 1 : -1];

struct Ow20CurveInterval {
    Ow20CurveInterval *next, *previous;
    float start, end;
    int motion;
    ZunVec3 direction, origin;
    float angle, speed, acceleration, accelerationAngle;

    void Sample(ZunVec3 *out, float *sampleSpeed, float *sampleAngle, float time) const;
    void SampleAt(ZunVec3 *point, float *speed, float *angle, const ZunVec3 *previous, float previousSpeed, float previousAngle, float time, int havePrevious) const;
    void SampleFromPrevious(const ZunVec3 *previous, ZunVec3 *out, float *sampleSpeed,
        float *sampleAngle, float previousSpeed, float previousAngle, float time) const;
};
typedef char Ow20CurveIntervalSize[sizeof(Ow20CurveInterval) == 0x3C ? 1 : -1];

struct Ow20CurveState : EnemyLaserCurvePacket {
    Ow20CurveState() { memset(this, 0, sizeof(*this)); }

    const Ow20CurveInterval *BorrowedIntervals() const {
        return reinterpret_cast<const Ow20CurveInterval *>(unknown34C);
    }
    void ClearBorrowedIntervals() { unknown34C = 0; }
    float InitialTime() const {
        return initialTime;
    }
};

struct Ow20LaserTwoVm : LfbLaserBase {
    Ow20CurveState state;   // +0x5C0
    AnmVm vm0;             // +0x914
    AnmVm vm1;             // +0xDFC
    Ow20CurveSample *samples; // +0x12E4
    void *vertices;            // +0x12E8
    Ow20CurveInterval intervals; // +0x12EC

    Ow20LaserTwoVm();
    virtual void Slot00(float distance, float *point);
    virtual void Slot01();
    virtual int Slot03(const void *packet);
    virtual int Slot04();
    virtual int Slot05();
};
struct Ow20LaserThreeVm : LfbLaserBase {
    Ow20LaserState state;   // +0x5C0
    Ow20AnmVm vm0;          // +0x914
    Ow20AnmVm vm1;          // +0xDFC
    Ow20AnmVm vm2;          // +0x12E4

    Ow20LaserThreeVm();
    virtual void Slot00(float distance, float *point);
    virtual void Slot01();
    virtual int Slot03(const void *packet);
    virtual int Slot04();
    virtual int Slot05();
    virtual int Slot06();
    virtual int Slot07(int unused, int skipProtected);
    virtual int CancelInBox(const ZunVec3 *center, const ZunVec3 *extent,
        float angle, int unused, int skipProtected); // Slot 8 (0x004A2C3C)
};

struct Ow20LaserInfinite : LfbLaserBase {
    Ow20InfiniteState state; // +0x5C0..+0x933
    unsigned int unknown934;
    Ow20AnmVm vm0;          // +0x938
    Ow20AnmVm vm1;          // +0xE20

    Ow20LaserInfinite();
    virtual void Slot00(float distance, float *point);
    virtual void Slot01();
    virtual int Slot03(const void *packet);
};
typedef char Ow20LaserOneVmSize[sizeof(Ow20LaserOneVm) == 0x1E00 ? 1 : -1];
typedef char Ow20LaserTwoVmSize[sizeof(Ow20LaserTwoVm) == 0x1328 ? 1 : -1];
typedef char Ow20LaserThreeVmSize[sizeof(Ow20LaserThreeVm) == 0x17CC ? 1 : -1];
typedef char Ow20LaserInfiniteSize[sizeof(Ow20LaserInfinite) == 0x1308 ? 1 : -1];

} // namespace th128
