#include "EclVmRun.hpp"

#include <math.h>
#include <stdlib.h>
#include <string.h>

namespace th128 {

static inline int EclRunPushRaw4(EclRunStack *s, int val) {
    if (s->sp + 4 >= 0x1000) {
        return -1;
    }
    *(int *)&s->data[s->sp] = val;
    s->sp += 4;
    return 0;
}

static inline int EclRunPopRaw4(EclRunStack *s, int *outVal) {
    if (s->sp - 4 < 0) {
        return -1;
    }
    s->sp -= 4;
    *outVal = *(int *)&s->data[s->sp];
    return 0;
}

static inline void *EclRunLocalPtr(EclRunStack *s, int offset) {
    int off = s->bp + offset;
    return (unsigned char *)s + off;
}

__forceinline int EclRunStack::Push(const void *val, char typeTag) {
    if (sp + 4 >= 0x1000) {
        return -1;
    }
    if (typeTag != 0) {
        data[sp] = (unsigned char)typeTag;
        sp += 4;
    }
    struct WordTransfer {
        int offset, value;
        WordTransfer(int cursor, int word) : offset(cursor), value(word) {}
    };
    const WordTransfer transfer(sp, *static_cast<const int *>(val));
    *reinterpret_cast<int *>(transfer.offset + data) = transfer.value;
    sp += 4;
    return 0;
}

int EclRunStack::Pop(void *outVal, char expectedType) {
    int *out = (int *)outVal;
    if (sp - 4 < 0) {
        return -1;
    }
    sp -= 4;
    *out = *(int *)&data[sp];
    if (expectedType != 0) {
        sp -= 4;
        char tag = data[sp];
        switch (tag) {
        case 'f':
            if (expectedType == 'i') {
                *out = (int)(*(float *)outVal);
            }
            break;
        case 'i':
            if (expectedType == 'f') {
                *(float *)outVal = (float)(*(int *)outVal);
            }
            break;
        }
    }
    return 0;
}

int EclRunStack::AllocFrame(int size) {
    int oldSp = sp;
    if (oldSp + size >= 0x1000) {
        return -1;
    }
    sp = oldSp + size;
    if (sp + 4 < 0x1000) {
        *(int *)&data[sp] = bp;
        sp += 4;
    }
    bp = oldSp;
    return 0;
}

int EclRunStack::FreeFrame() {
    int oldBp = bp;
    if (sp - 4 >= 0) {
        sp -= 4;
        bp = *(int *)&data[sp];
    }
    sp = oldBp;
    return 0;
}

__declspec(noinline) void __stdcall EclRunRotateVec2(EclRunVec2 *out, const EclRunVec2 *in, float angle) {
    float s = sinf(angle);
    float c = cosf(angle);
    float nx = in->x * c - in->y * s;
    out->y = in->x * s + in->y * c;
    out->x = nx;
}

__declspec(noinline) EclRunContext::EclRunContext() {
    stack.sp = 0;
    stack.bp = 0;
    for (int i = 0; i < 8; ++i) {
        interps[i].timer[4] &= ~1; // interpolator timer flags
    }
    for (int i = 0; i < 8; ++i) {
        interps[i].duration = 0;
    }
}

int EclRunContext::GetIntVar(int id) {
    if (id >= 0) {
        return *(int *)EclRunLocalPtr(&stack, id);
    }
    if (id == -1) {
        if (stack.sp - 4 >= 0) {
            stack.sp -= 4;
            id = *(int *)&stack.data[stack.sp];
            stack.sp -= 4;
            if (stack.data[stack.sp] == 'f') {
                return (int)(*(float *)&id);
            }
        }
        return id;
    }
    return owner->GetIntVar(id);
}

float EclRunContext::GetFloatVar(float id) {
    if (id >= 0.0f) {
        return *(float *)(stack.data + stack.bp + (int)id);
    }
    if (id == -1.0f) {
        float val;
        if (stack.sp - 4 < 0) {
            return id;
        }
        stack.sp -= 4;
        *(int *)&val = *(int *)&stack.data[stack.sp];
        stack.sp -= 4;
        unsigned char tag = stack.data[stack.sp];
        if (tag != 'f' && tag == 'i') {
            val = (float)(*(int *)&val);
        }
        return val;
    }
    return owner->GetFloatVar((int)id);
}

int EclRunContext::GetIntArg(int argIndex) {
    EclRunInstr *instr = curInstr;
    if ((instr->paramMask & (1 << argIndex)) != 0) {
        int id = instr->iargs[argIndex];
        if (id >= 0) {
            return *(int *)EclRunLocalPtr(&stack, id);
        }
        if (id == -1) {
            stack.Pop(&argIndex, 'i');
            return argIndex;
        }
        return owner->GetIntVar(id);
    }
    return instr->iargs[argIndex];
}

float EclRunContext::GetFloatArg(int argIndex) {
    EclRunInstr *instr = curInstr;
    if ((instr->paramMask & (1 << argIndex)) != 0) {
        if (instr->fargs[argIndex] >= 0.0f) {
            return *(float *)(stack.data + stack.bp + (int)instr->fargs[argIndex]);
        }
        if (instr->fargs[argIndex] == -1.0f) {
            float val;
            if (stack.sp - 4 >= 0) {
                stack.sp -= 4;
                *(int *)&val = *(int *)&stack.data[stack.sp];
                stack.sp -= 4;
                unsigned char tag = stack.data[stack.sp];
                if (tag != 'f' && tag == 'i') {
                    val = (float)(*(int *)&val);
                }
            }
            return val;
        }
        return owner->GetFloatVar((int)instr->fargs[argIndex]);
    }
    return instr->fargs[argIndex];
}

int *EclRunContext::GetIntArg0Ptr() {
    EclRunInstr *instr = curInstr;
    if ((instr->paramMask & 1) != 0) {
        int id = instr->iargs[0];
        if (id >= 0) {
            return (int *)EclRunLocalPtr(&stack, id);
        }
        return owner->GetIntVarPtr(id);
    }
    return NULL;
}

float *EclRunContext::GetFloatArgPtr(int argIndex) {
    EclRunInstr *instr = curInstr;
    if ((instr->paramMask & (1 << argIndex)) != 0) {
        if (instr->fargs[argIndex] >= 0.0f) {
            return (float *)EclRunLocalPtr(&stack, (int)instr->fargs[argIndex]);
        }
        return owner->GetFloatVarPtr((int)instr->fargs[argIndex]);
    }
    return NULL;
}

float *EclRunContext::GetFloatArg1Ptr(EclRunInstr *instr) {
    if ((instr->paramMask & 2) != 0) {
        if (instr->fargs[1] >= 0.0f) {
            return (float *)EclRunLocalPtr(&stack, (int)instr->fargs[1]);
        }
        return owner->GetFloatVarPtr((int)instr->fargs[1]);
    }
    return NULL;
}

int EclRunContext::CallSub(EclRunContext *target, int argStartIndex) {
    unsigned int byteOff = curInstr->iargs[0] + argStartIndex * 4 + 4;
    int savedBp = 0;
    int savedSp = target->stack.sp;
    int dstOff = savedSp + 12;
    if (savedSp == 0) {
        EclRunPushRaw4(&target->stack, savedBp);
        dstOff = 16;
    }
    int i = argStartIndex + 1;
    unsigned int operandMask = _rotl(1U, i);
    if (i < curInstr->paramCount) {
        int *dstPtr = (int *)(target->stack.data + dstOff);
        for (; i < curInstr->paramCount; ++i,
                operandMask = _rotl(operandMask, 1), byteOff += 8, ++dstPtr) {
            unsigned char srcType = curInstr->bargs[byteOff];
            if (srcType == 'f' || srcType == 'g') {
                const unsigned short usedMask = curInstr->paramMask;
                const float operand = curInstr->fargs[(byteOff + 4) >> 2];
                float val;
                if ((usedMask & operandMask) != 0)
                    val = GetFloatVar(operand);
                else
                    val = operand;
                if (curInstr->bargs[byteOff + 1] == 'f') {
                    *(float *)dstPtr = val;
                } else {
                    *dstPtr = (int)val;
                }
            } else {
                int val = curInstr->iargs[(byteOff + 4) >> 2];
                if ((curInstr->paramMask & operandMask) != 0) {
                    if (val >= 0) {
                        val = *(int *)EclRunLocalPtr(&stack, val);
                    } else if (val == -1) {
                        if (stack.sp - 4 >= 0) {
                            stack.sp -= 4;
                            union { int word; float real; } popped;
                            memcpy(&popped.word, stack.data + stack.sp, sizeof(popped.word));
                            stack.sp -= 4;
                            val = stack.data[stack.sp] == 'f' ? static_cast<int>(popped.real) : popped.word;
                        }
                    } else {
                        val = owner->GetIntVar(val);
                    }
                }
                if (curInstr->bargs[byteOff + 1] == 'f') {
                    *(float *)dstPtr = (float)val;
                } else {
                    *dstPtr = val;
                }
            }
        }
    }

    int newSp = target->stack.sp;
    if (savedSp != 0) {
        EclRunPopRaw4(&target->stack, &savedBp);
        target->stack.sp = savedSp;
        *(int *)(target->stack.data + savedSp - 4) = savedBp;
    } else {
        target->stack.sp = 4;
    }

    EclRunPushRaw4(&target->stack, newSp);
    // A frame records the caller's time and instruction; an outermost call
    // records two zero words instead.
    if (savedSp != 0) {
        EclRunPushRaw4(&target->stack, *(int *)&time);
        target->stack.Push(&curInstr, 0);
    } else {
        const int noTime = 0;
        target->stack.Push(&noTime, 0);
        EclRunPushRaw4(&target->stack, 0);
    }

    EclRunContext *prevActive = owner->activeContext;
    owner->activeContext = target;
    EclRunVm *vm = owner;
    EclRunInstr *entry = vm->resource->FindSub((const char *)&curInstr->iargs[1]);
    vm->activeContext->curInstr = entry;
    vm->activeContext->time = 0.0f;
    if (vm->activeContext->curInstr == NULL) {
        EclRunSubNotFoundLog((const char *)&curInstr->iargs[1]);
        curInstr = NULL;
        return -1;
    }
    owner->activeContext = prevActive;
    return 0;
}

// Integer results publish their encoded word after the 'i' tag.
static __forceinline int PublishEclInteger(EclRunStack &stack, const void *payload)
{
    if (stack.sp + 4 >= 0x1000)
        return -1;
    stack.data[stack.sp] = 'i';
    stack.sp += 4;
    const int *source = static_cast<const int *>(payload);
    const int word = *source;
    int *dest = reinterpret_cast<int *>(&stack.data[stack.sp]);
    *dest = word;
    stack.sp += 4;
    return 0;
}

// Float results keep their bit pattern when publishing the tagged stack word.
static __forceinline int PublishEclFloatWord(EclRunStack &stack, const float &payload)
{
    if (stack.sp + 4 >= 0x1000)
        return -1;
    stack.data[stack.sp] = 'f';
    stack.sp += 4;
    memcpy(stack.data + stack.sp, &payload, sizeof(payload));
    stack.sp += 4;
    return 0;
}

// Float comparisons consume the encoded word and its tag before converting
// an integer operand. Leave the generic stack reader unchanged for other uses.
static __forceinline int PopEclFloatOperand(EclRunStack &stack, float *out)
{
    if (stack.sp - 4 < 0)
        return -1;
    stack.sp -= 4;
    float &value = *out;
    int &word = reinterpret_cast<int &>(value);
    const unsigned char *const bytes = stack.data;
    word = *reinterpret_cast<const int *>(bytes + stack.sp);
    const int tagOffset = stack.sp - 4;
    stack.sp = tagOffset;
    const char tag = bytes[tagOffset];
    if (tag != 'f' && tag == 'i')
        value = (float)word;
    return 0;
}

// A typed stack operand has a four-byte tag slot below its payload word.
struct EclTaggedOperand {
    char tag;
    unsigned char reserved[3];
    int word;
};

static __forceinline void DecodeEclTaggedFloat(float &value, const int &word, const char &tag)
{
    if (tag != 'f' && tag == 'i')
        value = (float)word;
}

static __forceinline int PopEclTaggedFloat(EclRunStack &stack, float *out)
{
    if (stack.sp - 4 < 0)
        return -1;
    stack.sp -= 4;
    float &value = *out;
    int &word = reinterpret_cast<int &>(value);
    const int tagOffset = stack.sp - 4;
    const EclTaggedOperand &entry = *reinterpret_cast<const EclTaggedOperand *>(stack.data + tagOffset);
    word = entry.word;
    stack.sp = tagOffset;
    const char &tag = entry.tag;
    DecodeEclTaggedFloat(value, word, tag);
    return 0;
}

// Some predicates read the tag through the context after committing the cursor.
static __forceinline int PopEclTaggedFloat(EclRunContext &context, float *out)
{
    EclRunStack &stack = context.stack;
    if (stack.sp - 4 < 0)
        return -1;
    stack.sp -= 4;
    float &value = *out;
    int &word = reinterpret_cast<int &>(value);
    const int tagOffset = stack.sp - 4;
    const EclTaggedOperand &entry = *reinterpret_cast<const EclTaggedOperand *>(stack.data + tagOffset);
    word = entry.word;
    stack.sp = tagOffset;
    const char &tag = *(reinterpret_cast<const char *>(&context) + offsetof(EclRunContext, stack) + stack.sp);
    DecodeEclTaggedFloat(value, word, tag);
    return 0;
}

static __forceinline int PopEclPredicateInteger(EclRunContext &context, int &out)
{
    EclRunStack &stack = context.stack;
    if (stack.sp - 4 < 0)
        return -1;
    stack.sp -= 4;
    const int tagOffset = stack.sp - 4;
    const EclTaggedOperand &entry = *reinterpret_cast<const EclTaggedOperand *>(stack.data + tagOffset);
    out = entry.word;
    stack.sp = tagOffset;
    const char &tag = *(reinterpret_cast<const char *>(&context) + offsetof(EclRunContext, stack) + stack.sp);
    if (tag == 'f')
        out = static_cast<int>(reinterpret_cast<const float &>(out));
    return 0;
}

namespace {
struct EclStackOperandAddress {
    const unsigned char *bytes;
    int offset;

    EclStackOperandAddress(const unsigned char *base, int cursor) : bytes(base), offset(cursor) {}
    explicit EclStackOperandAddress(const EclRunStack &stack) : bytes(stack.data), offset(stack.sp) {}

    __forceinline int Word() const { return *reinterpret_cast<const int *>(offset + bytes); }
};

// The multiply and divide handlers sample the payload before committing the
// tag cursor, then read the tag through the newly committed stack position.
__forceinline int PopEclArithmeticInput(EclRunStack &stack, int &word)
{
    if (stack.sp - 4 < 0)
        return -1;
    stack.sp -= 4;
    const EclStackOperandAddress payload(stack.data, stack.sp);
    word = payload.Word();
    stack.sp -= 4;
    const EclStackOperandAddress kind(stack);
    const char &tag = *reinterpret_cast<const char *>(kind.bytes + kind.offset);
    if (tag == 'f')
        word = static_cast<int>(reinterpret_cast<const float &>(word));
    return 0;
}
}

// Ordered comparisons can sample the payload and then resolve the committed
// tag through the enclosing context rather than through the sampled address.
static __forceinline int PopEclFloatAtCommittedTag(EclRunContext &context, float *out)
{
    EclRunStack &stack = context.stack;
    if (stack.sp - 4 < 0)
        return -1;
    stack.sp -= 4;
    float &value = *out;
    int &word = reinterpret_cast<int &>(value);
    const EclStackOperandAddress payload(stack.data, stack.sp);
    word = payload.Word();
    stack.sp -= 4;
    const char &tag = *(reinterpret_cast<const char *>(&context) + offsetof(EclRunContext, stack) + stack.sp);
    DecodeEclTaggedFloat(value, word, tag);
    return 0;
}

// Equality reads the saved word first, then the tag at the committed cursor.
static __forceinline int PopEclEqualityOperand(EclRunStack &stack, int &result)
{
    int *out = &result;
    if (stack.sp - 4 < 0) {
        return -1;
    }
    stack.sp -= 4;
    *out = *(int *)&stack.data[stack.sp];
    stack.sp -= 4;
    const EclTaggedOperand &operand = *reinterpret_cast<const EclTaggedOperand *>(stack.sp + stack.data);
    const char tag = operand.tag;
    if (tag == 'f')
        *out = static_cast<int>(reinterpret_cast<const float &>(result));
    return 0;
}

// Conditional jumps resolve the operand tag through the context after
// publishing the new stack cursor.
static __forceinline int PopEclJumpOperand(EclRunContext &context, void *outVal, char expectedType) {
    EclRunStack &stack = context.stack;
    int *out = (int *)outVal;
    if (stack.sp - 4 < 0) {
        return -1;
    }
    stack.sp -= 4;
    *out = *(int *)&stack.data[stack.sp];
    if (expectedType != 0) {
        stack.sp -= 4;
        const char tag = *(reinterpret_cast<const char *>(&context) + offsetof(EclRunContext, stack) + stack.sp);
        switch (tag) {
        case 'f':
            if (expectedType == 'i') {
                *out = (int)(*(float *)outVal);
            }
            break;
        case 'i':
            if (expectedType == 'f') {
                *(float *)outVal = (float)(*(int *)outVal);
            }
            break;
        }
    }
    return 0;
}

// Keep the encoded payload copy common. The ordered predicate samples
// the tag slot as a record; equality reads it at the committed cursor.
template <bool UseRecord>
static __forceinline int PopEclComparisonAtContext(EclRunContext &context, float *out)
{
    EclRunStack &stack = context.stack;
    if (stack.sp - 4 < 0)
        return -1;
    stack.sp -= 4;
    float &value = *out;
    int &word = reinterpret_cast<int &>(value);
    const unsigned char *const bytes = stack.data;
    word = *reinterpret_cast<const int *>(bytes + stack.sp);
    const int tagOffset = stack.sp - 4;
    stack.sp = tagOffset;
    const unsigned char *const frame = reinterpret_cast<const unsigned char *>(&context) + offsetof(EclRunContext, stack);
    const char tag = UseRecord ? reinterpret_cast<const EclTaggedOperand *>(frame + tagOffset)->tag
                               : *reinterpret_cast<const char *>(frame + stack.sp);
    if (tag != 'f' && tag == 'i')
        value = (float)word;
    return 0;
}

// The ordered operand uses the sampled word address and resolves its tag
// through the context's committed cursor.
static __forceinline int PopEclOrderedOperand(EclRunContext &context, void *outVal, char expectedType) {
    EclRunStack &stack = context.stack;
    int *out = (int *)outVal;
    if (stack.sp - 4 < 0) {
        return -1;
    }
    stack.sp -= 4;
    const EclStackOperandAddress payload(stack);
    *out = payload.Word();
    if (expectedType != 0) {
        stack.sp -= 4;
        const char tag = *(reinterpret_cast<const char *>(&context) + offsetof(EclRunContext, stack) + stack.sp);
        switch (tag) {
        case 'f':
            if (expectedType == 'i') {
                *out = (int)(*(float *)outVal);
            }
            break;
        case 'i':
            if (expectedType == 'f') {
                *(float *)outVal = (float)(*(int *)outVal);
            }
            break;
        }
    }
    return 0;
}

int EclRunContext::Run(float deltaTime) {
    if (curInstr == NULL) {
        return -1;
    }
    while ((double)curInstr->time <= time) {
        if ((difficultyMask & curInstr->difficultyMask) != 0) {
            switch (curInstr->opcode) {
            case 10: {
                stack.FreeFrame();
                if (stack.sp == 0) {
                    curInstr = NULL;
                    return -1;
                }
                EclRunContext &resume = *this;
                int newSp;
                resume.stack.Pop(&resume.curInstr, 0);
                resume.stack.Pop(&resume.time, 0);
                stack.Pop(&newSp, 0);
                stack.sp = newSp;
                if (curInstr == NULL) {
                    return -1;
                }
                break;
            }
            case 15:
                owner->SpawnAsyncContext(-1, 0);
                break;
            case 21:
                owner->StopAsyncContexts();
                break;
            case 16: {
                const unsigned int operandOffset = static_cast<unsigned int>(curInstr->iargs[0]) + 4;
                const int id = curInstr->iargs[operandOffset >> 2];
                const int asyncId = (curInstr->paramMask & 2) != 0 ? GetIntVar(id) : id;
                owner->SpawnAsyncContext(asyncId, 1);
                break;
            }
            case 17: {
                EclRunNode *n = owner->FindAsyncContext(GetIntArg(0));
                if (n != NULL) {
                    n->ctx->curInstr = NULL;
                }
                break;
            }
            case 18: {
                EclRunNode *n = owner->FindAsyncContext(GetIntArg(0));
                if (n != NULL) {
                    n->ctx->flags |= 1;
                }
                break;
            }
            case 19: {
                EclRunNode *n = owner->FindAsyncContext(GetIntArg(0));
                if (n != NULL) {
                    n->ctx->flags &= ~1;
                }
                break;
            }
            case 20: {
                EclRunNode *n = owner->FindAsyncContext(GetIntArg(0));
                if (n != NULL) {
                    EclRunContext *context = n->ctx;
                    context->unk1018 = GetIntArg(1);
                }
                break;
            }
            case 11:
                if (CallSub(this, 0) != 0) {
                    return -1;
                }
                continue;
            case 14: {
                int v;
                PopEclJumpOperand(*this, &v, 'i');
                if (v != 0) {
                    goto do_jmp;
                }
                break;
            }
            case 13: {
                int v;
                PopEclJumpOperand(*this, &v, 'i');
                if (v != 0) {
                    break;
                }
            }
            case 12:
            do_jmp:
                time = (float)curInstr->iargs[1];
                curInstr = (EclRunInstr *)((char *)curInstr + curInstr->iargs[0]);
                continue;
            case 83:
                time = (float)((double)time - (double)GetIntArg(0));
                break;
            case 40:
                stack.AllocFrame(GetIntArg(0));
                break;
            case 41:
                stack.FreeFrame();
                break;
            case 42: {
                int v = GetIntArg(0);
                PublishEclInteger(stack, &v);
                break;
            }
            case 43: {
                int *p = GetIntArg0Ptr();
                stack.Pop(p, 'i');
                break;
            }
            case 44: {
                float v = GetFloatArg(0);
                PublishEclFloatWord(stack, v);
                break;
            }
            case 45: {
                float *p = GetFloatArgPtr(0);
                stack.Pop(p, 'f');
                break;
            }
            case 50: {
                int b, a;
                stack.Pop(&b, 'i');
                stack.Pop(&a, 'i');
                a += b;
                PublishEclInteger(stack, &a);
                break;
            }
            case 52: {
                int b, a;
                stack.Pop(&b, 'i');
                stack.Pop(&a, 'i');
                a -= b;
                PublishEclInteger(stack, &a);
                break;
            }
            case 54: {
                int b, a;
                PopEclArithmeticInput(stack, b);
                PopEclArithmeticInput(stack, a);
                a *= b;
                PublishEclInteger(stack, &a);
                break;
            }
            case 56: {
                int b, a;
                PopEclArithmeticInput(stack, b);
                PopEclArithmeticInput(stack, a);
                a /= b;
                PublishEclInteger(stack, &a);
                break;
            }
            case 58: {
                int b, a;
                stack.Pop(&b, 'i');
                stack.Pop(&a, 'i');
                a %= b;
                PublishEclInteger(stack, &a);
                break;
            }
            case 51: {
                float b, a;
                stack.Pop(&b, 'f');
                stack.Pop(&a, 'f');
                a += b;
                PublishEclFloatWord(stack, a);
                break;
            }
            case 53: {
                float b, a;
                stack.Pop(&b, 'f');
                stack.Pop(&a, 'f');
                a -= b;
                PublishEclFloatWord(stack, a);
                break;
            }
            case 55: {
                float b, a;
                stack.Pop(&b, 'f');
                stack.Pop(&a, 'f');
                a *= b;
                PublishEclFloatWord(stack, a);
                break;
            }
            case 57: {
                float b, a;
                stack.Pop(&b, 'f');
                stack.Pop(&a, 'f');
                a /= b;
                PublishEclFloatWord(stack, a);
                break;
            }
            case 59: {
                int b, a;
                PopEclEqualityOperand(stack, b);
                stack.Pop(&a, 'i');
                int r = (a == b) ? 1 : 0;
                PublishEclInteger(stack, &r);
                break;
            }
            case 61: {
                int b, a;
                PopEclEqualityOperand(stack, b);
                EclRunStack &operands = stack;
                operands.Pop(&a, 'i');
                int r = (a != b) ? 1 : 0;
                PublishEclInteger(stack, &r);
                break;
            }
            case 63: {
                int b, a;
                stack.Pop(&b, 'i');
                EclRunStack &operands = stack;
                operands.Pop(&a, 'i');
                int r = (a < b) ? 1 : 0;
                PublishEclInteger(stack, &r);
                break;
            }
            case 65: {
                int b, a;
                stack.Pop(&b, 'i');
                EclRunStack &operands = stack;
                operands.Pop(&a, 'i');
                int r = (a <= b) ? 1 : 0;
                PublishEclInteger(stack, &r);
                break;
            }
            case 67: {
                int b, a;
                stack.Pop(&b, 'i');
                EclRunStack &operands = stack;
                operands.Pop(&a, 'i');
                int r = (a > b) ? 1 : 0;
                PublishEclInteger(stack, &r);
                break;
            }
            case 69: {
                EclRunContext &context = *this;
                int b, a;
                stack.Pop(&b, 'i');
                PopEclPredicateInteger(context, a);
                int r = (a >= b) ? 1 : 0;
                PublishEclInteger(stack, &r);
                break;
            }
            case 71: {
                EclRunContext &context = *this;
                int a;
                PopEclPredicateInteger(context, a);
                int r = (a == 0) ? 1 : 0;
                PublishEclInteger(stack, &r);
                break;
            }
            case 60: {
                float b, a;
                PopEclComparisonAtContext<false>(*this, &b);
                EclRunStack &operands = stack;
                PopEclFloatOperand(operands, &a);
                int r = (a == b) ? 1 : 0;
                PublishEclInteger(stack, &r);
                break;
            }
            case 62: {
                float b, a;
                PopEclComparisonAtContext<false>(*this, &b);
                EclRunStack &operands = stack;
                PopEclFloatOperand(operands, &a);
                int r = (a != b) ? 1 : 0;
                PublishEclInteger(stack, &r);
                break;
            }
            case 64: {
                float b, a;
                stack.Pop(&b, 'f');
                EclRunStack &operands = stack;
                PopEclFloatOperand(operands, &a);
                int r = (a < b) ? 1 : 0;
                PublishEclInteger(stack, &r);
                break;
            }
            case 66: {
                float b, a;
                PopEclOrderedOperand(*this, &b, 'f');
                EclRunStack &operands = stack;
                PopEclFloatOperand(operands, &a);
                int r = (a <= b) ? 1 : 0;
                PublishEclInteger(stack, &r);
                break;
            }
            case 68: {
                float b, a;
                PopEclFloatAtCommittedTag(*this, &b);
                PopEclTaggedFloat(*this, &a);
                int r = (a > b) ? 1 : 0;
                PublishEclInteger(stack, &r);
                break;
            }
            case 70: {
                float b, a;
                PopEclFloatAtCommittedTag(*this, &b);
                EclRunStack &operands = stack;
                PopEclComparisonAtContext<true>(*this, &a);
                int r = (a >= b) ? 1 : 0;
                PublishEclInteger(operands, &r);
                break;
            }
            case 72: {
                float a;
                EclRunContext &context = *this;
                PopEclTaggedFloat(context, &a);
                int r = (a == 0.0f) ? 1 : 0;
                PublishEclInteger(context.stack, &r);
                break;
            }
            case 73: {
                EclRunContext &context = *this;
                int b, a;
                context.stack.Pop(&b, 'i');
                context.stack.Pop(&a, 'i');
                int r = (a || b) ? 1 : 0;
                PublishEclInteger(context.stack, &r);
                break;
            }
            case 74: {
                int b, a;
                stack.Pop(&b, 'i');
                stack.Pop(&a, 'i');
                int r = (a && b) ? 1 : 0;
                PublishEclInteger(stack, &r);
                break;
            }
            case 75: {
                int b, a;
                stack.Pop(&b, 'i');
                stack.Pop(&a, 'i');
                int r = a ^ b;
                PublishEclInteger(stack, &r);
                break;
            }
            case 76: {
                int b, a;
                stack.Pop(&b, 'i');
                stack.Pop(&a, 'i');
                int r = a | b;
                PublishEclInteger(stack, &r);
                break;
            }
            case 77: {
                int b, a;
                stack.Pop(&b, 'i');
                stack.Pop(&a, 'i');
                int r = a & b;
                PublishEclInteger(stack, &r);
                break;
            }
            case 84: {
                int a;
                stack.Pop(&a, 'i');
                a = -a;
                PublishEclInteger(stack, &a);
                break;
            }
            case 85: {
                float a;
                stack.Pop(&a, 'f');
                a = -a;
                PublishEclFloatWord(stack, a);
                break;
            }
            case 78: {
                int v = GetIntArg(0);
                *GetIntArg0Ptr() = v - 1;
                PublishEclInteger(stack, &v);
                break;
            }
            case 79: {
                float a;
                stack.Pop(&a, 'f');
                float r = (float)sin(a);
                PublishEclFloatWord(stack, r);
                break;
            }
            case 88: {
                float a;
                stack.Pop(&a, 'f');
                float r = (float)sqrt(a);
                PublishEclFloatWord(stack, r);
                break;
            }
            case 80: {
                float a;
                stack.Pop(&a, 'f');
                float r = (float)cos(a);
                PublishEclFloatWord(stack, r);
                break;
            }
            case 81: {
                float ang = EclRunNormalizeAngle(GetFloatArg(2));
                float rad = GetFloatArg(3);
                EclRunVec3 v;
                v.FromAngle(ang, rad);
                *GetFloatArgPtr(0) = v.x;
                *GetFloatArgPtr(1) = v.y;
                break;
            }
            case 86: {
                float x = GetFloatArg(1);
                const float &y = GetFloatArg(2);
                const double dy = y;
                double dx = x;
                float *destination = GetFloatArgPtr(0);
                *destination = (float)(dx * dx + dy * dy);
                break;
            }
            case 82: {
                float a = EclRunNormalizeAngle(GetFloatArg(0));
                *GetFloatArgPtr(0) = a;
                break;
            }
            case 87: {
                float x1 = GetFloatArg(1);
                float y1 = GetFloatArg(2);
                float x2 = GetFloatArg(3);
                float y2 = GetFloatArg(4);
                float dy = y2 - y1;
                float dx = x2 - x1;
                float ang = atan2f(dy, dx);
                *GetFloatArgPtr(0) = ang;
                break;
            }
            case 89: {
                float a = GetFloatArg(1);
                float b = GetFloatArg(2);
                float *destination = GetFloatArgPtr(0);
                *destination = EclRunNormalizeAngleDiff(b, a);
                break;
            }
            case 90: {
                EclRunVec3 in;
                in.x = GetFloatArg(2);
                in.y = GetFloatArg(3);
                float ang = EclRunNormalizeAngle(GetFloatArg(4));
                EclRunVec3 out;
                EclRunRotateVec2(&out, &in, ang);
                *GetFloatArgPtr(0) = out.x;
                *GetFloatArgPtr(1) = out.y;
                break;
            }
            case 91: {
                int slot = GetIntArg(0);
                interpInstrs[slot] = curInstr;
                EclRunInterpScalar(&interps[slot]);
                interps[slot].duration = GetIntArg(2);
                interps[slot].mode = GetIntArg(3);
                float s = GetFloatArg(4);
                float g = GetFloatArg(5);
                interps[slot].start = s;
                interps[slot].goal = g;
                interps[slot].vel1 = 0.0f;
                interps[slot].vel2 = 0.0f;
                EclRunResetInterpTimer(&interps[slot]);
                break;
            }
            case 92: {
                int slot = GetIntArg(0);
                interpInstrs[slot] = curInstr;
                EclRunInterpScalar(&interps[slot]);
                interps[slot].duration = GetIntArg(2);
                interps[slot].mode = GetIntArg(3);
                float s = GetFloatArg(4);
                float g = GetFloatArg(5);
                interps[slot].start = s;
                interps[slot].goal = g;
                // The endpoint values are published before decoding the tangent pair.
                s = GetFloatArg(6);
                g = GetFloatArg(7);
                interps[slot].vel1 = s;
                interps[slot].vel2 = g;
                EclRunResetInterpTimer(&interps[slot]);
                break;
            }
            case 0:
            case 22:
            case 30:
                break;
            case 1:
                curInstr = NULL;
                return -1;
            default:
                if (owner->OnSubHook() == -1) {
                    goto update_interps;
                }
                break;
            }
        }
        curInstr = (EclRunInstr *)((char *)curInstr + curInstr->size);
    }
    time += deltaTime;

update_interps:
    for (int i = 0; i < 8; ++i) {
        if (interps[i].duration != 0) {
            float *dst = GetFloatArg1Ptr(interpInstrs[i]);
            *dst = EclRunInterpScalar(&interps[i]);
        }
    }
    return 0;
}

__declspec(noinline) int EclRunVm::RunAllContexts(float deltaTime) {
    EclRunNode *node = &listHead;
    int isMain = 1;
    while (node != NULL) {
        EclRunNode *next = node->next;
        activeContext = node->ctx;
        int res = activeContext->Run(deltaTime);
        if (isMain != 0) {
            if (res != 0) {
                return -1;
            }
            isMain = 0;
        } else if (res != 0) {
            delete activeContext;
            if (node->next != NULL) {
                node->next->prev = node->prev;
            }
            if (node->prev != NULL) {
                node->prev->next = node->next;
            }
            node->next = NULL;
            node->prev = NULL;
            delete node;
        }
        node = next;
    }
    activeContext = &mainContext;
    return 0;
}

static __forceinline void InsertEclContextAfter(EclRunNode *previous, EclRunNode *node) {
    if (previous->next != NULL) {
        node->next = previous->next;
        previous->next->prev = node;
    }
    previous->next = node;
    node->prev = previous;
}

int EclRunVm::SpawnAsyncContext(int asyncId, int argStartIndex) {
    EclRunContext *ctx = new EclRunContext;
    EclRunNode *node = new EclRunNode;
    ctx->time = 0.0f;
    ctx->asyncId = asyncId;
    ctx->owner = this;
    ctx->curInstr = NULL;
    ctx->difficultyMask = activeContext->difficultyMask;

    node->ctx = ctx;
    node->next = NULL;
    node->prev = NULL;
    InsertEclContextAfter(&listHead, node);

    return activeContext->CallSub(ctx, argStartIndex);
}

EclRunNode *EclRunVm::FindAsyncContext(int asyncId) {
    for (EclRunNode *node = &listHead; node != NULL; node = node->next) {
        if (node->ctx->asyncId == asyncId) {
            return node;
        }
    }
    return NULL;
}

void EclRunVm::StopAsyncContexts() {
    EclRunNode *node = listHead.next;
    while (node != NULL) {
        EclRunNode *next = node->next;
        node->ctx->curInstr = NULL;
        node = next;
    }
}

EclRunInstr *EclRunResource::FindSub(const char *name) {
    int low = 0;
    int high = subCount - 1;
    while (low <= high) {
        int mid = (high - low) / 2 + low;
        int cmp = strcmp(name, subs[mid].name);
        if (cmp == 0) {
            return (EclRunInstr *)((char *)subs[mid].code + 0x10);
        }
        if (cmp < 0) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return NULL;
}

EclRunVm::EclRunVm() {
    for (int i = 0; i < 8; ++i) {
        mainContext.interps[i].duration = 0;
    }
}

EclRunVm *EclRunResource::CreateVm(const char *subName) {
    EclRunVm *vm = new EclRunVm();
    vm->resource = this;
    vm->activeContext->curInstr = FindSub(subName);
    vm->activeContext->time = 0.0f;
    return vm;
}

int EclRunVm::JumpToSub(const char *subName) {
    activeContext->curInstr = resource->FindSub(subName);
    activeContext->time = 0.0f;
    return 0;
}

} // namespace th128
