#include "FreezeMaskGrid.hpp"
namespace th128 {
void FreezeMaskGrid::AddMask(const ZunVec3 *pos, const unsigned int *mask, int h, int w)
{
    // The phase bias differs from the destination-word bias.
    int shift = (int)(pos->x + 384.0f - (w << 4)) % 32;
    int wordX = (int)((pos->x + 192.0 - (double)w * 16.0) * 0.03125);
    int startY = (int)(pos->y - (double)h * 0.5);
    for (int y = 0; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            if (wordX + x >= 0 && wordX + x < 12 && (unsigned int)(startY + y) <= 447)
            {
                unsigned int &fragment = bits[(startY + y) * 12 + wordX + x];
                fragment |= mask[y * w + x] >> shift;
            }
            if (wordX + x + 1 >= 0 && wordX + x + 1 < 12 && (unsigned int)(startY + y) <= 447 && shift > 0)
            {
                unsigned int &fragment = bits[(startY + y) * 12 + wordX + x + 1];
                fragment |= mask[y * w + x] << (32 - shift);
            }
        }
    }
}

void FreezeMaskGrid::ClearMask(const ZunVec3 *pos, const unsigned int *mask, int h, int w)
{
    // The phase bias differs from the destination-word bias.
    int shift = (int)(pos->x + 384.0f - (w << 4)) % 32;
    int wordX = (int)((pos->x + 192.0 - (double)w * 16.0) * 0.03125);
    int startY = (int)(pos->y - (double)h * 0.5);
    for (int y = 0; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            if (wordX + x >= 0 && wordX + x < 12 && (unsigned int)(startY + y) <= 447)
            {
                unsigned int &fragment = bits[(startY + y) * 12 + wordX + x];
                fragment &= ~(mask[y * w + x] >> shift);
            }
            if (wordX + x + 1 >= 0 && wordX + x + 1 < 12 && (unsigned int)(startY + y) <= 447 && shift > 0)
            {
                unsigned int &fragment = bits[(startY + y) * 12 + wordX + x + 1];
                fragment &= ~(mask[y * w + x] << (32 - shift));
            }
        }
    }
}

}
