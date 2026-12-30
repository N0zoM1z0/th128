#include "Laser.hpp"
#include "ItemVmReset.hpp"
#include "AnmResource.hpp"
#include "BulletLaunchViews.hpp"
#include "OpusWave07.hpp"
#include "SoundManager.hpp"
#include "ZunTimer.hpp"

#include <string.h>

namespace {
// Subview beginning at LaserLineInf +0x74. The flags and command bank
// belong to LaserDataInf; only the timed motion outputs are described here.
struct LineExMotion
{
    float speed;
    unsigned char unknown78[8];
    int id;
    ZunTimer initialTimer;
    unsigned char unknown98[0x1C];
    float initialClock;
    unsigned char unknownB8[0x14];
    ZunTimer accelerationTimer;
    float accelerationSpeed, accelerationAngle;
    unsigned char unknownE8[0xC];
    ZunVec3 acceleration;
    int accelerationDuration;
    unsigned char unknown104[0x10];
    ZunTimer angularTimer;
    float angularAcceleration, angularSpeed;
    unsigned char unknown130[0x18];
    int angularDuration;
    unsigned char unknown14C[0x10];
    ZunTimer turnTimer;
    float turnSpeed, turnAngle;
    unsigned char unknown178[0x18];
    int turnDuration, turnRepeat, turnCount, turnMode;
    unsigned char unknown1A0[0x18];
    float bounceSpeed;
    unsigned char unknown1BC[0x1C];
    int bounceCount, bounceLimit, bounceMask;
    unsigned char unknown1E4[8];
    ZunTimer timeout;
    unsigned char unknown200[0x34];
    ZunTimer interval;
};
typedef char LineExAccelerationOffset[offsetof(LineExMotion, accelerationTimer) == 0xCC - 0x74 ? 1 : -1];
typedef char LineExTurnOffset[offsetof(LineExMotion, turnTimer) == 0x15C - 0x74 ? 1 : -1];
typedef char LineExIntervalOffset[offsetof(LineExMotion, interval) == 0x234 - 0x74 ? 1 : -1];
typedef char LineExCommandSize[sizeof(LaserCommand) == sizeof(th128::EnemyShooterCommand) ? 1 : -1];

inline int LineRebindScript(const th128::EnemyShooterCommand &command)
{
    return th128::g_BulletLaunchTypes[command.operand[0]].mainScript + command.operand[1];
}

inline void SetLineTimer(ZunTimer &timer, int value)
{
    timer.Initialize();
    timer.current = value;
    timer.previous = value - 1;
    timer.currentF = (float)value;
}
}

// Target 0x0042AC10, LaserLineInf vtable slot 1. Unlike bullet EX, this
// loop gates synchronous commands on any busy flag and has no active-bit test.
void LaserLineInf::Slot01()
{
    using namespace th128;
    unsigned char *const bytes = reinterpret_cast<unsigned char *>(this);
    LineExMotion &motion = *reinterpret_cast<LineExMotion *>(bytes + 0x74);
    int &sound = *reinterpret_cast<int *>(bytes + 0x910);
    while (commandIndex < 18)
    {
        const int index = commandIndex;
        EnemyShooterCommand &command = *reinterpret_cast<EnemyShooterCommand *>(bytes + 0x5F4 + index * sizeof(EnemyShooterCommand));
        const unsigned int type = command.type;
        if (type == 0 || (command.asyncFlag == 0 && busy != 0))
            return;

        switch (type)
        {
        case 1:
            busy |= 1;
            SetLineTimer(motion.initialTimer, 0);
            motion.initialClock = 0.0f;
            break;
        case 4:
        {
            busy |= 4;
            motion.accelerationSpeed = command.r;
            const float accelerationAngle = (double)command.s <= -990.0 ? angle :
                (double)command.s >= 990.0 ? Ow7AngleFromPointToPlayer(reinterpret_cast<const Ow7Vec2 *>(&position)) : command.s;
            motion.accelerationAngle = accelerationAngle;
            SetLineTimer(motion.accelerationTimer, 0);
            motion.accelerationDuration = command.operand[0];
            motion.acceleration.SetPolarXY(motion.accelerationAngle, motion.accelerationSpeed);
            if (commandIndex != 0 && sound >= 0)
                g_SoundManager.PlaySfx(sound);
            break;
        }
        case 8:
            busy |= 8;
            motion.angularAcceleration = command.r;
            motion.angularSpeed = command.s;
            SetLineTimer(motion.angularTimer, 0);
            motion.angularDuration = command.operand[0];
            if (commandIndex != 0 && sound >= 0)
                g_SoundManager.PlaySfx(sound);
            break;
        case 0x10:
            busy |= command.type;
            motion.turnAngle = command.r;
            motion.turnSpeed = (double)command.s > -999.0 ? command.s : motion.speed;
            SetLineTimer(motion.turnTimer, 0);
            motion.turnDuration = command.operand[0];
            motion.turnRepeat = command.operand[1];
            motion.turnCount = 0;
            ++commandIndex;
            motion.turnMode = command.operand[2];
            continue;
        case 0x40:
            if (command.operand[0] > 0)
            {
                busy |= command.type;
                if (command.r >= 0.0f)
                    motion.bounceSpeed = command.r;
                else
                    motion.bounceSpeed = motion.speed;
                --command.operand[0];
                motion.bounceLimit = command.operand[0];
                motion.bounceCount = 0;
                const int mask = command.operand[1];
                ++commandIndex;
                motion.bounceMask = mask;
                continue;
            }
            break;
        case 0x80:
            commandValue80 = command.operand[0];
            break;
        case 0x200:
        {
            const int script = LineRebindScript(command);
            AnmResource *const resource = reinterpret_cast<BulletPoolFrame *>(g_EnemyBulletManager)->resource;
            AnmVm &vm = *reinterpret_cast<AnmVm *>(bytes + 0x914);
            vm.ResetForReuse();
            FontVmView &font = *reinterpret_cast<FontVmView *>(&vm);
            font.fontWidth = 16;
            font.fontHeight = 16;
            resource->BindVmScript(&vm, script);
            ++commandIndex;
            continue;
        }
        case 0x400:
        {
            int &cursor = commandIndex;
            ++cursor;
            state = 3;
            continue;
        }
        case 0x800:
            g_SoundManager.PlaySfxWithPan(command.operand[0], position.x);
            ++commandIndex;
            continue;
        case 0x1000:
            busy |= command.type;
            SetLineTimer(motion.interval, command.operand[0]);
            break;
        case 0x2000:
        {
            EnemyShooter shooter;
            memset(&shooter, 0, sizeof(shooter));
            shooter.field374 = -1;
            ZunVec3 &start = reinterpret_cast<ZunVec3 &>(shooter.position);
            start.SetPolarXY(angle, length);
            const unsigned int packed = command.operand[0];
            const unsigned int cancelBits = packed & 0x80000000U;
            int cancel;
            // Keep the cancellation bit separate from the packed launch fields.
            memcpy(&cancel, &cancelBits, sizeof(cancel));
            const unsigned char *lanes = reinterpret_cast<const unsigned char *>(&command.operand[0]);
            start.x += position.x;
            shooter.type = lanes[2];
            start.y += position.y;
            shooter.aimMode = (unsigned short)((packed >> 24) & 0x7F);
            const unsigned int color = lanes[1];
            start.z = 0.0f;
            shooter.speed1 = command.r;
            shooter.ways = (short)command.operand[1];
            shooter.speed2 = command.s;
            ++commandIndex;
            shooter.color = color;
            const EnemyShooterCommand &nextCommand = (&command)[1];
            unsigned int flags;
            memcpy(&flags, &nextCommand.operand[1], sizeof(flags));
            shooter.angle1 = nextCommand.r;
            shooter.field378 = packed & 0xFF;
            shooter.angle2 = nextCommand.s;
            shooter.flags36C = flags;
            shooter.layers = (short)nextCommand.operand[0];
            memcpy(shooter.commands, bytes + 0x5F4, sizeof(shooter.commands));
            ShootEnemyVolley(&shooter);
            ++commandIndex;
            if (cancel == 0)
                continue;
            Slot07(0, 0);
            break;
        }
        case 0x8000:
            motion.id = command.operand[0];
            commandIndex = index + 1;
            continue;
        case 0x10000:
            commandIndex = command.operand[0];
            continue;
        case 0x100000:
        {
            unsigned int &flags = *reinterpret_cast<unsigned int *>(bytes + 0xDC4);
            if (command.operand[0] != 0)
                flags = (flags & ~0xC0U) | 0x20U;
            else
                flags &= ~0xE0U;
            break;
        }
        case 0x80000000U:
            busy |= command.type;
            SetLineTimer(motion.timeout, command.operand[0]);
            break;
        }
        ++commandIndex;
    }
}
