#include "EclVmHelpers.hpp"
#include "SceneSecondaryDraw.hpp"
#include "EnemyExtension.hpp"
#include "EnemyFrame.hpp"
#include "AngleMath.hpp"
#include "AngleConstants.hpp"
#include "AnmHelpers.hpp"
#include "AnmManager.hpp"
#include "AsciiInfCore.hpp"
#include "BulletCancel.hpp"
#include "BulletLaunchViews.hpp"
#include "CardInfActions.hpp"
#include "CleanWaveA.hpp"
#include "EclArgDecode.hpp"
#include "EnemyDeath.hpp"
#include "EnemyScriptArgs.hpp"
#include "EnemySpawn.hpp"
#include "EngineWave1B.hpp"
#include "GuiDialogConstruction.hpp"
#include "GuiMathHelpers.hpp"
#include "GuiLaserWave.hpp"
#include "LaserMotherHelpers.hpp"
#include "LowFpuWaveA.hpp"
#include "LowFpuWaveB.hpp"
#include "MotionPopupHelpers.hpp"
#include "OpusWave02.hpp"
#include "OpusWave04.hpp"
#include "OpusWave05.hpp"
#include "OpusWave07.hpp"
#include "OpusWave10.hpp"
#include "OpusWave16.hpp"
#include "PlayerOptions.hpp"
#include "ReplayInitBatch.hpp"
#include "SceneMeshConstruction.hpp"
#include "SoundManager.hpp"
#include "StageValueHelpers.hpp"
#include "Supervisor.hpp"
#include "TinyWave01.hpp"
#include "UpdateTimer.hpp"
#include <d3d9.h>
#include <math.h>
#include <string.h>

void ResetTransitionTimer(void *owner);                        // 0x00406F80

// Original JP 1.00a: the full 0x00417FF0 enemy ECL extension switch.
// Exact as enemy-extension-dispatch. Some providers still have logical
// declarations without joined native definitions.
namespace th128 {
struct EnemyEffectResource : AnmResource {
    AnmId CreateSpatialEffect(int script, const CoreFloat3 *point);
    AnmId CreateScreenEffect(int script, const CoreFloat3 *point);
};
struct EnemyExtensionNode {
    EnemyExtensionActor *actor;
    EnemyExtensionNode *next;
};
struct EnemyExtensionManager {
    int RetireActorsInBox(const CoreFloat3 *center, const Ew1bVec2 *size, float angle);

    unsigned char unknown00[0x20];
    int contactValue;                     // +0x20
    unsigned char unknown24[0x5C - 0x24];
    EclRunVm *bosses[8];
    union {
        unsigned int flags7C;
        struct {
            unsigned int flag0 : 1;
            unsigned int : 31;
        } stateBits;
    };
    PlayerOptionResource *animationResources[8];
    ZunTimer age;                         // +0xA0
    EclRunResource *resource;             // +0xB4
    EnemyExtensionNode *first;           // +0xB8
};
typedef char EnemyExtensionManagerAge[offsetof(EnemyExtensionManager, age) == 0xA0 ? 1 : -1];
typedef char EnemyExtensionManagerList[offsetof(EnemyExtensionManager, first) == 0xB8 ? 1 : -1];
struct EnemyProjectionMatrix { float elements[4][4]; };
struct EnemyExtensionBullets {
    unsigned char unknown00[0x60];
    float cancelRadiusSquared;
};
struct EnemyExtensionStageEffects {
    unsigned char unknown00[0x20];
    AnmId vmId;
    unsigned char unknown24[0x58];
    unsigned int flags;
};
struct EnemyExtensionGameMode {
    unsigned char unknown00[0x74];
    int replay;
};
struct EnemyExtensionLaser;
struct EnemyExtensionLaserVtable {
    void *unknown00[2];
    void (__thiscall *changeState)(EnemyExtensionLaser *, int);
    void *unknown0C[4];
    int (__thiscall *cancel)(EnemyExtensionLaser *, int, int);
};
struct EnemyExtensionLaser {
    EnemyExtensionLaserVtable *vtable;
    unsigned char unknown04[0x4C];
    DropVec3 position;
    unsigned char unknown5C[0x0C];
    float angle, unknown6C, field70, speed;
    unsigned char unknown78[8];
    int id;
    unsigned char unknown84[0x558];
    float field5DC;
};
extern EnemyExtensionManager *g_EnemyExtensionManager;           // 0x004B8948
extern EnemyExtensionBullets *g_EnemyBulletManager;               // 0x004B8930
extern EnemyExtensionStageEffects *g_EnemyStageEffects;           // 0x004B8934
extern EnemyExtensionGameMode *g_EnemyGameMode;                   // 0x004B8954
// The replay field named rank contains difficulty, not the live ECL rank.
static_assert(offsetof(RibGameState, rank) == 0x4C, "difficulty offset");
static_assert(offsetof(RibGameState, eclRank) == 0x70, "ECL rank offset");
// Camera zero starts in the supervisor at +0x204.
static_assert(offsetof(AsciiSupervisorMini, viewports) == 0x204, "camera zero offset");
static_assert(offsetof(SceneRenderCamera, viewMatrix) == 0x4C &&
    offsetof(SceneRenderCamera, projectionMatrix) == 0x8C &&
    offsetof(SceneRenderCamera, viewport) == 0xCC, "camera projection fields");
extern EnemyProjectionMatrix g_GlobalMatrix4x4;                  // 0x004B4F10
extern CoreFloat3 scriptMotionDefaults;                          // 0x004D2E54
EnemyAfterScript g_EnemyAfterScriptTable[5] = { // 0x004B1E54
    0,
    &EnemyAfterScriptOwner::FireVolleyFromMatureBullets,
    &EnemyAfterScriptOwner::TurnNearbyBullets,
    &Ow2Enemy::CancelNearbyBullets,
    &EnemyAfterScriptOwner::AccelerateNearbyBullets,
};
extern int (__thiscall *g_EnemyDamageTable[])(EnemyExtensionData *);      // 0x004D2E18
extern void (__thiscall *g_EnemyCollisionTable[])(EnemyExtensionData *);  // 0x004D2E1C

extern "C" __declspec(dllimport) EspVec3 * __stdcall D3DXVec3Project(EspVec3 *, const EspVec3 *,
    const D3DVIEWPORT9 *, const EnemyProjectionMatrix *, const EnemyProjectionMatrix *,
    const EnemyProjectionMatrix *);
int __stdcall ShootSingleEnemyBullet(EnemyExtensionBullets *pool, EnemyShooter *shooter,
    int way, int layer, float aim);                             // 0x004091F0
extern void CancelBulletsForDialog();                            // 0x0040C9F0
extern void FinishRecordedStage();                              // 0x00438030

namespace {

__forceinline EnemyExtensionActor *FindExtensionEnemy(int id)
{
    return reinterpret_cast<EnemyExtensionActor *>(DropEnemyMgr::FindEnemyById(id));
}

__forceinline EnemyExtensionLaser *FindEnemyLaser(int id)
{
    return reinterpret_cast<EnemyExtensionLaser *>(EmItemMgrMini::FindById(id));
}

__forceinline const EnemyFrameData *Args(const EnemyExtensionData *owner)
{
    return reinterpret_cast<const EnemyFrameData *>(owner);
}
__forceinline int ReadEnemyIntArg(int index, const EnemyExtensionData *owner)
{
    return ReadEnemyIntArg(Args(owner), index);
}
__forceinline float ReadEnemyFloatArg(int index, const EnemyExtensionData *owner)
{
    return ReadEnemyFloatArg(Args(owner), index);
}
__forceinline float *ReadEnemyFloatArgPtr(int index, const EnemyExtensionData *owner)
{
    return ReadEnemyFloatArgPtr(Args(owner), index);
}
__forceinline int *ReadEnemyIntArg0Ptr(const EnemyExtensionData *owner)
{
    return ReadEnemyIntArg0Ptr(Args(owner));
}
__forceinline int DecodeInlineSpawnIntIf(EclRunContext *context, bool indirect, int value)
{
    if (indirect)
    {
        if (value >= 0)
        {
            EclRunStack *stack = &context->stack;
            const unsigned char *frame = stack->data + stack->bp;
            value = *reinterpret_cast<const int *>(frame + value);
        }
        else if (value == -1)
        {
            int top = context->stack.sp - 4;
            if (top >= 0)
            {
                context->stack.sp = top;
                memcpy(&value, context->stack.data + top, sizeof(value));
                top -= 4;
                context->stack.sp = top;
                if (context->stack.data[top] == 'f')
                {
                    float floating;
                    memcpy(&floating, &value, sizeof(floating));
                    value = (int)floating;
                }
            }
        }
        else
        {
            value = context->owner->GetIntVar(value);
        }
    }
    return value;
}
__forceinline int DecodeInlineSpawnInt(EclRunContext *context, int index, int value)
{
    return DecodeInlineSpawnIntIf(context, (context->curInstr->paramMask & (1 << index)) != 0, value);
}

// A tagged ECL pop used by the spawn result paths. An empty stack leaves
// the operand unchanged; only a float-tagged word needs conversion.
__forceinline void PopSpawnInt(EclRunStack &stack, int &out)
{
    int &sp = stack.sp;
    if (sp - 4 < 0)
        return;

    sp -= 4;
    union {
        int word;
        float floating;
    } payload;
    const int valueOffset = sp;
    const unsigned char *const data = stack.data;
    payload.word = *reinterpret_cast<const int *>(data + valueOffset);
    sp -= 4;
    switch (stack.data[sp])
    {
    case 'f':
        out = static_cast<int>(payload.floating);
        break;
    default:
        out = payload.word;
        break;
    }
}

// Return frame reads and variable lookups directly. The camera spawn and
// flagged relative spawn resolve their operands before the packet store.
__forceinline int DecodeSpawnIntResult(EclRunContext *context, int index, int value)
{
    if ((context->curInstr->paramMask & (1 << index)) != 0)
    {
        if (value >= 0)
        {
            EclRunStack *stack = &context->stack;
            const unsigned char *frame = stack->data + stack->bp;
            return *reinterpret_cast<const int *>(frame + value);
        }
        if (value == -1)
        {
            PopSpawnInt(context->stack, value);
            return value;
        }
        return context->owner->GetIntVar(value);
    }
    return value;
}

// The last absolute and camera operands use the stack's indexed dword read.
// In the absolute spawn this also joins the relative spawn's negative
// decode path instead of emitting a separate pop in the linked owner.
__forceinline void PopSpawnTailInt(EclRunStack &stack, int &out)
{
    if (stack.sp - 4 < 0)
        return;

    stack.sp -= 4;
    union {
        int word;
        float floating;
    } payload;
    payload.word = *reinterpret_cast<const int *>(&stack.data[stack.sp]);
    stack.sp -= 4;
    out = stack.data[stack.sp] == 'f' ? static_cast<int>(payload.floating) : payload.word;
}

__forceinline int DecodeSpawnTailInt(EclRunContext *context, int index, int value)
{
    if ((context->curInstr->paramMask & (1 << index)) != 0)
    {
        if (value >= 0)
        {
            EclRunStack *stack = &context->stack;
            const unsigned char *frame = stack->data + stack->bp;
            return *reinterpret_cast<const int *>(frame + value);
        }
        if (value == -1)
        {
            PopSpawnTailInt(context->stack, value);
            return value;
        }
        return context->owner->GetIntVar(value);
    }
    return value;
}

// The absolute spawn has already tested the operand mask when it resolves
// one of its first two trailing operands.
__forceinline int DecodeIndirectSpawnInt(EclRunContext *context, int value)
{
    if (value >= 0)
    {
        const EclRunStack &stack = context->stack;
        return *reinterpret_cast<const int *>(stack.data + stack.bp + value);
    }
    if (value == -1)
    {
        PopSpawnInt(context->stack, value);
        return value;
    }
    return context->owner->GetIntVar(value);
}

__forceinline void SetDirectionAnimationBinding(EnemyExtensionData &enemy, int index, unsigned int id, int script)
{
    enemy.flags &= ~0x00200000U;
    enemy.animations[0].id = id;
    enemy.direction = 0;
    enemy.boundAnimationScript = script;
    enemy.boundAnimationResource = index;
}

struct EnemyAnimationReplacement
{
    int script;
    int slot;
};

static __forceinline EnemyAnimationReplacement DecodeAnimationReplacement(EnemyExtensionData &owner)
{
    const int slot = ReadEnemyIntArg(0, &owner);
    const int script = ReadEnemyIntArg(1, &owner);
    AnmHelpers::DeleteVmByIdPtr(&owner.animations[slot]);
    const EnemyAnimationReplacement replacement = {script, slot};
    return replacement;
}

__forceinline PlayerOptionResource *GetEnemyAnimationResource(int file)
{
    return g_EnemyExtensionManager->animationResources[file];
}

__forceinline void FinishEnemyAnimation(EnemyExtensionData *owner, int slot)
{
    AnmId *id = &owner->animations[slot];
    AnmVm *animation = AnmHelpers::ResolveVmIdPtr(id);
    if (slot == 0)
    {
        owner->width = animation->uvScrollY * animation->scaleY;
        owner->height = animation->uvScrollX * animation->scaleX;
    }
    if (owner->flags & 0x20U)
        AnmHelpers::ClearVisibleBitByIdPtr(id);
}

inline CoreFloat3 AddMotionPositions(const CoreFloat3 &a, const CoreFloat3 &b)
{
    const CoreFloat3 result = {a.x + b.x, a.y + b.y, a.z + b.z};
    return result;
}

inline EnemyShooterPosition AddShooterOffset(const EnemyShooterPosition &offset, const CoreFloat3 &origin)
{
    const double &offsetX = offset.x;
    const double &originX = origin.x;
    const EnemyShooterPosition p = {static_cast<float>(offsetX + originX), offset.y + origin.y, offset.z + origin.z};
    return p;
}

__forceinline float ReadMotionFloat(const EclRunVm &args, int index)
{
    return args.activeContext->GetFloatArg(index);
}

__forceinline void WrappedMotionAngle(CoreMotionState *motion, float angle)
{
    GmSetDoubleWrapped1C(reinterpret_cast<GmMoveObj *>(motion), angle);
}
} // namespace

__declspec(noinline) AnmId EnemyEffectResource::CreateScreenEffect(int script, const CoreFloat3 *point)
{
    g_Supervisor.EnterCriticalSection(9);
    ++activeVmCount;
    AnmVm *vm = AllocateAnmVm();
    vm->stateFlags |= 2U;
    vm->scriptState = 9;
    if (point == 0)
    {
        const ZunVec3 origin = { 0.0f, 0.0f, 0.0f };
        vm->position = origin;
    }
    else
    {
        memcpy(&vm->position, point, sizeof(vm->position));
    }
    BindVmScript(vm, script);
    const AnmId id = { vm->RegisterWorldVmAtHead().id };
    g_Supervisor.LeaveCriticalSection(9);
    return id;
}

__declspec(noinline) AnmId EnemyEffectResource::CreateSpatialEffect(int script, const CoreFloat3 *point)
{
    g_Supervisor.EnterCriticalSection(9);
    ++activeVmCount;
    AnmVm *vm = AllocateAnmVm();
    vm->stateFlags |= 2U;
    vm->scriptState = 9;
    if (point == 0)
    {
        const ZunVec3 origin = { 0.0f, 0.0f, 0.0f };
        vm->position = origin;
    }
    else
    {
        vm->position.x = (float)((double)point->x + 128.0 + 192.0);
        vm->position.y = (float)((double)point->y + 16.0);
        vm->position.z = point->z;
    }
    BindVmScript(vm, script);
    const AnmId id = { vm->RegisterWorldVmAtHead().id };
    g_Supervisor.LeaveCriticalSection(9);
    return id;
}

__declspec(noinline) EnemyLaserInfinitePacket::EnemyLaserInfinitePacket()
{
    memset(this, 0, sizeof(*this));
    speed = 8.0f;
}
__declspec(noinline) int ShootEnemyVolley(EnemyShooter *shooter)
{
    EnemyExtensionBullets *pool = g_EnemyBulletManager;
    const float aim = Ow7AngleFromPointToPlayer(
        reinterpret_cast<const Ow7Vec2 *>(&shooter->position));
    for (int layer = 0; layer < shooter->layers; ++layer)
    {
        for (int way = 0; way < shooter->ways; ++way)
        {
            const int result = ShootSingleEnemyBullet(pool, shooter, way, layer, aim);
            if (result != 0 && result == 1)
                goto PlayVolleySound;
        }
    }
PlayVolleySound:
    if ((shooter->flags36C & 0x20U) != 0)
        g_SoundManager.PlaySfxWithPan(shooter->sound, shooter->position.x);
    return 0;
}

// After-script table entry 1 (0x0041E730).
int EnemyAfterScriptOwner::FireVolleyFromMatureBullets()
{
    EnemyExtensionData *enemy = reinterpret_cast<EnemyExtensionData *>(this);
    const BulletPoolFrame *pool = reinterpret_cast<const BulletPoolFrame *>(g_EnemyBulletManager);
    const BulletFrameOwner *bullet = pool->entries;
    int remaining = 2000;
    do
    {
        if ((bullet->flags & 1U) != 0 && bullet->state == 1)
        {
            const short type = reinterpret_cast<const BulletLaunchIdentity *>(bullet->unknown11AC)->type;
            if ((type == 0x17 || type == 0x19) && bullet->age.current >= 30)
            {
                if (enemy->shooterOrigins[0].z > static_cast<double>(0.9f))
                {
                    const float x = enemy->shooterOffsets[0].x + enemy->shooterOrigins[0].x;
                    const EnemyShooterPosition &origin = enemy->shooterOrigins[0];
                    const EnemyShooterPosition &offset = enemy->shooterOffsets[0];
                    const EnemyShooterPosition point = { x, offset.y + origin.y, offset.z + origin.z };
                    memcpy(&enemy->shooters[0].position, &point, sizeof(point));
                    enemy->shooters[0].position.z = 0.0f;
                }
                else
                {
                    const ZunVec3 &position = bullet->position;
                    const EnemyShooterPosition &offset = enemy->shooterOffsets[0];
                    const EnemyShooterPosition point = { position.x + offset.x,
                        position.y + offset.y, offset.z + position.z };
                    memcpy(&enemy->shooters[0].position, &point, sizeof(point));
                }
                ShootEnemyVolley(&enemy->shooters[0]);
            }
        }
        ++bullet;
    } while (--remaining != 0);
    return 0;
}

// After-script table entry 2 (0x0041E860).
int EnemyAfterScriptOwner::TurnNearbyBullets()
{
    BulletPoolFrame *pool = reinterpret_cast<BulletPoolFrame *>(g_EnemyBulletManager);
    BulletFrameOwner *bullet = pool->entries;
    for (int remaining = 2000; remaining != 0; --remaining, ++bullet)
    {
        if ((bullet->flags & 1U) == 0 || bullet->state != 1)
            continue;
        const float dy = posY - bullet->position.y;
        const float dx = posX - bullet->position.x;
        const float distanceSquared = dx * dx + dy * dy;
        if (!(distanceSquared < 9216.0f))
            continue;
        const float aimY = posY - bullet->position.y;
        const float aim = static_cast<float>(atan2(static_cast<double>(aimY), static_cast<double>(dx)));
        const float delta = Ow5AngleDiff(bullet->heading, aim);
        if (bullet->position.y > posY)
        {
            if (delta < 0.0f)
                bullet->heading = accum + bullet->heading;
            else
                bullet->heading -= accum;
        }
        else if (delta < 0.0f)
        {
            bullet->heading -= accum;
        }
        else
        {
            bullet->heading = accum + bullet->heading;
        }
        reinterpret_cast<EnemyShooterPosition *>(&bullet->velocity)->SetPolar(bullet->heading, bullet->speed);
    }
    accum += step;
    return 0;
}

// After-script table entry 4 (0x0041EA40).
int EnemyAfterScriptOwner::AccelerateNearbyBullets()
{
    BulletPoolFrame *pool = reinterpret_cast<BulletPoolFrame *>(g_EnemyBulletManager);
    BulletFrameOwner *bullet = pool->entries;
    for (int remaining = 2000; remaining != 0; --remaining, ++bullet)
    {
        if ((bullet->flags & 1U) == 0 || bullet->state != 1)
            continue;
        const float dy = posY - bullet->position.y;
        const float dx = posX - bullet->position.x;
        const float distanceSquared = dx * dx + dy * dy;
        if (distanceSquared < 9216.0f)
        {
            const float speed = accum + bullet->speed;
            bullet->speed = speed;
            reinterpret_cast<EnemyShooterPosition *>(&bullet->velocity)->SetPolar(bullet->heading, speed);
        }
    }
    accum += step;
    return 0;
}

static __forceinline void StartDecodedCard(EclRunVm &vm, int card, const char *name)
{
    CardInfActions::Start(card, name, vm.activeContext->GetIntArg(1));
}

static __forceinline void SetLaserStartPoint(EnemyLaserLinePacket &packet,
    const EnemyExtensionData &enemy, int id)
{
    EnemyShooterPosition &destination = packet.start;
    const unsigned char *const row = reinterpret_cast<const unsigned char *>(&enemy.shooterOrigins[id]);
    const float *const depth = reinterpret_cast<const float *>(row + offsetof(EnemyShooterPosition, z));
    if (*depth > static_cast<double>(0.9f))
    {
        const EnemyShooterPosition &offset = enemy.shooterOffsets[id];
        const EnemyShooterPosition &origin = enemy.shooterOrigins[id];
        EnemyShooterPosition point;
        const double &ox = offset.x;
        const double &rx = origin.x;
        point.x = static_cast<float>(ox + rx);
        const double &oy = offset.y;
        const double &ry = origin.y;
        point.y = static_cast<float>(oy + ry);
        const double &oz = offset.z;
        const double &rz = origin.z;
        point.z = static_cast<float>(oz + rz);
        memcpy(&destination, &point, sizeof(point));
        destination.z = 0.0f;
    }
    else
    {
        const EnemyShooterPosition &axisOffset = enemy.shooterOffsets[id];
        const double &offsetX = axisOffset.x;
        const float x = static_cast<float>(offsetX + enemy.current.pos.x);
        const CoreFloat3 &origin = enemy.current.pos;
        const EnemyShooterPosition &offset = enemy.shooterOffsets[id];
        const EnemyShooterPosition point = {x, offset.y + origin.y, offset.z + origin.z};
        destination = point;
    }
}

static __forceinline EnemyShooterPosition AddFixedShooterOrigin(
    const EnemyShooterPosition &offset, const EnemyShooterPosition &origin)
{
    const float x = offset.x + origin.x;
    const EnemyShooterPosition point = {x, offset.y + origin.y, offset.z + origin.z};
    return point;
}

template<class Packet>
static __forceinline void SetPacketLaserStartPoint(Packet &packet,
    const EnemyExtensionData &enemy, int id)
{
    if (enemy.shooterOrigins[id].z > static_cast<double>(0.9f))
    {
        const EnemyShooterPosition &offset = enemy.shooterOffsets[id];
        const double &offsetX = offset.x;
        const float x = static_cast<float>(offsetX + enemy.shooterOrigins[id].x);
        const EnemyShooterPosition &origin = enemy.shooterOrigins[id];
        EnemyShooterPosition point;
        point.x = x;
        const double &offsetY = offset.y;
        const double &originY = origin.y;
        point.y = static_cast<float>(offsetY + originY);
        const double &offsetZ = offset.z;
        point.z = static_cast<float>(offsetZ + origin.z);
        memcpy(&packet.start, &point, sizeof(point));
        packet.start.z = 0.0f;
    }
    else
    {
        const EnemyShooterPosition point = AddShooterOffset(enemy.shooterOffsets[id], enemy.current.pos);
        memcpy(&packet.start, &point, sizeof(point));
    }
}

static __forceinline void SetSpecialLaserStartPoint(EnemyLaserSpecialPacket &packet,
    const EnemyExtensionData &enemy, int id)
{
    if (enemy.shooterOrigins[id].z > static_cast<double>(0.9f))
    {
        const EnemyShooterPosition &origin = enemy.shooterOrigins[id];
        const EnemyShooterPosition &offset = enemy.shooterOffsets[id];
        const double &offsetX = offset.x;
        const EnemyShooterPosition point = {
            static_cast<float>(offsetX + origin.x),
            offset.y + origin.y,
            offset.z + origin.z
        };
        memcpy(&packet.start, &point, sizeof(point));
        packet.start.z = 0.0f;
    }
    else
    {
        const double &offsetX = enemy.shooterOffsets[id].x;
        const float x = static_cast<float>(offsetX + enemy.current.pos.x);
        const CoreFloat3 &origin = enemy.current.pos;
        const EnemyShooterPosition &offset = enemy.shooterOffsets[id];
        const EnemyShooterPosition point = {x, offset.y + origin.y, offset.z + origin.z};
        memcpy(&packet.start, &point, sizeof(point));
    }
}

static __forceinline void SetInfiniteLaserStartPoint(EnemyLaserInfinitePacket &packet,
    const EnemyExtensionData &enemy, int id)
{
    if (enemy.shooterOrigins[id].z > static_cast<double>(0.9f))
    {
        const EnemyShooterPosition point = AddFixedShooterOrigin(enemy.shooterOffsets[id], enemy.shooterOrigins[id]);
        memcpy(&packet.start, &point, sizeof(point));
        packet.start.z = 0.0f;
    }
    else
    {
        const double &offsetX = enemy.shooterOffsets[id].x;
        const float x = static_cast<float>(offsetX + enemy.current.pos.x);
        const CoreFloat3 &origin = enemy.current.pos;
        const EnemyShooterPosition &offset = enemy.shooterOffsets[id];
        const EnemyShooterPosition point = {x, offset.y + origin.y, offset.z + origin.z};
        memcpy(&packet.start, &point, sizeof(point));
    }
}

// Opcode 0x1C3's global list pass at 0x00417670. It schedules the death
// sub, but does not execute it here.
__declspec(noinline) void __stdcall RetireEnemyScriptGroup(int group)
{
    EnemyExtensionManager *manager = g_EnemyExtensionManager;
    EnemyExtensionNode *node = manager->first;
    while (node != 0)
    {
        EnemyExtensionNode *next = node->next;
        EnemyExtensionActor *actor = node->actor;
        EnemyExtensionData &data = actor->data;
        const unsigned int flags = data.flags;
        if (!((flags & 0xA0U) || (flags & 0x01800400U)) || (flags & 0x100U))
        {
            if (data.scriptGroup == group)
            {
                if (data.deathScript >= 0)
                {
                    EnemyWorldAnimationResource *resource = reinterpret_cast<EnemyWorldAnimationResource *>(
                        g_EnemyExtensionManager->animationResources[data.deathResource]);
                    resource->Create(4, data.deathScript, &data.current.pos);
                }
                if (data.deathSub != 0)
                {
                    EclRunNode *context = actor->listHead.next;
                    while (context != 0)
                    {
                        EclRunNode *nextContext = context->next;
                        operator delete(context->ctx);
                        operator delete(context);
                        context = nextContext;
                    }
                    reinterpret_cast<LfaEclVm *>(actor)->Reset();
                    SptResourceInf *resource = reinterpret_cast<SptResourceInf *>(actor->resource);
                    EclInstr *instruction = resource->FindSub(data.deathSub);
                    actor->activeContext->curInstr = reinterpret_cast<EclRunInstr *>(instruction);
                    actor->activeContext->time = 0.0f;
                    data.deathSub = 0;
                }
                data.flags |= 0x04000000U;
            }
        }
        node = next;
    }

    ZunTimer &timer = manager->age;
    timer.previous = timer.current;
    if (*timer.gameSpeed > (double)0.99f && *timer.gameSpeed < 1.01f)
    {
        ++timer.current;
        timer.currentF = (float)(1.0 + timer.currentF);
    }
    else
    {
        timer.currentF = *timer.gameSpeed + timer.currentF;
        timer.current = (int)timer.currentF;
    }
}

// 0x004174F0: retire actors left by the dialog and run their pending death sub.
__declspec(noinline) void UpdateBossesAfterDialog()
{
    EnemyExtensionManager *manager = g_EnemyExtensionManager;
    for (EnemyExtensionNode *node = manager->first; node != 0; )
    {
        EnemyExtensionNode *next = node->next;
        EnemyExtensionActor *actor = node->actor;
        EnemyExtensionData &data = actor->data;
        const unsigned int flags = data.flags;
        if (!((flags & 0xA0U) || (flags & 0x01800400U)) || (flags & 0x100U))
        {
            if (data.deathScript >= 0)
            {
                EnemyWorldAnimationResource *resource = reinterpret_cast<EnemyWorldAnimationResource *>(
                    g_EnemyExtensionManager->animationResources[data.deathResource]);
                resource->Create(4, data.deathScript, &data.current.pos);
            }
            if (data.deathSub != 0)
            {
                EclRunNode *context = actor->listHead.next;
                while (context != 0)
                {
                    EclRunNode *nextContext = context->next;
                    operator delete(context->ctx);
                    operator delete(context);
                    context = nextContext;
                }
                reinterpret_cast<LfaEclVm *>(actor)->Reset();
                SptResourceInf *resource = reinterpret_cast<SptResourceInf *>(actor->resource);
                EclInstr *instruction = resource->FindSub(data.deathSub);
                actor->activeContext->curInstr = reinterpret_cast<EclRunInstr *>(instruction);
                actor->activeContext->time = 0.0f;
                actor->RunAllContexts(0.0f);
                data.deathSub = 0;
            }
            data.flags |= 0x04000000U;
        }
        node = next;
    }

    ZunTimer &timer = manager->age;
    int current = timer.current;
    const float *speed = timer.gameSpeed;
    timer.previous = current;
    if (*speed > (double)0.99f && *speed < 1.01f)
    {
        timer.current = ++current;
        timer.currentF = (float)(1.0 + timer.currentF);
    }
    else
    {
        float value = *speed + timer.currentF;
        timer.currentF = value;
        timer.current = (int)value;
    }
}

// 0x00417800: retire eligible actors whose hit circles overlap the box.
__declspec(noinline) int EnemyExtensionManager::RetireActorsInBox(const CoreFloat3 *center,
    const Ew1bVec2 *size, float angle)
{
    EnemyExtensionNode *node = first;
    int retired = 0;
    while (node != 0)
    {
        EnemyExtensionNode *next = node->next;
        EnemyExtensionActor *actor = node->actor;
        EnemyExtensionData &data = actor->data;
        const unsigned int flags = data.flags;
        if (!(flags & 0x02000000U))
        {
            const unsigned int suppressEffect = (flags >> 5) & 1U;
            if ((!suppressEffect && !(flags & 0x80U) && !(flags & 0x01806400U)) ||
                ((flags & 0x100U) && !(flags & 0x2000U)))
            {
                if (Ew1bCircleIntersectsRotatedRect(center->x, center->y, size->x, size->y, angle,
                                                    data.current.pos.x, data.current.pos.y, data.hitbox[0]))
                {
                    if (data.deathScript >= 0 && !suppressEffect)
                    {
                        EnemyWorldAnimationResource *animation = reinterpret_cast<EnemyWorldAnimationResource *>(
                            g_EnemyExtensionManager->animationResources[data.deathResource]);
                        animation->Create(4, data.deathScript, &data.current.pos);
                    }
                    if (data.deathSub != 0)
                    {
                        age.Initialize();
                        age.currentF = 0.0f;
                        age.current = 0;
                        age.previous = -1;
                        reinterpret_cast<EclHostClean *>(actor)->FreeList();
                        reinterpret_cast<LfaEclVm *>(actor)->Reset();
                        SptResourceInf *resource = reinterpret_cast<SptResourceInf *>(actor->resource);
                        actor->activeContext->curInstr = reinterpret_cast<EclRunInstr *>(resource->FindSub(data.deathSub));
                        actor->activeContext->time = 0.0f;
                        actor->RunAllContexts(0.0f);
                        data.deathSub = 0;
                    }
                    else
                    {
                        data.flags |= 0x04000000U;
                    }
                    ++retired;
                }
            }
        }
        node = next;
    }
    return retired;
}

static __forceinline AnmVm *GetEnemyAnimation(AnmManager *anm, EnemyExtensionData &enemy)
{
    AnmVm *vm = anm->GetVmById(enemy.animations[0]);
    if (vm == 0)
        enemy.animations[0].id = 0;
    return vm;
}

// 0x004179C0: count eligible circle overlaps and sum contact values.
__declspec(noinline) int __stdcall QueryActorsInBox(EnemyExtensionManager *manager,
    const Ew1bVec2 *center, const Ew1bVec2 *size, float angle, int *bossOverlap)
{
    EnemyExtensionNode *node = manager->first;
    int count = 0;
    manager->contactValue = 0;
    while (node != 0)
    {
        EnemyExtensionNode *next = node->next;
        EnemyExtensionActor *actor = node->actor;
        EnemyExtensionData &enemy = actor->data;
        const double spriteScale = 0.75;
        if (!(enemy.flags & 0x20U) && *bossOverlap == 0 && !(enemy.flags & 0x01000000U))
        {
            AnmManager *anm = g_AnmManager;
            if (GetEnemyAnimation(anm, enemy) != 0)
            {
                if (GetEnemyAnimation(anm, enemy)->anmFileEntry != 0 &&
                    g_EnemyExtensionManager->bosses[0] != 0)
                {
                    EnemyExtensionManager *global = g_EnemyExtensionManager;
                    const AnmFileEntry *enemyHeight = GetEnemyAnimation(anm, enemy)->anmFileEntry;
                    const AnmFileEntry *enemyWidth = GetEnemyAnimation(anm, enemy)->anmFileEntry;
                    EnemyExtensionData &boss = ExtensionActor(global->bosses[0])->data;
                    const AnmFileEntry *bossHeight = GetEnemyAnimation(anm, boss)->anmFileEntry;
                    EnemyExtensionData &bossForWidth = ExtensionActor(g_EnemyExtensionManager->bosses[0])->data;
                    const AnmFileEntry *bossWidth = GetEnemyAnimation(g_AnmManager, bossForWidth)->anmFileEntry;
                    const CoreFloat3 &bossPosition = ExtensionActor(g_EnemyExtensionManager->bosses[0])->data.current.pos;
                    if (Ow2RectsOverlap(bossPosition.x, bossPosition.y,
                                        (float)(bossWidth->spriteWidth * spriteScale),
                                        (float)(bossHeight->spriteHeight * spriteScale),
                                        enemy.current.pos.x, enemy.current.pos.y,
                                        (float)(enemyWidth->spriteWidth * spriteScale),
                                        (float)(enemyHeight->spriteHeight * spriteScale)))
                    {
                        *bossOverlap = 1;
                    }
                }
            }
        }
        if (Ew1bCircleIntersectsRotatedRect(center->x, center->y, size->x, size->y, angle,
                                            enemy.current.pos.x, enemy.current.pos.y, enemy.hitbox[0]))
        {
            const unsigned int flags = enemy.flags;
            if (!(flags & 0x02000000U) &&
                ((!(flags & 0xA0U) && !(flags & 0x01802400U)) ||
                 ((flags & 0x100U) && !(flags & 0x2000U))))
            {
                ++count;
            }
            manager->contactValue += enemy.field3F9C;
        }
        node = next;
    }
    return count;
}

// Both views describe the same embedded enemy data. The composition owner
// uses only the three motion records, the clamp bounds, and the flags.
typedef char SharedEnemyCompositionLayout[
    offsetof(EnemyExtensionData, current) == offsetof(EnemyFrameData, current) &&
    offsetof(EnemyExtensionData, relative) == offsetof(EnemyFrameData, relative) &&
    offsetof(EnemyExtensionData, absolute) == offsetof(EnemyFrameData, absolute) &&
    offsetof(EnemyExtensionData, boundsCenterX) == offsetof(EnemyFrameData, boundsCenterX) &&
    offsetof(EnemyExtensionData, boundsCenterY) == offsetof(EnemyFrameData, boundsCenterY) &&
    offsetof(EnemyExtensionData, boundsWidth) == offsetof(EnemyFrameData, boundsWidth) &&
    offsetof(EnemyExtensionData, boundsHeight) == offsetof(EnemyFrameData, boundsHeight) &&
    offsetof(EnemyExtensionData, flags) == offsetof(EnemyFrameData, flags) ? 1 : -1];

__forceinline void EnemyExtensionData::ComposePosition()
{
    reinterpret_cast<EnemyFrameData *>(this)->ComposePosition();
}

__forceinline void SpawnFlaggedEnemy(EnemyExtensionData *owner, EclArgEnemyView *spawnArgs,
                                     const EclRunInstr *instruction, int nameWords, EspSpawnData &spawn, int hpOperand)
{
    spawn.hp = hpOperand;
    spawn.field0C = spawnArgs->DecodeInt(4, instruction->iargs[nameWords + 3]);
    spawn.field10 = spawnArgs->DecodeInt(5, instruction->iargs[nameWords + 4]);
    memcpy(spawn.extra, owner->spawnDefaults, sizeof(spawn.extra));
    spawn.flag20 = 1;
    spawn.field50 = ExtensionActor(owner->vm)->id;
    SpawnEnemy(reinterpret_cast<const char *>(&instruction->iargs[1]), &spawn);
}

__forceinline void SpawnFromCamera(EnemyExtensionData &enemy,
                                  EclArgEnemyView *spawnArgs, const EclRunInstr *instruction, int nameWords)
{
    const SceneRenderCamera &camera = reinterpret_cast<const SceneRenderCamera &>(g_SupervisorMini.viewports[0]);
    EspSpawnData spawn;
    memset(&spawn, 0, sizeof(spawn));
    const float *const coordinates = &instruction->fargs[nameWords];
    spawn.pos.x = spawnArgs->DecodeFloat(1, coordinates[0]) + camera.pos.x;
    spawn.pos.y = spawnArgs->DecodeFloat(2, coordinates[1]) + camera.pos.y;
    spawn.pos.z = spawnArgs->DecodeFloat(3, coordinates[2]);
    const int *const parameters = &instruction->iargs[nameWords + 3];
    spawn.hp = DecodeSpawnIntResult(enemy.vm->activeContext, 4, parameters[0]);
    spawn.field0C = DecodeSpawnIntResult(enemy.vm->activeContext, 5, parameters[1]);
    const int lastOperand = parameters[2];
    const int finalValue = DecodeSpawnTailInt(enemy.vm->activeContext, 6, lastOperand);
    spawn.field10 = finalValue;
    memcpy(spawn.extra, enemy.spawnDefaults, sizeof(spawn.extra));
    spawn.flag27 |= 1;
    spawn.field50 = ExtensionActor(enemy.vm)->id;
    SpawnEnemy(reinterpret_cast<const char *>(&instruction->iargs[1]), &spawn);
}

// Opcode 0x208 calls a separate float wrapper; its body is still a frontier.
__declspec(noinline) float __stdcall EnemyAngleFromDelta(float y, float x)
{
    return static_cast<float>(atan2(static_cast<double>(y), static_cast<double>(x)));
}

__declspec(noinline) int EnemyExtensionData::Dispatch()
{
    EclRunInstr *const instruction = vm->activeContext->curInstr;
    EclArgEnemyView *const spawnArgs = reinterpret_cast<EclArgEnemyView *>(this);
    int nameWords;
    int animationSlot;
    AnmId *selectedAnimation;
    int rankIntegerResult;
    float decodedFloat;
    switch (instruction->opcode)
    {
case 0x109:
    if (g_EnemyExtensionManager->bosses[0] != 0)
        break;
    // fall through
case 0x100:
case 0x118:
{
    nameWords = (instruction->iargs[0] + 4) / 4;
    EspSpawnData spawn;
    memset(&spawn, 0, sizeof(spawn));
    if (!(flags & 0x08000000U))
    {
        const float baseX = current.pos.x;
        spawn.pos.x = spawnArgs->DecodeFloat(1, instruction->fargs[nameWords]) + baseX;
        const float baseY = current.pos.y;
        spawn.pos.y = spawnArgs->DecodeFloat(2, instruction->fargs[nameWords + 1]) + baseY;
    }
    else
    {
        EspVec3 world;
        float base = current.pos.x;
        world.x = base + spawnArgs->DecodeFloat(1, instruction->fargs[nameWords]);
        base = current.pos.y;
        world.y = base + spawnArgs->DecodeFloat(2, instruction->fargs[nameWords + 1]);
        world.z = current.pos.z;
        g_SupervisorMini.SetViewport(0);
        const SceneRenderCamera &camera = reinterpret_cast<const SceneRenderCamera &>(g_SupervisorMini.viewports[0]);
        D3DXVec3Project(&spawn.pos, &world, &camera.viewport,
            reinterpret_cast<const EnemyProjectionMatrix *>(&camera.projectionMatrix),
            reinterpret_cast<const EnemyProjectionMatrix *>(&camera.viewMatrix), &g_GlobalMatrix4x4);
        spawn.pos.x = (float)(spawn.pos.x - 224.0);
        spawn.pos.y = (float)(spawn.pos.y - 16.0);
        spawn.pos.z = 0.0f;
    }
    spawn.hp = DecodeSpawnIntResult(vm->activeContext, 3, instruction->iargs[nameWords + 2]);
    spawn.field0C = DecodeSpawnIntResult(vm->activeContext, 4, instruction->iargs[nameWords + 3]);
    // The absolute spawn joins this last operand's decode after its own mask test.
    spawn.field10 = DecodeSpawnIntResult(vm->activeContext, 5, instruction->iargs[nameWords + 4]);
    memcpy(spawn.extra, spawnDefaults, sizeof(spawn.extra));
    spawn.field50 = ExtensionActor(vm)->id;
    SpawnEnemy(reinterpret_cast<const char *>(&instruction->iargs[1]), &spawn);
    break;
}
case 0x10a:
    if (g_EnemyExtensionManager->bosses[0] != 0)
        break;
    // fall through
case 0x101:
{
    nameWords = (instruction->iargs[0] + 4) / 4;
    EspSpawnData spawn;
    memset(&spawn, 0, sizeof(spawn));
    spawn.pos.x = spawnArgs->DecodeFloat(1, instruction->fargs[nameWords]);
    spawn.pos.y = spawnArgs->DecodeFloat(2, instruction->fargs[nameWords + 1]);
    EclRunContext *const hpContext = vm->activeContext;
    const int rawHp = instruction->iargs[nameWords + 2];
    const int hp = (hpContext->curInstr->paramMask & (1U << 3))
        ? DecodeIndirectSpawnInt(hpContext, rawHp) : rawHp;
    EclRunContext *const fieldContext = vm->activeContext;
    const unsigned int mask = fieldContext->curInstr->paramMask;
    spawn.hp = hp;
    const int rawField = instruction->iargs[nameWords + 3];
    spawn.field0C = (mask & (1U << 4))
        ? DecodeIndirectSpawnInt(fieldContext, rawField) : rawField;
    spawn.field10 = DecodeSpawnTailInt(vm->activeContext, 5, instruction->iargs[nameWords + 4]);
    memcpy(spawn.extra, spawnDefaults, sizeof(spawn.extra));
    spawn.field50 = ExtensionActor(vm)->id;
    SpawnEnemy(reinterpret_cast<const char *>(&instruction->iargs[1]), &spawn);
    break;
}

case 0x10f:
    if (g_EnemyExtensionManager->bosses[0] != 0)
        break;
    // fall through
case 0x10e:
    nameWords = (instruction->iargs[0] + 4) / 4;
    SpawnFromCamera(*this, spawnArgs, instruction, nameWords);
    break;

case 0x10b:
    if (g_EnemyExtensionManager->bosses[0] != 0)
        break;
    // fall through
case 0x104:
{
    EspSpawnData spawn;
    nameWords = (instruction->iargs[0] + 4) / 4;
    memset(&spawn, 0, sizeof(spawn));
    const float baseX = current.pos.x;
    spawn.pos.x = spawnArgs->DecodeFloat(1, instruction->fargs[nameWords]) + baseX;
    const float baseY = current.pos.y;
    spawn.pos.y = spawnArgs->DecodeFloat(2, instruction->fargs[nameWords + 1]) + baseY;
    const int hpOperand = DecodeSpawnIntResult(vm->activeContext, 3, instruction->iargs[nameWords + 2]);
    SpawnFlaggedEnemy(this, spawnArgs, instruction, nameWords, spawn, hpOperand);
    break;
}
case 0x10c:
    if (g_EnemyExtensionManager->bosses[0] != 0)
        break;
    // fall through
case 0x105:
{
    EspSpawnData spawn;
    nameWords = (instruction->iargs[0] + 4) / 4;
    memset(&spawn, 0, sizeof(spawn));
    spawn.pos.x = spawnArgs->DecodeFloat(1, instruction->fargs[nameWords]);
    spawn.pos.y = spawnArgs->DecodeFloat(2, instruction->fargs[nameWords + 1]);
    const int hpOperand = spawnArgs->DecodeInt(3, instruction->iargs[nameWords + 2]);
    SpawnFlaggedEnemy(this, spawnArgs, instruction, nameWords, spawn, hpOperand);
    break;
}

case 0x102:
    animationResourceIndex = ReadEnemyIntArg(0, this);
    break;
case 0x144:
{
    motionBits.mirrorMotion = ReadEnemyIntArg(0, this);
    break;
}
case 0x210:
{
    const unsigned int enabled = ReadEnemyIntArg(0, this);
    g_EnemyExtensionManager->stateBits.flag0 = enabled;
    break;
}
case 0x1c4:
    layer = ReadEnemyIntArg(0, this);
    break;
case 0x1c5:
    hitSound = ReadEnemyIntArg(0, this);
    break;
case 0x217:
{
    const int score = ReadEnemyIntArg(0, this);
    CardInfActions::AddScore(score);
    ShowNumericPopup(reinterpret_cast<const ZunVec3 *>(&current.pos), score, -1);
    break;
}
case 0x103:
{
    const EnemyAnimationReplacement replacement = DecodeAnimationReplacement(*this);
    const int animationSlot = replacement.slot;
    if (replacement.script < 0)
        break;

    PlayerOptionResource *resource = g_EnemyExtensionManager->animationResources[animationResourceIndex];
    const int enemyLayer = layer;
    const int initialState = enemyLayer + 7;
    const int animationScript = ReadEnemyIntArg(1, this);
    animations[animationSlot] = resource->CreateIndicatorVm(animationScript, initialState);
    if (animationSlot == 0)
    {
        boundAnimationScript = ReadEnemyIntArg(1, this);
        boundAnimationResource = animationResourceIndex;
    }
    FinishEnemyAnimation(this, animationSlot);
    break;
}
case 0x115:
{
    const int slot = ReadEnemyIntArg(0, this);
    AnmVm *animation = AnmHelpers::ResolveVmIdPtr(&animations[slot]);
    decodedFloat = ReadMotionFloat(*vm, 1);
    if (animation != 0)
    {
        animation->flags |= 4U;
        animation->unknown02C = decodedFloat;
    }
    break;
}
case 0x116:
{
    const int slot = ReadEnemyIntArg(0, this);
    AnmVm *animation = AnmHelpers::ResolveVmIdPtr(&animations[slot]);
    const float x = ReadMotionFloat(*vm, 1);
    const float y = ReadMotionFloat(*vm, 2);
    if (animation != 0)
    {
        animation->flags |= 8U;
        animation->scaleX = x;
        animation->scaleY = y;
    }
    break;
}
case 0x117:
{
    const int slot = ReadEnemyIntArg(0, this);
    animationOffsets[slot].x = ReadMotionFloat(*vm, 1);
    animationOffsets[slot].y = ReadMotionFloat(*vm, 2);
    animationOffsets[slot].z = 0.0f;
    break;
}
case 0x11a:
    deathResource = ReadEnemyIntArg(0, this);
    deathScript = ReadEnemyIntArg(1, this);
    break;
case 0x119:
{
    const int parent = ReadEnemyIntArg(1, this);
    animationParents[ReadEnemyIntArg(0, this)] = parent;
    break;
}
case 0x107:
    if (!(flags & 0x08000000U))
    {
        EnemyEffectResource *resource = reinterpret_cast<EnemyEffectResource *>(g_EnemyExtensionManager->animationResources[ReadEnemyIntArg(0, this)]);
        resource->CreateSpatialEffect(ReadEnemyIntArg(1, this), &current.pos);
    }
    else
    {
        EnemyEffectResource *resource = reinterpret_cast<EnemyEffectResource *>(g_EnemyExtensionManager->animationResources[ReadEnemyIntArg(0, this)]);
        resource->CreateScreenEffect(ReadEnemyIntArg(1, this), &current.pos);
    }
    break;
case 0x110:
    if (!(flags & 0x08000000U))
    {
        EnemyWorldAnimationResource *resource = reinterpret_cast<EnemyWorldAnimationResource *>(g_EnemyExtensionManager->animationResources[ReadEnemyIntArg(0, this)]);
        resource->Create(9, ReadEnemyIntArg(1, this), &current.pos);
    }
    else
    {
        AnmResource *resource = g_EnemyExtensionManager->animationResources[ReadEnemyIntArg(0, this)];
        const int script = ReadEnemyIntArg(1, this);
        resource->CreateVmByScript(script, reinterpret_cast<const ZunVec3 *>(&current.pos), 9, 0);
    }
    break;
case 0x108:
{
    PlayerOptionResource *resource = g_EnemyExtensionManager->animationResources[ReadEnemyIntArg(0, this)];
    resource->CreateIndicatorVm(ReadEnemyIntArg(1, this), 9);
    break;
}
case 0x111:
{
    AnmId id;
    const CoreFloat3 *worldPosition;
    if (!(flags & 0x08000000U))
    {
        EnemyEffectResource *resource = reinterpret_cast<EnemyEffectResource *>(g_EnemyExtensionManager->animationResources[ReadEnemyIntArg(0, this)]);
        worldPosition = &current.pos;
        id = resource->CreateSpatialEffect(ReadEnemyIntArg(1, this), worldPosition);
    }
    else
    {
        EnemyEffectResource *resource = reinterpret_cast<EnemyEffectResource *>(g_EnemyExtensionManager->animationResources[ReadEnemyIntArg(0, this)]);
        worldPosition = &current.pos;
        id = resource->CreateScreenEffect(ReadEnemyIntArg(1, this), worldPosition);
    }
    AnmVm *animation = AnmHelpers::ResolveVmIdPtr(&id);
    const ZunVec3 *position = reinterpret_cast<const ZunVec3 *>(worldPosition);
    if (!(flags & 0x08000000U))
        position = reinterpret_cast<const ZunVec3 *>(GetStageScreenPoint(position));
    // Bind the separate EndVmMini::SetPos464 provider, not a field-store stub.
    reinterpret_cast<EndVmMini *>(animation)->SetPos464(reinterpret_cast<const EndVec3 *>(position));
    EclRunVm *const args = vm;
    animation->unknown02C = args->activeContext->GetFloatArg(2);
    animation->flags |= 4U;
    break;
}
case 0x106:
{
    const int slot = ReadEnemyIntArg(0, this);
    const int script = ReadEnemyIntArg(1, this);
    AnmId &id = animations[slot];
    AnmHelpers::DeleteVmByIdPtr(&id);
    PlayerOptionResource *resource = g_EnemyExtensionManager->animationResources[animationResourceIndex];
    id = resource->CreateIndicatorVm(script, layer + 7);
    AnmVm *animation = AnmHelpers::ResolveVmIdPtr(&id);
    if (slot == 0)
    {
        width = animation->uvScrollY * animation->scaleY;
        height = animation->uvScrollX * animation->scaleX;
    }
    if (flags & 0x20U)
        AnmHelpers::ClearVisibleBitByIdPtr(&id);
    if (slot == 0)
    {
        flags |= 0x00200000U;
        directionScript = script;
        direction = 0;
        boundAnimationScript = script;
        boundAnimationResource = animationResourceIndex;
    }
    break;
}
case 0x114:
{
    AnmId &id = animations[0];
    AnmHelpers::DeleteVmByIdPtr(&id);
    PlayerOptionResource *resource = g_EnemyExtensionManager->animationResources[animationResourceIndex];
    const unsigned int newId = resource->CreateIndicatorVm(directionScript, 8).id;
    animations[0].id = newId;
    direction = 0;
    boundAnimationScript = directionScript;
    boundAnimationResource = animationResourceIndex;
    flags &= ~0x00200000U;
    break;
}
case 0x10d:
{
    const int slot = ReadEnemyIntArg(0, this);
    selectedAnimation = &animations[slot];
    AnmHelpers::DeleteVmByIdPtr(selectedAnimation);
    PlayerOptionResource *resource = GetEnemyAnimationResource(animationResourceIndex);
    *selectedAnimation = resource->CreateIndicatorVm(directionScript + 5, 8);
    FinishEnemyAnimation(this, slot);
    break;
}
case 0x112:
{
    animationSlot = ReadEnemyIntArg(0, this);
    selectedAnimation = &animations[animationSlot];
    AnmHelpers::DeleteVmByIdPtr(selectedAnimation);
    PlayerOptionResource *resource = g_EnemyExtensionManager->animationResources[animationResourceIndex];
    const EnemyFrameData *const args = Args(this);
    *selectedAnimation = resource->CreateIndicatorVm(th128::ReadEnemyIntArg(args, 1) + (directionScript + 5), 8);
    FinishEnemyAnimation(this, animationSlot);
    break;
}
case 0x113:
{
    const int slot = ReadEnemyIntArg(0, this);
    const short interrupt = static_cast<short>(ReadEnemyIntArg(1, this));
    g_AnmManager->StopVmById(animations[slot], interrupt);
    break;
}

case 0x147:
    relative.pos.x = absolute.pos.x + relative.pos.x;
    relative.pos.y = absolute.pos.y + relative.pos.y;
    relative.pos.z = absolute.pos.z + relative.pos.z;
    absolute.pos = scriptMotionDefaults;
    absolute.speed = 0.0f;
    relative.speed = 0.0f;
    absolute.vel = scriptMotionDefaults;
    relative.vel = scriptMotionDefaults;
    {
        CoreMotionState *const motions[] = { &absolute, &relative };
        for (int i = 0; i < 2; ++i)
            motions[i]->flags &= ~3U;
        for (int i = 0; i < 2; ++i)
            motions[i]->flags &= ~2U;
    }
    relativePosition.duration = 0;
    absolutePosition.duration = 0;
    relativePolar.duration = 0;
    absolutePolar.duration = 0;
    relativeOrbit.duration = 0;
    absoluteOrbit.duration = 0;
    relativeEllipse.duration = 0;
    absoluteEllipse.duration = 0;
    break;

case 0x12c:
case 0x12e:
{
    CoreMotionState &motion = instruction->opcode == 0x12c ? relative : absolute;
    CoreFloat3 &combined = current.pos;
    const float x = vm->activeContext->GetFloatArg(0);
    EclRunVm *const args = vm;
    const float y = args->activeContext->GetFloatArg(1);
    if (-999999.0 < x)
        motion.pos.x = x;
    if (y > -999999.0)
        motion.pos.y = y;
    motion.flags &= ~3U;
    const CoreFloat3 base = {relative.pos.x + absolute.pos.x,
        absolute.pos.y + relative.pos.y, absolute.pos.z + relative.pos.z};
    combined = base;
    ComposePosition();
    break;
}

case 0x13c:
case 0x13d:
{
    CoreMotionState &motion = instruction->opcode == 0x13c ? relative : absolute;
    const float x = vm->activeContext->GetFloatArg(0);
    const float y = ReadMotionFloat(*vm, 1);
    const float z = ReadMotionFloat(*vm, 2);
    const double &positionX = motion.pos.x;
    motion.pos.x = static_cast<float>(positionX + x);
    motion.pos.y = y + motion.pos.y;
    motion.pos.z = z + motion.pos.z;
    ComposePosition();
    break;
}

case 0x12d:
case 0x12f:
{
    CoreMotionState *motion = instruction->opcode == 0x12d ? &relative : &absolute;
    AnmVmVectorTransition *transition = instruction->opcode == 0x12d ? &relativePosition : &absolutePosition;
    const float x = vm->activeContext->GetFloatArg(2);
    EclRunVm *const yArgs = vm;
    const float y = yArgs->activeContext->GetFloatArg(3);
    if (ReadEnemyIntArg(0, this) <= 0)
    {
        transition->duration = 0;
        break;
    }
    // The second resolution is real; an operand can consume the ECL stack.
    transition->duration = ReadEnemyIntArg(0, this);
    memcpy(transition->values + 6, &scriptMotionDefaults, sizeof(CoreFloat3));
    memcpy(transition->values + 9, &scriptMotionDefaults, sizeof(CoreFloat3));
    transition->mode = ReadEnemyIntArg(1, this);
    memcpy(transition->values, &motion->pos, sizeof(CoreFloat3));
    const float targetY = -999999.0 < y ? y : motion->pos.y;
    const float targetX = x > -999999.0 ? x : motion->pos.x;
    const CoreFloat3 goal = { targetX, targetY, 0.0f };
    memcpy(transition->values + 3, &goal, sizeof(goal));
    ResetTransitionTimer(transition);
    motion->flags &= ~3U;
    break;
}

case 0x145:
case 0x146:
{
    CoreMotionState *motion = instruction->opcode == 0x145 ? &relative : &absolute;
    AnmVmVectorTransition *transition = instruction->opcode == 0x145 ? &relativePosition : &absolutePosition;
    const float x = vm->activeContext->GetFloatArg(3);
    EclRunVm *const yArgs = vm;
    const float y = yArgs->activeContext->GetFloatArg(4);
    CoreFloat3 startTangent;
    EclRunVm *const startXArgs = vm;
    startTangent.x = startXArgs->activeContext->GetFloatArg(1);
    EclRunVm *const startArgs = vm;
    startTangent.y = startArgs->activeContext->GetFloatArg(2);
    startTangent.z = 0.0f;
    CoreFloat3 endTangent;
    EclRunVm *const endXArgs = vm;
    endTangent.x = endXArgs->activeContext->GetFloatArg(5);
    EclRunVm *const endArgs = vm;
    endTangent.y = endArgs->activeContext->GetFloatArg(6);
    endTangent.z = 0.0f;
    transition->duration = ReadEnemyIntArg(0, this);
    memcpy(transition->values + 6, &startTangent, sizeof(startTangent));
    memcpy(transition->values + 9, &endTangent, sizeof(endTangent));
    transition->mode = 8;
    memcpy(transition->values, &motion->pos, sizeof(CoreFloat3));
    const float targetY = -999999.0 < y ? y : motion->pos.y;
    const float targetX = x > -999999.0 ? x : motion->pos.x;
    const CoreFloat3 goal = { targetX, targetY, 0.0f };
    memcpy(transition->values + 3, &goal, sizeof(goal));
    ResetTransitionTimer(transition);
    motion->flags &= ~3U;
    break;
}

case 0x130:
case 0x132:
case 0x148:
case 0x14a:
{
    CoreMotionState &motion = (instruction->opcode == 0x130 || instruction->opcode == 0x148) ? relative : absolute;
    float angle = vm->activeContext->GetFloatArg(0);
    const float speed = ReadMotionFloat(*vm, 1);
    if (angle > -999999.0)
    {
        if ((flags & 0x100000U) && (instruction->opcode == 0x130 || instruction->opcode == 0x132))
        {
            const float centered = (float)(angle - static_cast<double>(1.5707963705062866f));
            const float mirrored = (float)(static_cast<double>(1.5707963705062866f) - NormalizeAngle(centered));
            angle = NormalizeAngle(mirrored);
        }
        WrappedMotionAngle(&motion, angle);
    }
    if (speed > -999999.0)
        motion.speed = speed;
    motion.flags &= ~3U;
    break;
}

case 0x131:
case 0x133:
case 0x149:
case 0x14b:
{
    CoreMotionState &motion = (instruction->opcode == 0x131 || instruction->opcode == 0x149)
        ? relative : absolute;
    EmInterp2D &transition = (instruction->opcode == 0x131 || instruction->opcode == 0x149)
        ? relativePolar : absolutePolar;
    const float angle = vm->activeContext->GetFloatArg(2);
    const float speed = ReadMotionFloat(*vm, 3);
    if (ReadEnemyIntArg(0, this) <= 0)
    {
        transition.duration = 0;
        break;
    }
    transition.mode = ReadEnemyIntArg(1, this);
    EmVec2 goal;
    if (transition.mode != 7)
    {
        float chosenAngle;
        if (angle > -999999.0)
        {
            if ((flags & 0x100000U) && (instruction->opcode == 0x131 || instruction->opcode == 0x133))
            {
                const float centered = (float)(angle - static_cast<double>(1.5707963705062866f));
                const float mirrored = (float)(static_cast<double>(1.5707963705062866f) - NormalizeAngle(centered));
                chosenAngle = NormalizeAngle(mirrored);
            }
            else
                chosenAngle = angle;
        }
        else
            chosenAngle = motion.angle;
        goal.x = chosenAngle;
        const float chosenSpeed = speed > -999999.0 ? speed : motion.speed;
        goal.y = chosenSpeed;
    }
    else
    {
        goal.x = -999999.0 < angle ? angle : 0.0f;
        goal.y = speed > -999999.0 ? speed : 0.0f;
    }

    EmVec2 start = { motion.angle, motion.speed };
    const float difference = start.x - goal.x;
    const float magnitude = (float)fabs((double)difference);
    if (magnitude >= kPi)
    {
        if (goal.x > start.x)
            start.x = (float)(start.x + kTwoPi);
        else
            goal.x = (float)(goal.x + kTwoPi);
    }
    transition.duration = ReadEnemyIntArg(0, this);
    transition.SetInterpVelocity<0>();
    transition.SetInterpVelocity<1>();
    memcpy(&transition.start, &start, sizeof(start));
    memcpy(&transition.end, &goal, sizeof(goal));
    transition.ResetTimer();
    motion.flags &= ~3U;
    break;
}

case 0x134:
case 0x136:
{
    CoreMotionState &motion = instruction->opcode == 0x134 ? relative : absolute;
    const float angle = vm->activeContext->GetFloatArg(0);
    const float speed = ReadMotionFloat(*vm, 1);
    const float radius = ReadMotionFloat(*vm, 2);
    const float radialSpeed = ReadMotionFloat(*vm, 3);
    if (!(motion.flags & 1U))
        memcpy(&motion.vel, &motion.pos, sizeof(motion.vel));
    if (-999999.0 < angle)
        WrappedMotionAngle(&motion, angle);
    if (speed > -999999.0)
        motion.speed = speed;
    if (radius > -999999.0)
        motion.radius = radius;
    if (radialSpeed > -999999.0)
        motion.radiusVel = radialSpeed;
    motion.flags |= 1U;
    motion.ApplyPosition();
    ComposePosition();
    break;
}

case 0x135:
case 0x137:
{
    CoreMotionState &motion = instruction->opcode == 0x135 ? relative : absolute;
    EmInterp2D &polar = instruction->opcode == 0x135 ? relativePolar : absolutePolar;
    EmInterp2D &orbit = instruction->opcode == 0x135 ? relativeOrbit : absoluteOrbit;
    EclRunContext *const args = vm->activeContext;
    const float speed = args->GetFloatArg(2);
    const float radius = ReadMotionFloat(*vm, 3);
    const float radiusVel = ReadMotionFloat(*vm, 4);

    const float chosenSpeed = -999999.0 < speed ? speed : motion.speed;
    const EmVec2 polarEnd = { 0.0f, chosenSpeed };
    const EmVec2 polarStart = { 0.0f, motion.speed };
    const float endRadiusVel = radiusVel > -999999.0 ? radiusVel : motion.radiusVel;
    const float endRadius = radius > -999999.0 ? radius : motion.radius;
    const EmVec2 orbitEnd = { endRadius, endRadiusVel };
    const EmVec2 orbitStart = { motion.radius, motion.radiusVel };
    const int duration = ReadEnemyIntArg(0, this);
    const int mode = ReadEnemyIntArg(1, this);
    if (duration <= 0)
    {
        polar.duration = 0;
        orbit.duration = 0;
        break;
    }

    polar.duration = duration;
    polar.SetInterpVelocity<0>();
    polar.SetInterpVelocity<1>();
    polar.mode = mode;
    polar.start = polarStart;
    polar.end = polarEnd;
    polar.ResetTimer();

    orbit.duration = duration;
    orbit.SetInterpVelocity<0>();
    orbit.SetInterpVelocity<1>();
    orbit.mode = mode;
    orbit.start = orbitStart;
    orbit.end = orbitEnd;
    orbit.ResetTimer();

    motion.flags |= 1U;
    motion.ApplyPosition();
    ComposePosition();
    break;
}

case 0x13e:
case 0x13f:
{
    CoreMotionState &motion = instruction->opcode == 0x13e ? relative : absolute;
    const float x = vm->activeContext->GetFloatArg(0);
    EclRunVm *const args = vm;
    const float y = args->activeContext->GetFloatArg(1);
    if (-999999.0 < x)
        motion.vel.x = x;
    if (y > -999999.0)
        motion.vel.y = y;
    motion.ApplyPosition();
    ComposePosition();
}
// Falls through without changing the instruction. The following test therefore
// selects absolute motion for BOTH 0x13e and 0x13f on their second pass.
case 0x140:
case 0x142:
{
    CoreMotionState &motion = instruction->opcode == 0x140 ? relative : absolute;
    const float angle = ReadMotionFloat(*vm, 0);
    EclRunVm *const speedVm = vm;
    const float speed = speedVm->activeContext->GetFloatArg(1);
    const float radius = ReadMotionFloat(*vm, 2);
    const float radialSpeed = ReadMotionFloat(*vm, 3);
    const float ellipseAngle = ReadEnemyFloatArg(4, this);
    const float ellipseScale = ReadEnemyFloatArg(5, this);
    if (!(motion.flags & 1U))
    {
        const CoreFloat3 center = motion.pos;
        motion.vel = center;
    }
    if (-999999.0 < angle)
        WrappedMotionAngle(&motion, angle);
    if (speed > -999999.0)
        motion.speed = speed;
    if (radius > -999999.0)
        motion.radius = radius;
    if (radialSpeed > -999999.0)
        motion.radiusVel = radialSpeed;
    if (ellipseAngle > -999999.0)
        motion.ellipseAngle = NormalizeAngle(ellipseAngle);
    if (ellipseScale > -999999.0)
        motion.ellipseScaleY = ellipseScale;
    motion.flags |= 3U;
    motion.ApplyPosition();
    ComposePosition();
    break;
}

case 0x141:
case 0x143:
{
    CoreMotionState *motionPtr = &relative;
    if (instruction->opcode != 0x141)
        motionPtr = &absolute;
    CoreMotionState &motion = *motionPtr;
    EmInterp2D &polar = instruction->opcode == 0x141 ? relativePolar : absolutePolar;
    EmInterp2D &orbit = instruction->opcode == 0x141 ? relativeOrbit : absoluteOrbit;
    EmInterp2D *ellipsePtr = &relativeEllipse;
    if (instruction->opcode != 0x141)
        ellipsePtr = &absoluteEllipse;
    EmInterp2D &ellipse = *ellipsePtr;
    const float speed = ReadEnemyFloatArg(2, this);
    const float radius = ReadEnemyFloatArg(3, this);
    const float radiusVel = ReadEnemyFloatArg(4, this);
    const float ellipseAngle = ReadEnemyFloatArg(5, this);
    const float ellipseScale = ReadEnemyFloatArg(6, this);

    const float chosenSpeed = -999999.0 < speed ? speed : motion.speed;
    const EmVec2 polarEnd = { 0.0f, chosenSpeed };
    const EmVec2 polarStart = { 0.0f, motion.speed };
    const float endRadiusVel = radiusVel > -999999.0 ? radiusVel : motion.radiusVel;
    const float endRadius = radius > -999999.0 ? radius : motion.radius;
    const EmVec2 orbitEnd = { endRadius, endRadiusVel };
    const EmVec2 orbitStart = { motion.radius, motion.radiusVel };
    const float endEllipseScale = ellipseScale > -999999.0 ? ellipseScale : motion.ellipseScaleY;
    const float endEllipseAngle = ellipseAngle > -999999.0 ? ellipseAngle : motion.ellipseAngle;
    const EmVec2 ellipseEnd = { endEllipseAngle, endEllipseScale };
    const EmVec2 ellipseStart = { motion.ellipseAngle, motion.ellipseScaleY };
    const int duration = ReadEnemyIntArg(0, this);
    const int mode = ReadEnemyIntArg(1, this);

    if (duration <= 0)
    {
        polar.duration = 0;
        orbit.duration = 0;
        ellipse.duration = 0;
        break;
    }

    polar.duration = duration;
    polar.SetInterpVelocity<0>();
    polar.SetInterpVelocity<1>();
    polar.mode = mode;
    polar.start = polarStart;
    polar.end = polarEnd;
    polar.ResetTimer();

    orbit.duration = duration;
    orbit.SetInterpVelocity<0>();
    orbit.SetInterpVelocity<1>();
    orbit.mode = mode;
    orbit.start = orbitStart;
    orbit.end = orbitEnd;
    orbit.ResetTimer();

    ellipse.duration = duration;
    ellipse.SetInterpVelocity<0>();
    ellipse.SetInterpVelocity<1>();
    ellipse.mode = mode;
    ellipse.start = ellipseStart;
    ellipse.end = ellipseEnd;
    ellipse.ResetTimer();

    motion.vel = motion.pos;
    motion.flags |= 3U;
    motion.ApplyPosition();
    ComposePosition();
    break;
}

case 0x13a:
    relative.pos = ExtensionActor(g_EnemyExtensionManager->bosses[0])->data.current.pos;
    break;
case 0x13b:
    absolute.pos = ExtensionActor(g_EnemyExtensionManager->bosses[0])->data.current.pos;
    break;
case 0x14c:
    relative.pos = FindExtensionEnemy(ReadEnemyIntArg(0, this))->data.current.pos;
    break;
case 0x14d:
    absolute.pos = FindExtensionEnemy(ReadEnemyIntArg(0, this))->data.current.pos;
    break;
case 0x194:
    flags |= 0x40000U;
    boundsCenterX = ReadEnemyFloatArg(0, this);
    boundsCenterY = ReadEnemyFloatArg(1, this);
    boundsWidth = ReadEnemyFloatArg(2, this);
    boundsHeight = ReadEnemyFloatArg(3, this);
    break;
case 0x195:
    flags &= ~0x40000U;
    break;
case 0x1aa:
{
    const double radius = ReadEnemyFloatArg(0, this);
    pointBlankRadiusSquared = static_cast<float>(radius * radius);
    break;
}
case 0x138:
case 0x139:
{
    CoreMotionState &motion = instruction->opcode == 0x138 ? relative : absolute;
    EmInterp2D *steering = &relativePolar;
    if (instruction->opcode != 0x138)
        steering = &absolutePolar;
    float angle;
    const double xMargin = boundsWidth * 0.25;
    if (current.pos.x < boundsCenterX - xMargin)
    {
        angle = (float)(Ow16RandAngle() / 3.0);
    }
    else if (current.pos.x > boundsCenterX + xMargin)
    {
        angle = NormalizeAngle((float)(Ow16RandAngle() / 3.0 + kPi));
    }
    else if (current.pos.x < g_EnemyFramePlayer->position.x)
    {
        angle = (float)(Ow16RandAngle() * 0.25);
        if (g_Ow16Rng.GetU16() % 3 == 0)
            angle = (float)(angle + kPi);
    }
    else
    {
        angle = (float)(Ow16RandAngle() * 0.25);
        if (g_Ow16Rng.GetU16() % 3 != 0)
            angle = (float)(angle + kPi);
    }

    const double yMargin = boundsHeight * 0.25;
    if (current.pos.y < boundsCenterY - yMargin)
        angle = (float)fabs(angle);
    else if (current.pos.y > boundsCenterY + yMargin)
        angle = (float)-fabs(angle);

    if (fabs((float)(angle + static_cast<double>(1.5707963705062866f))) < (double)0.05f)
    {
        angle = angle < -static_cast<double>(1.5707963705062866f) ? -1.6207963228225708f : -1.5207964181900024f;
    }
    else if (fabs((float)(angle - static_cast<double>(1.5707963705062866f))) < 0.05)
    {
        angle = static_cast<double>(1.5707963705062866f) > angle ? 1.5207964181900024f : 1.6207963228225708f;
    }

    steering->mode = ReadEnemyIntArg(1, this);
    EmVec2 end;
    end.x = angle;
    end.y = 0.0f;
    EmVec2 start;
    start.x = angle;
    start.y = ReadEnemyFloatArg(2, this);
    steering->duration = ReadEnemyIntArg(0, this);
    steering->SetInterpVelocity<0>();
    steering->SetInterpVelocity<1>();
    steering->start = start;
    steering->end = end;
    steering->ResetTimer();
    motion.flags &= ~3U;
    break;
}

case 0x1ce:
    field3F9C = ReadEnemyIntArg(0, this);
    break;
case 0x1ab:
{
    const int hpSnapshot = hp.field04;
    const EnemyFrameData *const args = Args(this);
    const int gauge = ReadEnemyIntArg(2, this);
    DropGuiMini::SetEntry(bossSlot, th128::ReadEnemyIntArg(args, 0), th128::ReadEnemyFloatArg(args, 1) / hpSnapshot, gauge);
    break;
}
case 0x211:
    afterScript = g_EnemyAfterScriptTable[ReadEnemyIntArg(0, this)];
    afterScriptMode = 0;
    break;
case 0x218:
    afterScript = g_EnemyAfterScriptTable[ReadEnemyIntArg(0, this)];
    afterScriptMode = 1;
    break;
case 0x212:
    damage = g_EnemyDamageTable[ReadEnemyIntArg(0, this)];
    break;
case 0x213:
    collision = g_EnemyCollisionTable[ReadEnemyIntArg(0, this)];
    break;
case 0x216:
    (reinterpret_cast<EnemyAfterScriptOwner *>(this)->*g_EnemyAfterScriptTable[ReadEnemyIntArg(0, this)])();
    break;
case 0x190:
    hitbox[0] = ReadEnemyFloatArg(0, this);
    hitbox[1] = ReadEnemyFloatArg(1, this);
    break;
case 0x191:
    hitbox[2] = ReadEnemyFloatArg(0, this);
    hitbox[3] = ReadEnemyFloatArg(1, this);
    break;
case 0x192:
    flags |= ReadEnemyIntArg(0, this);
    if (flags & 0x20U)
        for (int i = 0; i < 16; ++i)
            AnmHelpers::ClearVisibleBitByIdPtr(&animations[i]);
    break;
case 0x193:
    flags &= ~ReadEnemyIntArg(0, this);
    if (!(flags & 0x20U))
        for (int i = 0; i < 16; ++i)
            AnmHelpers::SetVisibleBitByIdPtr(&animations[i]);
    break;
case 0x196:
    drops.ClearCounts();
    break;
case 0x197:
{
    const int index = ReadEnemyIntArg(0, this);
    reinterpret_cast<int *>(&drops)[index] = ReadEnemyIntArg(1, this);
    break;
}
case 0x198:
{
    const float x = ReadEnemyFloatArg(0, this);
    const float y = ReadEnemyFloatArg(1, this);
    drops.radiusX = x;
    drops.radiusY = y;
    break;
}
case 0x199:
    EmitAllEnemyDrops(&drops, reinterpret_cast<const EnemyDropPosition *>(&current.pos));
    break;
case 0x19a:
    drops.mainItem = ReadEnemyIntArg(0, this);
    break;
case 0x19b:
{
    const int value = ReadEnemyIntArg(0, this);
    hp.hp = value;
    hp.field04 = value;
    hp.field08 = value;
    if (flags & 0x01000000U)
        flags |= 0x80000000U;
    hp.rawHp = value * 7;
    break;
}
case 0x19c:
{
    const int slot = ReadEnemyIntArg(0, this);
    EnemyExtensionManager *manager = g_EnemyExtensionManager;
    manager->flags7C &= ~1U;
    if (slot < 0)
    {
        if (motionBits.registeredBoss)
            manager->bosses[bossSlot] = 0;
        flags &= ~0x01000000U;
    }
    else
    {
        flags |= 0x01000000U;
        manager->bosses[slot] = vm;
        bossSlot = slot;
    }
    break;
}
case 0x19f:
    SetUpdateTimerCurrent(&damageProtection, ReadEnemyIntArg(0, this));
    break;
case 0x1b9:
    SetUpdateTimerCurrent(&collisionProtection, ReadEnemyIntArg(0, this));
    break;
case 0x1c3:
    RetireEnemyScriptGroup(ReadEnemyIntArg(0, this));
    break;

case 0x1b3:
{
    const int easy = ReadEnemyIntArg(1, this);
    const int normal = ReadEnemyIntArg(2, this);
    const int hard = ReadEnemyIntArg(3, this);
    rankIntegerResult = ReadEnemyIntArg(4, this);
    switch (g_RibGameState.rank)
    {
    case 0: *ReadEnemyIntArg0Ptr(this) = easy; break;
    case 1: *ReadEnemyIntArg0Ptr(this) = normal; break;
    case 2: *ReadEnemyIntArg0Ptr(this) = hard; break;
    case 3:
    case 4: goto StoreRankInteger;
    }
    break;
}
case 0x1b4:
{
    const float easy = ReadEnemyFloatArg(1, this);
    const float normal = ReadEnemyFloatArg(2, this);
    const float hard = ReadEnemyFloatArg(3, this);
    decodedFloat = ReadEnemyFloatArg(4, this);
    switch (g_RibGameState.rank)
    {
    case 0: *ReadEnemyFloatArgPtr(0, this) = easy; break;
    case 1: *ReadEnemyFloatArgPtr(0, this) = normal; break;
    case 2: *ReadEnemyFloatArgPtr(0, this) = hard; break;
    case 3:
    case 4: *ReadEnemyFloatArgPtr(0, this) = decodedFloat; break;
    }
    break;
}
case 0x1f4:
{
    const int id = ReadEnemyIntArg(0, this);
    memset(&shooters[id], 0, sizeof(shooters[id]));
    shooters[id].angle1 = 0.0f;
    shooters[id].ways = 1;
    shooters[id].layers = 1;
    shooters[id].sound = 22;
    shooters[id].speed1 = 2.0f;
    shooters[id].field374 = 40;
    shooters[id].flags36C = 0x23U;
    shooterOffsets[id].x = 0.0f;
    shooterOffsets[id].y = 0.0f;
    shooterOrigins[id].x = 0.0f;
    shooterOrigins[id].y = 0.0f;
    shooterOrigins[id].z = 0.0f;
    break;
}
case 0x1ff:
{
    const int destination = ReadEnemyIntArg(0, this);
    const int source = ReadEnemyIntArg(1, this);
    shooters[destination] = shooters[source];
    shooterOffsets[destination] = shooterOffsets[source];
    shooterOrigins[destination] = shooterOrigins[source];
    break;
}
case 0x1f5:
{
    const int id = ReadEnemyIntArg(0, this);
    if (shooterOrigins[id].z > static_cast<double>(0.9f))
    {
        const EnemyShooterPosition &origin = shooterOrigins[id];
        const EnemyShooterPosition &offset = shooterOffsets[id];
        const EnemyShooterPosition point = {
            offset.x + origin.x,
            offset.y + origin.y,
            offset.z + origin.z
        };
        memcpy(&shooters[id].position, &point, sizeof(point));
        shooters[id].position.z = 0.0f;
    }
    else
    {
        const EnemyShooterPosition &axisOffset = shooterOffsets[id];
        const double &offsetX = axisOffset.x;
        const float x = static_cast<float>(offsetX + current.pos.x);
        const CoreFloat3 &origin = current.pos;
        const EnemyShooterPosition &offset = shooterOffsets[id];
        const EnemyShooterPosition point = {x, offset.y + origin.y, offset.z + origin.z};
        shooters[id].position = point;
    }
    g_EnemyBulletManager->cancelRadiusSquared = pointBlankRadiusSquared;
    ShootEnemyVolley(&shooters[id]);
    g_EnemyBulletManager->cancelRadiusSquared = 0.0f;
    break;
}
case 0x1f6:
{
    const int id = ReadEnemyIntArg(0, this);
    shooters[id].type = ReadEnemyIntArg(1, this);
    shooters[id].color = ReadEnemyIntArg(2, this);
    break;
}
case 0x1f7:
{
    const int id = ReadEnemyIntArg(0, this);
    shooterOffsets[id].x = ReadEnemyFloatArg(1, this);
    shooterOffsets[id].y = ReadEnemyFloatArg(2, this);
    break;
}
case 0x20b:
{
    const int id = ReadEnemyIntArg(0, this);
    const float first = ReadEnemyFloatArg(1, this);
    const float second = ReadEnemyFloatArg(2, this);
    EnemyShooterPosition offset;
    offset.SetPolar(first, second);
    shooterOffsets[id].x = offset.x;
    shooterOffsets[id].y = offset.y;
    break;
}
case 0x20c:
{
    const int id = ReadEnemyIntArg(0, this);
    shooters[id].distance = ReadEnemyFloatArg(1, this);
    break;
}
case 0x20d:
{
    const int id = ReadEnemyIntArg(0, this);
    shooterOrigins[id].x = ReadEnemyFloatArg(1, this);
    shooterOrigins[id].y = ReadEnemyFloatArg(2, this);
    if (shooterOrigins[id].x < -990.0)
        shooterOrigins[id].z = 0.0f;
    else
        shooterOrigins[id].z = 1.0f;
    break;
}
case 0x1f8:
{
    const int id = ReadEnemyIntArg(0, this);
    shooters[id].angle1 = ReadEnemyFloatArg(1, this);
    shooters[id].angle2 = ReadEnemyFloatArg(2, this);
    break;
}
case 0x1f9:
{
    const int id = ReadEnemyIntArg(0, this);
    shooters[id].speed1 = ReadEnemyFloatArg(1, this);
    shooters[id].speed2 = ReadEnemyFloatArg(2, this);
    break;
}
case 0x1fa:
{
    const int id = ReadEnemyIntArg(0, this);
    shooters[id].ways = (short)ReadEnemyIntArg(1, this);
    shooters[id].layers = (short)ReadEnemyIntArg(2, this);
    break;
}
case 0x209:
{
    const int id = ReadEnemyIntArg(0, this);
    float firstSpeed;
    const int initialDifficulty = g_RibGameState.rank;
    if (initialDifficulty == 0)
        firstSpeed = ReadEnemyFloatArg(1, this);
    else if (initialDifficulty == 1)
        firstSpeed = ReadEnemyFloatArg(2, this);
    else if (initialDifficulty == 2)
        firstSpeed = ReadEnemyFloatArg(3, this);
    else
        firstSpeed = ReadEnemyFloatArg(4, this);
    shooters[id].speed1 = firstSpeed;
    const int finalDifficulty = g_RibGameState.rank;
    float secondSpeed;
    if (finalDifficulty == 0)
        secondSpeed = ReadEnemyFloatArg(5, this);
    else if (finalDifficulty == 1)
        secondSpeed = ReadEnemyFloatArg(6, this);
    else if (finalDifficulty == 2)
        secondSpeed = ReadEnemyFloatArg(7, this);
    else
        secondSpeed = ReadEnemyFloatArg(8, this);
    shooters[id].speed2 = secondSpeed;
    break;
}
case 0x20a:
{
    const int id = ReadEnemyIntArg(0, this);
    unsigned short value;
    const int initialDifficulty = g_RibGameState.rank;
    if (initialDifficulty == 0)
        value = static_cast<unsigned short>(ReadEnemyIntArg(1, this));
    else if (initialDifficulty == 1)
        value = static_cast<unsigned short>(ReadEnemyIntArg(2, this));
    else if (initialDifficulty == 2)
        value = static_cast<unsigned short>(ReadEnemyIntArg(3, this));
    else
        value = static_cast<unsigned short>(ReadEnemyIntArg(4, this));
    shooters[id].ways = value;
    const int finalDifficulty = g_RibGameState.rank;
    if (finalDifficulty == 0)
        value = static_cast<unsigned short>(ReadEnemyIntArg(5, this));
    else if (finalDifficulty == 1)
        value = static_cast<unsigned short>(ReadEnemyIntArg(6, this));
    else if (finalDifficulty == 2)
        value = static_cast<unsigned short>(ReadEnemyIntArg(7, this));
    else
        value = static_cast<unsigned short>(ReadEnemyIntArg(8, this));
    shooters[id].layers = value;
    break;
}
case 0x202:
{
    const int id = ReadEnemyIntArg(0, this);
    const int rank = g_RibGameState.eclRank;
    if (rank >= 512)
    {
        shooters[id].speed1 = ReadEnemyFloatArg(5, this);
        shooters[id].speed2 = ReadEnemyFloatArg(6, this);
    }
    else if (rank >= -512)
    {
        shooters[id].speed1 = ReadEnemyFloatArg(3, this);
        shooters[id].speed2 = ReadEnemyFloatArg(4, this);
    }
    else
    {
        shooters[id].speed1 = ReadEnemyFloatArg(1, this);
        shooters[id].speed2 = ReadEnemyFloatArg(2, this);
    }
    break;
}
case 0x203:
{
    const int id = ReadEnemyIntArg(0, this);
    const int rank = g_RibGameState.eclRank;
    if (rank >= 600)
    {
        shooters[id].speed1 = ReadEnemyFloatArg(9, this);
        shooters[id].speed2 = ReadEnemyFloatArg(10, this);
    }
    else if (rank >= 200)
    {
        shooters[id].speed1 = ReadEnemyFloatArg(7, this);
        shooters[id].speed2 = ReadEnemyFloatArg(8, this);
    }
    else if (rank >= -200)
    {
        shooters[id].speed1 = ReadEnemyFloatArg(5, this);
        shooters[id].speed2 = ReadEnemyFloatArg(6, this);
    }
    else if (rank >= -600)
    {
        shooters[id].speed1 = ReadEnemyFloatArg(3, this);
        shooters[id].speed2 = ReadEnemyFloatArg(4, this);
    }
    else
    {
        shooters[id].speed1 = ReadEnemyFloatArg(1, this);
        shooters[id].speed2 = ReadEnemyFloatArg(2, this);
    }
    break;
}
case 0x204:
{
    const int id = ReadEnemyIntArg(0, this);
    const float start1 = ReadEnemyFloatArg(1, this);
    const float start2 = ReadEnemyFloatArg(2, this);
    const float end1 = ReadEnemyFloatArg(3, this);
    const float end2 = ReadEnemyFloatArg(4, this);
    shooters[id].speed1 = (float)(start1 + ((double)end1 - start1) * (g_RibGameState.eclRank + 1024.0) * (1.0 / 2048.0));
    shooters[id].speed2 = (float)(start2 + ((double)end2 - start2) * (g_RibGameState.eclRank + 1024.0) * (1.0 / 2048.0));
    break;
}
case 0x205:
{
    const int id = ReadEnemyIntArg(0, this);
    const int rank = g_RibGameState.eclRank;
    if (rank >= 512)
    {
        shooters[id].ways = (short)ReadEnemyIntArg(5, this);
        shooters[id].layers = (short)ReadEnemyIntArg(6, this);
    }
    else if (rank >= -512)
    {
        shooters[id].ways = (short)ReadEnemyIntArg(3, this);
        shooters[id].layers = (short)ReadEnemyIntArg(4, this);
    }
    else
    {
        shooters[id].ways = (short)ReadEnemyIntArg(1, this);
        shooters[id].layers = (short)ReadEnemyIntArg(2, this);
    }
    break;
}
case 0x206:
{
    const int id = ReadEnemyIntArg(0, this);
    const int rank = g_RibGameState.eclRank;
    if (rank >= 600)
    {
        shooters[id].ways = (short)ReadEnemyIntArg(9, this);
        shooters[id].layers = (short)ReadEnemyIntArg(10, this);
    }
    else if (rank >= 200)
    {
        shooters[id].ways = (short)ReadEnemyIntArg(7, this);
        shooters[id].layers = (short)ReadEnemyIntArg(8, this);
    }
    else if (rank >= -200)
    {
        shooters[id].ways = (short)ReadEnemyIntArg(5, this);
        shooters[id].layers = (short)ReadEnemyIntArg(6, this);
    }
    else if (rank >= -600)
    {
        shooters[id].ways = (short)ReadEnemyIntArg(3, this);
        shooters[id].layers = (short)ReadEnemyIntArg(4, this);
    }
    else
    {
        shooters[id].ways = (short)ReadEnemyIntArg(1, this);
        shooters[id].layers = (short)ReadEnemyIntArg(2, this);
    }
    break;
}
case 0x207:
{
    const int id = ReadEnemyIntArg(0, this);
    const int start1 = ReadEnemyIntArg(1, this);
    const int start2 = ReadEnemyIntArg(2, this);
    const int end1 = ReadEnemyIntArg(3, this);
    const int end2 = ReadEnemyIntArg(4, this);
    shooters[id].ways = (short)(start1 + ((end1 - start1) * (g_RibGameState.eclRank + 1024)) / 2048);
    shooters[id].layers = (short)(start2 + ((end2 - start2) * (g_RibGameState.eclRank + 1024)) / 2048);
    break;
}
case 0x1fb:
{
    const int id = ReadEnemyIntArg(0, this);
    shooters[id].aimMode = (unsigned short)ReadEnemyIntArg(1, this);
    break;
}
case 0x1fc:
{
    const int id = ReadEnemyIntArg(0, this);
    shooters[id].sound = ReadEnemyIntArg(1, this);
    shooters[id].field374 = ReadEnemyIntArg(2, this);
    break;
}
case 0x1fd:
{
    const EnemyFrameData *const args = Args(this);
    const int shooterIndex = th128::ReadEnemyIntArg(args, 0);
    const int commandIndex = th128::ReadEnemyIntArg(args, 1);
    shooters[shooterIndex].commands[commandIndex].asyncFlag = th128::ReadEnemyIntArg(args, 2);
    shooters[shooterIndex].commands[commandIndex].type = th128::ReadEnemyIntArg(args, 3);
    shooters[shooterIndex].commands[commandIndex].operand[0] = th128::ReadEnemyIntArg(args, 4);
    shooters[shooterIndex].commands[commandIndex].operand[1] = th128::ReadEnemyIntArg(args, 5);
    shooters[shooterIndex].commands[commandIndex].r = th128::ReadEnemyFloatArg(args, 6);
    shooters[shooterIndex].commands[commandIndex].s = th128::ReadEnemyFloatArg(args, 7);
    break;
}
case 0x219:
{
    const int shooterIndex = ReadEnemyIntArg(0, this);
    const int commandIndex = ReadEnemyIntArg(1, this);
    shooters[shooterIndex].commands[commandIndex].asyncFlag = ReadEnemyIntArg(2, this);
    shooters[shooterIndex].commands[commandIndex].type = ReadEnemyIntArg(3, this);
    shooters[shooterIndex].commands[commandIndex].operand[0] = ReadEnemyIntArg(4, this);
    shooters[shooterIndex].commands[commandIndex].operand[1] = ReadEnemyIntArg(5, this);
    shooters[shooterIndex].commands[commandIndex].operand[2] = ReadEnemyIntArg(6, this);
    shooters[shooterIndex].commands[commandIndex].operand[3] = ReadEnemyIntArg(7, this);
    shooters[shooterIndex].commands[commandIndex].r = ReadEnemyFloatArg(8, this);
    shooters[shooterIndex].commands[commandIndex].s = ReadEnemyFloatArg(9, this);
    shooters[shooterIndex].commands[commandIndex].a = ReadEnemyFloatArg(10, this);
    shooters[shooterIndex].commands[commandIndex].b = ReadEnemyFloatArg(11, this);
    break;
}
case 0x21a:
{
    const int shooter = ReadEnemyIntArg(0, this);
    const char *text = reinterpret_cast<const char *>(instruction) + 0x1c;
    const int command = ReadEnemyIntArg(1, this);
    shooters[shooter].commands[command].text = text;
    break;
}
case 0x258:
{
    const int id = ReadEnemyIntArg(0, this);
    shooters[id].position.x = ReadEnemyFloatArg(1, this);
    shooters[id].position.y = ReadEnemyFloatArg(2, this);
    shooters[id].position.z = ReadEnemyFloatArg(3, this);
    shooters[id].laserValue340 = ReadEnemyFloatArg(4, this);
    break;
}
case 0x259:
{
    const int id = ReadEnemyIntArg(0, this);
    shooters[id].laserValues350[0] = ReadEnemyIntArg(1, this);
    shooters[id].laserValues350[1] = ReadEnemyIntArg(2, this);
    shooters[id].laserValues350[2] = ReadEnemyIntArg(3, this);
    shooters[id].laserValues350[3] = ReadEnemyIntArg(4, this);
    shooters[id].laserValues350[4] = ReadEnemyIntArg(5, this);
    break;
}

case 0x19e:
{
    const int time = ReadEnemyIntArg(2, this);
    const int hpThreshold = ReadEnemyIntArg(1, this);
    const int slot = ReadEnemyIntArg(0, this);
    EnemyExtensionActor *actor = ExtensionActor(vm);
    ExtensionInterrupts(actor)[slot].hp = hpThreshold;
    if (hpThreshold >= 0)
        Tw1SetInterrupt(reinterpret_cast<Tw1Enemy *>(actor), slot, time,
            reinterpret_cast<int>(reinterpret_cast<const char *>(instruction) + 0x20));
    break;
}
case 0x1a5:
{
    const int slot = ReadEnemyIntArg(0, this);
    ExtensionInterrupts(vm)[slot].timeSub = reinterpret_cast<const char *>(instruction) + 0x18;
    break;
}
case 0x1cf:
    deathSub = reinterpret_cast<const char *>(instruction) + 0x14;
    break;
case 0x1fe:
    CancelBulletsForDialog();                // 0x0040C9F0
    LmLaserMgr::CancelAll(1, 0);
    break;
case 0x1a0:
{
    const EnemyFrameData *const args = Args(this);
    g_SoundManager.PlaySfxWithPan(th128::ReadEnemyIntArg(args, 0), current.pos.x);
    break;
}
case 0x1a1:
{
    const EnemyFrameData *const args = Args(this);
    Ow10CreateScreenEffect(1, th128::ReadEnemyIntArg(args, 0), th128::ReadEnemyIntArg(args, 1),
        th128::ReadEnemyIntArg(args, 2), 0, 75);
    break;
}
case 0x1a2:
    StartGuiDialog(ReadEnemyIntArg(0, this));
    CancelBulletsForDialog();
    LmLaserMgr::CancelAll(0, 0);
    // fall through
case 0x1a9:
    UpdateBossesAfterDialog();               // 0x004174F0
    break;
case 0x1a3:
    if (g_DropGui->activeObj != 0 && DropGuiMini::GetActiveObjField17C() == 0)
        return -1;
    break;
case 0x1a4:
    if (g_EnemyExtensionManager->bosses[0] || g_EnemyExtensionManager->bosses[1] || g_EnemyExtensionManager->bosses[2])
        return -1;
    break;
case 0x1a6:
case 0x1ac:
case 0x1b5:
case 0x1b6:
case 0x1b7:
{
    // This target slot is shared with the spawn packet. The 0x80 capacity
    // accounts for its stack position; the consumer stores 0x40 bytes.
    char decodedCardName[0x80];
    const unsigned char *name = reinterpret_cast<const unsigned char *>(instruction) + 0x20;
    char *out = decodedCardName;
    unsigned char key = 0x77;
    unsigned char step = 7;
    for (int i = 0; i < instruction->iargs[3]; ++i)
    {
        *out++ = name[i] ^ key;
        key += step;
        step += 0x10;
    }
    int card = vm->activeContext->GetIntArg(0);
    switch (instruction->opcode)
    {
    case 0x1b5: card += g_RibGameState.rank; break;
    case 0x1b6: card += g_RibGameState.rank - 1; break;
    case 0x1b7: card += g_RibGameState.rank - 2; break;
    }
    vm->activeContext->GetIntArg(2);          // resolution can pop the VM stack
    StartDecodedCard(*vm, card, decodedCardName);
    const int &currentHp = hp.hp;
    hp.flags14 |= 1U;
    hp.rawHp = currentHp * 7;
}
// fall through
case 0x19d:
    SetUpdateTimerCurrent(&age, 0);
    break;
case 0x1a7:
    CardInfActions::Finish();
    hp.flags14 &= ~1U;
    break;
case 0x1ba:
    g_EnemyStageEffects->flags |= 0x10U;
    break;
case 0x1bb:
    g_EnemyStageEffects->flags |= 0x20U;
    AnmHelpers::DeleteVmByIdPtr(&g_EnemyStageEffects->vmId);
    break;
case 0x1bc:
{
    motionBits.flag28 = ReadEnemyIntArg(0, this);
    break;
}

case 0x25a:
{
    EnemyLaserLinePacket packet;
    memset(&packet, 0, sizeof(packet));
    const int id = ReadEnemyIntArg(0, this);
    memcpy(packet.commands, shooters[id].commands, sizeof(packet.commands));
    SetLaserStartPoint(packet, *this, id);
    packet.type = shooters[id].type;
    packet.color = shooters[id].color;
    packet.angle = NormalizeAngle(shooters[id].angle1);
    packet.speed = shooters[id].speed1;
    packet.flags |= 1U;
    packet.shooterX = shooters[id].position.x;
    packet.sound = shooters[id].sound;
    packet.shooterY = shooters[id].position.y;
    packet.field374 = shooters[id].field374;
    packet.shooterZ = shooters[id].position.z;
    packet.value340 = shooters[id].laserValue340;
    packet.distance = shooters[id].distance;
    GlwLaserMgr::Spawn(0, &packet);
    break;
}
case 0x25b:
{
    EnemyLaserInfinitePacket packet;
    const int id = ReadEnemyIntArg(0, this);
    memcpy(packet.commands, shooters[id].commands, sizeof(packet.commands));
    SetInfiniteLaserStartPoint(packet, *this, id);
    packet.type = shooters[id].type;
    packet.color = shooters[id].color;
    packet.angle = NormalizeAngle(shooters[id].angle1);
    packet.speed = shooters[id].speed1;
    packet.shooterX = shooters[id].position.x;
    packet.shooterY = shooters[id].position.y;
    packet.parameter350[0] = shooters[id].laserValues350[0];
    packet.parameter350[1] = shooters[id].laserValues350[1];
    packet.parameter350[2] = shooters[id].laserValues350[2];
    packet.parameter350[3] = shooters[id].laserValues350[3];
    packet.flags = shooters[id].laserValues350[4] | 2U;
    packet.value340 = shooters[id].laserValue340;
    packet.sound = shooters[id].sound;
    packet.distance = shooters[id].distance;
    packet.field374 = shooters[id].field374;
    packet.id = ReadEnemyIntArg(1, this);
    GlwLaserMgr::Spawn(1, &packet);
    break;
}
case 0x266:
{
    EnemyLaserSpecialPacket packet;
    memset(&packet, 0, sizeof(packet));
    const int id = ReadEnemyIntArg(0, this);
    memcpy(packet.commands, shooters[id].commands, sizeof(packet.commands));
    SetSpecialLaserStartPoint(packet, *this, id);
    packet.color = shooters[id].color;
    packet.angle = NormalizeAngle(shooters[id].angle1);
    packet.value340 = shooters[id].laserValue340;
    packet.shooterZ = shooters[id].position.z;
    packet.parameter350 = shooters[id].laserValues350[0];
    packet.distance = shooters[id].distance;
    packet.id = ReadEnemyIntArg(1, this);
    GlwLaserMgr::Spawn(3, &packet);
    break;
}
case 0x263:
{
    EnemyLaserCurvePacket packet;
    memset(&packet, 0, sizeof(packet));
    const int id = ReadEnemyIntArg(0, this);
    memcpy(packet.commands, shooters[id].commands, sizeof(packet.commands));
    SetPacketLaserStartPoint(packet, *this, id);
    packet.type = shooters[id].type;
    packet.color = shooters[id].color;
    packet.angle = NormalizeAngle(shooters[id].angle1);
    packet.speed = shooters[id].speed1;
    packet.value340 = shooters[id].laserValue340;
    packet.flags |= 1U;
    packet.distance = shooters[id].distance;
    packet.curveParameter = shooters[id].laserValues350[0];
    packet.sound = shooters[id].sound;
    packet.field374 = shooters[id].field374;
    GlwLaserMgr::Spawn(2, &packet);
    break;
}
case 0x262:
{
    EnemyExtensionLaser *laser = FindEnemyLaser(ReadEnemyIntArg(0, this));
    while (laser != 0)
    {
        laser->vtable->cancel(laser, 0, 0);
        laser->id = 0;
        laser = FindEnemyLaser(ReadEnemyIntArg(0, this));
    }
    break;
}
case 0x25c:
{
    EnemyExtensionLaser *laser = FindEnemyLaser(ReadEnemyIntArg(0, this));
    DropVec3 point;
    point.x = ReadEnemyFloatArg(1, this);
    point.y = ReadEnemyFloatArg(2, this);
    if (laser != 0)
    {
        point.z = 0.0f;
        laser->position = point;
    }
    break;
}
case 0x25d:
{
    EnemyExtensionLaser *laser = FindEnemyLaser(ReadEnemyIntArg(0, this));
    DropVec3 point;
    point.x = ReadEnemyFloatArg(1, this);
    point.y = ReadEnemyFloatArg(2, this);
    if (laser != 0)
    {
        point.z = 0.0f;
        reinterpret_cast<DropObj5CC *>(laser)->SetVec3(&point);
    }
    break;
}
case 0x25e:
{
    EnemyExtensionLaser *laser = FindEnemyLaser(ReadEnemyIntArg(0, this));
    if (laser != 0)
        laser->speed = ReadEnemyFloatArg(1, this);
    break;
}
case 0x25f:
{
    EnemyExtensionLaser *laser = FindEnemyLaser(ReadEnemyIntArg(0, this));
    if (laser != 0)
        laser->field70 = ReadEnemyFloatArg(1, this);
    break;
}
case 0x260:
{
    EnemyExtensionLaser *laser = FindEnemyLaser(ReadEnemyIntArg(0, this));
    if (laser != 0)
        laser->angle = ReadEnemyFloatArg(1, this);
    break;
}
case 0x261:
{
    EnemyExtensionLaser *laser = FindEnemyLaser(ReadEnemyIntArg(0, this));
    if (laser != 0)
        laser->field5DC = ReadEnemyFloatArg(1, this);
    break;
}
case 0x267:
{
    EnemyExtensionLaser *laser = FindEnemyLaser(ReadEnemyIntArg(0, this));
    if (laser != 0)
    {
        EnemyExtensionLaserVtable *vtable = laser->vtable;
        const int value = ReadEnemyIntArg(1, this);
        vtable->changeState(laser, value);
    }
    break;
}
case 0x200:
{
    const float radius = ReadEnemyFloatArg(0, this);
    CancelEnemyBulletsInCircle(&current.pos, radius);
    LmLaserMgr::CancelInCircle(reinterpret_cast<const LmVec3 *>(&current.pos), radius, 1, 1);
    break;
}
case 0x264:
{
    // The original initializes X and Y only; the callee copies the third lane as bytes.
    CoreFloat3 size;
    size.x = ReadEnemyFloatArg(0, this);
    size.y = ReadEnemyFloatArg(1, this);
    AnmVm *main = AnmHelpers::ResolveVmIdPtr(&animations[0]);
    CancelEnemyBulletsInRotatedBox(&current.pos, &size, main->unknown02C);
    break;
}
case 0x201:
{
    const float radius = ReadEnemyFloatArg(0, this);
    CancelEnemyBulletsInCircle(&current.pos, radius);
    LmLaserMgr::CancelInCircle(reinterpret_cast<const LmVec3 *>(&current.pos), radius, 0, 1);
    break;
}
case 0x214:
{
    const float radius = ReadEnemyFloatArg(0, this);
    CancelEnemyBulletsInCirclePeer(&current.pos, radius);
    LmLaserMgr::CancelInCircle(reinterpret_cast<const LmVec3 *>(&current.pos), radius, 1, 1);
    break;
}
case 0x215:
{
    const float radius = ReadEnemyFloatArg(0, this);
    CancelEnemyBulletsInCirclePeer(&current.pos, radius);
    LmLaserMgr::CancelInCircle(reinterpret_cast<const LmVec3 *>(&current.pos), radius, 0, 1);
    break;
}
case 0x1a8:
    reinterpret_cast<EmField5C &>(g_RibGameState).Set5C(ReadEnemyIntArg(0, this));
    break;
case 0x1ad:
{
    const int rank = g_RibGameState.eclRank;
    if (rank >= 512)
    {
        float *out = ReadEnemyFloatArgPtr(0, this);
        *out = ReadEnemyFloatArg(2, this);
        break;
    }
    if (rank >= -512)
    {
        float *out = ReadEnemyFloatArgPtr(0, this);
        *out = ReadEnemyFloatArg(0, this);
        break;
    }
    float *out = ReadEnemyFloatArgPtr(0, this);
    *out = ReadEnemyFloatArg(0, this);
    break;
}
case 0x1ae:
{
    const int rank = g_RibGameState.eclRank;
    if (rank >= 600)
    {
        float *out = ReadEnemyFloatArgPtr(0, this);
        *out = ReadEnemyFloatArg(4, this);
        break;
    }
    if (rank >= 200)
    {
        float *out = ReadEnemyFloatArgPtr(0, this);
        *out = ReadEnemyFloatArg(3, this);
        break;
    }
    if (rank >= -200)
    {
        float *out = ReadEnemyFloatArgPtr(0, this);
        *out = ReadEnemyFloatArg(2, this);
        break;
    }
    if (rank >= -400)
    {
        float *out = ReadEnemyFloatArgPtr(0, this);
        *out = ReadEnemyFloatArg(1, this);
        break;
    }
    float *out = ReadEnemyFloatArgPtr(0, this);
    *out = ReadEnemyFloatArg(0, this);
    break;
}
case 0x1af:
{
    const float start = ReadEnemyFloatArg(1, this);
    const float end = ReadEnemyFloatArg(2, this);
    const float result = (float)(start + ((double)end - start) * (g_RibGameState.eclRank + 1024.0) * (1.0 / 2048.0));
    *ReadEnemyFloatArgPtr(0, this) = result;
    break;
}

case 0x1b0:
{
    const int rank = g_RibGameState.eclRank;
    if (rank >= 512)
    {
        int *out = ReadEnemyIntArg0Ptr(this);
        *out = ReadEnemyIntArg(2, this);
        break;
    }
    if (rank >= -512)
    {
        int *out = ReadEnemyIntArg0Ptr(this);
        *out = ReadEnemyIntArg(0, this);
        break;
    }
    int *out = ReadEnemyIntArg0Ptr(this);
    *out = ReadEnemyIntArg(0, this);
    break;
}
case 0x1b1:
{
    const int rank = g_RibGameState.eclRank;
    if (rank >= 600)
    {
        int *out = ReadEnemyIntArg0Ptr(this);
        *out = ReadEnemyIntArg(4, this);
        break;
    }
    if (rank >= 200)
    {
        int *out = ReadEnemyIntArg0Ptr(this);
        *out = ReadEnemyIntArg(3, this);
        break;
    }
    if (rank >= -200)
    {
        int *out = ReadEnemyIntArg0Ptr(this);
        *out = ReadEnemyIntArg(2, this);
        break;
    }
    if (rank >= -400)
    {
        int *out = ReadEnemyIntArg0Ptr(this);
        *out = ReadEnemyIntArg(1, this);
        break;
    }
    int *out = ReadEnemyIntArg0Ptr(this);
    *out = ReadEnemyIntArg(0, this);
    break;
}
case 0x1b2:
{
    const int start = ReadEnemyIntArg(1, this);
    const int end = ReadEnemyIntArg(2, this);
    rankIntegerResult = start + ((end - start) * (g_RibGameState.eclRank + 1024)) / 2048;
    goto StoreRankInteger;
}
StoreRankInteger:
    *ReadEnemyIntArg0Ptr(this) = rankIntegerResult;
    break;

case 0x1bd:
    LfbCancelAllLasers();
    break;
case 0x1be:
{
    motionBits.flag29 = ReadEnemyIntArg(0, this);
    const int value = ReadEnemyIntArg(1, this);
    const int script = directionScript;
    flags &= ~0x40000000U;
    field3EEC = value;
    field3EF0 = script;
    break;
}
case 0x1bf:
    g_TimeScale = ReadEnemyFloatArg(0, this);
    break;
case 0x208:
{
    const double playerX = g_EnemyFramePlayer->position.x;
    const double playerY = g_EnemyFramePlayer->position.y;
    const float dx = (float)(playerX - ReadEnemyFloatArg(1, this));
    const float dy = (float)(playerY - ReadEnemyFloatArg(2, this));
    const float angle = EnemyAngleFromDelta(dy, dx);
    *ReadEnemyFloatArgPtr(0, this) = angle;
    break;
}
case 0x1c0:
{
    const int easy = ReadEnemyIntArg(0, this);
    const int normal = ReadEnemyIntArg(1, this);
    const int hard = ReadEnemyIntArg(2, this);
    const int higher = ReadEnemyIntArg(3, this);
    const int difficulty = g_RibGameState.rank;
    float amount;
    if (difficulty == 0)
        amount = (float)easy;
    else if (difficulty == 1)
        amount = (float)normal;
    else if (difficulty == 2)
        amount = (float)hard;
    else
        amount = (float)higher;
    EclRunVm *const owner = vm;
    const float nextTime = owner->activeContext->time - amount;
    owner->activeContext->time = nextTime;
    break;
}
case 0x20e:
    if (mesh != 0)
        StageBgMini::Destroy(reinterpret_cast<StageBgMini *>(mesh));
    mesh = 0;
    meshRadiusGoal = ReadEnemyFloatArg(0, this);
    meshRadius = 16.0f;
    meshColor = ReadEnemyIntArg(1, this);
    meshPhaseY = meshPhaseX = NormalizeAngle(0.0f);
    if (meshRadiusGoal > 0.0f)
        mesh = reinterpret_cast<EnemyFrameMesh *>(new SceneScriptMesh(17, 17));
    break;
case 0x20f:
    CwaBgJumpToLabel(ReadEnemyIntArg(0, this));
    break;
case 0x1c1:
{
    extraBits.flag0 = ReadEnemyIntArg(0, this);
    break;
}
case 0x1c2:
    scriptGroup = ReadEnemyIntArg(0, this);
    break;
case 0x1c7:
{
    const int found = DropEnemyMgr::HasEnemyId(ReadEnemyIntArg(1, this));
    *ReadEnemyIntArg0Ptr(this) = found;
    break;
}
case 0x1c8:
{
    EnemyExtensionActor *actor = FindExtensionEnemy(ReadEnemyIntArg(2, this));
    const EnemyFrameData *const args = Args(this);
    const float &x = static_cast<float>(actor->data.current.pos.x);
    *th128::ReadEnemyFloatArgPtr(args, 0) = x;
    const float &y = static_cast<float>(actor->data.current.pos.y);
    *th128::ReadEnemyFloatArgPtr(args, 1) = y;
    break;
}
case 0x1c9:
    if (g_EnemyGameMode->replay == 0)
        FinishRecordedStage();             // 0x00438030
    else
        Ow4EndReplayPlayback();               // 0x00437050
    g_TimeScale = 1.0f;
    break;
case 0x265:
{
    const int slot = ReadEnemyIntArg(0, this);
    for (int i = 0; i < 3; ++i)
    {
        if (i == bossSlot)
            continue;
        EclRunVm *boss = g_EnemyExtensionManager->bosses[i];
        if (boss == 0)
            continue;
        const EnemyExtensionInterrupt &interrupt = ExtensionInterrupts(boss)[slot];
        if (interrupt.hp < 0 || interrupt.hpSub == 0)
            continue;
        reinterpret_cast<EclHostClean *>(boss)->FreeList();
        EclRunVm *const toReset = g_EnemyExtensionManager->bosses[i];
        reinterpret_cast<LfaEclVm *>(toReset)->Reset();
        boss = g_EnemyExtensionManager->bosses[i];
        reinterpret_cast<EclVm *>(boss)->JumpToSub(ExtensionInterrupts(boss)[slot].hpSub);
    }
    break;
}
case 0x11b:
{
    EnemyExtensionActor *actor = FindExtensionEnemy(ReadEnemyIntArg(2, this));
    if (actor != 0)
    {
        const float x = actor->data.current.pos.x;
        *ReadEnemyFloatArgPtr(0, this) = x;
        const float y = actor->data.current.pos.y;
        *ReadEnemyFloatArgPtr(1, this) = y;
    }
    else
    {
        const float &x = static_cast<float>(current.pos.x);
        *ReadEnemyFloatArgPtr(0, this) = x;
        const float &y = static_cast<float>(current.pos.y);
        *ReadEnemyFloatArgPtr(1, this) = y;
    }
    break;
}

    }
    return 0;
}

int EnemyExtensionActor::OnSubHook()
{
    return data.Dispatch();
}
}
