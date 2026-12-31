// Z:\Projects\SimJP\Source\World\ASimJPHeightField.cpp - the park's height field.
// Not written yet: the constructor, GenerateCustomHeightField, the levelling and mountain functions,
// CopyHeightField, the multiple-buffer functions other than LockMultipleBuffers, InvalidateSections.
#define SIMJPTERRAIN_EXPORTS
#include "ASimJPHeightField.h"
#include "ASimJPHeightFieldGeneration.h"
#include "ASimJPTerrain.h"
#include "TCString.h"
#include "TMath.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS(ASimJPHeightField, Toshi::THeightField)

void ASimJPHeightField::GenerateIslaNublar()
{
    ASimJPHeightFieldGeneration generation(GetFieldSizeX(), GetFieldSizeZ());

    generation.SetKernel(GetKernel());
    generation.LoadFullQuality(Toshi::TCString("Data\\Terrain\\islanub.hm"));
    CopyHeightField(generation);
}

// starts a batch of height changes: nothing deformed yet
void ASimJPHeightField::LockMultipleBuffers()
{
    m_unk4C = -1;
    m_unk50 = -1;
    m_unk44 = -1;
    m_unk48 = -1;
    m_unk124 = 0;
    m_iDeformMinX = Toshi::TMath::MAXINT;
    m_iDeformMinZ = Toshi::TMath::MAXINT;
    m_iDeformMaxX = Toshi::TMath::MININT;
    m_iDeformMaxZ = Toshi::TMath::MININT;
}

void ASimJPHeightField::Copy(ASimJPHeightFieldGeneration* pGeneration)
{
    CopyHeightField(*pGeneration);
}

ASimJPHeightField::~ASimJPHeightField()
{
}

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ASimJPHeightField)

// The highest and the lowest height of the area, its last row and column included
void ASimJPHeightField::GetMaxAndMinHeight(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1, float& maximum, float& minimum)
{
    maximum = minimum = GetHeight(x0, z0);
    for (unsigned int x = x0; x <= x1; x++) {
        for (unsigned int z = z0; z <= z1; z++) {
            float height = GetHeight(x, z);
            if (height < minimum) {
                minimum = height;
            }
            if (height > maximum) {
                maximum = height;
            }
        }
    }
}

ASimJPHeightField::ASimJPHeightField()
    : m_pTerrain(0),
      m_iDeformMinX(0),
      m_iDeformMinZ(0),
      m_iDeformMaxX(0),
      m_iDeformMaxZ(0),
      m_pKernel(0),
      m_uiBlendOriginZ(0),
      m_uiBlendOriginX(0),
      m_unk1FC(0),
      m_unk200(0)
{
    for (int row = 0; row < 4; row++)
    {
        for (int column = 0; column < 4; column++)
        {
            m_apBuffers[row][column] = 0;
            m_aoBufferPositions[row][column].x = -1.0f;
            m_aoBufferPositions[row][column].y = -1.0f;
        }
    }
    m_oDeformNoise.InitializePerlinNoise(1, 260.0f, 0.3f, 0.0f, 0.0f, 0.0005f * (GetFieldSectionsX() * 16), 0.0005f * (GetFieldSectionsZ() * 16),
                                         2000.0f, 2000.0f);
}

// Gives every locked buffer back to the terrain and marks the sections it covers as changed
void ASimJPHeightField::UnLockMultipleBuffers()
{
    for (int row = 0; row < 4; row++)
    {
        for (int column = 0; column < 4; column++)
        {
            if (m_apBuffers[row][column])
            {
                m_pTerrain->UnlockBuffer(m_apBuffers[row][column]);
                InvalidateSections(m_aoBufferPositions[row][column], m_aucBufferFlags[row][column]);
                m_unk124++;
                m_apBuffers[row][column] = 0;
            }
            m_aoBufferPositions[row][column].x = -1.0f;
            m_aoBufferPositions[row][column].y = -1.0f;
        }
    }
}
