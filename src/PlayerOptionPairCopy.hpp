#pragma once
// Two-word option coordinate view; the original class name is unproved.
namespace th128 {
struct PlayerOptionPairCopy {
    int x, y;
    PlayerOptionPairCopy operator=(const PlayerOptionPairCopy &other);
    PlayerOptionPairCopy operator+=(const PlayerOptionPairCopy &other);
    PlayerOptionPairCopy operator-(const PlayerOptionPairCopy &other) const;
    PlayerOptionPairCopy operator*(int scale) const;
    PlayerOptionPairCopy UnscalePercent() const;
    PlayerOptionPairCopy operator+(const PlayerOptionPairCopy &other) const;
};
}
