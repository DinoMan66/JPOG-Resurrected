// ASimJPTerrain: filling the meshes of every section once before the game starts.
#include "ASimJPTerrain.h"
#include "TTerrainMesh.h"
#include "TTerrainShader.h"

using Toshi::TShadowFieldBuffer;
using Toshi::TStrataFieldBuffer;
using Toshi::TTerrainMesh;
using Toshi::TTerrainMeshEx;
using Toshi::TTerrainSection;

// Builds each section's mesh as drawing it would, then gives the mesh back: what stays is what the graphics card
// and the shader keep.
void ASimJPTerrain::Precache()
{
    Toshi::TRenderInterface* renderer = GetRenderer();
    renderer->BeginScene();
    unsigned short* remap = GetVRemapTable();
    for (unsigned int z = 0; z < GetHeightField()->GetFieldSectionsZ(); z++)
    {
        for (unsigned int x = 0; x < GetHeightField()->GetFieldSectionsX(); x++)
        {
            TTerrainSection* section = GetSection(x, z);
            if (section == 0)
            {
                continue;
            }
            section->SetDirty(true);
            unsigned int grassMask = ComputeGrassMask(section);
            section->SetGrass(grassMask < 15);

            TTerrainMeshEx* meshEx = GetFreeMesh();
            meshEx->m_pSection = section;
            meshEx->m_pNextInSection = section->GetMeshList();
            section->SetMeshList(meshEx);
            if (meshEx->m_pMesh != 0)
            {
                meshEx->m_pMesh->SetPosition(Toshi::TVector3((float)(x * 16), 0.0f, (float)(z * 16)));
                TStrataFieldBuffer* strata = CacheStrataBuffer(x, z, section);
                TShadowFieldBuffer* shadow = CacheShadowBuffer(x, z, section);
                if (strata != 0 && shadow != 0)
                {
                    section->SetDirty(false);
                    if (GetTerrainShader()->IsHighEndTerrain())
                    {
                        TTerrainMesh::LockBuffer buffer;
                        if (meshEx->m_pMesh->Lock(&buffer))
                        {
                            // one byte each for the strata, the height and the two shadows
                            unsigned int* vertices = reinterpret_cast<unsigned int*>(buffer.m_oVertices.m_apStreams[0]);
                            float baseHeight;
                            signed char rawOffsets[17 * 17];
                            GetHeightField()->GetSectionDataRaw(x, z, baseHeight, rawOffsets);
                            for (unsigned int i = 0; i < 17 * 17; i++)
                            {
                                vertices[remap[i]] = (shadow->m_aucShadow[i] << 24) | (shadow->m_aucShadow2[i] << 16)
                                    | ((rawOffsets[i] + 128) << 8) | strata->m_aucStrata[i];
                            }
                            meshEx->m_pMesh->Unlock(17 * 17, 0);
                        }
                    }
                    GetTerrainShader()->RenderToTexture(meshEx->m_pMesh, grassMask, strata->m_aucStrata, shadow->m_aucShadow2, shadow->m_aucShadow);
                }
            }
            DeactivateTerrainSectionMesh(section);
            if (GetTerrainShader()->IsHighEndTerrain() == true)
            {
                DeactivateTerrainSectionShadow(section);
                DeactivateTerrainSectionStrata(section);
            }
        }
    }
    renderer->EndScene();
}
