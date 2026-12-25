// AFossilHuntGround: a place where fossils can be dug up.
#include "AFossilHuntGround.h"
#include "ARootTask.h"
#include "ADinoInfo.h"
#include "ADinoList.h"
#include "ADNAManager.h"
#include "AParkManager.h"
#include "AApplication.h"
#include "TNewDelete.h"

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
