// ASimJPTerrain: looks for a kind of UI block in a region, section by section. In a file of its own: it calls IsInRegion out of line.
#define SIMJPTERRAIN_EXPORTS
#include "ASimJPTerrain.h"

// The mask is one of the s_ui...4Mask values: a section without any of these bits has no block to look for. In the outermost
// sections only the blocks inside of the region count.
bool ASimJPTerrain::IsInRegionFast(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1, unsigned int mask, unsigned int uiFlags) const
{
    if (x1 - x0 < 32 || z1 - z0 < 32)
    {
        return IsInRegion(x0, z0, x1, z1, uiFlags);
    }

    unsigned int firstX = x0 / 16;
    unsigned int firstZ = z0 / 16;
    unsigned int lastX = x1 / 16;
    unsigned int lastZ = z1 / 16;
    bool skipLeft = ((x0 >> 7) & 1) != 0;
    bool skipBottom = ((z0 >> 7) & 1) != 0;
    bool skipRight = ((x0 >> 7) & 1) == 0;
    bool skipTop = ((z0 >> 7) & 1) == 0;
    bool skipAny = skipLeft || skipBottom || skipRight || skipTop;
    for (unsigned int x = firstX; x <= lastX; x++)
    {
        for (unsigned int z = firstZ; z <= lastZ; z++)
        {
            unsigned int flags = GetSectionFlags(x, z);
            if (!(flags & mask))
            {
                continue;
            }
            bool isLeft = x == firstX;
            bool isRight = x == lastX;
            bool isBottom = z == firstZ;
            bool isTop = z == lastZ;
            if (!skipAny || !(isLeft || isRight || isBottom || isTop))
            {
                return true;
            }
            bool topLeft = (GetTLUIFromFlags(flags) & uiFlags) != 0;
            bool topRight = (GetTRUIFromFlags(flags) & uiFlags) != 0;
            bool bottomLeft = (GetBLUIFromFlags(flags) & uiFlags) != 0;
            bool bottomRight = (GetBRUIFromFlags(flags) & uiFlags) != 0;
            if (isLeft && skipLeft)
            {
                topLeft = bottomLeft = false;
            }
            if (isRight && skipRight)
            {
                topRight = bottomRight = false;
            }
            if (isBottom && skipBottom)
            {
                bottomLeft = bottomRight = false;
            }
            if (isTop && skipTop)
            {
                topLeft = topRight = false;
            }
            if (topLeft || topRight || bottomLeft || bottomRight)
            {
                return true;
            }
        }
    }
    return false;
}
