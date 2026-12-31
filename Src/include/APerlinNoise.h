// APerlinNoise (SimJPTerrain.dll, Z:\Projects\SimJP\Source\world\APerlinNoise.cpp): Ken Perlin's
// reference gradient noise (p, g1, g2, g3, init, noise1/2/3, normalize2/3 keep his names), seeded
// from a TRandom, plus a 16x16 grid of precomputed byte textures.
// 0xB0 bytes: the compiler-generated operator= copies 0x2C dwords.
#ifndef APERLINNOISE_H
#define APERLINNOISE_H
#include "SimJPTerrainAPI.h"
#include "TRandom.h"

class SIMJPTERRAIN_API APerlinNoise
{
public:
    enum
    {
        B = 0x100,                  // gradient table size (Perlin's B and BM)
        BM = 0xFF
    };

    // one precomputed texture section: 17x17 bytes (16 cells plus the shared edge)
    struct APerlinSection
    {
        unsigned char m_aucTexture[17 * 17];
    };

    // one row of the stepping table that InitializeTexture fills (two directions, two entries each; meaning not known)
    struct APerlinIncrement
    {
        /* 0x00 */ int m_iUnk00;
        /* 0x04 */ int m_iUnk04;
        /* 0x08 */ int m_iUnk08;
    };

    APerlinNoise(unsigned int seed = 0);
    APerlinNoise(const APerlinNoise& other)
        : m_oRandom(other.m_oRandom), m_pfExponents(other.m_pfExponents), m_fScaleX(other.m_fScaleX), m_fScaleZ(other.m_fScaleZ),
          m_fOffsetX(other.m_fOffsetX), m_fOffsetZ(other.m_fOffsetZ), m_fLacunarity(other.m_fLacunarity), m_iOctaves(other.m_iOctaves)
    {
    }
    ~APerlinNoise();

    void init(unsigned int seed);
    void InitializePerlinNoise(int octaves, float lacunarity, float H, float offsetX, float offsetZ, float, float,
                               float scaleX, float scaleZ);
    float GetPerlinNoise(float x, float z);
    void InitializeTexture(unsigned int, int, float, float, float, float, float, float, float, float);
    unsigned char GetCurSectionTextureValue(int, int, int, int);
    float GetCurSectionTextureValue(float x, float z);
    unsigned char* GetSectionTexture(unsigned int x, unsigned int z);

    float noise1(float arg);
    float noise2(float vec[2]);
    float noise2(float x, float y);
    float noise3(float vec[3]);
    void normalize2(float v[2]);
    void normalize3(float v[3]);

private:
    static bool start;
    static int p[B + B + 2];
    static float g3[B + B + 2][3];
    static float g2[B + B + 2][2];
    static float g1[B + B + 2];
    static APerlinSection m_aPerlinTexture[16][16];
    static APerlinIncrement m_aInc[2][2];

    /* 0x00 */ Toshi::TRandom m_oRandom;
    /* 0x94 */ float* m_pfExponents;      // weight of each octave, frequency^-H (F. K. Musgrave's exponent_array)
    /* 0x98 */ float m_fScaleX;           // 1 / x scale
    /* 0x9C */ float m_fScaleZ;           // 1 / z scale
    /* 0xA0 */ float m_fOffsetX;
    /* 0xA4 */ float m_fOffsetZ;
    /* 0xA8 */ float m_fLacunarity;       // frequency step between octaves
    /* 0xAC */ int m_iOctaves;            // -1 until InitializePerlinNoise
};

#endif
