// ADinopediaState: the pages of the dinopedia.
#include "ADinopediaState.h"
#include "ADinopediaMainDialog.h"
#include "ADinopediaSizeDialog.h"
#include "AParkManager.h"
#include "ASoundManager.h"

extern AApplication g_oTheApp;

ADinopediaState::ADinopediaState()
    : AModalDialogState(&ADinopediaMainDialog::m_sClass), m_iPage(0)
{
    if (s_oContextPages.Count() == 0)
    {
        CreateContextPages();
    }
}

ADinopediaState::ADinopediaState(const Toshi::TClass* dialogClass)
    : AModalDialogState(dialogClass), m_iPage(0)
{
    if (s_oContextPages.Count() == 0)
    {
        CreateContextPages();
    }
}

bool ADinopediaState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    if (AModalDialogState::ProcessCommand(command, widget) == true)
    {
        return true;
    }
    AGUISystem::GetGUISystem();
    ADinopediaDialog* dialog = static_cast<ADinopediaDialog*>(m_pDialog);
    switch (command)
    {
        case 0xD:
        {
            ARootState* state = this;
            while (state->IsExactly(ADinopediaState::m_sClass))
            {
                state = state->GetParent();
            }
            state->TransferControl(new ADinopediaState(&ADinopediaMainDialog::m_sClass));
            break;
        }
        case 0xE:
            dialog->NextPage();
            SetHUDCommands(-1);
            break;
        case 0x1B:
        case 0x20:
            dialog->HandleDown();
            break;
        case 0x1C:
        case 0x1F:
            dialog->HandleUp();
            break;
        case 0x21:
            dialog->HandleLeft();
            break;
        case 0x22:
            dialog->HandleRight();
            break;
    }
    return false;
}

void ADinopediaState::OnInsertion()
{
    AParkManager::SafePause(true);
    ASoundManager::Pause(true);
    AModalDialogState::OnInsertion();
    if (m_pDialog->IsA(ADinopediaSizeDialog::m_sClass) == true)
    {
        m_oHUDState.SetBackgroundMatLib("Data/Matlibs/bkg_dinosize.tml");
    }
    else
    {
        m_oHUDState.SetBackgroundMatLib("Data/Matlibs/bkg_dinoped.tml");
    }
    if (g_oTheApp.GetRootTask()->IsLoadedMaterialLibrary(2))
    {
        m_unk50 = true;
        g_oTheApp.GetRootTask()->UnloadMaterialLibrary(2);
    }
    else
    {
        m_unk50 = false;
    }
    g_oTheApp.GetRootTask()->LoadMaterialLibrary(4);
}

void ADinopediaState::SetHUDCommands(int type)
{
    int firstCommand = 6;
    int lastCommand = 0xD;
    if (type == -1)
    {
        type = static_cast<ADinopediaDialog*>(m_pDialog)->GetType();
    }
    switch (type)
    {
    case 3:
        firstCommand = 5;
        lastCommand = 0xD;
        break;
    case 4:
        firstCommand = 5;
        lastCommand = 0xD;
        break;
    case 1:
        firstCommand = 6;
        lastCommand = 0;
        break;
    }
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(firstCommand), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                   static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(lastCommand));
}
