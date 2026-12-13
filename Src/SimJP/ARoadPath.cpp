// ARoadPath: a path along the road points.
#include "ARoadPath.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ARoadPath)

const ARoadPoint* ARoadPath::GetLastRoadPoint()
{
    return m_pLastNode->m_pRoadPoint;
}

const ARoadPoint* ARoadPath::GetCurrentRoadPoint()
{
    return m_pCurrentNode->m_pRoadPoint;
}

void ARoadPath::DrawPath(const Toshi::TVector3& position)
{
}

bool ARoadPath::IsLast() const
{
    return m_iUnk10 == 1;
}
