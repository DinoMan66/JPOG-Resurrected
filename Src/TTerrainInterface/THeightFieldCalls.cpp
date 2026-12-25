// THeightField: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"
#include "TFile.h"

namespace Toshi {

// the buffer lists free their buffers in their own destructors
THeightField::~THeightField()
{
    Destroy();
}

signed char THeightField::GetRawOffset(unsigned int x, unsigned int z) const
{
    if (x >= m_uiFieldSizeX)
        x = m_uiFieldSizeX - 1;
    if (z >= m_uiFieldSizeZ)
        z = m_uiFieldSizeZ - 1;

    const THeightFieldElement& element = m_pElems[x + z * m_uiFieldSizeX];
    // the original looks the section up here too, without using it
    const THeightFieldSection* pSection = GetSection(x, z);
    return element.GetRawOffset();
}

float THeightField::GetHeight(unsigned int x, unsigned int z) const
{
    if (x >= m_uiFieldSizeX)
        x = m_uiFieldSizeX - 1;
    if (z >= m_uiFieldSizeZ)
        z = m_uiFieldSizeZ - 1;

    const THeightFieldElement& element = m_pElems[x + z * m_uiFieldSizeX];
    const THeightFieldSection* pSection = GetSection(x, z);
    return element.GetRawOffset() * s_fSectionHRangeOn128 + pSection->m_fBaseHeight;
}

// Reads what Serialise wrote
bool THeightField::Deserialise(TFile* file)
{
    if (!file)
        return false;

    unsigned int header[3];
    file->Read(header, sizeof(header));
    m_uiFieldSectionsX = header[0];
    m_uiFieldSectionsZ = header[1];
    m_unk34 = header[2];

    if (!Create(header[0], header[1]))
        return false;

    file->Read(m_pSections, m_uiFieldSectionsX * sizeof(THeightFieldSection) * m_uiFieldSectionsZ);
    file->Read(m_pElems, m_uiFieldSizeX * m_uiFieldSizeZ);
    return true;
}

} // namespace Toshi
