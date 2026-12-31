// ATutorialPopup: the panel that says how a mission or an exercise ended.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "AMissionController.h"
#include "PGUIDialog.h"
#include "PPropertyValue.h"
#include "TSystem.h"

void ATutorialPopup::SetVictoryPanelEnabled(const bool& enabled, const bool& victory)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TGUIWidget* panel = m_pDialog->FindNamedChild(pool->Get("VictoryPanel"));
    if (panel)
    {
        panel->SetVisible(enabled);
        Toshi::TGUIWidget* label = m_pDialog->FindNamedChild(pool->Get("VictoryLabel"));
        AMissionController* missions = AMissionController::GetInstance();
        if (victory == true)
        {
            if (missions->IsMissionAction(-1) == true)
            {
                label->SetParameter(0, PPropertyValue(Toshi::TSystem::GetLocale()->Get("Mission_Victory_H")));
            }
            else
            {
                label->SetParameter(0, PPropertyValue(Toshi::TSystem::GetLocale()->Get("Mission_Exercise_Completed")));
            }
        }
        else
        {
            if (missions->IsMissionAction(-1) == true)
            {
                label->SetParameter(0, PPropertyValue(Toshi::TSystem::GetLocale()->Get("Mission_Failure_H")));
            }
            else
            {
                label->SetParameter(0, PPropertyValue(Toshi::TSystem::GetLocale()->Get("Mission_Exercise_Failed")));
            }
        }
    }
    m_pDialog->Pack();
    m_pDialog->Layout(-1, -1);
}
