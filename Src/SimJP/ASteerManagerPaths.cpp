// ASteerManager: the path elements, the passable cells and the random points.
#include "ASteerManager.h"
#include "TMath.h"
#include "TNewDelete.h"

ASteerManager::ASteerManager()
    : m_unkCC(0)
{
    for (int i = 0; i < 2; i++)
    {
        m_unkBC[i] = 1;
        m_unkC4[i] = 30;
        m_apucPassability[i] = 0;
        m_unk10C[i] = 0;
    }
    m_puiVisited = 0;
}

bool ASteerManager::IsPassable(Toshi::TVector2& position, unsigned int layer)
{
    int x = Toshi::TMath::FloorToInt(position.x * m_fOOLandScale);
    int z = Toshi::TMath::FloorToInt(position.y * m_fOOLandScale);
    if (!IsInsideMap(x, z))
    {
        return false;
    }
    if (m_apucPassability[layer][z * m_iPassabilityWidth + x] >= 0xFB)
    {
        return false;
    }
    return true;
}

bool ASteerManager::IsPassable(int x, int z, unsigned int layer)
{
    if (!IsInsideMap(x, z))
    {
        return false;
    }
    if (m_apucPassability[layer][z * m_iPassabilityWidth + x] >= 0xFB)
    {
        return false;
    }
    return true;
}

bool ASteerManager::IsPassable(int x, int z, unsigned int layer, unsigned char limit)
{
    if (!IsInsideMap(x, z))
    {
        return false;
    }
    return limit > m_apucPassability[layer][z * m_iPassabilityWidth + x] ? true : false;
}

bool ASteerManager::GetRandomPoint(Toshi::TVector2& point, unsigned int layer, bool other)
{
    int start = m_oRandom.GetInt(899);
    int cell = start;
    if (!other)
    {
        while (m_aaiNumPoints[0][layer][cell] == 0)
        {
            cell++;
            if (cell == 900)
            {
                cell = 0;
            }
            if (cell == start)
            {
                return false;
            }
        }
        int index = m_oRandom.GetInt(m_aaiNumPoints[0][layer][cell] - 1);
        point = m_aaPoints[0][layer][cell + index];
    }
    else
    {
        while (m_aaiNumPoints[1][layer][cell] == 0)
        {
            cell++;
            if (cell == 900)
            {
                cell = 0;
            }
            if (cell == start)
            {
                return false;
            }
        }
        int index = m_oRandom.GetInt(m_aaiNumPoints[1][layer][cell] - 1);
        point = m_aaPoints[1][layer][cell + index];
    }
    return true;
}

APathElement* ASteerManager::GetPathElement()
{
    APathElement* element = m_oFreeElements.RemoveHead();
    if (element)
    {
        element->m_unk18 = 0;
    }
    return element;
}

APathElement* ASteerManager::PopPathElement()
{
    return m_oPathElements.RemoveHead();
}

void ASteerManager::AStarCloseAnOpenElement(APathElement* element)
{
    m_oClosedElements.InsertHead(element);
}

void ASteerManager::FreePath()
{
    m_oFreeElements.Append(m_oPathElements);
    m_oFreeElements.Append(m_oClosedElements);
}

void ASteerManager::DiscardPath(Toshi::TNodeList<APathElement>* path)
{
    m_oFreeElements.Append(*path);
}
