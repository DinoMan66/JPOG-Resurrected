// AFlock: the units leave a flock that goes away.
#include "AFlock.h"
#include "AActiveUnit.h"
#include "TNewDelete.h"

AFlock::~AFlock()
{
    while (m_oFlockUnits.Count() > 0)
    {
        if (m_oFlockUnits.Head()->GetProxy() && m_oFlockUnits.Head()->GetProxy()->m_pUnit)
        {
            static_cast<AActiveUnit*>(m_oFlockUnits.Head()->GetProxy()->m_pUnit)->SetFlock(0);
        }
        delete m_oFlockUnits.RemoveHead();
    }
}
