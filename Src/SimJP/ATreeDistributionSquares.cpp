// ATreeDistribution: the trees of a region, square by square.
#include "ATreeDistribution.h"

ATreeDistribution::AType1Trees* ATreeDistribution::GetNextType1PointInRegion()
{
    if (m_usSquarePoint >= m_usNumSquarePoints)
    {
        m_ucSquareX++;
        if (m_ucSquareX > m_ucMaxX)
        {
            m_ucSquareY++;
            m_ucSquareX = m_ucMinX;
        }
        if (m_ucSquareY > m_ucMaxY)
        {
            return 0;
        }
        ASquare* square = m_pType1Squares + (m_ucSquareX & m_usSquareMask) + (m_ucSquareY & m_usSquareMask) * m_usNumSquares;
        m_usSquarePoint = square->m_usFirstPoint;
        m_usNumSquarePoints = m_usSquarePoint + square->m_usNumPoints;
    }
    return &m_pType1Points[m_usSquarePoint++];
}

ATreeDistribution::AType2Trees* ATreeDistribution::GetNextType2PointInRegion()
{
    if (m_usSquarePoint >= m_usNumSquarePoints)
    {
        m_ucSquareX++;
        if (m_ucSquareX > m_ucMaxX)
        {
            m_ucSquareY++;
            m_ucSquareX = m_ucMinX;
        }
        if (m_ucSquareY > m_ucMaxY)
        {
            return 0;
        }
        ASquare* square = m_pType2Squares + (m_ucSquareX & m_usSquareMask) + (m_ucSquareY & m_usSquareMask) * m_usNumSquares;
        m_usSquarePoint = square->m_usFirstPoint;
        m_usNumSquarePoints = m_usSquarePoint + square->m_usNumPoints;
    }
    return &m_pType2Points[m_usSquarePoint++];
}

void ATreeDistribution::SwapType1Tree(int first, int second)
{
    AType1Trees point = m_pType1Points[first];
    m_pType1Points[first] = m_pType1Points[second];
    m_pType1Points[second] = point;
}

void ATreeDistribution::SwapType2Tree(int first, int second)
{
    AType2Trees tree;
    tree = m_pType2Points[first];
    m_pType2Points[first] = m_pType2Points[second];
    m_pType2Points[second] = tree;
}
