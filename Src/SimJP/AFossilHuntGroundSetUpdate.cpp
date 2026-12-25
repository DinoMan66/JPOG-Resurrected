// AFossilHuntGroundSet: unlocking the next ground of the set when the park rating is high enough.
#include "AFossilHuntGroundSet.h"
#include "AFossilHuntGround.h"
#include "AFossilHuntManager.h"
#include "AParkEventSystem.h"
#include "AParkInfo.h"
#include "AParkManager.h"

bool AFossilHuntGroundSet::OnUpdate(float deltaTime)
{
    if (m_eStatus == 1)
    {
        int rating = AParkManager::GetParkInfo()->GetCurrent10Rating();
        if (m_aiStarRatingToUnlock[m_iNumUnlocked] * 2 <= rating)
        {
            m_eStatus = static_cast<Status>(2);
            if (rating > 0)
            {
                AParkManager::GetParkEventSystem()->AddEvent(0x68, false, 0, 0.0f);
            }
        }
        else if (m_iNumUnlocked == 1 && AParkManager::GetFossilHuntManager()->AreAllUnlockedSitesExhausted())
        {
            m_eStatus = static_cast<Status>(2);
            AParkManager::GetParkEventSystem()->AddEvent(0x69, false, 0, 0.0f);
        }
    }
    return true;
}

bool AFossilHuntGroundSet::IsGroundInSet(AFossilHuntGround* ground) const
{
    for (int i = 0; i < m_oHuntingGrounds.Count(); i++)
    {
        if (m_oHuntingGrounds[i] == ground)
        {
            return true;
        }
    }
    return false;
}

void AFossilHuntGroundSet::UserChosen(AFossilHuntGround* ground)
{
    m_iNumUnlocked++;
    if (m_iNumUnlocked < m_iMaxUnlocked)
    {
        m_eStatus = static_cast<Status>(1);
    }
    else
    {
        int count = m_oHuntingGrounds.Count();
        for (int i = 0; i < count; i++)
        {
            AFossilHuntGround* other = m_oHuntingGrounds[i];
            if (other != ground && !other->IsUnlocked())
            {
                other->DisableGround();
            }
        }
        m_eStatus = static_cast<Status>(3);
    }
}
