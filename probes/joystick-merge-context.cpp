#include "../src/JoystickMerge.hpp"

extern "C" unsigned int __stdcall JoystickMergeProbe(unsigned int first, unsigned int second) {
    return th128::MergeJoystickInput(first) | th128::MergeJoystickInput(second);
}
