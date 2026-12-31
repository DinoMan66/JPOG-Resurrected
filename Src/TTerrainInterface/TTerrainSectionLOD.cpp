// TTerrainSection::ComputeLOD, in a file of its own: the original calls TAABox's default constructor (an import) here,
// where SectionFrustumCheck builds the box in place.
#define TTERRAININTERFACE_EXPORTS
#define TAABOX_CTOR_NOT_INLINED
#include "TTerrainInterface.h"
#include "TSysShaderD3D.h"
#include "TNewDelete.h"
#include "TTerrainMesh.h"
#include "TMath.h"

namespace Toshi {

// The level of detail of the section for the camera at "position" (0 most detailed, 3 least), and the highest
// LOD it may show. Sections that do not cross the water line are drawn one level coarser; flat ones, or ones
// under the water, at level 3. The result is kept for the current LOD counter.
signed char TTerrainSection::ComputeLOD(TVector3& position, signed char& highestLOD)
{
    if (IsLODUpdatedSelf())
    {
        highestLOD = GetHighestPossibleLOD();
        return m_uiSystemFlags & 3;
    }
    TAABox box;
    GetBox(box);
    float level2Distance = TTerrainInterface::sm_fLev2MountLODDist;
    float lowDistance = TTerrainInterface::sm_fLowMountLODDist;
    if (m_unk0C < TTerrainInterface::sm_fMountainBounds)
    {
        level2Distance = TTerrainInterface::sm_fLev2LODDist;
        lowDistance = TTerrainInterface::sm_fLowLODDist;
    }
    double distanceSq = TVector3::DistanceSq(position, box.m_oCentre);
    unsigned int lod;
    if (box.m_oCentre.y - box.m_oBounds.y >= 0.0f || box.m_oCentre.y + box.m_oBounds.y <= 0.0f)
    {
        if (box.m_oBounds.y < TTerrainInterface::sm_fLowLODHeightChange || 2.0f * m_unk0C + m_unk10 < 0.0f)
        {
            lod = 3;
            highestLOD = 3;
        }
        else if (distanceSq <= lowDistance * lowDistance)
        {
            if (distanceSq <= level2Distance * level2Distance)
            {
                lod = 1;
                highestLOD = 1;
            }
            else
            {
                lod = 2;
                highestLOD = level2Distance > 0.0f ? 1 : 2;
            }
        }
        else
        {
            lod = 3;
            if (lowDistance > 0.0f)
            {
                highestLOD = level2Distance > 0.0f ? 1 : 2;
            }
            else
            {
                highestLOD = 3;
            }
        }
    }
    else if (TTerrainInterface::sm_fWaterHeight + (box.m_oCentre.y - box.m_oBounds.y) < 0.0f)
    {
        if (distanceSq <= lowDistance * lowDistance)
        {
            if (distanceSq <= level2Distance * level2Distance)
            {
                lod = 0;
                highestLOD = 0;
            }
            else
            {
                lod = 1;
                highestLOD = level2Distance > 0.0f ? 0 : 1;
            }
        }
        else
        {
            lod = 2;
            if (lowDistance > 0.0f)
            {
                highestLOD = level2Distance > 0.0f ? 0 : 1;
            }
            else
            {
                highestLOD = 2;
            }
        }
    }
    else
    {
        lod = 3;
        highestLOD = 3;
    }
    unsigned int flags = (m_uiSystemFlags & 0xFFC) | lod | sm_ui32Counter;
    if (lod < (flags & 0xC00) >> 10)
    {
        m_uiSystemFlags = (flags & ~0xC00) | (highestLOD << 10);
    }
    else
    {
        m_uiSystemFlags = flags;
    }
    return lod;
}

} // namespace Toshi
