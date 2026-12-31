// Z:\Toshi\Source\TTerrain\TTerrainDecal.cpp - the construction of a decal.
#define TTERRAININTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TTerrainInterface.h"
#include "TMath.h"

namespace Toshi {

// A decal of the given size around a point: it belongs to every section that its four planes touch
TTerrainDecal::TTerrainDecal(TTerrainInterface* pTerrain, unsigned int type, const TVector2& centre, const TVector2& size, TMaterial* pMaterial,
                             const TVector3& colour, int zBias, float alpha, TLightingNode* pLightingNode)
    : m_pPoints(0),
      m_pUVs(0),
      m_cNumPoints(0),
      m_pMaterial(pMaterial),
      m_pTerrain(pTerrain),
      m_oColour(colour),
      m_fAlpha(alpha),
      m_oMinPos(TMath::MAXFLOAT, TMath::MAXFLOAT),
      m_oMaxPos(TMath::MINFLOAT, TMath::MINFLOAT),
      m_iZBias(zBias),
      m_uiFlags(type),
      m_pLightingNode(pLightingNode),
      m_pSections(0)
{
    float scaleX = 1.0f / size.x;
    float scaleZ = 1.0f / size.y;
    float minX = size.x * -0.5f + centre.x;
    float minZ = size.y * -0.5f + centre.y;
    float maxX = size.x + minX;
    float maxZ = size.y + minZ;
    m_oTextureMatrix.m_f11 = scaleX;
    m_oTextureMatrix.m_f12 = 0.0f;
    m_oTextureMatrix.m_f13 = 0.0f;
    m_oTextureMatrix.m_f14 = 0.0f;
    m_oTextureMatrix.m_f21 = 0.0f;
    m_oTextureMatrix.m_f22 = 0.0f;
    m_oTextureMatrix.m_f23 = 0.0f;
    m_oTextureMatrix.m_f24 = 0.0f;
    m_oTextureMatrix.m_f31 = 0.0f;
    m_oTextureMatrix.m_f32 = scaleZ;
    m_oTextureMatrix.m_f33 = 0.0f;
    m_oTextureMatrix.m_f34 = 0.0f;
    m_oTextureMatrix.m_f41 = -(scaleX * minX);
    m_oTextureMatrix.m_f42 = -(scaleZ * minZ);
    m_oTextureMatrix.m_f43 = 0.0f;
    m_oTextureMatrix.m_f44 = 1.0f;

    TPlane planes[4];
    planes[0].Set(1.0f, 0.0f, 0.0f, minX);
    planes[1].Set(-1.0f, 0.0f, 0.0f, -maxX);
    planes[2].Set(0.0f, 0.0f, 1.0f, minZ);
    planes[3].Set(0.0f, 0.0f, -1.0f, -maxZ);
    TTerrainSection* pSection;
    pTerrain->CullTerrain(planes, 4, &pSection, 15, 0, 0);
    m_pSections = 0;
    for (; pSection != 0; pSection = pSection->m_pNextSection)
    {
        TTerrainDecalSection* pDecalSection = pSection->CreateDecalSection(this);
        if (pDecalSection != 0)
        {
            pDecalSection->m_pNextInDecal = m_pSections;
            m_pSections = pDecalSection;
        }
    }
}

// A decal over a polygon: the first point set is kept inside the height field and gives the decal's bounds, and each
// edge of the polygon is a plane for finding the sections the decal touches
TTerrainDecal::TTerrainDecal(TTerrainInterface* pTerrain, unsigned int type, TVector2* pPointsA, TVector2* pPointsB,
                             signed char numPoints, TMaterial* pMaterial, const TVector3& colour, int zBias, float alpha,
                             TLightingNode* pLightingNode)
    : m_pPoints(0),
      m_pUVs(0),
      m_cNumPoints(0),
      m_pMaterial(pMaterial),
      m_pTerrain(pTerrain),
      m_oColour(colour),
      m_fAlpha(alpha),
      m_oMinPos(TMath::MAXFLOAT, TMath::MAXFLOAT),
      m_oMaxPos(TMath::MINFLOAT, TMath::MINFLOAT),
      m_iZBias(zBias),
      m_uiFlags(type & ~0x20000000),
      m_pLightingNode(pLightingNode),
      m_pSections(0)
{
    m_pPoints = new TVector2[numPoints * 2];
    m_pUVs = m_pPoints + numPoints;
    for (short i = 0; i < numPoints; i++)
    {
        m_pPoints[i] = pPointsA[i];
        if (GetType() == 0x20000000)
        {
            m_pPoints[i].x = static_cast<float>(TMath::FloorToInt(m_pPoints[i].x));
            m_pPoints[i].y = static_cast<float>(TMath::FloorToInt(m_pPoints[i].y));
        }
        m_pUVs[i] = pPointsB[i];
        if (m_pPoints[i].x < 0.0f)
        {
            m_pPoints[i].x = 0.0f;
        }
        else if (m_pPoints[i].x >= static_cast<float>(m_pTerrain->GetSizeX()))
        {
            m_pPoints[i].x = static_cast<float>(m_pTerrain->GetSizeX() - 1);
        }
        if (m_pPoints[i].y < 0.0f)
        {
            m_pPoints[i].y = 0.0f;
        }
        else if (m_pPoints[i].y >= static_cast<float>(m_pTerrain->GetSizeZ()))
        {
            m_pPoints[i].y = static_cast<float>(m_pTerrain->GetSizeZ() - 1);
        }
        if (m_pPoints[i].x < m_oMinPos.x)
        {
            m_oMinPos.x = m_pPoints[i].x;
        }
        if (m_pPoints[i].x > m_oMaxPos.x)
        {
            m_oMaxPos.x = m_pPoints[i].x;
        }
        if (m_pPoints[i].y < m_oMinPos.y)
        {
            m_oMinPos.y = m_pPoints[i].y;
        }
        if (m_pPoints[i].y > m_oMaxPos.y)
        {
            m_oMaxPos.y = m_pPoints[i].y;
        }
    }
    m_cNumPoints = numPoints;

    TPlane* planes = new TPlane[m_cNumPoints];
    TVector2* pPrevious = &pPointsA[m_cNumPoints - 1];
    for (short j = 0; j < m_cNumPoints; j++)
    {
        TVector2 edge = pPointsA[j] - *pPrevious;
        TVector2 normal(-edge.y, edge.x);
        normal.Normalise();
        planes[j].Set(normal.x, 0.0f, normal.y, TVector2::DotProduct(pPointsA[j], normal));
        pPrevious = &pPointsA[j];
    }
    TTerrainSection* pSection;
    pTerrain->CullTerrain(planes, m_cNumPoints, &pSection, (1 << m_cNumPoints) - 1, 0, 0);
    delete[] planes;
    m_pSections = 0;
    for (; pSection != 0; pSection = pSection->m_pNextSection)
    {
        TTerrainDecalSection* pDecalSection = pSection->CreateDecalSection(this);
        if (pDecalSection != 0)
        {
            pDecalSection->m_pNextInDecal = m_pSections;
            m_pSections = pDecalSection;
        }
    }
}

} // namespace Toshi
