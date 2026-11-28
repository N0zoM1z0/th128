#include "OpusWave15.hpp"

namespace th128 {

Ow15Angle::Ow15Angle(float v) {
    value = NormalizeAngle(v);
}

Ow15Angle Ow15Angle::operator+(float delta) const {
    Ow15Angle result;
    result.value = NormalizeAngle(value + delta);
    return result;
}

Ow15Angle Ow15Angle::operator/(float divisor) const {
    Ow15Angle result;
    result.value = NormalizeAngle(value / divisor);
    return result;
}

Ow15Angle &Ow15Angle::operator+=(const Ow15Angle &other) {
    float sum = value + other.value;
    value = NormalizeAngle(sum);
    return *this;
}

Ow15Angle Ow15Angle::operator-(const Ow15Angle &other) const {
    Ow15Angle result;
    result.value = NormalizeAngle(Ow15ShortestAngleDifference(other.value, value));
    return result;
}

int Ow15Faller::ApplyGravity() {
    if (state != 2) {
        if (g_Ow15Bomb->active != 0) {
            vel.y = (float)(vel.y - 0.6000000238418579);
        } else {
            vel.y = (float)(vel.y - 0.3799999952316284);
        }
        vel.x += accelX;
        heading = NormalizeAngle(NormalizeAngle(vel.Angle()));
        speed = vel.Length();
    }
    return 0;
}

} // namespace th128
