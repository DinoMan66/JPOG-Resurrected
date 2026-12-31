// ASimJPHeightField: reads and writes heights through the 4 x 4 buffers that are locked around the current section.
#define SIMJPTERRAIN_EXPORTS
#include "ASimJPHeightField.h"
#include "TMath.h"

// The remainder of a division by four, never negative.  name: guess
static inline int WrapBufferIndex(int index)
{
    index -= index & ~3;
    while (index < 0)
    {
        index += 4;
    }
    index -= index & ~3;
    return index;
}

float ASimJPHeightField::MultipleBuffersGetData(unsigned int x, unsigned int z)
{
    unsigned int localX = x - m_unk4C * 16;
    unsigned int localZ = z - m_unk50 * 16;
    if (localX >= 16 || localZ >= 16)
    {
        int sectionX = x >> 4;
        int sectionZ = z >> 4;
        if (m_unk44 >= 0 && m_unk48 >= 0)
        {
            int i = WrapBufferIndex(sectionX - m_unk44 + 2);
            int j = WrapBufferIndex(sectionZ - m_unk48 + 2);
            if (m_aoBufferPositions[i][j].x == sectionX && m_aoBufferPositions[i][j].y == sectionZ)
            {
                return m_apBuffers[i][j]->m_afHeights[(z - sectionZ * 16) * 16 + (x - sectionX * 16)];
            }
            return GetHeight(x, z);
        }
        return GetHeight(x, z);
    }
    return m_pCurrentBuffer->m_afHeights[localZ * 16 + localX];
}

// Locks the buffer of the section when it is not one of those already locked, and notes at which edges it was changed
void ASimJPHeightField::MultipleBuffersSetData(unsigned int x, unsigned int z, float height)
{
    unsigned int localX = x - m_unk4C * 16;
    unsigned int localZ = z - m_unk50 * 16;
    if (localX >= 16 || localZ >= 16)
    {
        int sectionX = x >> 4;
        int sectionZ = z >> 4;
        int i;
        int j;
        if (m_unk44 >= 0 && m_unk48 >= 0)
        {
            i = WrapBufferIndex(sectionX - m_unk44 + 2);
            j = WrapBufferIndex(sectionZ - m_unk48 + 2);
        }
        else
        {
            i = 2;
            j = 2;
        }
        if (m_aoBufferPositions[i][j].x == sectionX && m_aoBufferPositions[i][j].y == sectionZ)
        {
            m_pCurrentBuffer = m_apBuffers[i][j];
            m_pucCurrentFlags = &m_aucBufferFlags[i][j];
        }
        else
        {
            if (m_apBuffers[i][j] != 0)
            {
                m_pTerrain->UnlockBuffer(m_apBuffers[i][j]);
                InvalidateSections(m_aoBufferPositions[i][j], m_aucBufferFlags[i][j]);
                m_unk124++;
            }
            if (sectionX < m_iDeformMinX)
            {
                m_iDeformMinX = sectionX;
            }
            if (sectionX > m_iDeformMaxX)
            {
                m_iDeformMaxX = sectionX;
            }
            if (sectionZ < m_iDeformMinZ)
            {
                m_iDeformMinZ = sectionZ;
            }
            if (sectionZ > m_iDeformMaxZ)
            {
                m_iDeformMaxZ = sectionZ;
            }
            m_apBuffers[i][j] = m_pTerrain->LockBuffer(sectionX, sectionZ);
            m_pTerrain->GetSection(sectionX, sectionZ)->SetDirty(true);
            m_pCurrentBuffer = m_apBuffers[i][j];
            m_pucCurrentFlags = &m_aucBufferFlags[i][j];
            if (i == 2 && j == 2)
            {
                m_unk44 = sectionX;
                m_unk48 = sectionZ;
            }
            m_aoBufferPositions[i][j].Set(sectionX, sectionZ);
            m_aucBufferFlags[i][j] = 0;
        }
        m_unk4C = sectionX;
        m_unk50 = sectionZ;
        localX = x - sectionX * 16;
        localZ = z - sectionZ * 16;
    }
    m_pCurrentBuffer->m_afHeights[localZ * 16 + localX] = height;

    if (localX <= 1)
    {
        *m_pucCurrentFlags |= 0x01;
        if (localZ <= 1)
        {
            *m_pucCurrentFlags |= 0x48;
        }
        else if (localZ >= 15)
        {
            *m_pucCurrentFlags |= 0x14;
        }
    }
    else if (localX >= 15)
    {
        *m_pucCurrentFlags |= 0x02;
        if (localZ <= 1)
        {
            *m_pucCurrentFlags |= 0x88;
        }
        else if (localZ >= 15)
        {
            *m_pucCurrentFlags |= 0x24;
        }
    }
    else if (localZ <= 1)
    {
        *m_pucCurrentFlags |= 0x08;
    }
    else if (localZ >= 15)
    {
        *m_pucCurrentFlags |= 0x04;
    }
}

// The heights to which the area can be levelled: from each pair of opposite edges, with a slope of 0.32 towards the middle
void ASimJPHeightField::GetMaxAndMinLevelHeight(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1, float& maximum, float& minimum)
{
    float maxX0 = -1000.0f;
    float minX0 = 1000.0f;
    float maxX1 = -1000.0f;
    float minX1 = 1000.0f;
    float maxZ0 = -1000.0f;
    float minZ0 = 1000.0f;
    float maxZ1 = -1000.0f;
    float minZ1 = 1000.0f;
    float height;
    for (unsigned int x = x0; x <= x1; x += 4)
    {
        height = GetHeight(x, z0);
        maxZ0 = Toshi::TMath::Max(maxZ0, height);
        minZ0 = Toshi::TMath::Min(minZ0, height);
        height = GetHeight(x, z1);
        maxZ1 = Toshi::TMath::Max(maxZ1, height);
        minZ1 = Toshi::TMath::Min(minZ1, height);
    }
    for (unsigned int z = z0; z <= z1; z += 4)
    {
        height = GetHeight(x0, z);
        maxX0 = Toshi::TMath::Max(maxX0, height);
        minX0 = Toshi::TMath::Min(minX0, height);
        height = GetHeight(x1, z);
        maxX1 = Toshi::TMath::Max(maxX1, height);
        minX1 = Toshi::TMath::Min(minX1, height);
    }
    float maxZ = Toshi::TMath::Max(maxZ0, maxZ1);
    float maxX = Toshi::TMath::Max(maxX0, maxX1);
    float minZ = Toshi::TMath::Min(minZ0, minZ1);
    float minX = Toshi::TMath::Min(minX0, minX1);
    int halfDepth = (z1 - z0) >> 1;
    maximum = maxZ + halfDepth * 0.32258067f;
    minimum = minZ - halfDepth * 0.32258067f;
    int halfWidth = (x1 - x0) >> 1;
    maximum = Toshi::TMath::Min(maximum, maxX + halfWidth * 0.32258067f);
    minimum = Toshi::TMath::Max(minimum, minX - halfWidth * 0.32258067f);
}
