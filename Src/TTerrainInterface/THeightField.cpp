// Z:\Toshi\Source\TTerrain\THeightField.cpp - the terrain height field: one signed byte per sample,
// stored as an offset from the base height of its 16x16 section.
// Not written yet: LockBuffer, UnlockBuffer.
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"
#include "TFile.h"
#include "TMath.h"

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

// The raw offset between the samples, interpolated over the same two triangles as GetHeight(float, float)
signed char THeightField::GetRawOffset(float x, float z) const
{
    unsigned int ix = (unsigned int)x;
    unsigned int iz = (unsigned int)z;
    float fx = x - ix;
    float fz = z - iz;
    signed char offset;
    if ((ix ^ iz) & 1)
    {
        signed char o10 = GetRawOffset(ix + 1, iz);
        signed char o01 = GetRawOffset(ix, iz + 1);
        fx = 1.0f - fx;
        if (fx > fz)
        {
            signed char o00 = GetRawOffset(ix, iz);
            offset = (signed char)(o10 - (-fx * (o00 - o10) + fz * (o00 - o01)));
        }
        else
        {
            signed char o11 = GetRawOffset(ix + 1, iz + 1);
            offset = (signed char)(o10 - (-fx * (o01 - o11) + fz * (o10 - o11)));
        }
    }
    else
    {
        signed char o00 = GetRawOffset(ix, iz);
        signed char o11 = GetRawOffset(ix + 1, iz + 1);
        if (fx > fz)
        {
            signed char o10 = GetRawOffset(ix + 1, iz);
            offset = (signed char)(o00 - (fz * (o10 - o11) + fx * (o00 - o10)));
        }
        else
        {
            signed char o01 = GetRawOffset(ix, iz + 1);
            offset = (signed char)(o00 - (fz * (o00 - o01) + fx * (o01 - o11)));
        }
    }
    return offset;
}

// The height between the samples. Each square is split into two triangles along the diagonal that alternates from
// square to square (a checkerboard), and the height is interpolated over the triangle that holds the point.
float THeightField::GetHeight(float x, float z) const
{
    unsigned int ix = (unsigned int)x;
    unsigned int iz = (unsigned int)z;
    float fx = x - ix;
    float fz = z - iz;
    float height;
    if ((ix ^ iz) & 1)
    {
        float h10 = GetHeight(ix + 1, iz);
        float h01 = GetHeight(ix, iz + 1);
        fx = 1.0f - fx;
        if (fx > fz)
        {
            float h00 = GetHeight(ix, iz);
            height = h10 - (fz * (h00 - h01) + -fx * (h00 - h10));
        }
        else
        {
            float h11 = GetHeight(ix + 1, iz + 1);
            height = h10 - (-fx * (h01 - h11) + fz * (h10 - h11));
        }
    }
    else
    {
        float h00 = GetHeight(ix, iz);
        float h11 = GetHeight(ix + 1, iz + 1);
        if (fx > fz)
        {
            float h10 = GetHeight(ix + 1, iz);
            height = h00 - (fx * (h00 - h10) + fz * (h10 - h11));
        }
        else
        {
            float h01 = GetHeight(ix, iz + 1);
            height = h00 - (fx * (h01 - h11) + fz * (h00 - h01));
        }
    }
    return height;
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

// The offset is clamped to its range; false when it had to be
bool THeightFieldElement::SetHeight(float height, float baseHeight)
{
    float offset = (baseHeight - height) * 8.0f;
    // One chain: the original keeps the clamp to 127 next to its test.
    if (offset > 127.0f)
    {
        m_iRawOffset = 127;
        return false;
    }
    else if (offset < -128.0f)
    {
        m_iRawOffset = -128;
        return false;
    }
    else
    {
        m_iRawOffset = static_cast<signed char>(TMath::FloorToInt(offset));
        return true;
    }
}

} // namespace Toshi
