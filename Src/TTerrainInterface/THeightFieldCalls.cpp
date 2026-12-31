// THeightField: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"
#include "TFile.h"
#include "TNewDelete.h"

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

// The offsets of the 17 x 17 points of a section; those on the border belong to the next sections
void THeightField::GetSectionDataRaw(unsigned int x, unsigned int z, float& baseHeight, signed char* rawOffsets) const
{
    baseHeight = m_pSections[x + z * m_uiFieldSectionsX].m_fBaseHeight;
    THeightFieldElement* elems = m_pElems + (z * m_uiFieldSizeX + x) * 16;
    unsigned int index = 0;
    for (unsigned int row = 0; row <= 16; row++)
    {
        for (unsigned int column = 0; column <= 16; column++)
        {
            if (column == 16 || row == 16)
            {
                THeightFieldElement elem;
                elem.SetHeight(baseHeight, GetHeight(x * 16 + column, z * 16 + row));
                rawOffsets[index] = elem.GetRawOffset();
            }
            else
            {
                rawOffsets[index] = elems[column].GetRawOffset();
            }
            index++;
        }
        elems += m_uiFieldSizeX;
    }
}

// A section's heights as floats, in a buffer that UnlockBuffer takes back
THeightFieldBuffer* THeightField::LockBuffer(unsigned int x, unsigned int z)
{
    THeightFieldBuffer* buffer = m_unk0C.RemoveHead();
    if (buffer == 0)
    {
        buffer = new THeightFieldBuffer;
    }
    if (buffer != 0)
    {
        THeightFieldSection* section = m_pSections + x + z * m_uiFieldSectionsX;
        THeightFieldElement* elems = m_pElems + (x + z * m_uiFieldSizeX) * 16;
        buffer->m_uiSectionX = x;
        buffer->m_uiSectionZ = z;
        int i = 0;
        for (unsigned int row = 0; row < 16; row++)
        {
            for (unsigned int column = 0; column < 16; column++)
            {
                buffer->m_afHeights[i++] = elems[column].GetHeight(section->m_fBaseHeight);
            }
            elems += m_uiFieldSizeX;
        }
        m_unk1C.InsertTail(buffer);
    }
    return buffer;
}

// Writes the heights back. The section's own height is the average, in steps of 1/8.
void THeightField::UnlockBuffer(THeightFieldBuffer* pBuffer)
{
    pBuffer->GetList()->Remove(pBuffer);
    unsigned int x = pBuffer->m_uiSectionX;
    unsigned int z = pBuffer->m_uiSectionZ;
    float average = 0.0f;
    int i;
    for (i = 0; i < 256; i++)
    {
        average += pBuffer->m_afHeights[i];
    }
    average *= 1.0f / 256.0f;
    int steps = static_cast<unsigned int>(average * 8.0f);
    THeightFieldSection* section = m_pSections + x + z * m_uiFieldSectionsX;
    section->m_fBaseHeight = steps * 0.125f;
    THeightFieldElement* elems = m_pElems + (x + z * m_uiFieldSizeX) * 16;
    i = 0;
    for (unsigned int row = 0; row < 16; row++)
    {
        for (unsigned int column = 0; column < 16; column++)
        {
            elems[column].SetHeight(section->m_fBaseHeight, pBuffer->m_afHeights[i++]);
        }
        elems += m_uiFieldSizeX;
    }
    m_unk0C.InsertHead(pBuffer);
}

} // namespace Toshi
