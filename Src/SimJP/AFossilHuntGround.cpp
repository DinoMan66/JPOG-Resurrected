// AFossilHuntGround: a place where fossils can be dug up.
#include "AFossilHuntGround.h"
#include "ARootTask.h"
#include "ADinoInfo.h"
#include "ADinoList.h"
#include "ADNAManager.h"
#include "AParkManager.h"
#include "AApplication.h"
#include "TNewDelete.h"
#include "ASaveData.h"

extern int g_84f944;

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AFossilHuntGround)












void AFossilHuntGround::UndoUnlockGround()
{
    m_bUnlocked = false;
}

void AFossilHuntGround::DisableGround()
{
    m_bEnabled = false;
}

bool AFossilHuntGround::CanEnter() const
{
    return IsEnabled() && IsUnlocked();
}

void AFossilHuntGround::StartDeserialisation()
{
    g_84f944 = 0;
}

void AFossilHuntGround::UnlockGround()
{
    if (!m_bUnlocked)
    {
        m_bUnlocked = true;
        if (m_iMaterialLibary != 0x1A)
        {
            g_oTheApp.GetRootTask()->LoadMaterialLibrary(m_iMaterialLibary);
        }
        ADNAManager* dnaManager = AParkManager::GetDNAManager();
        int count = m_aChosenDinos.Count();
        for (int i = 0; i < count; i++)
        {
            ADinoInfo* info = const_cast<ADinoInfo*>(dnaManager->GetDinoList()->GetDinoInfo(m_aChosenDinos[i]));
            info->PutInSelectedSet();
            info->SetExposed();
            info->PreCacheModel();
        }
    }
}

bool AFossilHuntGround::Serialise(ASaveData& data)
{
    data.PutValue("Title", m_oTitle);
    data.PutValue("Position", m_oPosition);
    data.PutValue("Name", m_oName);
    data.PutValue("TextureName", m_oTextureName);
    data.PutValue("Period", static_cast<int>(m_ePeriod));
    data.PutValue("Location", static_cast<int>(m_eLocation));
    data.PutValue("Description", m_oDescription.GetIdentifierString());
    data.PutValue("Enabled", m_bEnabled);
    data.PutValue("LinkedToSet", m_bLinkedToGroundSet);
    data.PutValue("Unlocked", m_bUnlocked);
    data.PutValue("UnlockCost", m_iUnlockCost);
    data.PutValue("MaterialLibary", m_iMaterialLibary);
    data.PutValue("MaterialLibaryName", m_unk84);
    data.StartSubSection("SimpleArray");
    int count = m_aChosenDinos.Count();
    data.PutValue("ArrayLength", count);
    for (int i = 0; i < count; i++)
    {
        data.PutValue("Node", m_aChosenDinos[i]);
    }
    data.EndSubSection("SimpleArray");
    data.PutValue("NumDigSites", m_oDigSites.Count());
    for (Toshi::TNodeList<AFossilHuntRegion>::Iterator it = m_oDigSites.Begin(); it != m_oDigSites.End(); ++it)
    {
        data.f594a70(it.Get());
    }
    return true;
}
