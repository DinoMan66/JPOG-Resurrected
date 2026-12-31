// ASimJPTerrain::ApplyOffsetToPos: positions on the pieces of the paths sit a little lower than the terrain.
#define SIMJPTERRAIN_EXPORTS
#include "ASimJPTerrain.h"

// The shape of the two kinds of piece (values in the data of the DLL; names not known)
extern float g_10024260;
extern float g_10024264;
extern float g_10024268;
extern float g_1002426c;
extern float g_10024270;
extern float g_10024274;
extern float g_10024278;
extern float g_1002427c;
extern bool g_10024698;
extern bool g_1002469c;

// The UI flags 14-17 and 18-21 are the two kinds of piece in their four directions. The position is measured inside its
// block of 8, turned to the piece's direction, and the piece's depth there is taken off its height.
void ASimJPTerrain::ApplyOffsetToPos(Toshi::TVector3& pos)
{
    unsigned int x = static_cast<int>(pos.x);
    unsigned int z = static_cast<int>(pos.z);
    unsigned int flags = GetUIFlags(x, z);
    if (flags < 14)
    {
        return;
    }
    int kind = flags < 18 ? 14 : 18;
    int direction = flags - kind;
    float u = pos.x - static_cast<float>(x & ~7);
    float v = pos.z - static_cast<float>(z & ~7);
    if (direction == 1 || direction == 3)
    {
        u = 8.0f - u;
    }
    if (direction == 2 || direction == 3)
    {
        v = 8.0f - v;
    }
    float high = u;
    float low = v;
    if (u < v)
    {
        high = v;
        low = u;
    }
    float offset = 0.0f;
    if (kind == 14)
    {
        static float s_fSlopeLength = 8.0f - g_10024264 - g_1002427c;
        if (low >= g_1002427c)
        {
            if (low < 8.0f - g_10024264)
            {
                offset = (low - g_1002427c) * g_10024260 / s_fSlopeLength;
            }
            else
            {
                offset = g_10024260;
            }
        }
    }
    else
    {
        static float s_fSlopeLength = 8.0f - g_10024278 - g_10024274;
        if ((1.0f / s_fSlopeLength) * g_1002426c * (high - g_10024278) + g_10024270 <= low)
        {
            if (!g_10024698 && high > g_10024278)
            {
                if (high < 8.0f - g_10024274)
                {
                    offset = (high - g_10024278) * g_10024268 * (1.0f / s_fSlopeLength);
                }
                else
                {
                    offset = g_10024268;
                }
            }
        }
        else if (!g_1002469c && low > g_10024270)
        {
            if (low < g_1002426c + g_10024270)
            {
                offset = (low - g_10024270) * (g_10024268 / g_1002426c);
            }
            else
            {
                offset = g_10024268;
            }
        }
    }
    pos.y -= offset;
}
