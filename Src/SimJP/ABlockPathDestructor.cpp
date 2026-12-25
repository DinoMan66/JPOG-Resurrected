// ABlockPath: the constructor and the destructor, called by those of the derived classes.
#include "ABlockPath.h"
#include "TNewDelete.h"

ABlockPath::~ABlockPath()
{
    m_oOpenList.DeleteAll();
    m_oClosedList.DeleteAll();
}

ABlockPath::ABlockPath()
    : m_unk04(0.0f, 0.0f), m_oGoal(0.0f, 0.0f), m_pCurrent(0), m_pStart(0), m_bAllow45DegreeTurns(false), m_bNoIntersections(false)
{
    sm_uiBlockSize = sm_uiRoadBlockSize;
}
