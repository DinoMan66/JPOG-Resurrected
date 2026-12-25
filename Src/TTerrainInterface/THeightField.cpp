// Z:\Toshi\Source\TTerrain\THeightField.cpp - the terrain height field: one signed byte per sample,
// stored as an offset from the base height of its 16x16 section.
// Not written yet: GetHeight(float, float), LockBuffer, UnlockBuffer.
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"
#include "TFile.h"

namespace Toshi {

TOSHI_DEFINE_CLASS(THeightField, TObject)

// a section spans 16 height units over 128 raw steps
const float THeightField::s_fSectionHRangeOn128 = 0.125f;

THeightField::THeightField()
{
    m_pElems = 0;
    m_pSections = 0;
    m_uiFieldSizeZ = 0;
    m_uiFieldSizeX = 0;
}

// Allocates the samples and the sections for a field of sectionsX by sectionsZ sections
bool THeightField::Create(unsigned int sectionsX, unsigned int sectionsZ)
{
    Destroy();

    m_uiFieldSectionsX = sectionsX;
    m_uiFieldSectionsZ = sectionsZ;
    unsigned int sizeX = sectionsX * 16;
    unsigned int sizeZ = sectionsZ * 16;
    m_uiFieldSizeX = sizeX;
    m_uiFieldSizeZ = sizeZ;

    m_pElems = (THeightFieldElement*)tmalloc(sizeZ * sizeX, 0, -1);
    m_pSections = (THeightFieldSection*)tmalloc(m_uiFieldSectionsX * sizeof(THeightFieldSection) * m_uiFieldSectionsZ,
                                                0, -1);
    if (m_pElems && m_pSections)
        return true;

    Destroy();
    return false;
}

// fills heights[] row by row; rowSkip floats are left out after every row
void THeightField::GetRegionHeights(unsigned int startX, unsigned int startZ, unsigned int endX,
                                    unsigned int endZ, float* heights, unsigned int rowSkip) const
{
    for (unsigned int z = startZ; z < endZ; z++, heights += rowSkip)
    {
        for (unsigned int x = startX; x < endX; x++)
            *heights++ = GetHeight(x, z);
    }
}

THeightFieldSection* THeightField::GetSection(unsigned int x, unsigned int z) const
{
    if (x < m_uiFieldSizeX && z < m_uiFieldSizeZ)
    {
        x >>= 4;
        z >>= 4;
        return m_pSections + x + z * m_uiFieldSectionsX;
    }
    return 0;
}

bool THeightField::Serialise(TFile* file) const
{
    unsigned int header[3];
    header[0] = m_uiFieldSectionsX;
    header[1] = m_uiFieldSectionsZ;
    header[2] = m_unk34;
    file->Write(header, sizeof(header));
    file->Write(m_pSections, m_uiFieldSectionsX * sizeof(THeightFieldSection) * m_uiFieldSectionsZ);
    file->Write(m_pElems, m_uiFieldSizeX * m_uiFieldSizeZ);
    return true;
}

const THeightFieldElement* THeightField::GetHeightElems(int x, int z) const
{
    return &m_pElems[z * GetFieldSizeX() + x];
}

void THeightField::Destroy()
{
    tfree(m_pElems);
    tfree(m_pSections);
    m_pElems = 0;
    m_pSections = 0;
    m_uiFieldSizeZ = 0;
    m_uiFieldSizeX = 0;
}

TOSHI_DEFINE_CLASS_FUNCTIONS(THeightField)

} // namespace Toshi
