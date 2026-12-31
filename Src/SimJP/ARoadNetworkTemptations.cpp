// ARoadNetwork: spreading the temptations of the buildings along the roads.
#include "ARoadNetwork.h"
#include "ADebugProfile.h"
#include "ARoadPoint.h"

// Goes over the points of the grid from where it stopped the last time, until nothing changes any more
// or until more than maxPoints points have been worked out.
void ARoadNetwork::ProcessUnknowns(int maxPoints)
{
    int count = 0;
    static ADebugProfile s_oProfile;
    bool changed;
    do
    {
        int startSquare = m_iCurrentSquare;
        bool started = false;
        changed = false;
        while (startSquare != m_iCurrentSquare || !started)
        {
            started = true;
            bool newSquare = m_pCurrentPoint == 0 ? true : false;
            if (newSquare)
            {
                m_pCurrentPoint = m_pGrid[m_iCurrentSquare].Begin();
            }
            while (m_pCurrentPoint != m_pGrid[m_iCurrentSquare].End())
            {
                ARoadPoint* point = m_pCurrentPoint;
                if (point != 0)
                {
                    m_pCurrentPoint = point->Next();
                }
                if (point->IsTemptatationChanged() == true)
                {
                    changed = true;
                    point->ProcessTemptations();
                    if (++count > maxPoints)
                    {
                        return;
                    }
                }
            }
            m_pCurrentPoint = 0;
            if (++m_iCurrentSquare >= static_cast<int>(m_uiGridSize * m_uiGridSize))
            {
                m_iCurrentSquare = 0;
            }
        }
    } while (changed);
}
