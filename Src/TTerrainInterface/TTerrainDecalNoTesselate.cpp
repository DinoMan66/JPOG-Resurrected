// TTerrainDecalSection: a decal that is only cut to the section.
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"

namespace Toshi {

// The four sides of the section are planes that point inwards
void TTerrainDecalSection::NoTesselate()
{
    short numVertices = 0;
    short numIndices = 0;
    signed char numPoints = 0;
    unsigned int left = m_pSection->m_ucPosX * 16;
    unsigned int top = m_pSection->m_ucPosZ * 16;
    TVector3 planes[4] = {
        TVector3(1.0f, 0.0f, static_cast<float>(left)),
        TVector3(-1.0f, 0.0f, -static_cast<float>(left + 16)),
        TVector3(0.0f, 1.0f, static_cast<float>(top)),
        TVector3(0.0f, -1.0f, -static_cast<float>(top + 16))
    };
    if (ClipPolygon2D(m_pDecal->m_pPoints, m_pDecal->m_pUVs, m_pDecal->m_cNumPoints, s_avGeomBuffer, s_avUVBuffer, numPoints, planes, 4) == true)
    {
        AddClippedPolyToBuffer(numVertices, numIndices, numPoints);
        BuildMeshes(numVertices);
    }
}

} // namespace Toshi
