#include "AnmVm.hpp"
#include "AnmVectorInterpolation.hpp"
#include "InterpBatch1.hpp"
#include "AnmVmGeometry.hpp"
#include "AnmVmView.hpp"
#include "AnmResource.hpp"
#include "AnmManager.hpp"
#include "AsciiStartup.hpp"
#include "AngleMath.hpp"
#include "Rng.hpp"
#include "Supervisor.hpp"
#include "UpdateTimer.hpp"

#include <math.h>
#include <stdlib.h>
#include <string.h>

// ANM view/position transitions and the ECL position opcodes all pass
// the owner of the timer embedded at +0x30.
__declspec(noinline) void ResetTransitionTimer(void *owner)
{
    ZunTimer *timer = reinterpret_cast<ZunTimer *>(
        reinterpret_cast<unsigned char *>(owner) +
        offsetof(AnmVmVectorTransition, timer));
    if (!timer->initialized)
    {
        timer->currentF = 0.0f;
        timer->current = 0;
        timer->previous = -999999;
        timer->gameSpeed = &g_TimeScale;
        timer->initialized = 1;
    }
    timer->currentF = 0.0f;
    timer->current = 0;
    timer->previous = -1;
}

namespace
{

    // Both binary32 comparison operands follow the eight-byte script header.
#pragma pack(push, 1)
    struct AnmVmFloatCompareOperands
    {
        AnmVmInstructionHeader header;
        float left, right;
    };
    struct AnmVmScaleInstruction
    {
        AnmVmInstructionHeader header;
        int duration;
        int mode;
        float x, y;
    };
    struct AnmVmPositionInstruction
    {
        AnmVmInstructionHeader header;
        int duration;
        int mode;
        float x, y, z;
    };
    struct AnmVmViewTransitionOperands
    {
        AnmVmInstructionHeader header;
        int mode;
        int flags;
        float x, y, z;
    };
    struct AnmVmWideInstructionHeader
    {
        unsigned short opcode, size;
        short frame;
        unsigned short flags;
    };
    static_assert(sizeof(AnmVmWideInstructionHeader) == sizeof(AnmVmInstructionHeader), "ANM instruction header size");

    struct AnmVmCustomViewTransitionOperands
    {
        AnmVmWideInstructionHeader header;
        int mode;
        float referenceA[3];
        float destination[3];
        float referenceB[3];
    };

    struct AnmVmVectorOperands
    {
        AnmVmInstructionHeader header;
        float x, y, z;
    };

    struct AnmVmFloatUpdateOperands
    {
        AnmVmInstructionHeader header;
        float destination, value;
    };

    struct AnmVmFloatBinaryOperands
    {
        AnmVmInstructionHeader header;
        float destination, left, right;
    };

    struct AnmVmEffectScrollOperands
    {
        AnmVmInstructionHeader header;
        float scroll;
        int count;
    };
    struct AnmVmFloatAssignment
    {
        AnmVmInstructionHeader header;
        float value;
    };
    struct AnmVmFloatPairAssignment
    {
        AnmVmInstructionHeader header;
        float x, y;
    };
    struct AnmVmScalarTransitionOperands
    {
        AnmVmInstructionHeader header;
        int duration;
        unsigned int mode;
        float goal;
    };

    struct AnmVmColorRecord
    {
        AnmVmInstructionHeader header;
        int duration;
        unsigned char mode, padding[3];
        int blue, green, red;
    };
#pragma pack(pop)

    __forceinline const unsigned char *InstructionBytes(const AnmVmInstructionHeader *instruction)
    {
        return reinterpret_cast<const unsigned char *>(instruction);
    }

    __forceinline int ReadInstructionInteger(const AnmVmInstructionHeader *instruction, unsigned int offset)
    {
        return *reinterpret_cast<const int *>(InstructionBytes(instruction) + offset);
    }

    __forceinline unsigned short ReadInstructionUnsignedShort(
        const AnmVmInstructionHeader *instruction,
        unsigned int offset)
    {
        return *reinterpret_cast<const unsigned short *>(InstructionBytes(instruction) + offset);
    }

    __forceinline float ReadInstructionFloat(const AnmVmInstructionHeader *instruction, unsigned int offset)
    {
        return *reinterpret_cast<const float *>(InstructionBytes(instruction) + offset);
    }

    __forceinline int *IntegerDestination(AnmVm &vm, const AnmVmInstructionHeader *instruction)
    {
        int *destination = reinterpret_cast<int *>(
            const_cast<unsigned char *>(InstructionBytes(instruction) + 8));
        if ((instruction->flags & 1U) != 0)
        {
            destination = vm.ResolveIntegerOperandAddress(destination);
        }
        return destination;
    }

    __forceinline float *FloatDestination(AnmVm &vm, const AnmVmInstructionHeader *instruction)
    {
        float *destination = reinterpret_cast<float *>(
            const_cast<unsigned char *>(InstructionBytes(instruction) + 8));
        if ((instruction->flags & 1U) != 0)
        {
            destination = vm.ResolveFloatOperandAddress(destination);
        }
        return destination;
    }

    __forceinline unsigned short InstructionOperandFlags(
        const AnmVmInstructionHeader *instruction)
    {
        return ReadInstructionUnsignedShort(instruction, 6);
    }

    __forceinline int IntegerSource(
        AnmVm &vm,
        const AnmVmInstructionHeader *instruction,
        unsigned int offset,
        unsigned short flag)
    {
        if ((InstructionOperandFlags(instruction) & flag) != 0)
        {
            return vm.ResolveIntegerOperand(ReadInstructionInteger(instruction, offset));
        }
        return ReadInstructionInteger(instruction, offset);
    }

    __forceinline float FloatSource(
        AnmVm &vm,
        const AnmVmInstructionHeader *instruction,
        unsigned int offset,
        unsigned short flag)
    {
        if ((InstructionOperandFlags(instruction) & flag) != 0)
        {
            return vm.ResolveFloatOperand(ReadInstructionFloat(instruction, offset));
        }
        return ReadInstructionFloat(instruction, offset);
    }

    __forceinline unsigned int NextInstructionAddress(const AnmVmInstructionHeader *instruction)
    {
        return (unsigned int)(InstructionBytes(instruction) + instruction->size);
    }

    // Scalar transition owners place the same timer immediately after their
    // four float lanes, at +0x10 rather than the vector owner's +0x30.
    __declspec(noinline) void ResetScalarTransitionTimer(void *owner)
    {
        ZunTimer *timer = reinterpret_cast<ZunTimer *>(
            reinterpret_cast<unsigned char *>(owner) +
            offsetof(AnmVmScalarTransition, timer));
        if (!timer->initialized)
        {
            timer->currentF = 0.0f;
            timer->current = 0;
            timer->previous = -999999;
            timer->gameSpeed = &g_TimeScale;
            timer->initialized = 1;
        }
        timer->currentF = 0.0f;
        timer->current = 0;
        timer->previous = -1;
    }

    // The view-angle transition has its own target helper copy at 0x45DAD0;
    // keep its owner-relative timer reset as a distinct natural C++ call edge.
    __declspec(noinline) void ResetViewTransitionTimer(void *owner)
    {
        ZunTimer *timer = reinterpret_cast<ZunTimer *>(
            reinterpret_cast<unsigned char *>(owner) +
            offsetof(AnmVmScalarTransition, timer));
        if (!timer->initialized)
        {
            timer->currentF = 0.0f;
            timer->current = 0;
            timer->previous = -999999;
            timer->gameSpeed = &g_TimeScale;
            timer->initialized = 1;
        }
        timer->currentF = 0.0f;
        timer->current = 0;
        timer->previous = -1;
    }

    inline void ResetBindingTimer(ZunTimer &timer)
    {
        timer.Initialize();
        timer.currentF = 0.0f;
        timer.current = 0;
        timer.previous = -1;
    }


    inline void InsertAnmVmNodeAfter(AnmVmListNode *head, AnmVmListNode *node)
    {
        if (head->next != 0)
        {
            node->next = head->next;
            head->next->previous = node;
        }
        head->next = node;
        node->previous = head;
    }

    __declspec(noinline) AnmVm *ResolveAnmVmId(unsigned int *id)
    {
        const AnmId vmId = { *id };
        AnmVm *vm = g_AnmManager->GetVmById(vmId);
        if (vm == 0)
        {
            *id = 0;
        }
        return vm;
    }

    __forceinline AnmResource *GetDefaultAnmResource()
    {
        return th128::g_AsciiStartup->resource;
    }
}

void __stdcall SetUpdateTimerCurrent(ZunTimer *timer, int value)
{
    timer->Initialize();
    timer->current = value;
    timer->previous = value - 1;
    timer->currentF = (float)value;
}

__forceinline void AnmVm::UpdateTextureRectFromView()
{
    float corners[12];
    BuildAnmVmViewCorners(this, corners);
    float *textureCoordinates = &textureRect[0][0];
    NormalizeAnmCoordinates(textureCoordinates, corners);
    NormalizeAnmCoordinates(textureCoordinates + 2, corners + 3);
    NormalizeAnmCoordinates(textureCoordinates + 4, corners + 6);
    NormalizeAnmCoordinates(textureCoordinates + 6, corners + 9);
}

__forceinline bool AnmVm::ExecuteWaitCommand(bool clearActiveFlag)
{
    if (clearActiveFlag)
    {
        flags &= ~1U;
    }

    if (currentFrame == 0)
    {
        flags |= 0x2000U;
        timer070.Add(-1.0f);
        return false;
    }

    const AnmVmInstructionHeader *match = 0;
    const AnmVmInstructionHeader *fallback = 0;
    const AnmVmInstructionHeader *marker =
        reinterpret_cast<const AnmVmInstructionHeader *>(scriptDataOffset);

    while (marker->opcode != 0xFFFFU)
    {
        if (marker->opcode == 0x40U)
        {
            // Opcode 0x40's first dword operand selects the wait target.
            // The header frame is a separate scheduled-frame value restored
            // into timer070 after the marker is selected.
            const int targetFrame = ReadInstructionInteger(marker, 8);
            if (targetFrame == currentFrame)
            {
                match = marker;
                break;
            }
            if (targetFrame == -1)
            {
                fallback = marker;
            }
        }

        marker = reinterpret_cast<const AnmVmInstructionHeader *>(
            InstructionBytes(marker) + marker->size);
    }

    if (match == 0)
    {
        match = fallback;
    }

    flags &= ~0x2000U;
    currentFrame = 0;
    if (match == 0)
    {
        timer070.Add(-1.0f);
        return false;
    }

    // Save the active script timer before moving it to the wait marker's
    // frame. The target snapshots timer070.current into timer3FC here.
    timer3FC.SetCurrent(timer070);
    waitScriptAddress = scriptDataOffsetCopy;
    timer070.SetCurrent(match->frame);
    flags |= 1U;
    scriptDataOffsetCopy = NextInstructionAddress(match);
    return true;
}


namespace
{
    // Callers validate mode 1..16 and pass the target's zero-based table index.
    float __stdcall EaseTransition(unsigned int modeIndex, float t)
    {
        __assume(modeIndex < 16U);
        switch (modeIndex)
        {
        case 0: return t * t;
        case 3: return 1.0f - (1.0f - t) * (1.0f - t);
        case 1: return t * t * t;
        case 4: return 1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t);
        case 2: return t * t * t * t;
        case 5: return 1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t) * (1.0f - t);
        case 8:
            t *= 2.0;
            if (t < 1.0f)
                return (float)((double)t * t * 0.5);
            {
                const double delta = 2.0 - (double)t;
                return (float)((2.0 - delta * delta) * 0.5);
            }
        case 11:
            t += t;
            if (t < 1.0f)
            {
                const double delta = 1.0 - t;
                const double power = delta * delta;
                const double half = 0.5;
                return (float)(half - half * power);
            }
            else
            {
                const double delta = t - 1.0;
                const double power = delta * delta;
                const double half = 0.5;
                return (float)(half + half * power);
            }
        case 9:
            t *= 2.0;
            if (t < 1.0f)
                return (float)((double)t * t * t * 0.5);
            {
                double delta = 2.0 - (double)t;
                delta *= delta;
                delta *= 2.0 - (double)t;
                return (float)((2.0 - delta) * 0.5);
            }
        case 12:
            t += t;
            if (t < 1.0f)
            {
                double delta = 1.0 - t;
                delta *= delta;
                delta *= 1.0 - t;
                const double half = 0.5;
                return (float)(half - half * delta);
            }
            else
            {
                double delta = t - 1.0;
                delta *= delta;
                delta *= t - 1.0;
                const double half = 0.5;
                return (float)(half + half * delta);
            }
        case 10:
            t *= 2.0;
            if (t < 1.0f)
                return (float)((double)t * t * t * t * 0.5);
            {
                double delta = 2.0 - (double)t;
                delta *= delta;
                delta *= 2.0 - (double)t;
                delta *= 2.0 - (double)t;
                return (float)((2.0 - delta) * 0.5);
            }
        case 13:
            t += t;
            if (t < 1.0f)
            {
                double delta = 1.0 - t;
                delta *= delta;
                delta *= 1.0 - t;
                delta *= 1.0 - t;
                const double half = 0.5;
                return (float)(half - half * delta);
            }
            else
            {
                double delta = t - 1.0;
                delta *= delta;
                delta *= t - 1.0;
                delta *= t - 1.0;
                const double half = 0.5;
                return (float)(half + half * delta);
            }
        case 14: return 0.0f;
        case 15: return 1.0f;
        case 6:
        case 7:
            return t;
        }
        __assume(0);
        return 0.0f;
    }

    __forceinline bool AdvanceTransition(
        ZunTimer *timer,
        int *duration,
        unsigned int mode)
    {
        if (*duration <= 0)
        {
            return false;
        }

        timer->Increment();
        if (timer->current < *duration)
        {
            return false;
        }

        timer->Initialize();
        timer->previous = *duration - 1;
        timer->current = *duration;
        timer->currentF = (float)*duration;
        *duration = 0;
        return true;
    }

    int *InterpolateColorVector(AnmVmColorTransition *transition, int result[3])
    {
        volatile int *const durationValue = &transition->duration;
        if (*durationValue > 0)
        {
            transition->timer.Increment();
            const int duration = *durationValue;
            if (transition->timer.current >= duration)
            {
                transition->timer.Initialize();
                transition->timer.previous = duration - 1;
                transition->timer.current = duration;
                transition->timer.currentF = (float)duration;
                *durationValue = 0;
                volatile unsigned int *const transitionMode = &transition->mode;
                if (*transitionMode != 7)
                {
                    result[0] = transition->values[3];
                    result[1] = transition->values[4];
                    result[2] = transition->values[5];
                }
                else
                {
                    result[0] = transition->values[0];
                    result[1] = transition->values[1];
                    result[2] = transition->values[2];
                }
                return result;
            }
        }

        unsigned int mode = transition->mode;
        if (mode == 7)
        {
            const int current0 = transition->values[0];
            const int current1 = transition->values[1];
            const int current2 = transition->values[2];
            const int delta0 = transition->values[3];
            const int delta1 = transition->values[4];
            const int delta2 = transition->values[5];
            const int next0 = current0 + delta0;
            const int next1 = current1 + delta1;
            const int next2 = current2 + delta2;
            transition->values[0] = next0;
            transition->values[1] = next1;
            transition->values[2] = next2;
            result[0] = next0;
            result[1] = next1;
            result[2] = next2;
            return result;
        }

        if (mode == 17)
        {
            const int current0 = transition->values[0];
            const int current1 = transition->values[1];
            const int current2 = transition->values[2];
            const int future0 = transition->values[9];
            const int future1 = transition->values[10];
            const int future2 = transition->values[11];
            const int next0 = future0 + current0;
            const int next1 = future1 + current1;
            const int next2 = future2 + current2;
            transition->values[0] = next0;
            transition->values[1] = next1;
            transition->values[2] = next2;
            result[0] = next0;
            result[1] = next1;
            result[2] = next2;
            volatile int nextFuture0 = future0 + transition->values[3];
            volatile int nextFuture1 = future1 + transition->values[4];
            volatile int nextFuture2 = future2 + transition->values[5];
            transition->values[9] = nextFuture0;
            transition->values[10] = nextFuture1;
            transition->values[11] = nextFuture2;
            return result;
        }

        const float t = transition->timer.currentF /
            (float)transition->duration;
        if (mode == 8)
        {
            const double tMinusOne = (double)t - 1.0;
            volatile float coefficients[4];
            coefficients[0] = (float)((t + t + 1.0) * tMinusOne * tMinusOne);
            coefficients[1] = (float)(t * t * (3.0 - (t + t)));
            coefficients[2] = (float)((1.0 - t) * (1.0 - t) * t);
            coefficients[3] = (float)(tMinusOne * t * t);
            volatile int terms[12];
            terms[0] = (int)((double)coefficients[3] * transition->values[9]);
            terms[1] = (int)((double)coefficients[3] * transition->values[10]);
            terms[2] = (int)((double)coefficients[3] * transition->values[11]);
            terms[3] = (int)((double)coefficients[2] * transition->values[6]);
            terms[4] = (int)((double)coefficients[2] * transition->values[7]);
            terms[5] = (int)((double)coefficients[2] * transition->values[8]);
            terms[6] = (int)((double)coefficients[1] * transition->values[3]);
            terms[7] = (int)((double)coefficients[1] * transition->values[4]);
            terms[8] = (int)((double)coefficients[1] * transition->values[5]);
            terms[9] = (int)((double)coefficients[0] * transition->values[0]);
            terms[10] = (int)((double)coefficients[0] * transition->values[1]);
            terms[11] = (int)((double)coefficients[0] * transition->values[2]);
            result[0] = terms[9] + terms[6] + terms[3] + terms[0];
            result[1] = terms[10] + terms[7] + terms[4] + terms[1];
            result[2] = terms[11] + terms[8] + terms[5] + terms[2];
            return result;
        }

        --mode;
        float eased = t;
        if (mode <= 15U)
        {
            eased = EaseTransition(mode, t);
        }
        const int delta0 = transition->values[3] - transition->values[0];
        const int delta1 = transition->values[4] - transition->values[1];
        const int delta2 = transition->values[5] - transition->values[2];
        const int value0 = transition->values[0] +
            (int)((double)delta0 * eased);
        const int value1 = transition->values[1] +
            (int)((double)delta1 * eased);
        const int value2 = transition->values[2] +
            (int)((double)delta2 * eased);
        result[0] = value0;
        result[1] = value1;
        result[2] = value2;
        return result;
}


    int InterpolateInteger(AnmVmIntegerTransition *transition)
    {
        if (AdvanceTransition(&transition->timer, &transition->duration,
            transition->mode))
        {
            return transition->values[(transition->mode == 7) ? 0 : 1];
        }

        unsigned int mode = transition->mode;
        if (mode == 7)
        {
            transition->values[0] += transition->values[1];
            return transition->values[0];
        }

        if (mode == 17)
        {
            transition->values[0] += transition->values[3];
            transition->values[3] += transition->values[1];
            return transition->values[0];
        }

        const double t = (double)transition->timer.currentF /
            (double)transition->duration;
        if (mode == 8)
        {
            const double tMinusOne = t - 1.0;
            const float h00 = (float)((t + t + 1.0) * tMinusOne * tMinusOne);
            const float h01 = (float)(t * t * (3.0 - (t + t)));
            const float h10 = (float)((1.0 - t) * (1.0 - t) * t);
            const float h11 = (float)(tMinusOne * t * t);
            const double h00Extended = (double)h00;
            const double h01Extended = (double)h01;
            const double h10Extended = (double)h10;
            const double h11Extended = (double)h11;
            const double value =
                h00Extended * transition->values[0] +
                h01Extended * transition->values[1] +
                h10Extended * transition->values[2] +
                h11Extended * transition->values[3];
            return (int)value;
        }

        --mode;
        float eased = (float)t;
        if (mode <= 15U)
        {
            eased = EaseTransition(mode, eased);
        }
        const int delta = transition->values[1] - transition->values[0];
        return (int)((double)delta * eased + transition->values[0]);
    }

    // Use the existing vector value type: operators round each component.
    inline const th128::IbVec3 &ReadTransitionVector(const float *value) {
        return *reinterpret_cast<const th128::IbVec3 *>(value);
    }
    inline th128::IbVec3 AddTransitionVector(const th128::IbVec3 &left,
        const th128::IbVec3 &right) {
        return left + right;
    }
    inline th128::IbVec3 ScaleTransitionVector(const th128::IbVec3 &value, float scale) {
        return value * scale;
    }
    inline void SetTransitionTime(ZunTimer &timer, int duration) {
        timer.Initialize();
        timer.current = duration;
        timer.previous = duration - 1;
        timer.currentF = (float)duration;
    }
}

// Shared target 0x004065D0: ANM, scene, player and enemy callers use this owner.
float *InterpolateVector(AnmVmVectorTransition *transition, float result[3])
{
    int duration = transition->duration;
    if (duration > 0) {
        transition->timer.Increment();
        duration = transition->duration;
        if (transition->timer.current >= duration) {
            SetTransitionTime(transition->timer, duration);
            transition->duration = 0;
            if (transition->mode != 7) {
                memcpy(result, transition->values + 3, sizeof(th128::IbVec3));
                return result;
            }
            memcpy(result, transition->values, sizeof(th128::IbVec3));
            return result;
        }
    }
    const unsigned int mode = transition->mode;
    if (mode == 7) {
        const th128::IbVec3 value = AddTransitionVector(
            ReadTransitionVector(transition->values + 3),
            ReadTransitionVector(transition->values));
        memcpy(transition->values, &value, sizeof(value));
        memcpy(result, &value, sizeof(value));
        return result;
    }
    if (mode == 17) {
        const th128::IbVec3 value = AddTransitionVector(
            ReadTransitionVector(transition->values + 9),
            ReadTransitionVector(transition->values));
        memcpy(transition->values, &value, sizeof(value));
        memcpy(result, &value, sizeof(value));
        const th128::IbVec3 velocity = AddTransitionVector(
            ReadTransitionVector(transition->values + 3),
            ReadTransitionVector(transition->values + 9));
        memcpy(transition->values + 9, &velocity, sizeof(velocity));
        return result;
    }
    float t = (float)((double)transition->timer.currentF / (double)duration);
    if (mode == 8) {
        const double u = t;
        const double minusOne = u - 1.0;
        const float h00 = (float)(minusOne * minusOne * (u * 2.0 + 1.0));
        const float h01 = (float)(u * u * (3.0 - u * 2.0));
        const float h10 = (float)((1.0 - u) * (1.0 - u) * u);
        const float h11 = (float)(minusOne * u * u);
        const th128::IbVec3 value = AddTransitionVector(AddTransitionVector(AddTransitionVector(
            ScaleTransitionVector(ReadTransitionVector(transition->values), h00),
            ScaleTransitionVector(ReadTransitionVector(transition->values + 3), h01)),
            ScaleTransitionVector(ReadTransitionVector(transition->values + 6), h10)),
            ScaleTransitionVector(ReadTransitionVector(transition->values + 9), h11));
        memcpy(result, &value, sizeof(value));
        return result;
    }
    const unsigned int modeIndex = mode - 1;
    if (modeIndex <= 15U) t = EaseTransition(modeIndex, t);
    const th128::IbVec3 delta(
        transition->values[3] - transition->values[0],
        transition->values[4] - transition->values[1],
        transition->values[5] - transition->values[2]);
    const th128::IbVec3 value = AddTransitionVector(ScaleTransitionVector(delta, t),
        ReadTransitionVector(transition->values));
    memcpy(result, &value, sizeof(value));
    return result;
}

namespace {
    // Typed view of the scale transition's four XY pairs. The vector
    // operations round each product and partial sum before the next one.
    struct AnmScaleInterpolator
    {
        th128::IbVec2 start, end, startTangent, endTangent;
        ZunTimer timer;
        int duration;
        unsigned int mode;

        th128::IbVec2 InterpolateScale();
    };
    typedef char AnmScaleInterpolatorLayout[
        sizeof(AnmScaleInterpolator) == sizeof(AnmVmScaleTransition) &&
        offsetof(AnmScaleInterpolator, timer) == offsetof(AnmVmScaleTransition, timer) ? 1 : -1];

    th128::IbVec2 AnmScaleInterpolator::InterpolateScale()
    {
        if (duration > 0)
        {
            timer.Increment();
            if (timer.current >= duration)
            {
                SetTransitionTime(timer, duration);
                duration = 0;
                if (mode != 7)
                    return end;
                return start;
            }
        }

        if (mode == 7)
        {
            const th128::IbVec2 current = start;
            start = end + current;
            return start;
        }
        if (mode == 17)
        {
            const th128::IbVec2 current = start;
            start = endTangent + current;
            endTangent = end + endTangent;
            return start;
        }

        const float t = timer.currentF / (float)duration;
        if (mode == 8)
        {
            const float w0 = (float)((t - 1.0) * (t - 1.0) * (2.0 * t + 1.0));
            const float w1 = (float)(t * t * (3.0 - 2.0 * t));
            const float w2 = (float)((1.0 - t) * (1.0 - t) * t);
            const float w3 = (float)((t - 1.0) * t * t);
            th128::IbVec2 value;
            value = start * w0 + end * w1 + startTangent * w2 + endTangent * w3;
            return value;
        }

        const unsigned int modeIndex = mode - 1;
        const float eased = modeIndex <= 15U ? EaseTransition(modeIndex, t) : t;
        th128::IbVec2 value;
        value = (end - start) * eased + start;
        return value;
    }


    // The view rotation is an angular scalar: relative and eased paths wrap,
    // and ordinary interpolation follows the shortest signed arc.
    float *InterpolateAngle(AnmVmScalarTransition *transition, float *result)
    {
        if (AdvanceTransition(&transition->timer, &transition->duration,
            transition->mode))
        {
            *result = transition->values[(transition->mode == 7) ? 0 : 1];
            return result;
        }

        unsigned int mode = transition->mode;
        if (mode == 7)
        {
            transition->values[0] = NormalizeAngle(
                transition->values[0] + transition->values[1]);
            *result = transition->values[0];
            return result;
        }

        if (mode == 17)
        {
            transition->values[0] = NormalizeAngle(
                transition->values[0] + transition->values[3]);
            transition->values[3] = NormalizeAngle(
                transition->values[3] + transition->values[1]);
            *result = transition->values[0];
            return result;
        }

        const double t = (double)transition->timer.currentF /
            (double)transition->duration;
        if (mode == 8)
        {
            const double tMinusOne = t - 1.0;
            const float targetTerm = NormalizeAngle(
                (float)(t * t * (3.0 - (t + t)) * transition->values[1]));
            const float startTerm = NormalizeAngle(
                (float)(tMinusOne * tMinusOne * (t + t + 1.0) *
                transition->values[0]));
            float angle = NormalizeAngle(startTerm + targetTerm);
            const float startTangentTerm = NormalizeAngle(
                (float)((1.0 - t) * (1.0 - t) * t * transition->values[2]));
            angle = NormalizeAngle(startTangentTerm + angle);
            const float targetTangentTerm = NormalizeAngle(
                (float)(tMinusOne * t * t * transition->values[3]));
            *result = NormalizeAngle(targetTangentTerm + angle);
            return result;
        }

        --mode;
        float eased = (float)t;
        if (mode <= 15U)
        {
            eased = EaseTransition(mode, eased);
        }
        const float difference = ShortestAngleDifference(
            transition->values[1], transition->values[0]);
        const float normalizedDifference = NormalizeAngle(difference);
        const float scaledDifference = NormalizeAngle(
            normalizedDifference * eased);
        *result = NormalizeAngle(scaledDifference + transition->values[0]);
        return result;
    }

    // Texture scroll offsets use the ordinary scalar helper at 0x0040CCF0.
    float InterpolateLinearScalar(AnmVmScalarTransition *transition)
    {
        int duration = transition->duration;
        if (duration > 0)
        {
            transition->timer.Increment();
            duration = transition->duration;
            if (transition->timer.current >= duration)
            {
                SetTransitionTime(transition->timer, duration);
                transition->duration = 0;
                if (transition->mode != 7)
                    return transition->values[1];
                return transition->values[0];
            }
        }

        unsigned int mode = transition->mode;
        if (mode == 7)
        {
            const float result = transition->values[1] + transition->values[0];
            transition->values[0] = result;
            return result;
        }
        if (mode == 17)
        {
            transition->values[0] = transition->values[3] + transition->values[0];
            transition->values[3] = transition->values[1] + transition->values[3];
            return transition->values[0];
        }

        // The target rounds the ratio and the Hermite weights, not the
        // products. Add the weighted goal before the weighted start.
        const float t = (float)((double)transition->timer.currentF / (double)duration);
        if (mode == 8)
        {
            const double u = t;
            const double minusOne = u - 1.0;
            const float goalWeight = (float)(u * u * (3.0 - (u + u)));
            const float startWeight = (float)(minusOne * minusOne * (u + u + 1.0));
            const float startTangent = (float)((1.0 - u) * (1.0 - u) * u);
            const float goalTangent = (float)(minusOne * u * u);
            const float result = goalWeight * transition->values[1] +
                startWeight * transition->values[0] +
                startTangent * transition->values[2] +
                goalTangent * transition->values[3];
            return result;
        }

        --mode;
        const float eased = mode <= 15 ? EaseTransition(mode, t) : t;
        const float result = (transition->values[1] - transition->values[0]) * eased +
            transition->values[0];
        return result;
    }
}

AnmId AnmResource::SpawnChildVm(
    int scriptIndex,
    AnmVm *parent,
    unsigned int listMode)
{
    g_Supervisor.EnterCriticalSection(9);
    ++activeVmCount;

    AnmVm *child = AllocateAnmVm();
    ZunVec3 initialPosition;
    initialPosition.x = 0.0f;
    initialPosition.y = 0.0f;
    initialPosition.z = 0.0f;
    child->scriptState = parent->scriptState;
    child->stateFlags |= 2U;
    child->position = initialPosition;
    BindVmScript(child, scriptIndex);
    child->parentVm = parent;
    AnmId childId;
    if ((listMode & 4U) != 0 && (listMode & 2U) != 0)
        childId = child->RegisterUiVmAtHead();
    else if ((listMode & 4U) != 0)
        childId = child->RegisterUiVmAtTail();
    else if ((listMode & 2U) != 0)
        childId = child->RegisterWorldVmAtHead();
    else
        childId = child->RegisterWorldVmAtTail();

    InsertAnmVmNodeAfter(&parent->childNode, &child->childNode);

    g_Supervisor.LeaveCriticalSection(9);
    return childId;
}

AnmId AnmResource::SpawnChildVmAtPosition(
    int scriptIndex,
    AnmVm *parent)
{
    g_Supervisor.EnterCriticalSection(9);
    ++activeVmCount;

    AnmVm *child = AllocateAnmVm();
    child->scriptState = parent->scriptState;
    child->stateFlags |= 2U;
    child->position = parent->position;
    BindVmScript(child, scriptIndex);
    memcpy(&child->unknown024, &parent->unknown024, 3 * sizeof(float));
    child->alternatePosition = parent->secondaryPosition;
    AnmId childId;
    childId = child->RegisterWorldVmAtTail();

    g_Supervisor.LeaveCriticalSection(9);
    return childId;
}

void AnmResource::BindVmScript(AnmVm *vm, int scriptIndex)
{
    if (scriptOffsets[scriptIndex] == 0 || finalizeCursor != 0)
    {
        memset(vm, 0, sizeof(AnmVm));
        return;
    }

    vm->ResetForReuse();
    vm->anmScriptIndex = (short)scriptIndex;
    vm->anmFileId = (short)fileId;
    vm->flags &= ~0xC00U;
    vm->resource = this;
    vm->stateFlags = (vm->stateFlags & ~0x40U) | 0x80U;
    const unsigned int scriptData = scriptOffsets[scriptIndex];
    vm->scriptDataOffset = scriptData;
    vm->scriptDataOffsetCopy = scriptData;

    ResetBindingTimer(vm->timer070);
    vm->flags &= ~1U;

    g_AnmManager->UpdateVm(vm);
    ++g_AnmManager->activeVmCount;

    vm->scale2X = 1.0f;
    vm->scale2Y = 1.0f;
    if ((vm->stateFlags & 0xC0U) == 0x80U)
    {
        vm->stateFlags = (vm->stateFlags & ~0x80U) | 0x40U;
    }
}

void AnmResource::BindVmAtPosition(
    AnmVm *vm,
    int scriptIndex,
    const ZunVec3 *position)
{
    if (scriptOffsets[scriptIndex] == 0 || finalizeCursor != 0)
    {
        memset(vm, 0, sizeof(AnmVm));
        return;
    }

    vm->ResetForReuse();
    vm->secondaryPosition = *position;
    vm->anmScriptIndex = (short)scriptIndex;
    vm->anmFileId = (short)fileId;
    vm->flags &= ~0xC00U;
    vm->resource = this;
    vm->stateFlags = (vm->stateFlags & ~0x40U) | 0x80U;
    const unsigned int scriptData = scriptOffsets[scriptIndex];
    vm->scriptDataOffset = scriptData;
    vm->scriptDataOffsetCopy = scriptData;

    ResetBindingTimer(vm->timer070);
    vm->flags &= ~1U;

    g_AnmManager->UpdateVm(vm);
    ++g_AnmManager->activeVmCount;

    if ((vm->stateFlags & 0xC0U) == 0x80U)
    {
        vm->stateFlags = (vm->stateFlags & ~0x80U) | 0x40U;
    }
}

__declspec(noinline) int AnmVm::BindAnmFile(
    AnmResource *resource,
    int fileIndex)
{
    AnmVm *vm = this;
    if (resource->anmFileHeader == 0 || resource->finalizeCursor != 0)
    {
        return -1;
    }

    vm->anmFileIndex = (short)fileIndex;
    AnmFileEntry *entry = &resource->anmFiles[fileIndex];
    vm->anmFileEntry = entry;
    AnmFileEntry *entryForLaterFields = entry;

    const float left = entry->uvLeft;
    vm->textureRect[1][0] = left;
    vm->textureRect[0][0] = left;
    const float bottom = entry->uvRight;
    vm->textureRect[1][2] = bottom;
    vm->textureRect[0][2] = bottom;
    const float top = entryForLaterFields->uvTop;
    vm->textureRect[0][3] = top;
    vm->textureRect[0][1] = top;
    const float right = entry->uvBottom;
    vm->textureRect[1][3] = right;
    vm->textureRect[1][1] = right;

    vm->uvScrollX = entryForLaterFields->spriteWidth;
    vm->uvScrollY = entry->spriteHeight;

    float *transformMatrix = vm->transformMatrix[0];
    transformMatrix[14] = 0.0f;
    transformMatrix[13] = 0.0f;
    transformMatrix[12] = 0.0f;
    transformMatrix[11] = 0.0f;
    transformMatrix[9] = 0.0f;
    transformMatrix[8] = 0.0f;
    transformMatrix[7] = 0.0f;
    transformMatrix[6] = 0.0f;
    transformMatrix[4] = 0.0f;
    transformMatrix[3] = 0.0f;
    transformMatrix[2] = 0.0f;
    transformMatrix[1] = 0.0f;
    transformMatrix[15] = 1.0f;
    transformMatrix[10] = 1.0f;
    transformMatrix[5] = 1.0f;
    transformMatrix[0] = 1.0f;

    vm->spriteScaleMatrix[3][3] = 1.0f;
    vm->spriteScaleMatrix[2][2] = 1.0f;
    vm->spriteScaleMatrix[1][1] = 1.0f;
    vm->spriteScaleMatrix[0][0] = 1.0f;
    vm->spriteScaleMatrix[3][2] = 0.0f;
    vm->spriteScaleMatrix[3][1] = 0.0f;
    vm->spriteScaleMatrix[3][0] = 0.0f;
    vm->spriteScaleMatrix[2][3] = 0.0f;
    vm->spriteScaleMatrix[2][1] = 0.0f;
    vm->spriteScaleMatrix[2][0] = 0.0f;
    vm->spriteScaleMatrix[1][3] = 0.0f;
    vm->spriteScaleMatrix[1][2] = 0.0f;
    vm->spriteScaleMatrix[1][0] = 0.0f;
    vm->spriteScaleMatrix[0][3] = 0.0f;
    vm->spriteScaleMatrix[0][2] = 0.0f;
    vm->spriteScaleMatrix[0][1] = 0.0f;

    AnmFileEntry *scaleEntry = vm->anmFileEntry;
    transformMatrix[0] = vm->uvScrollX * (1.0f / 256.0f);
    vm->transformMatrix[1][1] = vm->uvScrollY * (1.0f / 256.0f);

    vm->spriteScaleMatrix[0][0] =
        (vm->uvScrollX / scaleEntry->textureWidth) * scaleEntry->scaleX;
    memcpy(vm->textureTransformMatrix, transformMatrix, sizeof(vm->textureTransformMatrix));
    vm->spriteScaleMatrix[1][1] =
        (vm->uvScrollY / scaleEntry->textureHeight) * scaleEntry->scaleY;

    return 0;
}




namespace
{
    // The geometry step widens a binary32 two-pi value, divides by a
    // float-rounded segment count, then stores the quotient as float.
    const float kAnmVmGeometryTwoPi = 6.283185482025146484375f;


}




AnmId AnmVm::RegisterWorldVmAtTail()
{
    AnmManager *manager = g_AnmManager;
    AnmVmListNode *node = &managerNode;
    node->vm = this;
    node->next = 0;
    node->previous = 0;

    if (manager->worldVms == 0)
    {
        manager->worldVms = node;
    }
    else
    {
        AnmVmListNode *tail = manager->worldVmsTail;
        InsertAnmVmNodeAfter(tail, node);
    }
    manager->worldVmsTail = node;

    ++manager->nextVmId;
    if (manager->nextVmId == 0)
    {
        ++manager->nextVmId;
    }
    id = manager->nextVmId;
    AnmId result = { manager->nextVmId };
    return result;
}

AnmId AnmVm::RegisterWorldVmAtHead()
{
    AnmManager *manager = g_AnmManager;
    AnmVmListNode *node = &managerNode;
    node->vm = this;
    node->next = 0;
    node->previous = 0;

    AnmVmListNode *head = manager->worldVms;
    if (head == 0)
    {
        manager->worldVmsTail = node;
    }
    else
    {
        InsertAnmVmNodeAfter(node, head);
    }
    manager->worldVms = node;

    ++manager->nextVmId;
    if (manager->nextVmId == 0)
    {
        ++manager->nextVmId;
    }
    id = manager->nextVmId;
    AnmId result = { manager->nextVmId };
    return result;
}

AnmId AnmVm::RegisterUiVmAtTail()
{
    AnmManager *manager = g_AnmManager;
    AnmVmListNode *node = &managerNode;
    node->vm = this;
    node->next = 0;
    node->previous = 0;

    if (manager->uiVms == 0)
    {
        manager->uiVms = node;
    }
    else
    {
        AnmVmListNode *tail = manager->uiVmsTail;
        InsertAnmVmNodeAfter(tail, node);
    }
    manager->uiVmsTail = node;

    ++manager->nextVmId;
    if (manager->nextVmId == 0)
    {
        ++manager->nextVmId;
    }
    id = manager->nextVmId;
    AnmId result = { manager->nextVmId };
    return result;
}

AnmId AnmVm::RegisterUiVmAtHead()
{
    AnmManager *manager = g_AnmManager;
    AnmVmListNode *node = &managerNode;
    node->vm = this;
    node->next = 0;
    node->previous = 0;

    AnmVmListNode *head = manager->uiVms;
    if (head == 0)
    {
        manager->uiVmsTail = node;
    }
    else
    {
        InsertAnmVmNodeAfter(node, head);
    }
    manager->uiVms = node;

    ++manager->nextVmId;
    if (manager->nextVmId == 0)
    {
        ++manager->nextVmId;
    }
    id = manager->nextVmId;
    AnmId result = { manager->nextVmId };
    return result;
}

struct AnmPauseStateView
{
    unsigned char unknown000[0x60];
    unsigned int flags;
};
extern AnmPauseStateView *g_AnmPauseState; // 0x004B8954
extern Rng g_AnmUiRng; // 0x004D2AD8
extern Rng g_AnmEffectRng; // 0x004D2AE0
extern ZunVec3 g_AnmDefaultViewAnchor; // 0x004D2E54
extern ZunVec3 g_AnmPositionOffset; // 0x004D338C

// Partial reconstruction of the 13,604-byte per-VM update owner at
// 0x00459D90. This source mapping is not an exact match: the remaining target
// branches, ordering and side effects still require full control-flow review.
int AnmVm::Update()
{
    AnmVm *const vm = this;
    if (scriptDataOffsetCopy == 0)
    {
        return 1;
    }

    if ((flags & 0x00080000U) != 0)
    {
        return 0;
    }

    const float savedGameSpeed = g_TimeScale;
    if ((stateFlags & 1U) != 0)
    {
        g_TimeScale = 1.0f;
    }

    const AnmVmInstructionHeader *instruction;
    short waitFrame = currentFrame;
    if (waitFrame != 0)
    {
        goto AnmVmUpdateWaitScan;
    }

    if ((stateFlags & 0xC0U) == 0x40U)
    {
        const AnmPauseStateView *stageState = g_AnmPauseState;
        if (stageState != 0 && (stageState->flags & 2U) != 0)
        {
            // The target jumps past the normal speed-restoration block on
            // this frozen-stage edge.
            return 0;
        }
    }

    while ((instruction = reinterpret_cast<const AnmVmInstructionHeader *>(scriptDataOffsetCopy)),
           instruction->frame <= timer070.current)
    {

    int *integerDestination;
    float *floatDestination;
    int integerValue;
    float floatValue;

    switch (static_cast<short>(instruction->opcode))
    {
    // Both opcode zero and opcode 64 are explicit no-ops in the target's
    // dispatch table; they advance through the common instruction tail.
    case 0:
    case 64:
        break;

    case 4:
        SetUpdateTimerCurrent(&timer070, ReadInstructionInteger(instruction, 12));
        scriptDataOffsetCopy = scriptDataOffset + ReadInstructionInteger(instruction, 8);
        continue;

    case 5:
        integerDestination = IntegerDestination(*this, instruction);
        --(*integerDestination);
        integerValue = IntegerSource(*this, instruction, 8, 1U);
        if (integerValue > 0)
        {
            SetUpdateTimerCurrent(&timer070, ReadInstructionInteger(instruction, 16));
            scriptDataOffsetCopy = scriptDataOffset + ReadInstructionInteger(instruction, 12);
        }
        else
        {
            scriptDataOffsetCopy = NextInstructionAddress(instruction);
        }
        continue;

    case 69:
        flags &= ~1U;
        // Fall through to the wait opcode.

    case 63:
    {
        waitFrame = currentFrame;
        if (waitFrame == 0)
        {
            goto AnmVmUpdateWaitNoFrame;
        }

AnmVmUpdateWaitScan:
        const AnmVmInstructionHeader *fallback = 0;
        const AnmVmInstructionHeader *marker =
            reinterpret_cast<const AnmVmInstructionHeader *>(scriptDataOffset);

        for (;;)
        {
            if (static_cast<short>(marker->opcode) == 0x40 &&
                ReadInstructionInteger(marker, 8) == waitFrame)
            {
                break;
            }
            if (static_cast<short>(marker->opcode) == -1)
            {
                break;
            }
            if (static_cast<short>(marker->opcode) == 0x40 &&
                ReadInstructionInteger(marker, 8) == -1)
            {
                fallback = marker;
            }

            marker = reinterpret_cast<const AnmVmInstructionHeader *>(
                InstructionBytes(marker) + marker->size);
        }

        flags &= ~0x2000U;
        currentFrame = 0;
        if (marker->opcode != 0x40U)
        {
            if (fallback == 0)
            {
                goto AnmVmUpdateHoldTimer;
            }
            marker = fallback;
        }

        timer3FC.SetCurrent(timer070);
        waitScriptAddress = scriptDataOffsetCopy;
        SetUpdateTimerCurrent(&timer070, marker->frame);
        const unsigned int resumeAddress = NextInstructionAddress(marker);
        flags |= 1U;
        scriptDataOffsetCopy = resumeAddress;
        continue;
    }

    case 81:
        // Restore the saved active timer, then resume after the wait marker.
        timer070.SetCurrent(timer3FC);
        scriptDataOffsetCopy = waitScriptAddress;
        continue;

    case 28:
    {
        const int left = IntegerSource(*this, instruction, 8, 1U);
        const int right = IntegerSource(*this, instruction, 12, 2U);
        if (!(left == right)) goto AnmVmUpdateInstructionAdvance;
        goto AnmVmUpdateConditionalBranch;
    }

    case 29:
    {
        const AnmVmFloatCompareOperands &op = *reinterpret_cast<const AnmVmFloatCompareOperands *>(instruction);
        const float left = (op.header.flags & 1U) != 0 ? ResolveFloatOperand(op.left) : op.left;
        const float right = (op.header.flags & 2U) != 0 ? ResolveFloatOperand(op.right) : op.right;
        if (!(left == right)) goto AnmVmUpdateInstructionAdvance;
        goto AnmVmUpdateConditionalBranch;
    }

    case 30:
    {
        const int left = IntegerSource(*this, instruction, 8, 1U);
        const int right = IntegerSource(*this, instruction, 12, 2U);
        if (!(left != right)) goto AnmVmUpdateInstructionAdvance;
        goto AnmVmUpdateConditionalBranch;
    }

    case 31:
    {
        const AnmVmFloatCompareOperands &op = *reinterpret_cast<const AnmVmFloatCompareOperands *>(instruction);
        const float left = (op.header.flags & 1U) != 0 ? ResolveFloatOperand(op.left) : op.left;
        const float right = (op.header.flags & 2U) != 0 ? ResolveFloatOperand(op.right) : op.right;
        if (!(left != right)) goto AnmVmUpdateInstructionAdvance;
        goto AnmVmUpdateConditionalBranch;
    }

    case 32:
    {
        const int left = IntegerSource(*this, instruction, 8, 1U);
        const int right = IntegerSource(*this, instruction, 12, 2U);
        if (!(left < right)) goto AnmVmUpdateInstructionAdvance;
        goto AnmVmUpdateConditionalBranch;
    }

    case 33:
    {
        const AnmVmFloatCompareOperands &op = *reinterpret_cast<const AnmVmFloatCompareOperands *>(instruction);
        const float left = (op.header.flags & 1U) != 0 ? ResolveFloatOperand(op.left) : op.left;
        const float right = (op.header.flags & 2U) != 0 ? ResolveFloatOperand(op.right) : op.right;
        if (!(left < right)) goto AnmVmUpdateInstructionAdvance;
        goto AnmVmUpdateConditionalBranch;
    }

    case 34:
    {
        const int left = IntegerSource(*this, instruction, 8, 1U);
        const int right = IntegerSource(*this, instruction, 12, 2U);
        if (!(left <= right)) goto AnmVmUpdateInstructionAdvance;
        goto AnmVmUpdateConditionalBranch;
    }

    case 35:
    {
        const AnmVmFloatCompareOperands &op = *reinterpret_cast<const AnmVmFloatCompareOperands *>(instruction);
        const float left = (op.header.flags & 1U) != 0 ? ResolveFloatOperand(op.left) : op.left;
        const float right = (op.header.flags & 2U) != 0 ? ResolveFloatOperand(op.right) : op.right;
        if (!(left <= right)) goto AnmVmUpdateInstructionAdvance;
        goto AnmVmUpdateConditionalBranch;
    }

    case 36:
    {
        const int left = IntegerSource(*this, instruction, 8, 1U);
        const int right = IntegerSource(*this, instruction, 12, 2U);
        if (!(left > right)) goto AnmVmUpdateInstructionAdvance;
        goto AnmVmUpdateConditionalBranch;
    }

    case 37:
    {
        const AnmVmFloatCompareOperands &op = *reinterpret_cast<const AnmVmFloatCompareOperands *>(instruction);
        const float left = (op.header.flags & 1U) != 0 ? ResolveFloatOperand(op.left) : op.left;
        const float right = (op.header.flags & 2U) != 0 ? ResolveFloatOperand(op.right) : op.right;
        if (!(left > right)) goto AnmVmUpdateInstructionAdvance;
        goto AnmVmUpdateConditionalBranch;
    }

    case 38:
    {
        const int left = IntegerSource(*this, instruction, 8, 1U);
        const int right = IntegerSource(*this, instruction, 12, 2U);
        if (!(left >= right)) goto AnmVmUpdateInstructionAdvance;
        goto AnmVmUpdateConditionalBranch;
    }

    case 39:
    {
        const AnmVmFloatCompareOperands &op = *reinterpret_cast<const AnmVmFloatCompareOperands *>(instruction);
        const float left = (op.header.flags & 1U) != 0 ? ResolveFloatOperand(op.left) : op.left;
        const float right = (op.header.flags & 2U) != 0 ? ResolveFloatOperand(op.right) : op.right;
        if (!(left >= right)) goto AnmVmUpdateInstructionAdvance;
        goto AnmVmUpdateConditionalBranch;
    }

    case -1:
    case 1:
        flags &= ~1U;
        // Fall through to the shared script-completion case.
    case 2:
        scriptDataOffsetCopy = 0;
        g_TimeScale = savedGameSpeed;
        return 1;

    case 86:
        stateFlags = (stateFlags & ~1U) |
            ((unsigned int)IntegerSource(*this, instruction, 8, 1U) & 1U);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;

    case 88:
    {
        vm->resource->SpawnChildVm(IntegerSource(*this, instruction, 8, 1U), this, 0);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 96:
    {
        AnmId childId = vm->resource->SpawnChildVm(
            IntegerSource(*this, instruction, 8, 1U), this, 0);
        AnmVm *child = ResolveAnmVmId(&childId.id);
        child->alternatePosition.x = FloatSource(*this, instruction, 12, 2U);
        child->alternatePosition.y = FloatSource(*this, instruction, 16, 4U);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 91:
    {
        vm->resource->SpawnChildVm(IntegerSource(*this, instruction, 8, 1U), this, 2);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 90:
    {
        vm->resource->SpawnChildVm(IntegerSource(*this, instruction, 8, 1U), this, 4);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 92:
    {
        vm->resource->SpawnChildVm(IntegerSource(*this, instruction, 8, 1U), this, 6);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 111:
        stateFlags = (stateFlags & ~0xC0U) |
            (((unsigned int)IntegerSource(*this, instruction, 8, 1U) << 6) & 0xC0U);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;

    case 97:
    {
        AnmId childId = vm->resource->SpawnChildVmAtPosition(
            IntegerSource(*this, instruction, 8, 1U), this);
        AnmVm *child = ResolveAnmVmId(&childId.id);
        child->alternatePosition.x = FloatSource(*this, instruction, 12, 2U);
        child->alternatePosition.y = FloatSource(*this, instruction, 16, 4U);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 95:
    {
        vm->resource->SpawnChildVmAtPosition(IntegerSource(*this, instruction, 8, 1U), this);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 3:
    {
        flags |= 1U;
        int fileIndex = ReadInstructionInteger(instruction, 8);
        if (anmFileResolver != 0)
        {
            if ((instruction->flags & 1U) != 0)
            {
                fileIndex = ResolveIntegerOperand(fileIndex);
            }
            fileIndex = anmFileResolver(this, fileIndex);
        }
        else
        {
            if ((instruction->flags & 1U) != 0)
            {
                fileIndex = ResolveIntegerOperand(fileIndex);
            }
        }

        if (fileIndex < 0)
            BindAnmFile(GetDefaultAnmResource(), 0x139);
        else
            BindAnmFile(vm->resource, fileIndex);
        lastScriptFrame = timer070.current;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 102:
    {
        flags |= 1U;
        int fileIndex;
        if (anmFileResolver != 0)
        {
            const int firstIndex = IntegerSource(*this, instruction, 8, 1U);
            const unsigned int variantCount =
                (unsigned int)IntegerSource(*this, instruction, 12, 2U);
            const unsigned int randomValue =
                g_AnmEffectRng.GetU32();
            fileIndex = firstIndex + (int)(randomValue % variantCount);
            fileIndex = anmFileResolver(this, fileIndex);
        }
        else
        {
            const int firstIndex = IntegerSource(*this, instruction, 8, 1U);
            const unsigned int variantCount =
                (unsigned int)IntegerSource(*this, instruction, 12, 2U);
            const unsigned int randomValue =
                g_AnmEffectRng.GetU32();
            fileIndex = firstIndex + (int)(randomValue % variantCount);
        }

        AnmResource *fileResource = vm->resource;
        if (fileIndex < 0)
        {
            fileIndex = 0x139;
            fileResource = GetDefaultAnmResource();
        }
        BindAnmFile(fileResource, fileIndex);
        lastScriptFrame = timer070.current;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 50:
    {
        const AnmVmFloatPairAssignment &operand = *reinterpret_cast<const AnmVmFloatPairAssignment *>(instruction);
        scaleX = (operand.header.flags & 1U) != 0 ? ResolveFloatOperand(operand.x) : operand.x;
        scaleY = (operand.header.flags & 2U) != 0 ? ResolveFloatOperand(operand.y) : operand.y;
        flags |= 8U;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 106:
    {
        const AnmVmFloatPairAssignment &operand = *reinterpret_cast<const AnmVmFloatPairAssignment *>(instruction);
        unknown058 = (operand.header.flags & 1U) != 0 ? ResolveFloatOperand(operand.x) : operand.x;
        unknown05C = (operand.header.flags & 2U) != 0 ? ResolveFloatOperand(operand.y) : operand.y;
        flags |= 0x10U;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 51:
    {
        unsigned char *colorBytes = reinterpret_cast<unsigned char *>(&color);
        colorBytes[3] = (unsigned char)IntegerSource(*this, instruction, 8, 1U);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 52:
    {
        unsigned char *colorBytes = reinterpret_cast<unsigned char *>(&color);
        colorBytes[2] = (unsigned char)IntegerSource(*this, instruction, 8, 1U);
        colorBytes[1] = (unsigned char)IntegerSource(*this, instruction, 12, 2U);
        colorBytes[0] = (unsigned char)IntegerSource(*this, instruction, 16, 4U);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 77:
    {
        unsigned char *colorBytes = reinterpret_cast<unsigned char *>(&secondaryColor);
        colorBytes[3] = (unsigned char)IntegerSource(*this, instruction, 8, 1U);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 76:
    {
        unsigned char *colorBytes = reinterpret_cast<unsigned char *>(&secondaryColor);
        colorBytes[2] = (unsigned char)IntegerSource(*this, instruction, 8, 1U);
        colorBytes[1] = (unsigned char)IntegerSource(*this, instruction, 12, 2U);
        colorBytes[0] = (unsigned char)IntegerSource(*this, instruction, 16, 4U);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 61:
        flags ^= 0x400U;
        flags |= 8U;
        scaleX *= -1.0f;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;

    case 62:
        flags ^= 0x800U;
        flags |= 8U;
        scaleY *= -1.0f;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;

    case 49:
    {
        const AnmVmVectorOperands &op = *reinterpret_cast<const AnmVmVectorOperands *>(instruction);
        unknown024 = (op.header.flags & 1U) != 0 ? ResolveFloatOperand(op.x) : op.x;
        unknown028 = (op.header.flags & 2U) != 0 ? ResolveFloatOperand(op.y) : op.y;
        const float z = (op.header.flags & 4U) != 0 ? ResolveFloatOperand(op.z) : op.z;
        flags |= 4U;
        unknown02C = z;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 53:
    {
        const AnmVmVectorOperands &op = *reinterpret_cast<const AnmVmVectorOperands *>(instruction);
        scriptVector.x = (op.header.flags & 1U) != 0 ? ResolveFloatOperand(op.x) : op.x;
        scriptVector.y = (op.header.flags & 2U) != 0 ? ResolveFloatOperand(op.y) : op.y;
        const float z = (op.header.flags & 4U) != 0 ? ResolveFloatOperand(op.z) : op.z;
        flags |= 4U;
        scriptVector.z = z;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 54:
    {
        const AnmVmFloatPairAssignment &operand = *reinterpret_cast<const AnmVmFloatPairAssignment *>(instruction);
        unknown050 = (operand.header.flags & 1U) != 0 ? ResolveFloatOperand(operand.x) : operand.x;
        unknown054 = (operand.header.flags & 2U) != 0 ? ResolveFloatOperand(operand.y) : operand.y;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 55:
    {
        const unsigned int duration = (unsigned int)IntegerSource(*this, instruction, 12, 2U);
        const unsigned char parameter1 = InstructionBytes(instruction)[8];
        const unsigned char alpha = reinterpret_cast<unsigned char *>(&color)[3];
        SetEffectState(duration, 0, alpha, parameter1);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 66:
        flags ^= (((unsigned int)ReadInstructionInteger(instruction, 8) << 5) ^ flags) & 0x000000E0U;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;

    case 48:
    {
        const AnmVmVectorOperands &op = *reinterpret_cast<const AnmVmVectorOperands *>(instruction);
        if ((flags & 0x200U) == 0)
        {
            const float z = (op.header.flags & 4U) != 0 ? ResolveFloatOperand(op.z) : op.z;
            const float y = (op.header.flags & 2U) != 0 ? ResolveFloatOperand(op.y) : op.y;
            const float x = (op.header.flags & 1U) != 0 ? ResolveFloatOperand(op.x) : op.x;
            const ZunVec3 value = { x, y, z };
            memcpy(&secondaryPosition, &value, sizeof(value));
        }
        else
        {
            const float z = (op.header.flags & 4U) != 0 ? ResolveFloatOperand(op.z) : op.z;
            const float y = (op.header.flags & 2U) != 0 ? ResolveFloatOperand(op.y) : op.y;
            const float x = (op.header.flags & 1U) != 0 ? ResolveFloatOperand(op.x) : op.x;
            const ZunVec3 value = { x, y, z };
            memcpy(&alternatePosition, &value, sizeof(value));
        }
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 75:
    {
        const int frameOffset = IntegerSource(*this, instruction, 8, 1U);
        timer070.Add((float)-frameOffset);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 72:
        flags = (flags & ~0x00000001U) |
            ((unsigned int)ReadInstructionInteger(instruction, 8) & 1U);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;

    case 65:
    {
        flags = (flags & ~0x00300000U) |
            (((unsigned int)ReadInstructionUnsignedShort(instruction, 8) << 20) & 0x00300000U);
        flags = (flags & ~0x00C00000U) |
            (((unsigned int)ReadInstructionUnsignedShort(instruction, 10) << 22) & 0x00C00000U);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 70:
    {
        const AnmVmFloatAssignment &operand = *reinterpret_cast<const AnmVmFloatAssignment *>(instruction);
        textureOffsetX = (operand.header.flags & 1U) != 0 ? ResolveFloatOperand(operand.value) : operand.value;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 71:
    {
        const AnmVmFloatAssignment &operand = *reinterpret_cast<const AnmVmFloatAssignment *>(instruction);
        textureOffsetY = (operand.header.flags & 1U) != 0 ? ResolveFloatOperand(operand.value) : operand.value;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 73:
        flags = (flags & ~0x00001000U) |
            (((unsigned int)ReadInstructionInteger(instruction, 8) << 12) & 0x00001000U);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;

    case 74:
        flags = (flags & ~0x00004000U) |
            (((unsigned int)ReadInstructionInteger(instruction, 8) << 14) & 0x00004000U);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;

    case 89:
        stateFlags = (stateFlags & ~4U) |
            (((unsigned int)ReadInstructionInteger(instruction, 8) << 2) & 4U);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;

    case 56:
    {
        const AnmVmViewTransitionOperands &op = *reinterpret_cast<const AnmVmViewTransitionOperands *>(instruction);
        viewMode = (op.header.flags & 1U) != 0 ? ResolveIntegerOperand(op.mode) : op.mode;
        viewReferenceA = g_AnmDefaultViewAnchor;
        viewReferenceB = g_AnmDefaultViewAnchor;
        viewFlags = op.flags;

        if ((flags & 0x200U) == 0)
        {
            viewPosition = secondaryPosition;
        }
        else
        {
            viewPosition = alternatePosition;
        }

        // The target resolves Z, Y, X; resolving an indirect random operand
        // advances the VM RNG, so preserve that order before assigning fields.
        const float viewTargetZ = (op.header.flags & 0x10U) != 0 ? ResolveFloatOperand(op.z) : op.z;
        const float viewTargetY = (op.header.flags & 8U) != 0 ? ResolveFloatOperand(op.y) : op.y;
        const float viewTargetX = (op.header.flags & 4U) != 0 ? ResolveFloatOperand(op.x) : op.x;
        const ZunVec3 destination = { viewTargetX, viewTargetY, viewTargetZ };
        memcpy(&viewTarget, &destination, sizeof(destination));
        ResetTransitionTimer(&viewPosition);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 100:
    {
        const AnmVmCustomViewTransitionOperands &op = *reinterpret_cast<const AnmVmCustomViewTransitionOperands *>(instruction);
        const ZunVec3 referenceA = {
            (op.header.flags & 2U) != 0 ? ResolveFloatOperand(op.referenceA[0]) : op.referenceA[0],
            (op.header.flags & 4U) != 0 ? ResolveFloatOperand(op.referenceA[1]) : op.referenceA[1],
            (op.header.flags & 8U) != 0 ? ResolveFloatOperand(op.referenceA[2]) : op.referenceA[2]
        };
        const float referenceBX =
            (op.header.flags & 0x80U) != 0 ? ResolveFloatOperand(op.referenceB[0]) : op.referenceB[0];
        // Operand bits 8 and 9 are in the upper byte of the packed mask.
        const float referenceBY =
            (op.header.flags & 0x100U) != 0 ? ResolveFloatOperand(op.referenceB[1]) : op.referenceB[1];
        const float referenceBZ =
            (op.header.flags & 0x200U) != 0 ? ResolveFloatOperand(op.referenceB[2]) : op.referenceB[2];
        const int duration = (op.header.flags & 1U) != 0 ? ResolveIntegerOperand(op.mode) : op.mode;

        viewMode = duration;
        memcpy(&viewReferenceA, &referenceA, sizeof(referenceA));
        viewReferenceB.x = referenceBX;
        viewReferenceB.y = referenceBY;
        viewReferenceB.z = referenceBZ;
        viewFlags = 8;
        if ((flags & 0x200U) == 0)
            viewPosition = secondaryPosition;
        else
            viewPosition = alternatePosition;

        const float viewTargetZ = (op.header.flags & 0x40U) != 0 ? ResolveFloatOperand(op.destination[2]) : op.destination[2];
        const float viewTargetY = (op.header.flags & 0x20U) != 0 ? ResolveFloatOperand(op.destination[1]) : op.destination[1];
        const float viewTargetX = (op.header.flags & 0x10U) != 0 ? ResolveFloatOperand(op.destination[0]) : op.destination[0];
        // Publish each rounded destination lane as a binary32 copy.
        const float destinationX = viewTargetX;
        memcpy(&viewTarget.x, &destinationX, sizeof(float));
        const float destinationY = viewTargetY;
        memcpy(&viewTarget.y, &destinationY, sizeof(float));
        const float destinationZ = viewTargetZ;
        memcpy(&viewTarget.z, &destinationZ, sizeof(float));
        ResetTransitionTimer(&viewPosition);
        goto AnmVmUpdateInstructionAdvance;
    }

    case 57:
    {
        const unsigned char *source = reinterpret_cast<const unsigned char *>(&color);
        const unsigned char current[3] = {source[0], source[1], source[2]};
        const unsigned char first = (unsigned char)IntegerSource(*this, instruction, 24, 0x10U);
        const unsigned char second = (unsigned char)IntegerSource(*this, instruction, 20, 8U);
        const unsigned char third = (unsigned char)IntegerSource(*this, instruction, 16, 4U);
        const unsigned char target[3] = {first, second, third};
        SetColorTransition(
            current, target,
            IntegerSource(*this, instruction, 8, 1U),
            InstructionBytes(instruction)[12]);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 58:
    {
        const unsigned char parameter1 = (unsigned char)IntegerSource(*this, instruction, 16, 4U);
        const unsigned int duration = (unsigned int)IntegerSource(*this, instruction, 8, 1U);
        const unsigned char mode = InstructionBytes(instruction)[12];
        const unsigned char alpha = reinterpret_cast<unsigned char *>(&color)[3];
        SetEffectState(duration, mode, alpha, parameter1);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 78:
    {
        const AnmVmColorRecord &op = *reinterpret_cast<const AnmVmColorRecord *>(instruction);
        const unsigned char *source = reinterpret_cast<const unsigned char *>(&secondaryColor);
        const unsigned char current[3] = {source[0], source[1], source[2]};
        const unsigned char red = static_cast<unsigned char>(
            (op.header.flags & 0x10U) != 0 ? ResolveIntegerOperand(op.red) : op.red);
        int green;
        if ((op.header.flags & 8U) != 0)
            green = ResolveIntegerOperand(op.green);
        else
            green = op.green;
        const int blue = (op.header.flags & 4U) != 0 ? ResolveIntegerOperand(op.blue) : op.blue;
        const unsigned char target[3] = {
            red,
            static_cast<unsigned char>(green),
            static_cast<unsigned char>(blue)
        };
        const int duration = (op.header.flags & 1U) != 0 ? ResolveIntegerOperand(op.duration) : op.duration;
        SetSecondaryColorTransition(current, target, duration, op.mode);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 79:
    {
        const unsigned char parameter1 = (unsigned char)IntegerSource(*this, instruction, 16, 4U);
        const unsigned int duration = (unsigned int)IntegerSource(*this, instruction, 8, 1U);
        const unsigned char mode = InstructionBytes(instruction)[12];
        const unsigned char alpha = reinterpret_cast<unsigned char *>(&secondaryColor)[3];
        SetSecondaryEffectState(duration, mode, alpha, parameter1);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 59:
    {
        const AnmVmPositionInstruction &op = *reinterpret_cast<const AnmVmPositionInstruction *>(instruction);
        const float targetZ = (op.header.flags & 0x10U) != 0 ? ResolveFloatOperand(op.z) : op.z;
        const float targetY = (op.header.flags & 8U) != 0 ? ResolveFloatOperand(op.y) : op.y;
        const float targetX = (op.header.flags & 4U) != 0 ? ResolveFloatOperand(op.x) : op.x;
        const float target[3] = {targetX, targetY, targetZ};
        const int duration = (op.header.flags & 1U) != 0 ? ResolveIntegerOperand(op.duration) : op.duration;
        positionTransition.duration = duration;

        const ZunVec3 &reference = g_AnmDefaultViewAnchor;
        // The target copies these transition lanes as raw dwords; memcpy
        // preserves the bitwise stores instead of routing them through x87.
        memcpy(&positionTransition.values[6], &reference, sizeof(reference));
        memcpy(&positionTransition.values[9], &reference, sizeof(reference));
        positionTransition.mode = (unsigned int)op.mode;

        memcpy(&positionTransition.values[0], &unknown024, sizeof(float) * 3);
        memcpy(&positionTransition.values[3], target, sizeof(target));
        ResetTransitionTimer(&positionTransition);
        flags |= 4U;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 113:
    {
        const AnmVmScalarTransitionOperands &op = *reinterpret_cast<const AnmVmScalarTransitionOperands *>(instruction);
        const float input = (op.header.flags & 4U) != 0 ? ResolveFloatOperand(op.goal) : op.goal;
        const float goal = NormalizeAngle(input);
        const float origin = NormalizeAngle(unknown02C);
        const float tangent = NormalizeAngle(0.0f);
        AnmVmScalarTransition &transition = viewTransition;
        transition.duration = (op.header.flags & 1U) != 0 ? ResolveIntegerOperand(op.duration) : op.duration;
        transition.values[2] = tangent;
        transition.values[3] = tangent;
        transition.mode = op.mode;
        transition.values[0] = origin;
        transition.values[1] = goal;
        ResetViewTransitionTimer(&transition);
        flags |= 4U;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 60:
    {
        const AnmVmScaleInstruction &op = *reinterpret_cast<const AnmVmScaleInstruction *>(instruction);
        const float targetY = (op.header.flags & 8U) != 0 ? ResolveFloatOperand(op.y) : op.y;
        const float targetX = (op.header.flags & 4U) != 0 ? ResolveFloatOperand(op.x) : op.x;
        const float target[2] = {targetX, targetY};
        const int duration = (op.header.flags & 1U) != 0 ? ResolveIntegerOperand(op.duration) : op.duration;
        const unsigned char mode = (unsigned char)op.mode;
        // The setter reads the VM's live XY pair, not a temporary copy.
        SetScaleTransition(&scaleX, target, duration, mode);
        flags |= 8U;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 107:
    {
        const AnmVmScaleInstruction &op = *reinterpret_cast<const AnmVmScaleInstruction *>(instruction);
        const float targetY = (op.header.flags & 8U) != 0 ? ResolveFloatOperand(op.y) : op.y;
        const float targetX = (op.header.flags & 4U) != 0 ? ResolveFloatOperand(op.x) : op.x;
        const float target[2] = {targetX, targetY};
        SetSecondaryScaleTransition(
            &unknown058,
            target,
            (op.header.flags & 1U) != 0 ? ResolveIntegerOperand(op.duration) : op.duration,
            (unsigned char)op.mode);
        flags |= 0x10U;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 93:
    {
        const AnmVmScalarTransitionOperands &op = *reinterpret_cast<const AnmVmScalarTransitionOperands *>(instruction);
        // Resolve the target before the duration: either operand can advance the RNG.
        const float goal = (op.header.flags & 4U) != 0 ? ResolveFloatOperand(op.goal) : op.goal;
        textureOffsetXTransition.duration = (op.header.flags & 1U) != 0 ? ResolveIntegerOperand(op.duration) : op.duration;
        textureOffsetXTransition.values[2] = 0.0f;
        textureOffsetXTransition.values[3] = 0.0f;
        const unsigned int mode = op.mode;
        textureOffsetXTransition.values[0] = textureOffsetX;
        textureOffsetXTransition.mode = mode;
        textureOffsetXTransition.values[1] = goal;
        ResetScalarTransitionTimer(&textureOffsetXTransition);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 94:
    {
        const AnmVmScalarTransitionOperands &op = *reinterpret_cast<const AnmVmScalarTransitionOperands *>(instruction);
        const float goal = (op.header.flags & 4U) != 0 ? ResolveFloatOperand(op.goal) : op.goal;
        AnmVmScalarTransition &transition = textureOffsetYTransition;
        transition.duration = (op.header.flags & 1U) != 0 ? ResolveIntegerOperand(op.duration) : op.duration;
        transition.values[2] = 0.0f;
        transition.values[3] = 0.0f;
        transition.mode = op.mode;
        transition.values[0] = textureOffsetY;
        transition.values[1] = goal;
        ResetScalarTransitionTimer(&transition);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 67:
        flags ^= (((unsigned int)ReadInstructionInteger(instruction, 8) << 24) ^ flags) & 0x1F000000U;
        if ((flags & 0x1F000000U) == 0x0A000000U)
        {
            StartEffect10();
        }
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;

    case 83:
    {
        const ZunVec3 oldPosition = position;
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        secondaryPosition = oldPosition;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 84:
    {
        flags = (flags & 0xE9FFFFFFU) | 0x09000000U;
        const int vertexCount = IntegerSource(*this, instruction, 8, 1U);
        extraData = malloc(sizeof(AnmVmEffect10Vertex) * 2 * vertexCount);
        goto AnmVmUpdateInstructionAdvance;
    }

    case 101:
    {
        flags = (flags & 0xEDFFFFFFU) | 0x0D000000U;
        const int vertexCount = IntegerSource(*this, instruction, 8, 1U);
        extraData = malloc(sizeof(AnmVmEffect10Vertex) * 2 * vertexCount);
        goto AnmVmUpdateInstructionAdvance;
    }

    case 114:
    {
        flags = (flags & 0xEEFFFFFFU) | 0x0E000000U;
        const int vertexCount = IntegerSource(*this, instruction, 8, 1U);
        extraData = malloc(sizeof(AnmVmEffect10Vertex) * 2 * vertexCount);
        goto AnmVmUpdateInstructionAdvance;
    }

    case 98:
        UpdateTextureRectFromView();
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;

    case 99:
        stateFlags = (stateFlags & ~0x20U) |
            (((unsigned int)IntegerSource(*this, instruction, 8, 1U) << 5) & 0x20U);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;

    case 103:
    {
        const AnmVmFloatPairAssignment &operand = *reinterpret_cast<const AnmVmFloatPairAssignment *>(instruction);
        flags = (flags & 0xEFFFFFFFU) | 0x0F000000U;
        uvScrollX = (operand.header.flags & 1U) != 0 ? ResolveFloatOperand(operand.x) : operand.x;
        uvScrollY = (operand.header.flags & 2U) != 0 ? ResolveFloatOperand(operand.y) : operand.y;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 108:
    {
        const AnmVmFloatPairAssignment &operand = *reinterpret_cast<const AnmVmFloatPairAssignment *>(instruction);
        flags = (flags & 0xF3FFFFFFU) | 0x13000000U;
        uvScrollX = (operand.header.flags & 1U) != 0 ? ResolveFloatOperand(operand.x) : operand.x;
        uvScrollY = (operand.header.flags & 2U) != 0 ? ResolveFloatOperand(operand.y) : operand.y;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 109:
    {
        const AnmVmFloatPairAssignment &operand = *reinterpret_cast<const AnmVmFloatPairAssignment *>(instruction);
        flags = (flags & 0xF4FFFFFFU) | 0x14000000U;
        uvScrollX = (operand.header.flags & 1U) != 0 ? ResolveFloatOperand(operand.x) : operand.x;
        uvScrollY = (operand.header.flags & 2U) != 0 ? ResolveFloatOperand(operand.y) : operand.y;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 110:
    {
        const AnmVmFloatPairAssignment &operand = *reinterpret_cast<const AnmVmFloatPairAssignment *>(instruction);
        flags = (flags & 0xF5FFFFFFU) | 0x15000000U;
        uvScrollX = (operand.header.flags & 1U) != 0 ? ResolveFloatOperand(operand.x) : operand.x;
        uvScrollY = (operand.header.flags & 2U) != 0 ? ResolveFloatOperand(operand.y) : operand.y;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 104:
    {
        flags = (flags & 0xF0FFFFFFU) | 0x10000000U;
        const AnmVmEffectScrollOperands &op = *reinterpret_cast<const AnmVmEffectScrollOperands *>(instruction);
        if ((op.header.flags & 1U) != 0)
        {
            uvScrollX = ResolveFloatOperand(op.scroll);
        }
        else
        {
            uvScrollX = op.scroll;
        }
        goto AnmVmUpdateWriteEffectCount;
    }

    case 105:
    {
        flags = (flags & 0xF1FFFFFFU) | 0x11000000U;
        const AnmVmEffectScrollOperands &op = *reinterpret_cast<const AnmVmEffectScrollOperands *>(instruction);
        floatValue = (op.header.flags & 1U) != 0 ? ResolveFloatOperand(op.scroll) : op.scroll;
        uvScrollX = floatValue;
    }
AnmVmUpdateWriteEffectCount:
        integerVariables[0] = IntegerSource(*this, instruction, 12, 2U);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;

    case 112:
        stateFlags = (stateFlags & ~0x100U) |
            (((unsigned int)IntegerSource(*this, instruction, 8, 1U) << 8) & 0x100U);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;

    case 6:
        *IntegerDestination(*this, instruction) =
            IntegerSource(*this, instruction, 12, 2U);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;

    case 7:
    {
        const AnmVmFloatUpdateOperands &op = *reinterpret_cast<const AnmVmFloatUpdateOperands *>(instruction);
        *FloatDestination(*this, instruction) =
            (op.header.flags & 2U) != 0 ? ResolveFloatOperand(op.value) : op.value;
        goto AnmVmUpdateInstructionAdvance;
    }

    case 18:
    {
        const int left = IntegerSource(*this, instruction, 12, 2U);
        const int right = IntegerSource(*this, instruction, 16, 4U);
        *IntegerDestination(*this, instruction) = left + right;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 19:
    {
        const AnmVmFloatBinaryOperands &op = *reinterpret_cast<const AnmVmFloatBinaryOperands *>(instruction);
        const float left = (op.header.flags & 2U) != 0 ? ResolveFloatOperand(op.left) : op.left;
        const float right = (op.header.flags & 4U) != 0 ? ResolveFloatOperand(op.right) : op.right;
        *FloatDestination(*this, instruction) = left + right;
        goto AnmVmUpdateInstructionAdvance;
    }

    case 20:
    {
        const int left = IntegerSource(*this, instruction, 12, 2U);
        const int right = IntegerSource(*this, instruction, 16, 4U);
        *IntegerDestination(*this, instruction) = left - right;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 21:
    {
        const AnmVmFloatBinaryOperands &op = *reinterpret_cast<const AnmVmFloatBinaryOperands *>(instruction);
        const float left = (op.header.flags & 2U) != 0 ? ResolveFloatOperand(op.left) : op.left;
        const float right = (op.header.flags & 4U) != 0 ? ResolveFloatOperand(op.right) : op.right;
        *FloatDestination(*this, instruction) = left - right;
        goto AnmVmUpdateInstructionAdvance;
    }

    case 22:
    {
        const int left = IntegerSource(*this, instruction, 12, 2U);
        const int right = IntegerSource(*this, instruction, 16, 4U);
        *IntegerDestination(*this, instruction) = left * right;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 23:
    {
        const float left = FloatSource(*this, instruction, 12, 2U);
        const float right = FloatSource(*this, instruction, 16, 4U);
        *FloatDestination(*this, instruction) = left * right;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 24:
    {
        const int left = IntegerSource(*this, instruction, 12, 2U);
        const int right = IntegerSource(*this, instruction, 16, 4U);
        *IntegerDestination(*this, instruction) = left / right;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 25:
    {
        const float left = FloatSource(*this, instruction, 12, 2U);
        const float right = FloatSource(*this, instruction, 16, 4U);
        *FloatDestination(*this, instruction) = left / right;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 26:
    {
        const int left = IntegerSource(*this, instruction, 12, 2U);
        const int right = IntegerSource(*this, instruction, 16, 4U);
        *IntegerDestination(*this, instruction) = left % right;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 27:
    {
        const float right = FloatSource(*this, instruction, 16, 4U);
        const float left = FloatSource(*this, instruction, 12, 2U);
        floatValue = (float)fmod((double)left, (double)right);
        goto AnmVmUpdateStoreUnaryFloat;
    }

    case 8:
    {
        const int operand = IntegerSource(*this, instruction, 12, 2U);
        integerDestination = IntegerDestination(*this, instruction);
        *integerDestination += operand;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 9:
    {
        const AnmVmFloatUpdateOperands &op = *reinterpret_cast<const AnmVmFloatUpdateOperands *>(instruction);
        const float operand = (op.header.flags & 2U) != 0 ? ResolveFloatOperand(op.value) : op.value;
        floatDestination = FloatDestination(*this, instruction);
        *floatDestination += operand;
        goto AnmVmUpdateInstructionAdvance;
    }

    case 10:
    {
        const int operand = IntegerSource(*this, instruction, 12, 2U);
        integerDestination = IntegerDestination(*this, instruction);
        *integerDestination -= operand;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 11:
    {
        const AnmVmFloatUpdateOperands &op = *reinterpret_cast<const AnmVmFloatUpdateOperands *>(instruction);
        const float operand = (op.header.flags & 2U) != 0 ? ResolveFloatOperand(op.value) : op.value;
        floatDestination = FloatDestination(*this, instruction);
        *floatDestination -= operand;
        goto AnmVmUpdateInstructionAdvance;
    }

    case 12:
    {
        const int operand = IntegerSource(*this, instruction, 12, 2U);
        integerDestination = IntegerDestination(*this, instruction);
        *integerDestination *= operand;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 13:
    {
        const AnmVmFloatUpdateOperands &op = *reinterpret_cast<const AnmVmFloatUpdateOperands *>(instruction);
        const float operand = (op.header.flags & 2U) != 0 ? ResolveFloatOperand(op.value) : op.value;
        floatDestination = FloatDestination(*this, instruction);
        *floatDestination *= operand;
        goto AnmVmUpdateInstructionAdvance;
    }

    case 14:
    {
        const int operand = IntegerSource(*this, instruction, 12, 2U);
        integerDestination = IntegerDestination(*this, instruction);
        *integerDestination /= operand;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 15:
    {
        const AnmVmFloatUpdateOperands &op = *reinterpret_cast<const AnmVmFloatUpdateOperands *>(instruction);
        const float operand = (op.header.flags & 2U) != 0 ? ResolveFloatOperand(op.value) : op.value;
        floatDestination = FloatDestination(*this, instruction);
        *floatDestination /= operand;
        goto AnmVmUpdateInstructionAdvance;
    }

    case 16:
    {
        const int operand = IntegerSource(*this, instruction, 12, 2U);
        integerDestination = IntegerDestination(*this, instruction);
        *integerDestination %= operand;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 17:
    {
        const float right = FloatSource(*this, instruction, 12, 2U);
        const float left = FloatSource(*this, instruction, 8, 1U);
        floatValue = (float)fmod((double)left, (double)right);
        goto AnmVmUpdateStoreUnaryFloat;
    }

    case 40:
    {
        unsigned int value;
        if ((stateFlags & 2U) != 0)
        {
            const unsigned int limit =
                (unsigned int)IntegerSource(*this, instruction, 12, 2U);
            if (limit != 0)
            {
                value = g_AnmUiRng.GetU32() % limit;
                goto AnmVmUpdateStoreRandomInteger;
            }
        }
        else
        {
            const unsigned int limit =
                (unsigned int)IntegerSource(*this, instruction, 12, 2U);
            if (limit != 0)
            {
                value = g_AnmEffectRng.GetU32() % limit;
                goto AnmVmUpdateStoreRandomInteger;
            }
        }
        // A zero limit publishes zero without consuming either RNG.
        value = 0;
AnmVmUpdateStoreRandomInteger:
        *IntegerDestination(*this, instruction) = (int)value;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 41:
    {
        const bool useUiRandom = (stateFlags & 2U) != 0;
        float limit = ReadInstructionFloat(instruction, 12);
        float value;
        if (useUiRandom)
        {
            if ((InstructionOperandFlags(instruction) & 2U) != 0)
            {
                limit = ResolveFloatOperand(limit);
            }
            value = g_AnmUiRng.GetFloat(limit);
        }
        else
        {
            if ((InstructionOperandFlags(instruction) & 2U) != 0)
            {
                limit = ResolveFloatOperand(limit);
            }
            value = g_AnmEffectRng.GetFloat(limit);
        }
        float *destination = FloatDestination(*this, instruction);
        *destination = value;
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 42:
    {
        const double value = (double)FloatSource(*this, instruction, 12, 2U);
        floatValue = (float)sin(value);
        goto AnmVmUpdateStoreUnaryFloat;
    }

    case 43:
    {
        const double value = (double)FloatSource(*this, instruction, 12, 2U);
        floatValue = (float)cos(value);
        goto AnmVmUpdateStoreUnaryFloat;
    }

    case 44:
    {
        const double value = (double)FloatSource(*this, instruction, 12, 2U);
        floatValue = (float)tan(value);
        goto AnmVmUpdateStoreUnaryFloat;
    }

    case 45:
    {
        const double value = (double)FloatSource(*this, instruction, 12, 2U);
        floatValue = (float)acos(value);
        goto AnmVmUpdateStoreUnaryFloat;
    }

    case 46:
    {
        const double value = (double)FloatSource(*this, instruction, 12, 2U);
        floatValue = (float)atan(value);
        goto AnmVmUpdateStoreUnaryFloat;
    }

AnmVmUpdateStoreUnaryFloat:
    *FloatDestination(*this, instruction) = floatValue;
    scriptDataOffsetCopy = NextInstructionAddress(instruction);
    continue;

    case 47:
    {
        const float angle = FloatSource(*this, instruction, 8, 1U);
        float *destination = FloatDestination(*this, instruction);
        *destination = AddAngles(angle, 0.0f);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;
    }

    case 85:
        flags = (flags & 0x7FFFFFFFU) |
            ((unsigned int)InstructionBytes(instruction)[8] << 31);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;

    case 68:
        scriptState = (int)InstructionBytes(instruction)[8];
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;

    case 80:
        flags = (flags & ~0x00030000U) |
            (((unsigned int)InstructionBytes(instruction)[8] << 16) & 0x00030000U);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;

    case 82:
        flags = (flags & ~0x40000000U) |
            (((unsigned int)InstructionBytes(instruction)[8] << 30) & 0x40000000U);
        scriptDataOffsetCopy = NextInstructionAddress(instruction);
        continue;

    case 87:
        stateFlags = (stateFlags & ~2U) |
            (((unsigned int)InstructionBytes(instruction)[8] << 1) & 2U);
        break;

    default:
        break;
    }

AnmVmUpdateInstructionAdvance:
            scriptDataOffsetCopy = NextInstructionAddress(instruction);
            continue;

AnmVmUpdateConditionalBranch:
            SetUpdateTimerCurrent(&timer070, ReadInstructionInteger(instruction, 20));
            scriptDataOffsetCopy = scriptDataOffset + ReadInstructionInteger(instruction, 16);
            continue;
    }
    goto AnmVmUpdateAfterScript;

AnmVmUpdateWaitNoFrame:
    flags |= 0x2000U;
AnmVmUpdateHoldTimer:
    timer070.Add(-1.0f);
    goto AnmVmUpdateAfterScript;

AnmVmUpdateAfterScript:
    {
        if (scriptVector.x != 0.0f)
        {
            unknown024 = AddAngles(
                unknown024, g_TimeScale * scriptVector.x);
            flags |= 4U;
        }

        if (scriptVector.y != 0.0f)
        {
            unknown028 = AddAngles(
                unknown028, g_TimeScale * scriptVector.y);
            flags |= 4U;
        }

        if (scriptVector.z != 0.0f)
        {
            unknown02C = AddAngles(
                unknown02C, g_TimeScale * scriptVector.z);
            flags |= 4U;
        }

        if (unknown054 != 0.0f)
        {
            scaleY += g_TimeScale * unknown054;
            flags |= 8U;
        }

        if (unknown050 != 0.0f)
        {
            scaleX += unknown050 * g_TimeScale;
            flags |= 0x0CU;
        }

        textureScrollX += g_TimeScale * textureOffsetX;
        if (1.0f <= textureScrollX)
        {
            textureScrollX -= 1.0f;
        }
        else if (textureScrollX < 0.0f)
        {
            textureScrollX += 1.0f;
        }

        textureScrollY += textureOffsetY * g_TimeScale;
        if (textureScrollY >= 1.0f)
        {
            textureScrollY -= 1.0f;
        }
        else if (textureScrollY < 0.0f)
        {
            textureScrollY += 1.0f;
        }

        if ((flags & 0x4000U) != 0)
        {
            position.x += g_AnmPositionOffset.x;
            position.y += g_AnmPositionOffset.y;
            position.z += g_AnmPositionOffset.z;
        }
    }

    if ((stateFlags & 0x20U) != 0)
    {
        // These are separate output vectors, shared by all view-mode paths.
        ZunVec3 topLeft, topRight, bottomLeft, bottomRight;
        switch ((flags >> 24) & 0x1FU)
        {
        case 0:
            BuildAnmVmViewCornersMode0(this, &topLeft.x, &topRight.x, &bottomLeft.x, &bottomRight.x);
            break;
        case 1:
            BuildAnmVmViewCornersMode1(this, &topLeft.x, &topRight.x, &bottomLeft.x, &bottomRight.x);
            break;
        case 2:
        case 3:
            BuildAnmVmViewCornersMode23(this, &topLeft.x, &topRight.x, &bottomLeft.x, &bottomRight.x);
            break;
        }

        const float textureWidth = 640.0f;
        const float textureHeight = 480.0f;
        float *textureCoordinates = &textureRect[0][0];
        textureCoordinates[0] = topLeft.x / textureWidth;
        textureCoordinates[1] = topLeft.y / textureHeight;
        if (textureCoordinates[0] < 0.0f) textureCoordinates[0] = 0.0f;
        if (textureCoordinates[1] < 0.0f) textureCoordinates[1] = 0.0f;
        textureCoordinates[2] = topRight.x / textureWidth;
        textureCoordinates[3] = topRight.y / textureHeight;
        if (textureCoordinates[2] < 0.0f) textureCoordinates[2] = 0.0f;
        if (textureCoordinates[3] < 0.0f) textureCoordinates[3] = 0.0f;
        textureCoordinates[4] = bottomLeft.x / textureWidth;
        textureCoordinates[5] = bottomLeft.y / textureHeight;
        if (textureCoordinates[4] < 0.0f) textureCoordinates[4] = 0.0f;
        if (textureCoordinates[5] < 0.0f) textureCoordinates[5] = 0.0f;
        textureCoordinates[6] = bottomRight.x / textureWidth;
        textureCoordinates[7] = bottomRight.y / textureHeight;
        if (textureCoordinates[6] < 0.0f) textureCoordinates[6] = 0.0f;
        if (textureCoordinates[7] < 0.0f) textureCoordinates[7] = 0.0f;

    }


    if (viewMode != 0)
    {
        AnmVmVectorTransition *transition =
            reinterpret_cast<AnmVmVectorTransition *>(&viewPosition);
        if ((flags & 0x200U) != 0)
        {
            ZunVec3 value;
            memcpy(&alternatePosition, InterpolateVector(transition, &value.x),
                sizeof(alternatePosition));
        }
        else
        {
            ZunVec3 value;
            memcpy(&secondaryPosition, InterpolateVector(transition, &value.x),
                sizeof(secondaryPosition));
        }
    }

    if (vm->colorTransition.duration != 0)
    {
        int temporary[3];
        InterpolateColorVector(&vm->colorTransition, temporary);
        unsigned char *channels = reinterpret_cast<unsigned char *>(&vm->color);
        const unsigned char lane2 = static_cast<unsigned char>(temporary[2]);
        const unsigned char lane1 = static_cast<unsigned char>(temporary[1]);
        const unsigned char lane0 = static_cast<unsigned char>(temporary[0]);
        channels[2] = lane2;
        channels[1] = lane1;
        channels[0] = lane0;
    }

    if (effectTransition.duration != 0)
    {
        unsigned char *channels = reinterpret_cast<unsigned char *>(&color);
        channels[3] = (unsigned char)InterpolateInteger(&effectTransition);
    }

    if (scaleTransition.duration != 0)
    {
        const th128::IbVec2 value =
            reinterpret_cast<AnmScaleInterpolator *>(&scaleTransition)->InterpolateScale();
        memcpy(&scaleX, &value, sizeof(value));
        flags |= 8U;
    }

    if (secondaryScaleTransition.duration != 0)
    {
        const th128::IbVec2 value =
            reinterpret_cast<AnmScaleInterpolator *>(&secondaryScaleTransition)->InterpolateScale();
        memcpy(&scale2X, &value, sizeof(value));
        flags |= 0x10U;
    }

    if (positionTransition.duration != 0)
    {
        float value[3];
        memcpy(&unknown024, InterpolateVector(&positionTransition, value), sizeof(ZunVec3));
        flags |= 4U;
    }

    if (viewTransition.duration != 0)
    {
        float value;
        unknown02C = *InterpolateAngle(&viewTransition, &value);
        flags |= 4U;
    }

    if (vm->secondaryColorTransition.duration != 0)
    {
        int temporary[3];
        InterpolateColorVector(&vm->secondaryColorTransition, temporary);
        unsigned char *channels = reinterpret_cast<unsigned char *>(&vm->secondaryColor);
        const unsigned char lane2 = static_cast<unsigned char>(temporary[2]);
        const unsigned char lane1 = static_cast<unsigned char>(temporary[1]);
        const unsigned char lane0 = static_cast<unsigned char>(temporary[0]);
        channels[2] = lane2;
        channels[1] = lane1;
        channels[0] = lane0;
    }

    if (secondaryEffectTransition.duration != 0)
    {
        unsigned char *channels = reinterpret_cast<unsigned char *>(&secondaryColor);
        channels[3] = (unsigned char)InterpolateInteger(&secondaryEffectTransition);
    }

    if (textureOffsetXTransition.duration != 0)
    {
        textureOffsetX = InterpolateLinearScalar(&textureOffsetXTransition);
    }

    if (textureOffsetYTransition.duration != 0)
    {
        textureOffsetY = InterpolateLinearScalar(&textureOffsetYTransition);
    }

    const unsigned int geometryMode = (flags >> 24) & 0x1FU;
    if (geometryMode == 9U)
    {
        int remaining = integerVariables[0] - 1;
        float angle = unknown02C;
        AnmVmEffect10Vertex *pairVertices = static_cast<AnmVmEffect10Vertex *>(extraData);
        const float segments = (float)remaining;
        const float angleStep = (float)(kAnmVmGeometryTwoPi / (double)segments);
        float v = 0.0f;
        const float vStep = integerVariables[1] / segments;
        const AnmVm *parent = parentVm;

        const ZunVec3 localOffset = {
            alternatePosition.x + secondaryPosition.x,
            alternatePosition.y + secondaryPosition.y,
            alternatePosition.z + secondaryPosition.z
        };
        ZunVec3 center = {
            localOffset.x + position.x,
            position.y + localOffset.y,
            position.z + localOffset.z
        };

        if (parent != 0)
        {
            const ZunVec3 parentOffset = {
                parent->alternatePosition.x + parent->secondaryPosition.x,
                parent->secondaryPosition.y + parent->alternatePosition.y,
                parent->secondaryPosition.z + parent->alternatePosition.z
            };
            const ZunVec3 parentCenter = {
                parentOffset.x + parent->position.x,
                parent->position.y + parentOffset.y,
                parent->position.z + parentOffset.z
            };
            center.x = center.x + parentCenter.x;
            center.y = parentCenter.y + center.y;
            center.z = parentCenter.z + center.z;
        }

        const unsigned int vertexColor =
            (flags & 0x00030000U) == 0 ? color : secondaryColor;

        if (remaining > 0)
        {
            const float vertexZ = (float)(center.z + 0.0);
            do
            {
                pairVertices[0].color = vertexColor;
                pairVertices[0].reciprocalW = 1.0f;
                pairVertices[0].u = textureScrollX + textureRect[0][0];
                pairVertices[0].v = v + textureScrollY;
                pairVertices[0].SetPolarForUpdate(angle, (float)(scaleX * 0.5 + scaleY));
                pairVertices[0].x = center.x + pairVertices[0].x;
                pairVertices[0].y = center.y + pairVertices[0].y;
                pairVertices[0].z = vertexZ;

                pairVertices[1].color = vertexColor;
                pairVertices[1].reciprocalW = 1.0f;
                pairVertices[1].u = textureRect[0][2] + textureScrollX;
                pairVertices[1].v = v + textureScrollY;
                pairVertices[1].SetPolarForUpdate(angle, (float)(scaleY - scaleX * 0.5));
                pairVertices[1].x = center.x + pairVertices[1].x;
                pairVertices[1].y = center.y + pairVertices[1].y;
                pairVertices[1].z = vertexZ;
                v = vStep + v;
                angle = AddAngles(angle, angleStep);
                pairVertices += 2;
            } while (--remaining != 0);
        }

        // Close the strip by copying the first pair with the final V values.
        pairVertices[0] = static_cast<AnmVmEffect10Vertex *>(extraData)[0];
        pairVertices[0].v = v + textureScrollY;
        pairVertices[1] = static_cast<AnmVmEffect10Vertex *>(extraData)[1];
        pairVertices[1].v = v + textureScrollY;
    }
    else if (geometryMode == 13U || geometryMode == 14U)
    {
        const int count = integerVariables[0];
        float angle = NormalizeAngle((float)(unknown02C - unknown024 * 0.5));
        AnmVmEffect10Vertex *pairVertices = static_cast<AnmVmEffect10Vertex *>(extraData);
        const float segments = (float)(count - 1);
        const float angleStep = unknown024 / segments;
        float v = 0.0f;
        const float vStep = integerVariables[1] / segments;

        const ZunVec3 localOffset = {
            secondaryPosition.x + alternatePosition.x,
            secondaryPosition.y + alternatePosition.y,
            secondaryPosition.z + alternatePosition.z
        };
        ZunVec3 center = {
            position.x + localOffset.x,
            position.y + localOffset.y,
            position.z + localOffset.z
        };

        if (geometryMode == 14U)
        {
            angle = NormalizeAngle(unknown02C);
        }

        if (const AnmVm *parent = parentVm)
        {
            const ZunVec3 parentOffset = {
                parent->alternatePosition.x + parent->secondaryPosition.x,
                parent->secondaryPosition.y + parent->alternatePosition.y,
                parent->secondaryPosition.z + parent->alternatePosition.z
            };
            const ZunVec3 parentCenter = {
                parent->position.x + parentOffset.x,
                parent->position.y + parentOffset.y,
                parent->position.z + parentOffset.z
            };
            center.x = parentCenter.x + center.x;
            center.y = parentCenter.y + center.y;
            center.z = parentCenter.z + center.z;
        }

        const unsigned int vertexColor =
            (flags & 0x00030000U) == 0 ? color : secondaryColor;
        int remaining = integerVariables[0];
        if (remaining > 0)
        {
            const float vertexZ = (float)(center.z + 0.0);
            do
            {
                pairVertices[0].color = vertexColor;
                pairVertices[0].reciprocalW = 1.0f;
                pairVertices[0].u = textureScrollX + textureRect[0][0];
                pairVertices[0].v = v + textureScrollY;
                pairVertices[0].SetPolarForUpdate(angle, (float)(scaleX * 0.5 + scaleY));
                pairVertices[0].x += center.x;
                pairVertices[0].y = center.y + pairVertices[0].y;
                pairVertices[0].z = vertexZ;

                pairVertices[1].color = vertexColor;
                pairVertices[1].reciprocalW = 1.0f;
                pairVertices[1].u = textureRect[0][2] + textureScrollX;
                pairVertices[1].v = v + textureScrollY;
                pairVertices[1].SetPolarForUpdate(angle, (float)(scaleY - scaleX * 0.5));
                pairVertices[1].x += center.x;
                pairVertices[1].y = center.y + pairVertices[1].y;
                pairVertices[1].z = vertexZ;
                v = vStep + v;
                angle = AddAngles(angle, angleStep);
                pairVertices += 2;
            } while (--remaining != 0);
        }
    }

    if (frameCallback != 0)
    {
        const int callbackResult = frameCallback(this);
        if (callbackResult != 0)
        {
            // The target branches to its early epilogue, which explicitly
            // returns one for both script completion and callback termination.
            // This edge also skips the timer increment and speed restoration.
            return 1;
        }
    }

    timer070.previous = timer070.current;
    // The lower threshold is the widened binary32 value, as in the target.
    if (*timer070.gameSpeed > (double)0.99f && *timer070.gameSpeed < 1.01f)
    {
        ++timer070.current;
        timer070.currentF += 1.0f;
    }
    else
    {
        timer070.currentF += *timer070.gameSpeed;
        // Preserve VC10's __ftol2_sse conversion and its runtime rounding mode.
        timer070.current = (int)timer070.currentF;
    }
    g_TimeScale = savedGameSpeed;
    return 0;
}
