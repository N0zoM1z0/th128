#include "FreezeMaskGrid.hpp"
namespace th128 {
void FreezeMaskGrid::AddMask(const ZunVec3 *position, const unsigned int *mask, int height, int width)
{
    // Phase bias and destination bias are distinct in the original.
    int bitOffset = (int)(position->x + 384.0f - width * 16) % 32;
    int left = (int)(((double)position->x + 192.0 - (double)width * 16.0) * 0.03125);
    int y = (int)((double)position->y - (double)height * 0.5);
    for (int row = 0; row < height; ++row, ++y) {
        int destination = 12 * y + left + 1;
        for (int column = 0; column < width; ++column) {
            int carryColumn = left + column + 1;
            if (carryColumn - 1 >= 0)
                if (carryColumn - 1 < 12)
                    if ((unsigned int)y <= 447) {
                        bits[destination + column - 1] |= (mask[row * width + column] >> bitOffset);
                    }
            if (carryColumn >= 0)
                if (carryColumn < 12)
                    if ((unsigned int)y <= 447)
                        if (bitOffset > 0) {
                            bits[destination + column] |= (mask[row * width + column] << (32 - bitOffset));
                        }
        }
    }
}
void FreezeMaskGrid::ClearMask(const ZunVec3 *position, const unsigned int *mask, int height, int width)
{
    // Phase bias and destination bias are distinct in the original.
    int bitOffset = (int)(position->x + 384.0f - width * 16) % 32;
    int left = (int)(((double)position->x + 192.0 - (double)width * 16.0) * 0.03125);
    int y = (int)((double)position->y - (double)height * 0.5);
    for (int row = 0; row < height; ++row, ++y) {
        int destination = 12 * y + left + 1;
        for (int column = 0; column < width; ++column) {
            int carryColumn = left + column + 1;
            if (carryColumn - 1 >= 0)
                if (carryColumn - 1 < 12)
                    if ((unsigned int)y <= 447) {
                        bits[destination + column - 1] &= ~(mask[row * width + column] >> bitOffset);
                    }
            if (carryColumn >= 0)
                if (carryColumn < 12)
                    if ((unsigned int)y <= 447)
                        if (bitOffset > 0) {
                            bits[destination + column] &= ~(mask[row * width + column] << (32 - bitOffset));
                        }
        }
    }
}
}
