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
