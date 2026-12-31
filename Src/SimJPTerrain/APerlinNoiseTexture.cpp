// APerlinNoise::InitializeTexture: the noise is sampled into a 256 x 256 grid that tiles, then cut into 16 x 16 sections.
#define SIMJPTERRAIN_EXPORTS
#define ASIMJPHEIGHTFIELDGENERATION_SETDATA_NOT_INLINED
#define ASIMJPHEIGHTFIELDGENERATION_ACCESSORS_NOT_INLINED
#include "APerlinNoise.h"
#include "ASimJPHeightFieldGeneration.h"

// Each sample blends the noise at the point with the noise one period (256) away in x, in z and in both, so that the
// texture wraps. The grid is scaled to 0-255 and each section keeps 17 x 17 bytes, its last row and column taken from
// the next section (from the first one at the far edges).
void APerlinNoise::InitializeTexture(unsigned int seed, int octaves, float lacunarity, float H, float offsetX, float offsetZ,
                                     float unk1, float unk2, float scaleX, float scaleZ)
{
    init(seed);
    InitializePerlinNoise(octaves, lacunarity, H, offsetX, offsetZ, unk1, unk2, scaleX, scaleZ);
    ASimJPHeightFieldGeneration grid(256, 256);
    grid.SetAllZero();
    float x = 0.0f;
    for (int i = 0; i < 256; i++)
    {
        float z = 0.0f;
        for (int j = 0; j < 256; j++)
        {
            float here = GetPerlinNoise(x, z);
            float acrossX = GetPerlinNoise(x - 256.0f, z);
            float acrossBoth = GetPerlinNoise(x - 256.0f, z - 256.0f);
            float acrossZ = GetPerlinNoise(x, z - 256.0f);
            grid.SetData(i, j, (here * (256.0f - x) * (256.0f - z) + acrossX * x * (256.0f - z) + acrossBoth * x * z +
                                acrossZ * (256.0f - x) * z) / 65536.0f);
            z += 1.0f;
        }
        x += 1.0f;
    }
    grid.Normalize();
    grid.Scale(255.0f);
    for (int sectionZ = 0; sectionZ < 16; sectionZ++)
    {
        for (int sectionX = 0; sectionX < 16; sectionX++)
        {
            for (int row = 0; row < 17; row++)
            {
                for (int column = 0; column < 17; column++)
                {
                    int gridX = sectionX * 16 + column;
                    int gridZ = sectionZ * 16 + row;
                    unsigned char* texel = &m_aPerlinTexture[sectionX][sectionZ].m_aucTexture[row * 17 + column];
                    if (gridX < 256)
                    {
                        if (gridZ < 256)
                        {
                            *texel = static_cast<unsigned char>(grid.GetData(gridX, gridZ));
                        }
                        else
                        {
                            *texel = static_cast<unsigned char>(grid.GetData(gridX, 0));
                        }
                    }
                    else if (gridZ < 256)
                    {
                        *texel = static_cast<unsigned char>(grid.GetData(0, gridZ));
                    }
                    else
                    {
                        *texel = static_cast<unsigned char>(grid.GetData(0, 0));
                    }
                }
            }
        }
    }
    for (int k = 0; k < 2; k++)
    {
        if (k == 0)
        {
            m_aInc[k][0].m_iUnk00 = 1;
            m_aInc[k][0].m_iUnk04 = 0;
            m_aInc[k][0].m_iUnk08 = 0;
            m_aInc[k][1].m_iUnk00 = 1;
            m_aInc[k][1].m_iUnk04 = -31;
            m_aInc[k][1].m_iUnk08 = 240;
        }
        else
        {
            m_aInc[k][0].m_iUnk00 = -1;
            m_aInc[k][0].m_iUnk04 = 31;
            m_aInc[k][0].m_iUnk08 = 15;
            m_aInc[k][1].m_iUnk00 = -1;
            m_aInc[k][1].m_iUnk04 = 0;
            m_aInc[k][1].m_iUnk08 = 255;
        }
    }
}
