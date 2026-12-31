// ASimJPHeightField: the sections whose meshes have to be made again, and levelling an area.
#define SIMJPTERRAIN_EXPORTS
#include "ASimJPHeightField.h"
#include "ASimJPTerrain.h"

// name: guess
static inline void InvalidateSection(Toshi::TTerrainInterface* terrain, unsigned int x, unsigned int z)
{
    Toshi::TTerrainSection* section = terrain->GetSection(x, z);
    terrain->DeactivateTerrainSection(section);
    section->InvalidateDecals();
    section->SetBounds(-1, -1);
}

// The flags tell at which edges the section was changed (MultipleBuffersSetData): the sections beside it are drawn with
// those heights too
void ASimJPHeightField::InvalidateSections(Toshi::TVector2& position, unsigned char flags)
{
    unsigned int x = (unsigned int)position.x;
    unsigned int z = (unsigned int)position.y;
    InvalidateSection(m_pTerrain, x, z);
    if ((flags & 0x01) == 0x01 && x > 0)
    {
        InvalidateSection(m_pTerrain, x - 1, z);
    }
    if ((flags & 0x02) == 0x02 && x < GetFieldSectionsX() - 1)
    {
        InvalidateSection(m_pTerrain, x + 1, z);
    }
    if ((flags & 0x04) == 0x04 && z < GetFieldSectionsZ() - 1)
    {
        InvalidateSection(m_pTerrain, x, z + 1);
    }
    if ((flags & 0x08) == 0x08 && z > 0)
    {
        InvalidateSection(m_pTerrain, x, z - 1);
    }
    if ((flags & 0x10) == 0x10 && x > 0 && z < GetFieldSectionsZ() - 1)
    {
        InvalidateSection(m_pTerrain, x - 1, z + 1);
    }
    if ((flags & 0x20) == 0x20 && x < GetFieldSectionsX() - 1 && z < GetFieldSectionsZ() - 1)
    {
        InvalidateSection(m_pTerrain, x + 1, z + 1);
    }
    if ((flags & 0x40) == 0x40 && x > 0 && z > 0)
    {
        InvalidateSection(m_pTerrain, x - 1, z - 1);
    }
    if ((flags & 0x80) == 0x80 && x < GetFieldSectionsX() - 1 && z > 0)
    {
        InvalidateSection(m_pTerrain, x + 1, z - 1);
    }
}

// Everything in the area gets its average height
void ASimJPHeightField::FlattenRegion(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1)
{
    if (x0 > x1)
    {
        x0 = x1;
    }
    if (z0 > z1)
    {
        z0 = z1;
    }

    // Along the border the original asks for the heights beside buildings, but does nothing with them
    float total = 0.0f;
    unsigned int x;
    unsigned int z;
    for (z = z0 - 1; z < z1 + 1; z += ASimJPTerrain::s_uiTerrainUIBlockSize)
    {
        for (x = x0 - 1; x < x1 + 1; x += ASimJPTerrain::s_uiTerrainUIBlockSize)
        {
            if (static_cast<ASimJPTerrain*>(m_pTerrain)->IsBuilding(x, z))
            {
                GetHeight(x, z);
            }
            if (z != z0 - 1 || z == z1)
            {
                x = x1 - 1;
            }
        }
    }

    unsigned int count = 0;
    for (z = z0; z < z1; z++)
    {
        for (x = x0; x < x1; x++)
        {
            total += GetHeight(x, z);
            count++;
        }
    }
    float average = total / count;

    for (unsigned int sectionZ = z0 >> 4; sectionZ <= z1 >> 4; sectionZ++)
    {
        for (unsigned int sectionX = x0 >> 4; sectionX <= x1 >> 4; sectionX++)
        {
            Toshi::THeightFieldBuffer* buffer = m_pTerrain->LockBuffer(sectionX, sectionZ);
            m_pTerrain->GetSection(sectionX, sectionZ)->SetDirty(true);
            unsigned int startX = sectionX == x0 >> 4 ? x0 - sectionX * 16 : 0;
            unsigned int startZ = sectionZ == z0 >> 4 ? z0 - sectionZ * 16 : 0;
            unsigned int endX = sectionX == x1 >> 4 ? x1 - sectionX * 16 : 16;
            unsigned int endZ = sectionZ == z1 >> 4 ? z1 - sectionZ * 16 : 16;
            for (x = startX; x < endX; x++)
            {
                for (z = startZ; z < endZ; z++)
                {
                    buffer->m_afHeights[z * 16 + x] = average;
                }
            }
            m_pTerrain->UnlockBuffer(buffer);
        }
    }
}
