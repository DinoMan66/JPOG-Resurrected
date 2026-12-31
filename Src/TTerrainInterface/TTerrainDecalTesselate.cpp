// TTerrainDecalSection: a decal that is cut to the triangles of the terrain.
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"

namespace Toshi {

// Every square of the terrain is two triangles, and their diagonal changes its direction from square to square. The decal's polygon is clipped
// to each triangle that its bounds reach; the three planes of a triangle point inwards.
void TTerrainDecalSection::Tesselate()
{
    short numVertices = 0;
    short numIndices = 0;
    signed char numPoints = 0;
    unsigned int left = m_pSection->m_ucPosX * 16;
    unsigned int top = m_pSection->m_ucPosZ * 16;

    unsigned int startX;
    unsigned int endX;
    unsigned int startZ;
    unsigned int endZ;
    if (m_pDecal->m_oMinPos.x > (float)left)
    {
        startX = (unsigned int)(m_pDecal->m_oMinPos.x - (float)left);
    }
    else
    {
        startX = 0;
    }
    if (m_pDecal->m_oMaxPos.x < (float)(left + 16))
    {
        endX = (unsigned int)(m_pDecal->m_oMaxPos.x - (float)left) + 1;
    }
    else
    {
        endX = 16;
    }
    if (m_pDecal->m_oMinPos.y > (float)top)
    {
        startZ = (unsigned int)(m_pDecal->m_oMinPos.y - (float)top);
    }
    else
    {
        startZ = 0;
    }
    if (m_pDecal->m_oMaxPos.y < (float)(top + 16))
    {
        endZ = (unsigned int)(m_pDecal->m_oMaxPos.y - (float)top) + 1;
    }
    else
    {
        endZ = 16;
    }

    TVector3 planes[3];
    for (unsigned int z = startZ; z < endZ; z++)
    {
        for (unsigned int x = startX; x < endX; x++)
        {
            float z0 = (float)(top + z);
            float z1 = (float)(top + z + 1);
            if (((x ^ z) & 1) == 0)
            {
                float x0 = (float)(left + x);
                planes[0].Set(1.0f, 0.0f, x0);
                planes[1].Set(-0.7f, 0.7f, -0.7f * x0 + 0.7f * z0);
                planes[2].Set(0.0f, -1.0f, -z1);
                if (ClipPolygon2D(m_pDecal->m_pPoints, m_pDecal->m_pUVs, m_pDecal->m_cNumPoints, &s_avGeomBuffer[numVertices],
                                  &s_avUVBuffer[numVertices], numPoints, planes, 3) == true)
                {
                    AddClippedPolyToBuffer(numVertices, numIndices, numPoints);
                }
                planes[0].Set(0.0f, 1.0f, z0);
                planes[1].Set(-1.0f, 0.0f, -(float)(left + x + 1));
                planes[2].Set(0.7f, -0.7f, 0.7f * x0 + -0.7f * z0);
                if (ClipPolygon2D(m_pDecal->m_pPoints, m_pDecal->m_pUVs, m_pDecal->m_cNumPoints, &s_avGeomBuffer[numVertices],
                                  &s_avUVBuffer[numVertices], numPoints, planes, 3) == true)
                {
                    AddClippedPolyToBuffer(numVertices, numIndices, numPoints);
                }
            }
            else
            {
                float x1 = (float)(left + x + 1);
                planes[0].Set(1.0f, 0.0f, (float)(left + x));
                planes[1].Set(0.0f, 1.0f, z0);
                planes[2].Set(-0.7f, -0.7f, -0.7f * x1 + -0.7f * z0);
                if (ClipPolygon2D(m_pDecal->m_pPoints, m_pDecal->m_pUVs, m_pDecal->m_cNumPoints, &s_avGeomBuffer[numVertices],
                                  &s_avUVBuffer[numVertices], numPoints, planes, 3) == true)
                {
                    AddClippedPolyToBuffer(numVertices, numIndices, numPoints);
                }
                planes[0].Set(-1.0f, 0.0f, -x1);
                planes[1].Set(0.0f, -1.0f, -z1);
                planes[2].Set(0.7f, 0.7f, 0.7f * x1 + 0.7f * z0);
                if (ClipPolygon2D(m_pDecal->m_pPoints, m_pDecal->m_pUVs, m_pDecal->m_cNumPoints, &s_avGeomBuffer[numVertices],
                                  &s_avUVBuffer[numVertices], numPoints, planes, 3) == true)
                {
                    AddClippedPolyToBuffer(numVertices, numIndices, numPoints);
                }
            }
        }
    }
    BuildMeshes(numVertices);
}

} // namespace Toshi
