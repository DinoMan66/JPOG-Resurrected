// ATreeDistribution: starting a search and clearing the trees.
#include "ATreeDistribution.h"
#include <string.h>
#include "TNewDelete.h"

ATreeDistribution::~ATreeDistribution()
{
    Destroy();
}

ATreeDistribution::AType1Trees* ATreeDistribution::GetType1PointInRegion(unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2)
{
    m_ucMinX = x1 >> m_usSquareShift;
    m_ucMinY = y1 >> m_usSquareShift;
    m_ucMaxX = x2 >> m_usSquareShift;
    m_ucMaxY = y2 >> m_usSquareShift;
    m_ucSquareX = m_ucMinX;
    m_ucSquareY = m_ucMinY;
    ASquare* square = &m_pType1Squares[(m_ucSquareX & m_usSquareMask) + (m_ucSquareY & m_usSquareMask) * m_usNumSquares];
    m_usSquarePoint = square->m_usFirstPoint;
    m_usNumSquarePoints = m_usSquarePoint + square->m_usNumPoints;
    return GetNextType1PointInRegion();
}

ATreeDistribution::AType2Trees* ATreeDistribution::GetType2PointInRegion(unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2)
{
    m_ucMinX = x1 >> m_usSquareShift;
    m_ucMinY = y1 >> m_usSquareShift;
    m_ucMaxX = x2 >> m_usSquareShift;
    m_ucMaxY = y2 >> m_usSquareShift;
    m_ucSquareX = m_ucMinX;
    m_ucSquareY = m_ucMinY;
    ASquare* square = &m_pType2Squares[(m_ucSquareX & m_usSquareMask) + (m_ucSquareY & m_usSquareMask) * m_usNumSquares];
    m_usSquarePoint = square->m_usFirstPoint;
    m_usNumSquarePoints = m_usSquarePoint + square->m_usNumPoints;
    return GetNextType2PointInRegion();
}

ATreeDistribution::AType1Trees* ATreeDistribution::GetType1PointFromUISquare(unsigned int x, unsigned int y)
{
    m_ucSquareX = x;
    m_ucSquareY = y;
    ASquare* square = &m_pType1Squares[(m_ucSquareX & m_usSquareMask) + (m_ucSquareY & m_usSquareMask) * m_usNumSquares];
    m_usSquarePoint = square->m_usFirstPoint;
    m_usNumSquarePoints = m_usSquarePoint + square->m_usNumPoints;
    return GetNextType1PointFromUISquare();
}

ATreeDistribution::AType2Trees* ATreeDistribution::GetType2PointFromUISquare(unsigned int x, unsigned int y)
{
    m_ucSquareX = x;
    m_ucSquareY = y;
    ASquare* square = &m_pType2Squares[(m_ucSquareX & m_usSquareMask) + (m_ucSquareY & m_usSquareMask) * m_usNumSquares];
    m_usSquarePoint = square->m_usFirstPoint;
    m_usNumSquarePoints = m_usSquarePoint + square->m_usNumPoints;
    return GetNextType2PointFromUISquare();
}

void ATreeDistribution::SkipLine()
{
    m_pText = strchr(m_pText, '\n') + 1;
    while (*m_pText == ' ' || *m_pText == '\t' || *m_pText == '\r')
    {
        m_pText++;
    }
}

void ATreeDistribution::SkipRead(char*& text)
{
    while (*text != '\n' && *text != ' ')
    {
        text++;
    }
    text++;
}
