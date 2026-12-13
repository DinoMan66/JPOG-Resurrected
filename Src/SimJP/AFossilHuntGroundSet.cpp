// AFossilHuntGroundSet: a group of fossil hunting grounds that are unlocked together.
#include "AFossilHuntGroundSet.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AFossilHuntGroundSet)

int AFossilHuntGroundSet::GetMaxUnlocked()
{
    return m_iMaxUnlocked;
}

int AFossilHuntGroundSet::GetNumUnlocked()
{
    return m_iNumUnlocked;
}

AFossilHuntGroundSet::Status AFossilHuntGroundSet::GetStatus() const
{
    return m_eStatus;
}

Toshi::TArray<AFossilHuntGround*>& AFossilHuntGroundSet::GetHuntingGrounds()
{
    return m_oHuntingGrounds;
}

void AFossilHuntGroundSet::Activate()
{
}

Toshi::TPCString AFossilHuntGroundSet::GetName() const
{
    return m_oName;
}

void AFossilHuntGroundSet::ForceStatusOpen()
{
    if (m_eStatus == (Status)1)
    {
        m_eStatus = (Status)2;
        for (int i = 0; i < 10; i++)
        {
            m_unk14[i] = 0;
        }
    }
}
