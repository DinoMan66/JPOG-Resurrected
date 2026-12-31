// Z:\Toshi\Source\TTerrain\TTerrainDecal.cpp - decals laid over the terrain, cut into one
// TTerrainDecalSection per terrain section they cover.
// Not written yet: the polygon clipping and mesh building, TTerrainDecalSection::Invalidate.
#define TTERRAININTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TTerrainInterface.h"
#include "TResource.h"
#include "TTerrainDecalSectionMesh.h"

namespace Toshi {

void TTerrainDecal::Invalidate()
{
    for (TTerrainDecalSection* pSection = m_pSections; pSection; pSection = pSection->m_pNextInDecal)
        pSection->Invalidate();
}

TTerrainDecalSection::TTerrainDecalSection(TTerrainSection* pSection, TTerrainDecal* pDecal)
    : m_pNextInDecal(0), m_unk0C(false), m_pSection(pSection), m_iNumMeshes(0), m_apMeshes(0),
      m_pDecal(pDecal), m_iLOD(0)
{
    if (pSection)
        m_iLOD = pSection->GetLOD();
}

void TTerrainDecalSection::BuildMeshesFromPolyList()
{
    Invalidate();
}

void TTerrainDecalSection::SortDecalsByMaterial()
{
}

// signed distance of a point from a 2D line given as (normal x, normal y, distance)
float __stdcall TTerrainDecalSection::DistPointTo2DPlane(TVector2* point, TVector3* plane)
{
    return point->x * plane->x + point->y * plane->y - plane->z;
}

// Cuts a polygon at one plane: the points in front of it stay, and every edge that crosses it gets a new point.  name: guess
static inline void ClipPolygonToPlane(TVector2* points, TVector2* uvs, signed char numPoints, TVector2* outPoints, TVector2* outUVs,
                                      signed char& numOutPoints, TVector3* plane)
{
    numOutPoints = 0;
    signed char previous = numPoints - 1;
    for (signed char i = 0; i < numPoints; i++) {
        float previousDistance = TTerrainDecalSection::DistPointTo2DPlane(&points[previous], plane);
        float distance = TTerrainDecalSection::DistPointTo2DPlane(&points[i], plane);
        if (previousDistance * distance < 0.0f) {
            float fraction = distance / (distance - previousDistance);
            outPoints[numOutPoints].Lerp(points[i], points[previous], fraction);
            outUVs[numOutPoints].Lerp(uvs[i], uvs[previous], fraction);
            numOutPoints++;
        }
        if (distance >= 0.0f) {
            outPoints[numOutPoints] = points[i];
            outUVs[numOutPoints] = uvs[i];
            numOutPoints++;
        }
        previous = i;
    }
}

// Cuts a polygon at all planes, one after the other; false when nothing is left of it
bool __stdcall TTerrainDecalSection::ClipPolygon2D(TVector2* points, TVector2* uvs, signed char numPoints, TVector2* outPoints,
                                                   TVector2* outUVs, signed char& numOutPoints, TVector3* planes, signed char numPlanes)
{
    TVector2 pointBuffers[2][16];
    TVector2 uvBuffers[2][16];
    signed char source = 0;
    signed char target = 1;
    if (numPlanes > 1) {
        ClipPolygonToPlane(points, uvs, numPoints, pointBuffers[0], uvBuffers[0], numOutPoints, &planes[0]);
        if (numOutPoints == 0) {
            return false;
        }
        int plane;
        for (plane = 1; plane < numPlanes - 1; plane++) {
            ClipPolygonToPlane(pointBuffers[source], uvBuffers[source], numOutPoints, pointBuffers[target], uvBuffers[target],
                               numOutPoints, &planes[plane]);
            if (numOutPoints == 0) {
                return false;
            }
            source ^= 1;
            target = source ^ 1;
        }
        ClipPolygonToPlane(pointBuffers[source], uvBuffers[source], numOutPoints, outPoints, outUVs, numOutPoints, &planes[plane]);
    } else {
        ClipPolygonToPlane(points, uvs, numPoints, outPoints, outUVs, numOutPoints, &planes[0]);
    }
    return numOutPoints > 0;
}

TTerrainDecalSectionMesh::~TTerrainDecalSectionMesh()
{
    if (m_pMesh != 0) {
        m_pMesh->DestroyResource();
    }
}

void TTerrainDecalSection::Invalidate()
{
    for (signed char i = 0; i < m_iNumMeshes; i++)
        m_apMeshes[i]->DestroyResource();
    tfree(m_apMeshes);
    m_apMeshes = 0;
    m_iNumMeshes = 0;
    while (!m_oMeshes.IsEmpty())
        delete m_oMeshes.RemoveHead();
    m_unk0C = false;
}

TTerrainDecal::~TTerrainDecal()
{
    TTerrainDecalSection* pSection = m_pSections;
    ClearPolyList();
    while (pSection)
    {
        TTerrainDecalSection* pNext = pSection->m_pNextInDecal;
        delete pSection;
        pSection = pNext;
    }
    if (m_pPoints)
    {
        delete m_pPoints;
    }
}

} // namespace Toshi
