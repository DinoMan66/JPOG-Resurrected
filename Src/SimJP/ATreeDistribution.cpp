// ATreeDistribution: how trees are spread over an area.
#include "ATreeDistribution.h"
#include "TNewDelete.h"

unsigned short ATreeDistribution::GetNumberOfType2Points()
{
    return m_usNumType2Points;
}

unsigned short ATreeDistribution::GetNumberOfType1Points()
{
    return m_usNumType1Points;
}

ATreeDistribution::AType2Trees* ATreeDistribution::GetNextType2PointFromUISquare()
{
    if (m_usSquarePoint >= m_usNumSquarePoints)
        return 0;
    return &m_pType2Points[m_usSquarePoint++];
}

ATreeDistribution::AType1Trees* ATreeDistribution::GetNextType1PointFromUISquare()
{
    if (m_usSquarePoint >= m_usNumSquarePoints)
        return 0;
    return &m_pType1Points[m_usSquarePoint++];
}

// Reads the decimal number at the start of text.
short ATreeDistribution::ToInt(char* text)
{
    short value = *text - '0';
    while (text[1] >= '0' && text[1] <= '9')
    {
        value = value * 10 + text[1] - '0';
        text++;
    }
    return value;
}
