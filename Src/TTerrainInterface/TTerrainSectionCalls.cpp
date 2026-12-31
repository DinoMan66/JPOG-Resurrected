// TTerrainSection: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"
#include "TSysShaderD3D.h"
#include "TNewDelete.h"
#include "TTerrainMesh.h"
#include "TMath.h"

namespace Toshi {



void TTerrainSection::SetGrass(bool bGrass)
{
    if (bGrass)
        AddFlags(0x100);
    else
        SetFlags(m_uiFlags & ~0x100);
}

// A decal of type 0x30000000 has no bounds; every other decal must overlap the section
TTerrainDecalSection* TTerrainSection::CreateDecalSection(TTerrainDecal* pDecal)
{
    unsigned int x = m_ucPosX * 16;
    unsigned int z = m_ucPosZ * 16;
    if (pDecal->GetType() == 0x30000000 ||
        (pDecal->m_oMaxPos.x >= x && pDecal->m_oMaxPos.y >= z && pDecal->m_oMinPos.x <= x + 16 && pDecal->m_oMinPos.y <= z + 16))
    {
        TTerrainDecalSection* pDecalSection = new TTerrainDecalSection(this, pDecal);
        m_oDecalSections.InsertTail(pDecalSection);
        return pDecalSection;
    }
    return 0;
}

// Tests the section's box against the planes that are left; returns the planes that still cut it, -1 when it is outside
int TTerrainSection::SectionFrustumCheck(TPlane* planes, unsigned int numPlanes, int clipFlags, int planeMask)
{
    TAABox box;
    GetBox(box);
    planeMask &= clipFlags;
    unsigned int bit = 1;
    for (unsigned int i = 0; i < numPlanes; i++, bit <<= 1)
    {
        if (bit & planeMask)
        {
            switch (box.ComparePlane(planes[i]))
            {
            case 0:
                break;
            case 1:
                clipFlags ^= bit;
                break;
            case -1:
                return -1;
            }
        }
    }
    return clipFlags;
}

// Works out the height and the half height of the section's box from its 17 x 17 samples
void TTerrainSection::ComputeBounds(TTerrainInterface* pTerrain)
{
    unsigned int x0 = m_ucPosX * 16;
    unsigned int z0 = m_ucPosZ * 16;
    unsigned int x1 = x0 + 17;
    unsigned int z1 = z0 + 17;
    float minimum = pTerrain->m_pHeightField->GetHeight(x0, z0);
    float maximum = minimum;
    for (unsigned int z = z0; z < z1; z++)
    {
        for (unsigned int x = x0; x < x1; x++)
        {
            float height = pTerrain->m_pHeightField->GetHeight(x, z);
            if (height > maximum)
                maximum = height;
            else if (height < minimum)
                minimum = height;
        }
    }
    maximum += 2.0f;
    m_unk08 = -(maximum + minimum) * 0.5f;
    m_unk0C = m_unk08 + maximum;
    m_unk10 = minimum;
}

// Decals of type 3 are drawn over the terrain meshes themselves, the others have meshes of their own
void TTerrainSection::RenderDecals()
{
    for (TQList<TTerrainDecalSection>::Iterator it = m_oDecalSections.Begin(); it != TQList<TTerrainDecalSection>::Iterator(m_oDecalSections.End()); ++it)
    {
        TTerrainDecal* decal = it->GetDecal();
        if (decal->GetType() == 0x30000000)
        {
            for (TTerrainMeshEx* mesh = m_pMeshList; mesh != 0; mesh = mesh->m_pNextInSection)
            {
                mesh->m_pMesh->RenderDecal(decal);
            }
        }
        else
        {
            it->Render();
        }
    }
}

// The detail of the section and its four neighbours, two bits each, and above them the finest detail that they allow
unsigned short TTerrainSection::ComputePackedLOD(TTerrainInterface& terrain, TVector3& position)
{
    if (IsLODUpdatedOthers())
    {
        return m_uiSystemFlags & 0x3FF;
    }
    THeightField* heightField = terrain.GetHeightField();
    signed char highest[5];
    unsigned int packedLOD = ComputeLOD(position, highest[0]);
    int x = m_ucPosX;
    int z = m_ucPosZ;
    TTerrainSection* above = terrain.GetSection(x, z - 1 < 0 ? 0 : z - 1);
    TTerrainSection* right = terrain.GetSection(x + 1 < heightField->GetFieldSectionsX() ? x + 1 : heightField->GetFieldSectionsX() - 1, z);
    TTerrainSection* below = terrain.GetSection(x, z + 1 < heightField->GetFieldSectionsZ() ? z + 1 : heightField->GetFieldSectionsZ() - 1);
    TTerrainSection* left = terrain.GetSection(x - 1 < 0 ? 0 : x - 1, z);
    packedLOD |= above->ComputeLOD(position, highest[1]) << 2;
    packedLOD |= right->ComputeLOD(position, highest[2]) << 4;
    packedLOD |= below->ComputeLOD(position, highest[3]) << 6;
    packedLOD |= left->ComputeLOD(position, highest[4]) << 8;
    signed char highestVertical = TMath::Min(highest[1], highest[3]);
    signed char highestHorizontal = TMath::Min(highest[4], highest[2]);
    highestHorizontal = TMath::Min(highestHorizontal, highest[0]);
    packedLOD |= TMath::Min(highestHorizontal, highestVertical) << 10;
    m_uiSystemFlags = (sm_ui32Counter + 0x1000) | packedLOD;
    return packedLOD;
}


} // namespace Toshi
