// TTerrainDecalSection: the triangles of a polygon that was clipped to the section.
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"

namespace Toshi {

// Turns the polygon at the end of the two buffers into a fan of triangles that starts at its first point.
void TTerrainDecalSection::AddClippedPolyToBuffer(short& numVertices, short& numIndices, signed char numPoints)
{
    if (numPoints == 3)
    {
        numVertices += 3;
        numIndices += 3;
    }
    else if (numPoints > 3)
    {
        TVector2 triangles[4][3];
        int numTriangles = numPoints - 2;
        short i;
        for (i = 0; i < numTriangles; i++)
        {
            triangles[i][0] = s_avGeomBuffer[numVertices];
            triangles[i][1] = s_avGeomBuffer[numVertices + i + 1];
            triangles[i][2] = s_avGeomBuffer[numVertices + i + 2];
        }
        for (i = 0; i < numTriangles; i++)
        {
            s_avGeomBuffer[numVertices++] = triangles[i][0];
            s_avGeomBuffer[numVertices++] = triangles[i][1];
            s_avGeomBuffer[numVertices++] = triangles[i][2];
        }
        for (i = 0; i < numTriangles; i++)
        {
            triangles[i][0] = s_avUVBuffer[numIndices];
            triangles[i][1] = s_avUVBuffer[numIndices + i + 1];
            triangles[i][2] = s_avUVBuffer[numIndices + i + 2];
        }
        for (i = 0; i < numTriangles; i++)
        {
            s_avUVBuffer[numIndices++] = triangles[i][0];
            s_avUVBuffer[numIndices++] = triangles[i][1];
            s_avUVBuffer[numIndices++] = triangles[i][2];
        }
    }
}

} // namespace Toshi
