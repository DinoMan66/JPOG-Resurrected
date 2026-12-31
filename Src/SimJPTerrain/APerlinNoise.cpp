// Z:\Projects\SimJP\Source\world\APerlinNoise.cpp - Perlin gradient noise and the precomputed
// noise textures. init, normalize2 and normalize3 follow Ken Perlin's reference code, with his
// random() replaced by the object's TRandom.
// InitializePerlinNoise and GetPerlinNoise add octaves of noise2 the way F. K. Musgrave's fBm does
// (an exponent_array of frequency^-H weights).
// Not written yet: InitializeTexture (it also fills a static table whose layout is unknown) and the
// file's static APerlinNoise object (constructed at start-up, name unknown).
#define SIMJPTERRAIN_EXPORTS
#include "APerlinNoise.h"
#include "TMath.h"
#include <math.h>

// original macro: N, s_curve, lerp, setup, at2 and at3 are the macros of Ken Perlin's reference
// noise code, which noise1/2/3 follow line for line (same names p, g1, g2, g3, B, BM, start)
#define N 0x1000

#define s_curve(t) ( t * t * (3.0f - 2.0f * t) )

#define lerp(t, a, b) ( a + t * (b - a) )

#define setup(i, b0, b1, r0, r1) \
    t = vec[i] + N; \
    b0 = ((int)t) & BM; \
    b1 = (b0 + 1) & BM; \
    r0 = t - (int)t; \
    r1 = r0 - 1.0f;

#define at2(rx, ry) ( rx * q[0] + ry * q[1] )

#define at3(rx, ry, rz) ( rx * q[0] + ry * q[1] + rz * q[2] )

bool APerlinNoise::start = true;
int APerlinNoise::p[B + B + 2];
float APerlinNoise::g3[B + B + 2][3];
float APerlinNoise::g2[B + B + 2][2];
float APerlinNoise::g1[B + B + 2];
APerlinNoise::APerlinSection APerlinNoise::m_aPerlinTexture[16][16];
APerlinNoise::APerlinIncrement APerlinNoise::m_aInc[2][2];

// seed 0 takes a seed from the random generator
APerlinNoise::APerlinNoise(unsigned int seed)
{
    m_pfExponents = 0;
    m_fScaleX = 1.0f;
    m_fScaleZ = 1.0f;
    m_fOffsetX = 0.0f;
    m_fOffsetZ = 0.0f;
    m_fLacunarity = 2.0f;
    m_iOctaves = -1;

    if (seed == 0)
        init(m_oRandom.GetInt());
    else
        init(seed);
}

void APerlinNoise::init(unsigned int seed)
{
    int i, j, k;

    m_oRandom.SetSeed(seed);

    for (i = 0; i < B; i++)
    {
        p[i] = i;

        g1[i] = (float)(m_oRandom.GetInt(B + B) - B) / B;

        for (j = 0; j < 2; j++)
            g2[i][j] = (float)(m_oRandom.GetInt(B + B) - B) / B;
        normalize2(g2[i]);

        for (j = 0; j < 3; j++)
            g3[i][j] = (float)(m_oRandom.GetInt(B + B) - B) / B;
        normalize3(g3[i]);
    }

    while (--i)
    {
        k = p[i];
        p[i] = p[j = m_oRandom.GetInt(B)];
        p[j] = k;
    }

    for (i = 0; i < B + 2; i++)
    {
        p[B + i] = p[i];
        g1[B + i] = g1[i];
        for (j = 0; j < 2; j++)
            g2[B + i][j] = g2[i][j];
        for (j = 0; j < 3; j++)
            g3[B + i][j] = g3[i][j];
    }
}

// sets up the fBm octaves: the weight of each octave is frequency^-H, the frequency growing by
// lacunarity from one octave to the next; the two unnamed parameters are not used
void APerlinNoise::InitializePerlinNoise(int octaves, float lacunarity, float H, float offsetX, float offsetZ, float,
                                         float, float scaleX, float scaleZ)
{
    int i;
    float frequency;

    if (octaves != m_iOctaves)
    {
        tfree(m_pfExponents);
        m_pfExponents = (float*)tmalloc((octaves + 1) * sizeof(float), 0, -1);
    }

    frequency = 1.0f;
    m_fScaleX = frequency / scaleX;
    m_fScaleZ = frequency / scaleZ;
    m_fOffsetX = offsetX;
    m_fOffsetZ = offsetZ;
    m_fLacunarity = lacunarity;
    m_iOctaves = octaves;

    for (i = 0; i <= octaves; i++)
    {
        m_pfExponents[i] = Toshi::TMath::Pow(frequency, -H);
        frequency *= lacunarity;
    }
}

// the texture of section (x, z); the grid wraps every 16 sections
unsigned char* APerlinNoise::GetSectionTexture(unsigned int x, unsigned int z)
{
    return m_aPerlinTexture[x & 15][z & 15].m_aucTexture;
}

// one cell of the precomputed textures; a cell past the end of its section is found in the
// following section
unsigned char APerlinNoise::GetCurSectionTextureValue(int sectionX, int sectionZ, int x, int z)
{
    while (x >= 16)
    {
        x -= 16;
        sectionX++;
    }

    while (z >= 16)
    {
        z -= 16;
        sectionZ++;
    }

    return GetSectionTexture(sectionX, sectionZ)[x + z * 17];
}

// the precomputed textures at a point given in cells (16 to a section), filtered between the four
// nearest cells and scaled to 0..1
float APerlinNoise::GetCurSectionTextureValue(float x, float z)
{
    float fx = fabs(x);
    float fz = fabs(z);
    int ix = (int)fx;
    int iz = (int)fz;
    float rx = fx - ix;
    float rz = fz - iz;
    unsigned char* texture = GetSectionTexture(ix >> 4, iz >> 4);
    int i = (ix & 15) + (iz & 15) * 17;
    float a = texture[i] * (1.0f - rz) + texture[i + 17] * rz;
    float b = texture[i + 1] * (1.0f - rz) + texture[i + 18] * rz;

    return (a * (1.0f - rx) + b * rx) * (1.0f / 255.0f);
}

float APerlinNoise::noise1(float arg)
{
    int bx0, bx1;
    float rx0, rx1, sx, t, u, v, vec[1];

    vec[0] = arg;

    setup(0, bx0, bx1, rx0, rx1);

    sx = s_curve(rx0);

    u = rx0 * g1[p[bx0]];
    v = rx1 * g1[p[bx1]];

    return lerp(sx, u, v);
}

float APerlinNoise::noise2(float vec[2])
{
    int bx0, bx1, by0, by1, b00, b10, b01, b11;
    float rx0, rx1, ry0, ry1, *q, sx, sy, a, b, t, u, v;
    int i, j;

    setup(0, bx0, bx1, rx0, rx1);
    setup(1, by0, by1, ry0, ry1);

    i = p[bx0];
    j = p[bx1];

    b00 = p[i + by0];
    b10 = p[j + by0];
    b01 = p[i + by1];
    b11 = p[j + by1];

    sx = s_curve(rx0);
    sy = s_curve(ry0);

    q = g2[b00];
    u = at2(rx0, ry0);
    q = g2[b10];
    v = at2(rx1, ry0);
    a = lerp(sx, u, v);

    q = g2[b01];
    u = at2(rx0, ry1);
    q = g2[b11];
    v = at2(rx1, ry1);
    b = lerp(sx, u, v);

    return lerp(sy, a, b);
}

// noise2 with the point given as two values (the same code as above)
float APerlinNoise::noise2(float x, float y)
{
    int bx0, bx1, by0, by1, b00, b10, b01, b11;
    float rx0, rx1, ry0, ry1, *q, sx, sy, a, b, t, u, v, vec[2];
    int i, j;

    vec[0] = x;
    vec[1] = y;

    setup(0, bx0, bx1, rx0, rx1);
    setup(1, by0, by1, ry0, ry1);

    i = p[bx0];
    j = p[bx1];

    b00 = p[i + by0];
    b10 = p[j + by0];
    b01 = p[i + by1];
    b11 = p[j + by1];

    sx = s_curve(rx0);
    sy = s_curve(ry0);

    q = g2[b00];
    u = at2(rx0, ry0);
    q = g2[b10];
    v = at2(rx1, ry0);
    a = lerp(sx, u, v);

    q = g2[b01];
    u = at2(rx0, ry1);
    q = g2[b11];
    v = at2(rx1, ry1);
    b = lerp(sx, u, v);

    return lerp(sy, a, b);
}

float APerlinNoise::noise3(float vec[3])
{
    int bx0, bx1, by0, by1, bz0, bz1, b00, b10, b01, b11;
    float rx0, rx1, ry0, ry1, rz0, rz1, *q, sy, sz, a, b, c, d, t, u, v;
    int i, j;

    setup(0, bx0, bx1, rx0, rx1);
    setup(1, by0, by1, ry0, ry1);
    setup(2, bz0, bz1, rz0, rz1);

    i = p[bx0];
    j = p[bx1];

    b00 = p[i + by0];
    b10 = p[j + by0];
    b01 = p[i + by1];
    b11 = p[j + by1];

    t = s_curve(rx0);
    sy = s_curve(ry0);
    sz = s_curve(rz0);

    q = g3[b00 + bz0];
    u = at3(rx0, ry0, rz0);
    q = g3[b10 + bz0];
    v = at3(rx1, ry0, rz0);
    a = lerp(t, u, v);

    q = g3[b01 + bz0];
    u = at3(rx0, ry1, rz0);
    q = g3[b11 + bz0];
    v = at3(rx1, ry1, rz0);
    b = lerp(t, u, v);

    c = lerp(sy, a, b);

    q = g3[b00 + bz1];
    u = at3(rx0, ry0, rz1);
    q = g3[b10 + bz1];
    v = at3(rx1, ry0, rz1);
    a = lerp(t, u, v);

    q = g3[b01 + bz1];
    u = at3(rx0, ry1, rz1);
    q = g3[b11 + bz1];
    v = at3(rx1, ry1, rz1);
    b = lerp(t, u, v);

    d = lerp(sy, a, b);

    return lerp(sz, c, d);
}

void APerlinNoise::normalize2(float v[2])
{
    float s;

    s = sqrt(v[0] * v[0] + v[1] * v[1]);
    v[0] = v[0] / s;
    v[1] = v[1] / s;
}

void APerlinNoise::normalize3(float v[3])
{
    float s;

    s = sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    v[0] = v[0] / s;
    v[1] = v[1] / s;
    v[2] = v[2] / s;
}

APerlinNoise::~APerlinNoise()
{
    tfree(m_pfExponents);
}
