// Z:\Projects\SimJP\Source\world\ASimJPRiverGeneration.cpp - a river line of points.
// Not written yet: ConvertToHeightField.
#define SIMJPTERRAIN_EXPORTS
#include "ASimJPRiverGeneration.h"
#include "ASimJPHeightFieldGeneration.h"
#include "TMath.h"
#include "TNewDelete.h"

ASimJPRiverGeneration::ASimJPRiverGeneration(int noOfPoints, float roughness, float startX, float startY, float endX,
                                             float endY, float minX, float minY, float maxX, float maxY)
{
    m_fRoughness = roughness;
    m_iNoOfPoints = noOfPoints;
    m_fStep = 1.0f / noOfPoints;
    m_fMinX = minX;
    m_fMinY = minY;
    m_fMaxX = maxX;
    m_fMaxY = maxY;
    m_pPoints = new Toshi::TVector2[noOfPoints];
    CreateRiver(roughness, startX, startY, endX, endY);
}

ASimJPRiverGeneration::ASimJPRiverGeneration(int noOfPoints)
{
    m_fRoughness = 1.0f;
    m_iNoOfPoints = noOfPoints;
    m_fStep = 1.0f / noOfPoints;
    m_fMaxX = 1.0f;
    m_fMaxY = 1.0f;
    m_pPoints = new Toshi::TVector2[noOfPoints];
}

void ASimJPRiverGeneration::Calc(float roughness, float startX, float startY, float endX, float endY, float minX,
                                 float minY, float maxX, float maxY)
{
    m_fRoughness = roughness;
    m_fMinX = minX;
    m_fMinY = minY;
    m_fMaxX = maxX;
    m_fMaxY = maxY;
    CreateRiver(roughness, startX, startY, endX, endY);
}

void ASimJPRiverGeneration::CreateRiver(float roughness, float startX, float startY, float endX, float endY)
{
    m_fRoughness = roughness;
    m_pPoints[0].x = startX;
    m_pPoints[0].y = startY;
    m_pPoints[m_iNoOfPoints - 1].x = endX;
    m_pPoints[m_iNoOfPoints - 1].y = endY;
    Split(0, m_iNoOfPoints - 1);
}

// moves the midpoint of points first..last off the straight line by up to the roughness times the
// segment's share of the river, keeps it inside the bounds, then splits both halves
void ASimJPRiverGeneration::Split(int first, int last)
{
    int count = last - first;
    int mid;
    double scale;   // a double: the original keeps it as a qword and multiplies in the order written

    if (count < 2)
        return;

    mid = first + (count >> 1);
    scale = count * m_fStep;

    m_pPoints[mid].x = (m_pPoints[first].x + m_pPoints[last].x) * 0.5f +
                       m_fRoughness * scale * ASimJPHeightFieldGeneration::m_oRand.GetFloat2();
    m_pPoints[mid].y = (m_pPoints[first].y + m_pPoints[last].y) * 0.5f +
                       m_fRoughness * scale * ASimJPHeightFieldGeneration::m_oRand.GetFloat2();

    // keep the new point inside the river's bounds (each coordinate is written back on both paths)
    m_pPoints[mid].x = (m_pPoints[mid].x < m_fMinX) ? m_fMinX : m_pPoints[mid].x;
    m_pPoints[mid].y = (m_pPoints[mid].y < m_fMinY) ? m_fMinY : m_pPoints[mid].y;
    m_pPoints[mid].x = (m_fMaxX < m_pPoints[mid].x) ? m_fMaxX : m_pPoints[mid].x;
    m_pPoints[mid].y = (m_fMaxY < m_pPoints[mid].y) ? m_fMaxY : m_pPoints[mid].y;

    Split(first, mid);
    Split(mid, last);
}

int ASimJPRiverGeneration::GetNoOfPoints()
{
    return m_iNoOfPoints;
}

void ASimJPRiverGeneration::GetPoint(int index, float& x, float& y)
{
    x = m_pPoints[index].x;
    y = m_pPoints[index].y;
}

ASimJPRiverGeneration::~ASimJPRiverGeneration()
{
    delete[] m_pPoints;
}
