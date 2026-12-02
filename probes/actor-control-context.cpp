#include "ActorControl.hpp"
extern "C" unsigned int __stdcall PlayerOptionsProbe(
    th128::PlayerStageResetState *, th128::PlayerOptionResource *, int, int,
    AnmId, int, const ZunVec3 *, unsigned int, th128::Ow2Gauge *);
extern "C" unsigned int __stdcall ActorControlProbe(
    th128::PlayerStageResetState *player, th128::PlayerOptionResource *resource,
    int script, int state, AnmId id, int interrupt, const ZunVec3 *position,
    unsigned int flags, th128::Ow2Gauge *gauge, th128::EnemyClearManager *enemy)
{
    th128::ClearEnemyControl(enemy);
    th128::EnablePlayerAndRebuildOptions();
    return PlayerOptionsProbe(player, resource, script, state, id, interrupt, position, flags, gauge);
}
