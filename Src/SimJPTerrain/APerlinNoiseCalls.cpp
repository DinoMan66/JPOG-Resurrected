// APerlinNoise: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define SIMJPTERRAIN_EXPORTS
#include "APerlinNoise.h"
#include "TMath.h"
#include <math.h>

// original macro: N, s_curve, lerp, setup, at2 and at3 are the macros of Ken Perlin's reference
// noise code, which noise1/2/3 follow line for line (same names p, g1, g2, g3, B, BM, start)
#define N 0x1000

#define s_curve(t) ( t * t * (3. - 2. * t) )

#define lerp(t, a, b) ( a + t * (b - a) )

#define setup(i, b0, b1, r0, r1) \
    t = vec[i] + N; \
    b0 = ((int)t) & BM; \
    b1 = (b0 + 1) & BM; \
    r0 = t - (int)t; \
    r1 = r0 - 1.;

#define at2(rx, ry) ( rx * q[0] + ry * q[1] )

#define at3(rx, ry, rz) ( rx * q[0] + ry * q[1] + rz * q[2] )


// fBm noise at (x, z): the first octave at full weight, then m_iOctaves - 1 more
float APerlinNoise::GetPerlinNoise(float x, float z)
{
    int i;
    float value;

    x = x * m_fScaleX + m_fOffsetX;
    z = z * m_fScaleZ + m_fOffsetZ;
    x *= m_fLacunarity;
    z *= m_fLacunarity;

    value = noise2(x, z);

    for (i = 1; i < m_iOctaves; i++)
    {
        x *= m_fLacunarity;
        z *= m_fLacunarity;
        value += noise2(x, z) * m_pfExponents[i];
    }

    return value;
}
