#include "BulletLaunchViews.hpp"
#include "AnmManager.hpp"
#include "AngleMath.hpp"
#include "AngleConstants.hpp"
#include "CardIceHelpers.hpp"
#include "EclVmRun.hpp"
#include "EnemyDeath.hpp"
#include "EnemySpawn.hpp"
#include "OpusWave07.hpp"
#include "Rng.hpp"
#include "SoundManager.hpp"
#include "UpdateTimer.hpp"
#include "ZeroCallBatchA.hpp"
#include "ZeroCallMedium11.hpp"

#include <string.h>

namespace th128 {

// Both scalar transition owners place the resettable timer at +0x10.
typedef char BulletScaleTimerOffsetMatchesEcl[
    offsetof(AnmVmScalarTransition, timer) == offsetof(EclRunInterp, timer) ? 1 : -1];

namespace {
// The bullet move command publishes a signed mode in the vector transition layout.
struct BulletMoveTransition {
    float values[12];
    ZunTimer timer;
    int duration;
    int mode;
};
typedef char BulletMoveTransitionSize[sizeof(BulletMoveTransition) == sizeof(AnmVmVectorTransition) ? 1 : -1];

struct BulletCommandState {
    float initialSpeedClock;                 // +D8C
    unsigned char unknownD90[0x14];
    ZunTimer accelTimer;                     // +DA4
    float accelSpeed, accelAngle;
    unsigned char unknownDC0[0x0C];
    ZunVec3 acceleration;
    int accelDuration;
    unsigned char unknownDDC[0x58];
    ZunTimer turnTimer;                      // +E34
    float turnSpeed, turnAngle;
    unsigned char unknownE50[0x18];
    int turnDuration, turnRepeat, turnCount, turnMode, turnBasis;
    unsigned char unknownE7C[0xC4];
    int frameCounter, frameInterval, frameLimit; // +F40
    unsigned char unknownF4C[0x50];
    ZunTimer moveToTimer;                    // +F9C
    float moveToInitialSpeed;
    unsigned char unknownFB4[0x10];
    ZunVec3 moveToTarget;
    int moveToDuration, moveToMode;
    unsigned char unknownFD8[0x0C];
    ZunTimer timedMoveTimer;                 // +FE4
    float timedMoveSpeed, timedMoveAngle;
    unsigned char unknown1000[0x0C];
    ZunVec3 timedMovement;
    int timedMoveDuration;
    unsigned char unknown101C[0x10];
    ZunTimer speedToTimer;                   // +102C
    float speedToAcceleration, speedToAngle;
    unsigned char unknown1048[0x0C];
    ZunVec3 speedToVector;
    int speedToDuration;
    unsigned char unknown1064[0x10];
    ZunTimer delayTimer;                     // +1074
    unsigned char unknown1088[0x20];
    int delayMode;
    unsigned char unknown10AC[0x24];
    float savedSpeed, savedHeading;           // +10D0
    ZunVec3 savedPosition;
    unsigned char unknown10E4[0x24];
    BulletMoveTransition moveToTransition;    // +1108
};
typedef char BulletCommandStateSize[sizeof(BulletCommandState) == 0x1154 - 0xD8C ? 1 : -1];
typedef char BulletCommandMoveOffset[offsetof(BulletCommandState, moveToTimer) == 0xF9C - 0xD8C ? 1 : -1];
typedef char BulletCommandDelayOffset[offsetof(BulletCommandState, delayMode) == 0x10A8 - 0xD8C ? 1 : -1];

__forceinline AnmResource *ActiveBulletResource()
{
    return reinterpret_cast<BulletPoolFrame *>(g_EnemyBulletManager)->resource;
}

__forceinline float AimFromBullet(const ZunVec3 &position)
{
    return Ow7AngleFromPointToPlayer(reinterpret_cast<const Ow7Vec2 *>(&position));
}

__forceinline float ResolveCommandAngle(const BulletFrameOwner &bullet, const float &angle)
{
    if ((double)angle <= -990.0)
        return bullet.heading;
    if ((double)angle >= 990.0)
        return AimFromBullet(bullet.position);
    return angle;
}

__forceinline void SetBulletCommandTimer(ZunTimer &timer, int value)
{
    timer.Initialize();
    timer.current = value;
    timer.previous = value - 1;
    timer.currentF = (float)value;
}

__forceinline void SetBulletPolar(ZunVec3 &out, float angle, float speed)
{
    reinterpret_cast<BulletPolarVelocity *>(&out)->SetPolar(angle, speed);
}

inline void PlayBulletCommandSound(const int &cursor, const int &cue)
{
    if (cursor != 0)
    {
        const int sound = cue;
        if (sound >= 0)
            g_SoundManager.PlaySfx(sound);
    }
}

__forceinline void InterruptBulletVm(AnmVm &vm, short interrupt)
{
    if (vm.stopCallback != NULL)
        vm.stopCallback(&vm, interrupt);
    vm.currentFrame = interrupt;
}
}

__declspec(noinline) int CancelBulletImmediately(BulletFrameOwner *bullet)
{
    if (bullet->state != 2 && bullet->state != 1)
        return 0;
    bullet->state = 3;
    InterruptBulletVm(bullet->animation, 1);
    if (bullet->shadow.flags & 1U)
        InterruptBulletVm(bullet->shadow, 1);
    if (bullet->cancelScript >= 0)
    {
        AnmId id = reinterpret_cast<EnemyWorldAnimationResource *>(ActiveBulletResource())->Create(
            23, bullet->cancelScript, reinterpret_cast<const CoreFloat3 *>(&bullet->position));
        AnmVm *effect = g_AnmManager->GetVmById(id);
        const Zc11Float3 step = {
            bullet->velocity.x * g_TimeScale, bullet->velocity.y * g_TimeScale, bullet->velocity.z * g_TimeScale
        };
        const Zc11Float3 movement = {
            (float)(step.x * 10.0), (float)(step.y * 10.0), (float)(step.z * 10.0)
        };
        Zc11InitBulletTimer(reinterpret_cast<Zc11BulletObj *>(effect), 30, 6, &g_Zc11CamPos, &movement);
    }
    SetBulletCommandTimer(bullet->age, 0);
    return 1;
}

void BulletFrameOwner::ProcessExInstructions()
{
    const ZunVec3 &currentPosition = position;
    BulletCommandState &commands = *reinterpret_cast<BulletCommandState *>(&unknownD70[0x1C]);
    int &cursor = reinterpret_cast<int &>(unknownA3C);
    while (cursor < 18)
    {
        const int index = cursor;
        const EnemyShooterCommand &command = *reinterpret_cast<const EnemyShooterCommand *>(
            unknownA44 + index * sizeof(EnemyShooterCommand));
        const unsigned int type = command.type;
        if (type == 0 || (command.asyncFlag == 0 && (exFlags & ~0x100U) != 0) || (type & exFlags) != 0)
            return;

        switch (command.type)
        {
        case 1:
            exFlags |= 1U;
            SetUpdateTimerCurrent(&initialSpeedTimer, 0);
            commands.initialSpeedClock = 0.0f;
            break;
        case 4:
            exFlags |= 4U;
            commands.accelSpeed = command.r;
            commands.accelAngle = ResolveCommandAngle(*this, command.s);
            SetUpdateTimerCurrent(&commands.accelTimer, 0);
            commands.accelDuration = command.operand[0];
            SetBulletPolar(commands.acceleration, commands.accelAngle, commands.accelSpeed);
            PlayBulletCommandSound(cursor, exSound);
            break;
        case 8:
            exFlags |= 8U;
            angularAcceleration = command.r;
            angularVelocity = command.s;
            SetUpdateTimerCurrent(&angularTimer, 0);
            angularDuration = command.operand[0];
            PlayBulletCommandSound(cursor, exSound);
            break;
        case 0x10:
            exFlags |= type;
            switch (command.operand[3])
            {
            case 0:
                commands.turnAngle = ResolveCommandAngle(*this, command.r);
                break;
            case 1:
            {
                const double aim = AimFromBullet(commands.savedPosition);
                commands.turnAngle = NormalizeAngle((float)(aim + command.r));
                break;
            }
            case 2:
            {
                const float heading = commands.savedHeading + command.r;
                commands.turnAngle = NormalizeAngle(heading);
                break;
            }
            case 3:
                commands.turnAngle = command.r;
                break;
            }
            commands.turnSpeed = (double)command.s > -999.0 ? command.s : speed;
            SetUpdateTimerCurrent(&commands.turnTimer, 0);
            commands.turnDuration = command.operand[0];
            commands.turnRepeat = command.operand[1];
            commands.turnCount = 0;
            commands.turnMode = command.operand[2];
            commands.turnBasis = command.operand[3];
            break;
        case 0x40:
            exFlags |= type;
            bounceSpeed = command.r;
            bounceLimit = command.operand[0];
            bounceCount = 0;
            bounceMask = command.operand[1];
            break;
        case 0x80:
            cooldown = command.operand[0];
            break;
        case 0x100:
            exFlags |= type;
            SetBulletCommandTimer(commands.delayTimer, command.operand[0]);
            commands.delayMode = command.operand[1];
            break;
        case 0x400:
            CancelBulletImmediately(this);
            break;
        case 0x800:
            g_SoundManager.PlaySfxWithPan(command.operand[0], position.x);
            break;
        case 0x1000:
            exFlags |= type;
            commands.frameInterval = command.operand[0];
            commands.frameCounter = 0;
            commands.frameLimit = command.operand[1];
            break;
        case 0x2000:
        {
            EnemyShooter shooter;
            memset(&shooter, 0, sizeof(shooter));
            shooter.field374 = -1;
            shooter.speed1 = command.r;
            shooter.speed2 = command.s;
            memcpy(&shooter.position, &position, sizeof(shooter.position));
            const unsigned int packed = command.operand[0];
            const unsigned int cancelBits = packed & 0x80000000U;
            int cancel;
            // Carry the packed cancellation bit, not the signed launch word, across the volley.
            memcpy(&cancel, &cancelBits, sizeof(cancel));
            const unsigned char *components = reinterpret_cast<const unsigned char *>(&command.operand[0]);
            shooter.aimMode = (unsigned short)((packed >> 24) & 0x7F);
            shooter.type = components[2];
            shooter.field378 = packed & 0xFF;
            shooter.color = (signed char)components[1];
            shooter.ways = (short)command.operand[1];
            cursor = index + 1;
            const EnemyShooterCommand &motion = (&command)[1];
            shooter.layers = (short)motion.operand[0];
            shooter.angle1 = motion.r;
            shooter.flags36C = motion.operand[1];
            shooter.angle2 = motion.s;
            memcpy(shooter.commands, unknownA44, sizeof(shooter.commands));
            ShootEnemyVolley(&shooter);
            ++cursor;
            if (cancel == 0)
                continue;
            CancelBulletImmediately(this);
            break;
        }
        case 0x8000:
            *reinterpret_cast<int *>(&unknownA00[4]) = command.operand[0];
            cursor = index + 1;
            continue;
        case 0x10000:
            cursor = command.operand[0];
            continue;
        case 0x20000:
        {
            exFlags |= 0x20000U;
            commands.moveToTarget.x = command.r;
            commands.moveToTarget.y = command.s;
            if (command.operand[1] & 0x100)
                commands.moveToTarget += currentPosition;
            commands.moveToInitialSpeed = speed;
            commands.moveToTarget.z = 0.0f;
            commands.moveToDuration = command.operand[0];
            commands.moveToMode = command.operand[1] & 0xFF;
            SetBulletCommandTimer(commands.moveToTimer, 0);
            BulletMoveTransition &transition = commands.moveToTransition;
            memcpy(transition.values, &position, sizeof(position));
            memcpy(transition.values + 3, &commands.moveToTarget, sizeof(commands.moveToTarget));
            memcpy(transition.values + 6, &g_Zc11CamPos, sizeof(g_Zc11CamPos));
            memcpy(transition.values + 9, &g_Zc11CamPos, sizeof(g_Zc11CamPos));
            transition.duration = command.operand[0];
            transition.mode = command.operand[1] & 0xFF;
            SetBulletCommandTimer(transition.timer, 0);
            break;
        }
        case 0x40000:
            if ((double)command.r >= 990.0)
            {
                const float offset = (float)((double)command.r - 999.0);
                heading = ::AddAngles(
                    Ow7AngleFromPointToPlayer(reinterpret_cast<const Ow7Vec2 *>(&position)), offset);
            }
            else if ((double)command.r >= -990.0)
                heading = command.r;
            if ((double)command.s >= -990.0)
                speed = command.s;
            SetBulletPolar(velocity, heading, speed);
            break;
        case 0x80000:
            exFlags |= 0x80000U;
            SetBulletPolar(commands.timedMovement, command.r, command.s);
            commands.timedMovement.z = 0.0f;
            commands.timedMoveAngle = command.r;
            commands.timedMoveSpeed = command.s;
            commands.timedMoveDuration = command.operand[0];
            SetBulletCommandTimer(commands.timedMoveTimer, 0);
            break;
        case 0x200:
        {
            BulletLaunchIdentity &identity = *reinterpret_cast<BulletLaunchIdentity *>(unknown11AC);
            identity.type = (short)command.operand[0];
            identity.color = (short)(command.operand[1] & 0x7FFF);
            const float radius = g_BulletLaunchTypes[command.operand[0]].hitboxRadius;
            hitbox.y = radius;
            hitbox.x = radius;
            // Scale uses the command operand; the binding reads the stored signed type.
            struct ShapeChoice { double scale; int type; };
            const ShapeChoice shape = { g_BulletLaunchTypes[command.operand[0]].shapeScale, identity.type };
            *reinterpret_cast<float *>(unknownA00) = (float)shape.scale;
            identity.info = &g_BulletLaunchTypes[shape.type];
            layer = identity.info->layer;
            animation.ResetForReuse();
            animation.anmFileResolver = reinterpret_cast<int (__fastcall *)(AnmVm *, int)>(&ZcaGetBulletParam16);
            animation.unknown4E4 = reinterpret_cast<unsigned int>(this);
            BindPreparedBulletAnimation(ActiveBulletResource(),
                g_BulletLaunchTypes[command.operand[0]].mainScript, &animation);
            flags |= 0x10U;
            shadow.ResetForReuse();
            shadow.flags &= ~1U;
            if (g_BulletLaunchTypes[command.operand[0]].shadowScript != 0)
            {
                shadow.flags |= 1U;
                BindPreparedBulletAnimation(ActiveBulletResource(),
                    g_BulletLaunchTypes[command.operand[0]].shadowScript, &shadow);
            }
            switch (g_BulletLaunchTypes[identity.type].spriteMode)
            {
            case 0: cancelScript = identity.color * 2 + 4; break;
            case 1: cancelScript = g_BulletLaunchSpriteByColor[identity.color]; break;
            case 2: cancelScript = -1; goto UseFixedSprite;
            case 3: cancelScript = 16; break;
            case 4: cancelScript = 6; break;
            case 5: cancelScript = 12; break;
            case 6: cancelScript = g_BulletLaunchTypes[identity.type].colorSprites[identity.color * 4]; goto UseFixedSprite;
            case 7: cancelScript = 0x177; goto UseFixedSprite;
            case 8: cancelScript = 0x173; goto UseFixedSprite;
            case 9:
                cancelScript = 0x17D;
            UseFixedSprite:
                flags |= 0x10U;
                break;
            }
            if (command.operand[1] & 0x8000)
                reinterpret_cast<CardAnmVmMini *>(&animation)->SetInterrupt2();
            break;
        }
        case 0x100000:
            if (command.operand[0] != 0)
                animation.flags = (animation.flags & ~0xC0U) | 0x20U;
            else
                animation.flags &= ~0xE0U;
            break;
        case 0x200000:
            exFlags |= 0x200000U;
            commands.speedToAcceleration = (command.r - speed) / command.operand[0];
            commands.speedToAngle = ResolveCommandAngle(*this, command.s);
            SetBulletCommandTimer(commands.speedToTimer, 0);
            commands.speedToDuration = command.operand[0];
            SetBulletPolar(commands.speedToVector, commands.speedToAngle, commands.speedToAcceleration);
            PlayBulletCommandSound(cursor, exSound);
            break;
        case 0x400000:
            exFlags |= 0x400000U;
            scaleTransition.values[0] = command.r;
            scaleTransition.values[1] = command.s;
            scaleTransition.values[2] = 0.0f;
            scaleTransition.values[3] = 0.0f;
            scaleTransition.duration = command.operand[0];
            scaleTransition.mode = command.operand[1];
            EclRunResetInterpTimer(&scaleTransition);
            flags |= 0x40U;
            break;
        case 0x800000:
        {
            // The live position and saved motion occupy disjoint fields.
            const float *__restrict sourceY = &currentPosition.y;
            float *__restrict destY = &commands.savedPosition.y;
            const float *__restrict sourceZ = &currentPosition.z;
            float *__restrict destZ = &commands.savedPosition.z;
            const double headingSample = heading;
            memcpy(&commands.savedPosition.x, &position.x, sizeof(float));
            commands.savedHeading = (float)headingSample;
            const int next = index + 1;
            commands.savedSpeed = speed;
            memcpy(destY, sourceY, sizeof(float));
            memcpy(destZ, sourceZ, sizeof(float));
            cursor = next;
            continue;
        }
        case 0x1000000:
        {
            EspSpawnData spawn;
            memset(&spawn, 0, sizeof(spawn));
            memcpy(&spawn.pos, &position, sizeof(spawn.pos));
            spawn.hp = 10000;
            spawn.field0C = 0;
            spawn.field10 = 0;
            memcpy(spawn.ex.integers, command.operand, sizeof(command.operand));
            spawn.ex.scalars[0] = command.r;
            spawn.ex.scalars[1] = command.s;
            spawn.ex.scalars[2] = command.a;
            spawn.ex.scalars[3] = command.b;
            SpawnEnemy(command.text, &spawn);
            break;
        }
        case 0x80000000U:
            if (command.operand[0] > 0)
            {
                exFlags |= type;
                SetBulletCommandTimer(timeout, command.operand[0]);
            }
            else
            {
                cursor = index + 1;
                continue;
            }
            break;
        }
        ++cursor;
    }
}

extern Rng g_BulletLaunchRng;

// The flag word is read before the type halfword is published.
static __forceinline void PublishLaunchType(BulletFrameOwner *bullet, short type)
{
    const unsigned int flags = bullet->flags;
    reinterpret_cast<BulletLaunchIdentity *>(bullet->unknown11AC)->type = type;
    bullet->unknownA34 = 0;
    bullet->flags = (flags & ~0xCU) | 2U;
}

static __forceinline float LaunchRandomOffset(float span)
{
    const float unit = (float)((float)g_BulletLaunchRng.GetU32() * (1.0 / 4294967296.0));
    return unit * span;
}

static __forceinline float LaunchRandomUnit()
{
    return (float)((float)g_BulletLaunchRng.GetU32() * (1.0 / 4294967296.0));
}

static __forceinline float RandomLaunchAngle(const EnemyShooter &params)
{
    const float &lower = params.angle2;
    const float spread = (params.angle1 - lower);
    const float offset = (float)(LaunchRandomUnit() * spread);
    return lower + offset;
}

int __stdcall ShootSingleEnemyBullet(EnemyExtensionBullets *manager, EnemyShooter *shooter,
    int way, int layer, float aim)
{
    BulletPoolFrame *pool = reinterpret_cast<BulletPoolFrame *>(manager);
    BulletFrameOwner *bullet = pool->cursor;
    int checked = 0;
    for (; checked < 2000; ++checked)
    {
        if (bullet->state == 0)
            break;
        ++bullet;
        if (bullet->state == 6)
            bullet = pool->entries;
    }
    if (checked >= 2000)
        return 1;

    float angle = 0.0f;
    float speed;
    if (shooter->layers > 1)
        speed = shooter->speed1 - (shooter->speed1 - shooter->speed2) * layer / (shooter->layers - 1);
    else
        speed = shooter->speed1;

    switch (shooter->aimMode)
    {
    case 0:
    case 1:
        if (shooter->ways & 1)
            angle = (float)(((way + 1) / 2) * shooter->angle2 + 0.0);
        else
            angle = (float)((way / 2) * shooter->angle2 + shooter->angle2 * 0.5 + 0.0);
        if (way & 1)
            angle = (float)(angle * -1.0);
        if (shooter->aimMode == 0)
            angle += aim;
        angle = shooter->angle1 + angle;
        break;
    case 2:
        angle = (float)(aim + 0.0);
        // Fall through: the centered ring uses the supplied aim only in mode 2.
    case 3:
        angle = (float)((way * kTwoPi) / shooter->ways + angle);
        angle += shooter->angle2 * layer + shooter->angle1;
        break;
    case 4:
        angle = (float)(aim + 0.0);
        // Fall through: modes 4 and 5 add a half-step offset to the ring.
    case 5:
        angle = (float)(kPi / shooter->ways + angle);
        angle = (float)((way * kTwoPi) / shooter->ways + angle);
        angle += shooter->angle2 * layer + shooter->angle1;
        break;
    case 6:
    {
        const float &lower = shooter->angle2;
        const float spread = (shooter->angle1 - lower);
        const float offset = (float)(LaunchRandomUnit() * spread);
        angle = lower + offset;
        break;
    }
    case 7:
        speed = LaunchRandomOffset(shooter->speed1 - shooter->speed2) + shooter->speed2;
        angle = (float)((way * kTwoPi) / shooter->ways + 0.0);
        angle += shooter->angle2 * layer + shooter->angle1;
        break;
    case 8:
    {
        angle = RandomLaunchAngle(*shooter);
    }
        speed = LaunchRandomOffset(shooter->speed1 - shooter->speed2) + shooter->speed2;
        break;
    }

    bullet->speed = speed;
    bullet->heading = ::AddAngles(angle, 0.0f);
    memcpy(&bullet->position, &shooter->position, sizeof(bullet->position));
    // Launch applies the polar XY offset; the first command can rewind all three axes.
    struct LaunchDisplacement : BulletPolarVelocity { float z; };
    LaunchDisplacement shift;
    if (shooter->distance != 0.0f)
    {
        shift.SetPolar(bullet->heading, shooter->distance);
        const float &shiftX = shift.x;
        float &x = bullet->position.x;
        x = shiftX + x;
        bullet->position.y += shift.y;
    }
    bullet->position.z = 0.1f;
    const float &cancelRadiusSquared = *reinterpret_cast<const float *>(&pool->unknown060);
    if (cancelRadiusSquared > 0.0f)
    {
        const Ow7Player *player = g_Ow7Player;
        const double dy = bullet->position.y - player->pos.y;
        const double dx = bullet->position.x - player->pos.x;
        const float thresholdSquared = cancelRadiusSquared;
        const float distanceSquared = (float)(dx * dx + dy * dy);
        if (thresholdSquared > distanceSquared)
            return -1;
    }

    bullet->state = 1;
    bullet->flags |= 1U;
    bullet->age.Initialize();
    bullet->age.currentF = 0.0f;
    bullet->age.current = 0;
    bullet->age.previous = -1;
    ZunTimer &lifetime = bullet->lifetime;
    lifetime.Initialize();
    lifetime.currentF = 0.0f;
    lifetime.current = 0;
    lifetime.previous = -1;
    bullet->scale = 1.0f;
    bullet->cooldown = 0;
    bullet->scaleTransition.duration = 0;
    reinterpret_cast<BulletPolarVelocity *>(&bullet->velocity)->SetPolar(angle, speed);

    bullet->exFlags = shooter->flags36C;
    BulletLaunchIdentity &identity = *reinterpret_cast<BulletLaunchIdentity *>(bullet->unknown11AC);
    identity.color = (short)shooter->color;
    PublishLaunchType(bullet, (short)shooter->type);

    bullet->animation.ResetForReuse();
    bullet->animation.anmFileResolver = reinterpret_cast<int (__fastcall *)(AnmVm *, int)>(&ZcaGetBulletParam16);
    bullet->animation.unknown4E4 = reinterpret_cast<unsigned int>(bullet);
    BindPreparedBulletAnimation(pool->resource, g_BulletLaunchTypes[shooter->type].mainScript, &bullet->animation);
    bullet->flags |= 0x10U;
    bullet->shadow.ResetForReuse();
    bullet->shadow.flags &= ~1U;
    if (g_BulletLaunchTypes[shooter->type].shadowScript != 0)
    {
        bullet->shadow.flags |= 1U;
        BulletPoolFrame *current = reinterpret_cast<BulletPoolFrame *>(g_EnemyBulletManager);
        BindPreparedBulletAnimation(current->resource, g_BulletLaunchTypes[shooter->type].shadowScript, &bullet->shadow);
    }
    identity.info = &g_BulletLaunchTypes[shooter->type];

    switch (g_BulletLaunchTypes[shooter->type].spriteMode)
    {
    case 0:
        bullet->cancelScript = shooter->color * 2 + 4;
        break;
    case 1:
        bullet->cancelScript = g_BulletLaunchSpriteByColor[shooter->color];
        break;
    case 2:
        bullet->cancelScript = -1;
        goto UseFixedSprite;
    case 3:
        bullet->cancelScript = 16;
        break;
    case 4:
        bullet->cancelScript = 6;
        break;
    case 6:
        bullet->cancelScript = g_BulletLaunchTypes[identity.type].colorSprites[shooter->color * 4];
        goto UseFixedSprite;
    case 7:
        bullet->cancelScript = 0x177;
        goto UseFixedSprite;
    case 8:
        bullet->cancelScript = 0x173;
        goto UseFixedSprite;
    case 9:
        bullet->cancelScript = 0x17D;
    UseFixedSprite:
        bullet->flags |= 0x10U;
        break;
    }

    bullet->layer = g_BulletLaunchTypes[shooter->type].layer;
    bullet->exSound = shooter->field374;
    bullet->boundsGrace = 5;
    const float radius = g_BulletLaunchTypes[shooter->type].hitboxRadius;
    bullet->hitbox.y = radius;
    bullet->hitbox.x = radius;
    *reinterpret_cast<float *>(bullet->unknownA00) = g_BulletLaunchTypes[shooter->type].shapeScale;
    memcpy(bullet->unknownA24, &shooter->flags36C, sizeof(shooter->flags36C));
    bullet->exFlags = 0;
    bullet->unknownA3C = shooter->field378;
    const int index = bullet->unknownA3C;
    memcpy(bullet->unknownA44, shooter->commands, sizeof(shooter->commands));
    if (shooter->commands[index].type == 2)
    {
        InterruptBulletVm(bullet->animation,
            (short)(shooter->commands[bullet->unknownA3C].operand[0] + 7));
        bullet->state = 2;
        const ZunVec3 &velocity = bullet->velocity;
        shift.x = (float)(velocity.x * 4.0);
        shift.y = (float)(velocity.y * 4.0);
        shift.z = (float)(velocity.z * 4.0);
        ZunVec3 &position = bullet->position;
        position.x = position.x - shift.x;
        position.y = position.y - shift.y;
        position.z = position.z - shift.z;
        ++bullet->unknownA3C;
    }
    else
    {
        InterruptBulletVm(bullet->animation, 2);
    }

    bullet->ProcessExInstructions();
    bullet->animation.Update();
    if (bullet->shadow.flags & 1U)
        bullet->shadow.Update();
    ++bullet;
    if (bullet->state == 6)
    {
        pool->cursor = pool->entries;
        return 0;
    }
    pool->cursor = bullet;
    return 0;
}

} // namespace th128
