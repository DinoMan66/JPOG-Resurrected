// AHeadOfficePerformanceDialog: the head office performance page.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AHeadOfficePerformanceDialog.h"
#include "TSystem.h"
#include "AParkEventSystem.h"
#include "PPropertyValue.h"
#include "TGUITextureSection.h"
#include "TGUIInterface.h"
#include "TGUIScreen.h"
#include "TGUIStyle.h"
#include "PGUIDialog.h"
#include "AGUISystem.h"
#include "AHeadOfficePerformanceData.h"
#include "AParkInfo.h"
#include "AParkManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AHeadOfficePerformanceDialog)

void AHeadOfficePerformanceDialog::SetPanel(int panel)
{
}

void AHeadOfficePerformanceDialog::UpdateFields()
{
}

bool __stdcall AHeadOfficePerformanceDialog::OnFocusChange(AHeadOfficePerformanceDialog*, Toshi::TGUIScreen*, Toshi::TGUIFocusChangeEvent*)
{
    return true;
}

bool AHeadOfficePerformanceDialog::OnActivate()
{
    AHeadOfficePerformanceData* performance = AParkManager::GetParkInfo()->m_pPerformanceData;
    int faceParameter = m_pDialog->GetStyle()->FindParameter(Toshi::TSystem::GetCStringPool()->Get("FACE"));
    if (faceParameter >= 0)
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        Toshi::TPCString faceName;
        if (performance->m_eFaceType == 0)
        {
            faceName = pool->Get("facebuttonHammond");
        }
        else
        {
            faceName = pool->Get("facebuttonLudlow");
        }
        Toshi::TGUITextureSection* face = AGUISystem::GetGUISystem()->GetGUIInterface()->FindTextureSection(faceName);
        PPropertyValue value;
        value.SetTObject(face);
        m_pDialog->SetParameter(faceParameter, value);
    }
    UpdateVoiceChoice();
    bool activated = AFullScreenDialog::OnActivate();
    m_oFocusListener.Connect(m_pDialog->GetScreen()->GetFocusChangeEmitter(), this, OnFocusChange, 0);
    SetPanel(0);
    if (m_iShownQuarter == -1)
    {
        m_iShownQuarter = 0;
    }
    RefreshReport();
    AParkEventSystem::GetParkEventSystem()->AddEvent(0x93, false, 0, 0.0f);
    return activated;
}
