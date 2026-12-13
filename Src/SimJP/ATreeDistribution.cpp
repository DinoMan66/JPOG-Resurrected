// ATreeDistribution: how trees are spread over an area.
#include "ATreeDistribution.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ATreeDistribution)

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
