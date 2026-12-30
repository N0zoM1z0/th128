#include "EnemyFrame.hpp"
#include "CardActivityViews.hpp"
#include "SoundManager.hpp"
#include "Supervisor.hpp"
#include <math.h>

// Complete JP target owners: rectangle 350B, circle 232B, boxes 644B/660B
// and hit reaction 691B.
// Physical views and class ownership remain provisional.
namespace th128 {
struct HitVector : ZunVec3 {
    HitVector() {}
    HitVector(float px, float py, float pz) { x = px; y = py; z = pz; }
};
inline HitVector operator*(const ZunVec3 &vector, float scale)
{
    return HitVector(vector.x * scale, vector.y * scale, vector.z * scale);
}
inline HitVector operator+(const ZunVec3 &left, const ZunVec3 &right)
{
    return HitVector(left.x + right.x, left.y + right.y, left.z + right.z);
}
inline HitVector operator-(const ZunVec3 &left, const ZunVec3 &right)
{
    return HitVector(left.x - right.x, left.y - right.y, left.z - right.z);
}
inline void RotatePoint(ZunVec3 *out, const ZunVec3 *in, float angle)
{
    const float sine = sinf(angle);
    const float cosine = cosf(angle);
    out->y = in->x * sine + in->y * cosine;
    out->x = in->x * cosine - in->y * sine;
}
struct CollisionShape { unsigned char unknown00[4]; float radius; };

// Axis-aligned enemy rectangle; the graze fallback replaces its bounds with
// a fixed 24-unit square around position rather than enlarging enemy size.
int EnemyFramePlayer::CollideRectangle(const CoreFloat3 *position, const IbVec2 *size) {
    IbVec2 minimum, maximum;
    minimum.x = (float)((double)position->x - (double)size->x * 0.5);
    minimum.y = (float)((double)position->y - (double)size->y * 0.5);
    maximum.x = (float)((double)position->x + (double)size->x * 0.5);
    maximum.y = (float)((double)position->y + (double)size->y * 0.5);
    if (!(collisionMinX > maximum.x || collisionMinY > maximum.y ||
          collisionMaxX < minimum.x || collisionMaxY < minimum.y)) {
        if ((g_EnemyFrameGui == NULL || g_EnemyFrameGui->active == 0) &&
            state != 2 && state != 4 && state != 3 && !(flags & 2U)) {
            if (protectionTimer.current <= 0) ApplyCollisionHit();
            return 1;
        }
    } else {
        minimum.x = (float)((double)position->x - 24.0);
        minimum.y = (float)((double)position->y - 24.0);
        maximum.x = (float)((double)position->x + 24.0);
        maximum.y = (float)((double)position->y + 24.0);
        if (!(collisionMinX > maximum.x || collisionMinY > maximum.y ||
              collisionMaxX < minimum.x || collisionMaxY < minimum.y)) return 2;
    }
    return 0;
}

int EnemyFramePlayer::CollideCircle(const CoreFloat3 *position, float radius) {
    EnemyFramePlayer *player = this;
    const double dy = (double)player->position.y - position->y;
    const double dx = (double)player->position.x - position->x;
    const float distanceSquared = (float)(dx * dx + dy * dy);
    const double playerRadius = player->shape->radius;
    const double radiusSquared = (double)radius * radius;
    if (distanceSquared >= radiusSquared + playerRadius * playerRadius) {
        radius = (float)((double)radius / 2.5);
        if (radius < 40.0f) radius = 40.0f;
        CollisionShape *const &shape = player->shape;
        const double expanded = (double)shape->radius + radius;
        if (distanceSquared >= radiusSquared + expanded * expanded) return 0;
        return 2;
    }
    if (g_EnemyFrameGui != NULL && g_EnemyFrameGui->active != 0) return 0;
    if (player->state == 2) return 0;
    if (player->state == 4) return 0;
    if (player->state == 3) return 0;
    if (player->flags & 2U) return 0;
    if (player->protectionTimer.current <= 0)
        player->ApplyCollisionHit();
    return 1;
}
int EnemyFramePlayer::CollideBox(const CoreFloat3 *position, float angle, float width, float length) {
    EnemyFramePlayer *player = this;
    const ZunVec3 &half = reinterpret_cast<const ZunVec3 &>(player->extentX);
    ZunVec3 delta;
    delta.x = player->position.x - position->x;
    delta.y = player->position.y - position->y;
    ZunVec3 center;
    RotatePoint(&center, &delta, -angle);
    ZunVec3 minimum = center - half * 16.0f;
    ZunVec3 maximum = center + half * 16.0f;
    if (minimum.x > length || minimum.y > width * 0.5 || maximum.x < 0.0f || maximum.y < -width * 0.5) return 0;
    minimum = center - half;
    maximum = center + half;
    if (minimum.x > length || minimum.y > width * 0.5 || maximum.x < 0.0f || maximum.y < -width * 0.5) return 2;
    if (g_EnemyFrameGui != NULL && g_EnemyFrameGui->active != 0) return 0;
    if (player->state == 2) return 0;
    if (player->state == 4) return 0;
    if (player->state == 3) return 0;
    if (player->flags & 2U) return 0;
    if (player->protectionTimer.current > 0) return 0;
    player->ApplyCollisionHit();
    return 1;
}

// This separate target owner uses centered X and Y intervals. Its receiver
// remains a real input, unlike the globally specialized CollideBox owner.
int EnemyFramePlayer::CollideCenteredBox(const CoreFloat3 *position,
    float angle, float width, float length) {
    const float dx = this->position.x - position->x;
    const float dy = this->position.y - position->y;
    const float negativeAngle = -angle;
    const float sine = sinf(negativeAngle);
    const float cosine = cosf(negativeAngle);
    const float rotatedY = (float)((double)cosine * dy + (double)dx * sine);
    const float rotatedX = (float)((double)cosine * dx - (double)sine * dy);
    const float outerX = (float)((double)extentX * 16.0);
    const float outerY = (float)((double)extentY * 16.0);
    const float minX = (float)((double)rotatedX - outerX);
    const float minY = (float)((double)rotatedY - outerY);
    const float maxX = (float)((double)rotatedX + outerX);
    const float maxY = (float)((double)rotatedY + outerY);
    const double halfLength = (double)length * 0.5;
    const double halfWidth = (double)width * 0.5;
    if (minX > halfLength) return 0;
    if (minY > halfWidth) return 0;
    const double negativeHalfLength = -halfLength;
    const double negativeHalfWidth = -halfWidth;
    if (maxX < negativeHalfLength) return 0;
    if (maxY < negativeHalfWidth) return 0;
    const float innerMinX = rotatedX - extentX;
    const float innerMinY = rotatedY - extentY;
    const float innerMaxX = rotatedX + extentX;
    const float innerMaxY = rotatedY + extentY;
    if (innerMinX > halfLength) return 2;
    if (innerMinY > halfWidth) return 2;
    if (innerMaxX < negativeHalfLength) return 2;
    if (innerMaxY < negativeHalfWidth) return 2;
    if (g_EnemyFrameGui != NULL && g_EnemyFrameGui->active != 0) return 0;
    if (state == 2) return 0;
    if (state == 4) return 0;
    if (state == 3) return 0;
    if (flags & 2U) return 0;
    if (protectionTimer.current > 0) return 0;
    ApplyCollisionHit();
    return 1;
}

}

namespace th128 {

struct EnemyHitBomb {
    unsigned char unknown000[0x3C];
    int active;
};

static inline void SetHitTime(ZunTimer *timer, int value) {
    timer->Initialize();
    timer->currentF = (float)value;
    timer->current = value;
    timer->previous = value - 1;
}

static inline AnmVm *FindHitAnimation(AnmId id) {
    if (id.id == 0) return NULL;
    AnmManager *manager = g_AnmManager;
    for (AnmVmListNode *node = manager->worldVms; node != NULL; node = node->next)
        if (node->vm->id == id.id) return node->vm;
    for (AnmVmListNode *node = manager->uiVms; node != NULL; node = node->next)
        if (node->vm->id == id.id) return node->vm;
    return NULL;
}

static inline void ToHitScreen(ZunVec3 &out, const ZunVec3 &in) {
    const double x = (double)in.x + 128.0 + 192.0;
    const double y = (double)in.y + 16.0;
    out.x = (float)x;
    out.y = (float)y;
    out.z = in.z;
}

void EnemyFramePlayer::ApplyCollisionHit() {
    EnemyFramePlayer *player = this;
    CardEffectResourceView *effects = g_CardEffectResources;
    player->state = 4;
    ZunVec3 position;
    ToHitScreen(position, player->position);
    const AnmId initial = effects->resource->CreateVmByScript(83, NULL, 0, 0);
    AnmVm *effect = g_AnmManager->GetVmById(initial);
    if (effect != NULL) effect->position = position;

    ZunVec3 zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    int remaining = 32;
    do {
        AnmResource *resource = g_CardEffectResources->resource;
        g_Supervisor.EnterCriticalSection(9);
        ++resource->activeVmCount;
        AnmVm *vm = AllocateAnmVm();
        vm->stateFlags |= 2U;
        vm->scriptState = 0;
        vm->position = zero;
        resource->BindVmScript(vm, 84);
        AnmId id;
        id = vm->RegisterWorldVmAtTail();
        g_Supervisor.LeaveCriticalSection(9);

        AnmVm *created = FindHitAnimation(id);
        if (created != NULL) created->position = position;
    } while (--remaining != 0);

    SetHitTime(&player->hitTime, 0);
    if (g_EnemyFrameSupervisor != NULL && !(g_EnemyFrameSupervisor->flags & 0x200U))
        g_SoundManager.PlaySfx(2);
    SetHitTime(&player->protectionTimer, 6);
    player->resource->BindVmScript(&player->animation, 0);

    CardInf *card = g_CardInf;
    unsigned int flags = card->flags;
    if (flags & 1U) {
        if (card->timer.current >= 60) {
            flags &= ~0x46U;
            card->bonus = 0;
            card->flags = flags;
        } else if (reinterpret_cast<EnemyHitBomb *>(g_CardGateState)->active != 0) {
            card->flags = flags | 0x40U;
        }
    }
}
}
