// AFossilHuntGroundSet: a group of fossil hunting grounds that are unlocked together.
#include "AFossilHuntGroundSet.h"
#include "AFossilHuntManager.h"
#include "AParkManager.h"
#include "ASaveData.h"
#include "TNewDelete.h"
#include "AFossilHuntGround.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AFossilHuntGroundSet)

void AFossilHuntGroundSet::Activate()
{
}

void AFossilHuntGroundSet::ForceStatusOpen()
{
    if (m_eStatus == (Status)1)
    {
        m_eStatus = (Status)2;
    }
    for (int i = 0; i < 10; i++)
    {
        m_aiStarRatingToUnlock[i] = 0;
    }
}

// The grounds are saved as their indices in the fossil hunt manager.
bool AFossilHuntGroundSet::Serialise(ASaveData& data)
{
    data.PutValue("Name", m_oName);
    data.PutValue("StarRatingToUnlock", m_aiStarRatingToUnlock, 10);
    data.PutValue("Status", m_eStatus);
    data.PutValue("NumGrounds", m_oHuntingGrounds.Count());
    AFossilHuntManager* fossilHuntManager = AParkManager::GetFossilHuntManager();
    for (int i = 0; i < m_oHuntingGrounds.Count(); i++)
        data.PutValue("Ground", fossilHuntManager->GetIndexForHuntingGround(m_oHuntingGrounds[i]));
    data.PutValue("ChosenNumber", m_iNumUnlocked);
    data.PutValue("MaxChosen", m_iMaxUnlocked);
    return true;
}

void AFossilHuntGroundSet::GiveInitialSite()
{
    OnUpdate(0.0f);
    if (m_eStatus != 2)
    {
        return;
    }
    int count = 0;
    while (count < 3 && m_apInitialGrounds[count])
    {
        count++;
    }
    if (count > 0)
    {
        int index = g_oTheApp.GetRootTask()->GetRandom().GetInt(count);
        m_apInitialGrounds[index]->UnlockGround();
        UserChosen(m_apInitialGrounds[index]);
    }
}

bool AFossilHuntGroundSet::Deserialise(ASaveData& data)
{
    unsigned short version = data.GetClassVersionMajor(m_sClass);
    data.GetValue("Name", m_oName);
    if (version == 1)
    {
        data.GetValue("StarRatingToUnlock", m_aiStarRatingToUnlock[0]);
    }
    else
    {
        data.GetValue("StarRatingToUnlock", m_aiStarRatingToUnlock, 10);
    }
    int status;
    data.GetValue("Status", status);
    m_eStatus = static_cast<Status>(status);
    int numGrounds = 0;
    data.GetValue("NumGrounds", numGrounds);
    AFossilHuntManager* fossilHuntManager = AParkManager::GetFossilHuntManager();
    for (int i = 0; i < numGrounds; i++)
    {
        int ground;
        data.GetValue("Ground", ground);
        m_oHuntingGrounds.Add(fossilHuntManager->GetHuntingGroundForIndex(ground));
    }
    if (version >= 2)
    {
        data.GetValue("ChosenNumber", m_iNumUnlocked);
        data.GetValue("MaxChosen", m_iMaxUnlocked);
    }
    return true;
}
