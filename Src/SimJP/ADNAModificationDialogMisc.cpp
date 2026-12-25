// ADNAModificationDialog: small functions.
// The original calls the string destructors of this file out of line
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AApplication.h"
#include "ADNAManager.h"
#include "ADinoList.h"
#include "AParkManager.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "PGUISliderBar.h"
#include "PGUIDialog.h"
#include "TGUIScreen.h"
#include "ADialogClasses.h"

extern AApplication g_oTheApp;

bool ADNAModificationDialog::OnDeactivate()
{
    m_oFocusListener.Disconnect();
    return AFullScreenDialog::OnDeactivate();
}

bool ADNAModificationDialog::OnActivate()
{
    AFullScreenDialog::OnActivate();
    m_iSpecies = -1;
    m_pSpeciesInfo = 0;
    EnableSliders(false);
    SelectNextSpecies();
    UpdateSliders();
    m_pDescription->SetParameter(0, Toshi::TLString());
    m_oFocusListener.Connect(GetGUIDialog()->GetScreen()->GetFocusChangeEmitter(), this, OnFocusChange, 0);
    return true;
}

void ADNAModificationDialog::EnableSliders(bool enable)
{
    for (int i = 0; i < 6; i++)
    {
        m_pSliders[i]->SetEnabled(enable);
    }
    m_pSpeciesButton->SetEnabled(!enable);
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().SetAllowExit(!enable);
    if (enable == true)
    {
        m_pSliders[0]->RequestFocus();
    }
    else
    {
        m_pSpeciesButton->RequestFocus();
    }
    GetGUIDialog()->GetScreen()->GetInputContext()->UpdateStatusDisplay();
}

bool ADNAModificationDialog::SelectPrevSpecies()
{
    const ADinoList* dinoList = AParkManager::GetDNAManager()->GetDinoList();
    for (int i = m_iSpecies - 1; i >= 0; i--)
    {
        if (IsValidDinoType(i))
        {
            m_iSpecies = i;
            m_pSpeciesInfo = dinoList->GetDinoInfo(i);
            return true;
        }
    }
    return false;
}

bool ADNAModificationDialog::SelectNextSpecies()
{
    const ADinoList* dinoList = AParkManager::GetDNAManager()->GetDinoList();
    for (int i = m_iSpecies + 1; i < dinoList->GetNumDinoTypes(); i++)
    {
        if (IsValidDinoType(i))
        {
            m_iSpecies = i;
            m_pSpeciesInfo = dinoList->GetDinoInfo(i);
            return true;
        }
    }
    return false;
}
