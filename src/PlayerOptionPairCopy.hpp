#pragma once
// Isolated two-word view; original scalar/class identity and retention are unproved.
namespace th128 {
struct PlayerOptionPairCopy {
    int x, y;
    PlayerOptionPairCopy operator=(const PlayerOptionPairCopy &other);
};
}
