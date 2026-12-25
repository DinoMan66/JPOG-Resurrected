// ADinopediaSpeciesListDialog: the dinopedia page that lists the species.
#include "ADinopediaSpeciesListDialog.h"
#include "TNewDelete.h"
#include "AGUISystem.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ADinopediaState.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADinopediaSpeciesListDialog)

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaSpeciesListDialog::GetType() const
{
    return DINOPEDIA_TYPE_5;
}

void ADinopediaSpeciesListDialog::SetCurrentNotes(int species)
{
    s_iCurNotes = species;
}

void ADinopediaSpeciesListDialog::UnloadNotes()
{
}

int ADinopediaSpeciesListDialog::s_iCurNotes;

Toshi::TClass const& ADinopediaSpeciesListDialog::GetNextDialog() const
{
    return ADinopediaDialog::GetNextDialog();
}

const ADinopediaSpeciesListDialog::ADinoNotes& ADinopediaSpeciesListDialog::GetCurrentNotes()
{
    return s_aDinoNotes[s_iCurNotes];
}

Toshi::TGUITextureSection* ADinopediaSpeciesListDialog::GetCurrentTexture()
{
    return s_aDinoTextures[s_iCurNotes];
}

void ADinopediaSpeciesListDialog::HandleUp()
{
    m_bUnk128 = 0;
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetContextCommands(
        static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0),
        static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0xD));
}

// The notes are shared by every species list; the first user loads them.
void __stdcall ADinopediaSpeciesListDialog::LoadNotes()
{
    if (s_iLoadCount++ == 0)
    {
        LoadDinoNotes("Data/GUI/Dinoped.ini");
    }
}

bool __stdcall ADinopediaSpeciesListDialog::OnMoreAction(ADinopediaSpeciesListDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event)
{
    ARootStateController* controller = g_oTheApp.GetRootTask()->GetRootStateController();
    controller->TransferControl(new ADinopediaState(&dialog->GetNextDialog()));
    return true;
}
