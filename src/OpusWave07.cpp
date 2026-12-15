#include "OpusWave07.hpp"

namespace th128 {

int Ow7Bullet::ReflectLeftWall() {
    if (posX < -192.0f) {
        if (!(flags & 0x10)) {
            angle = AddAngles((float)(-angle - (double)3.1415927f), 0.0f);
            posX = (float)(-384.0 - posX);
        }
        return 1;
    }
    return 0;
}

int Ow7Bullet::ReflectRightWall() {
    if (posX >= 192.0f) {
        if (!(flags & 0x10)) {
            angle = AddAngles((float)(-angle - (double)3.1415927f), 0.0f);
            posX = (float)(384.0 - posX);
        }
        return 1;
    }
    return 0;
}

float Ow7Player::AngleToPoint(const Ow7Vec2 *point) {
    float dx = point->x - pos.x;
    float dy = point->y - pos.y;
    if (dy == 0.0f && dx == 0.0f) {
        return 1.5707964f;
    }
    double angle = atan2((double)dy, (double)dx);
    return (float)angle;
}

float __fastcall Ow7AngleFromPointToPlayer(const Ow7Vec2 *point) {
    const Ow7Player &player = *g_Ow7Player;
    const float playerX = player.pos.x;
    const float dx = playerX - point->x;
    const float dy = player.pos.y - point->y;
    if (dy == 0.0f && dx == 0.0f)
        return 1.5707964f;
    const double angle = atan2((double)dy, (double)dx);
    return (float)angle;
}

} // namespace th128
