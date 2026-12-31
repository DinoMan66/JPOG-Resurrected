// ASimJPHeightField: takes over a generated grid.
#define SIMJPTERRAIN_EXPORTS
#define ASIMJPHEIGHTFIELDGENERATION_ACCESSORS_NOT_INLINED
#include "ASimJPHeightField.h"
#include "ASimJPHeightFieldGeneration.h"

// A smaller grid is continued with its last row and column
void ASimJPHeightField::CopyHeightField(ASimJPHeightFieldGeneration& generation)
{
    unsigned int sectionX;
    unsigned int sectionZ;
    unsigned int x;
    unsigned int z;
    if (GetFieldSizeX() == generation.GetWidth() && GetFieldSizeZ() == generation.GetHeight())
    {
        for (sectionZ = 0; sectionZ < GetFieldSectionsZ(); sectionZ++)
        {
            for (sectionX = 0; sectionX < GetFieldSectionsX(); sectionX++)
            {
                Toshi::THeightFieldBuffer* buffer = m_pTerrain->LockBuffer(sectionX, sectionZ);
                m_pTerrain->GetSection(sectionX, sectionZ)->SetDirty(true);
                for (z = 0; z < 16; z++)
                {
                    for (x = 0; x < 16; x++)
                    {
                        buffer->m_afHeights[z * 16 + x] = generation.m_ppData[sectionX * 16 + x][sectionZ * 16 + z];
                    }
                }
                m_pTerrain->UnlockBuffer(buffer);
            }
        }
    }
    else
    {
        for (sectionZ = 0; sectionZ < GetFieldSectionsZ(); sectionZ++)
        {
            for (sectionX = 0; sectionX < GetFieldSectionsX(); sectionX++)
            {
                Toshi::THeightFieldBuffer* buffer = m_pTerrain->LockBuffer(sectionX, sectionZ);
                m_pTerrain->GetSection(sectionX, sectionZ)->SetDirty(true);
                unsigned int row = sectionZ * 16;
                int index = 0;
                for (z = 0; z < 16; z++)
                {
                    if (row >= generation.m_sHeight)
                    {
                        row = generation.m_sHeight - 1;
                    }
                    unsigned int column = sectionX * 16;
                    for (x = 0; x < 16; x++)
                    {
                        if (column >= generation.m_sWidth)
                        {
                            column = generation.m_sWidth - 1;
                        }
                        buffer->m_afHeights[index++] = generation.GetData(column, row);
                        column++;
                    }
                    row++;
                }
                m_pTerrain->UnlockBuffer(buffer);
            }
        }
    }
}
