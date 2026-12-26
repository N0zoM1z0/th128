#include "../src/JoystickMerge.hpp"

// In the game three functions call the merge once each. Two calls from one
// function would make VC10 align that caller instead of the merge itself.
extern "C" unsigned int __stdcall JoystickMergeProbe(unsigned int first, unsigned int second) {
    return th128::MergeJoystickInput(first) | second;
}
