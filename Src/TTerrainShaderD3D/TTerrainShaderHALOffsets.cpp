// TTerrainShaderHAL: the offsets of the blur, and a picture of the inscattering.
#define TTERRAINSHADERD3D_EXPORTS
#include <stdio.h>
#include "TTerrainShaderD3D.h"
#include "TMath.h"
#include "TMemory.h"
#include "TNewDelete.h"

namespace Toshi {

void __stdcall f10002350(const TVector2& uv, float unk1, float unk2, TVector3& colour);      // the colour at a point of the picture

// The offsets of the four samples that each kind of picture pass takes, for a picture of width x height texels: the middle
// of the texel, samples that the wind moves, samples of which it moves one, and the neighbours. The blur has its own.
void TTerrainShaderHAL::CreateUVOffsets(int width, int height)
{
    m_unk544 = 1.0f / width;
    m_unk548 = 1.0f / height;
    float middleU = 0.5f * m_unk544;
    float middleV = 0.5f * m_unk548;
    int i;

    float* offsets = m_aafOffsets[0];
    for (i = 0; i < 4; i++) {
        offsets[i * 4] = middleU;
        offsets[i * 4 + 1] = middleV;
        offsets[i * 4 + 2] = 0.0f;
        offsets[i * 4 + 3] = 0.0f;
    }

    offsets = m_aafOffsets[1];
    offsets[0] = 0.0f;
    offsets[1] = 0.0f;
    offsets[2] = 0.0f;
    offsets[3] = 0.0f;
    offsets[4] = -m_unk544;
    offsets[5] = -m_unk548;
    offsets[6] = 0.0f;
    offsets[7] = 0.0f;
    offsets[8] = m_unk544;
    offsets[9] = -m_unk548;
    offsets[10] = 0.0f;
    offsets[11] = 0.0f;
    offsets[12] = m_unk544;
    offsets[13] = m_unk548;
    offsets[14] = 0.0f;
    offsets[15] = 0.0f;
    for (i = 0; i < 4; i++) {
        offsets[i * 4] = offsets[i * 4] * 1.5f + m_fWindX + middleU;
        offsets[i * 4 + 1] = offsets[i * 4 + 1] * 1.5f + m_fWindY + middleV;
    }

    offsets = m_aafOffsets[2];
    offsets[0] = 0.0f;
    offsets[1] = 0.0f;
    offsets[2] = 0.0f;
    offsets[3] = 0.0f;
    offsets[4] = -m_unk544;
    offsets[5] = m_unk548;
    offsets[6] = 0.0f;
    offsets[7] = 0.0f;
    offsets[8] = 0.0f;
    offsets[9] = 0.0f;
    offsets[10] = 0.0f;
    offsets[11] = 0.0f;
    offsets[12] = 0.0f;
    offsets[13] = 0.0f;
    offsets[14] = 0.0f;
    offsets[15] = 0.0f;
    offsets[0] = offsets[0] * 1.5f + middleU;
    offsets[1] = offsets[1] * 1.5f + middleV;
    offsets[4] = offsets[4] * 1.5f + m_fWindX + middleU;
    offsets[5] = offsets[5] * 1.5f + m_fWindY + middleV;
    offsets[8] = offsets[8] * 1.5f + middleU;
    offsets[9] = offsets[9] * 1.5f + middleV;
    offsets[12] = offsets[12] * 1.5f + middleU;
    offsets[13] = offsets[13] * 1.5f + middleV;

    offsets = m_aafOffsets[4];
    offsets[0] = -m_unk544;
    offsets[1] = 0.0f;
    offsets[2] = 0.0f;
    offsets[3] = 0.0f;
    offsets[4] = m_unk544;
    offsets[5] = 0.0f;
    offsets[6] = 0.0f;
    offsets[7] = 0.0f;
    offsets[8] = 0.0f;
    offsets[9] = m_unk548;
    offsets[10] = 0.0f;
    offsets[11] = 0.0f;
    offsets[12] = 0.0f;
    offsets[13] = -m_unk548;
    offsets[14] = 0.0f;
    offsets[15] = 0.0f;
    for (i = 0; i < 4; i++) {
        offsets[i * 4] = offsets[i * 4] * 1.0f + middleU;
        offsets[i * 4 + 1] = offsets[i * 4 + 1] * 1.0f + middleV;
    }
    CreateUVBlurOffsets();
}

// Four points around the middle of a texel
void TTerrainShaderHAL::CreateUVBlurOffsets()
{
    float* offsets = m_aafOffsets[3];
    offsets[0] = 0.0f;
    offsets[1] = -m_unk548;
    offsets[2] = 0.0f;
    offsets[3] = 0.0f;
    offsets[4] = m_unk544;
    offsets[5] = 0.0f;
    offsets[6] = 0.0f;
    offsets[7] = 0.0f;
    offsets[8] = 0.0f;
    offsets[9] = m_unk548;
    offsets[10] = 0.0f;
    offsets[11] = 0.0f;
    offsets[12] = -m_unk544;
    offsets[13] = 0.0f;
    offsets[14] = 0.0f;
    offsets[15] = 0.0f;
    float middleU = 0.5f * m_unk544 + m_unk54C;
    float middleV = 0.5f * m_unk548 + m_unk550;
    for (int i = 0; i < 4; i++) {
        offsets[i * 4] = offsets[i * 4] * m_unk380 + middleU;
        offsets[i * 4 + 1] = offsets[i * 4 + 1] * m_unk380 + middleV;
    }
}

// Writes a PPM file of 1024 x 128 points
void TTerrainShaderHAL::RenderInscattering(char* fileName)
{
    FILE* file = fopen(fileName, "wb");
    if (file != 0) {
        unsigned char* line = new unsigned char[1024 * 3];
        if (line != 0) {
            fprintf(file, "P6\n%d %d\n255\n", 1024, 128);
            for (unsigned int y = 0; y < 128; y++) {
                for (unsigned int x = 0; x < 1024; x++) {
                    TVector2 uv((x + 0.5f) * (1.0f / 1024.0f), (y + 0.5f) * (1.0f / 128.0f));
                    TVector3 colour;
                    f10002350(uv, m_unk570, m_unk56C, colour);
                    TMath::Clip(colour.x, 0.0f, 1.0f);
                    TMath::Clip(colour.y, 0.0f, 1.0f);
                    TMath::Clip(colour.z, 0.0f, 1.0f);
                    line[x * 3] = TMath::TruncToInt(colour.x * 255.0f);
                    line[x * 3 + 1] = TMath::TruncToInt(colour.y * 255.0f);
                    line[x * 3 + 2] = TMath::TruncToInt(colour.z * 255.0f);
                }
                fwrite(line, 1024 * 3, 1, file);
            }
        }
        fclose(file);
    }
}

} // namespace Toshi
