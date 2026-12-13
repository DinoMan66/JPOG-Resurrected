// AGameDialog: base class of the in-game dialogs.
#include "AGameDialog.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AGameDialog)

bool AGameDialog::ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* map)
{
    return false;
}

bool AGameDialog::OnUpdate(float deltaTime)
{
    UpdateFields();
    return true;
}

void AGameDialog::ForceUpdateFields()
{
    UpdateFields();
}

int AGameDialog::GetVoice()
{
    return m_iVoice;
}

AGUIGameHUD::HUDComponents AGameDialog::GetHUDComponents() const
{
    return m_eHUDComponents;
}

AGUISystem::DialogLocation AGameDialog::GetLocation() const
{
    return m_eLocation;
}

PGUIDialog* AGameDialog::GetGUIDialog() const
{
    return m_pDialog;
}

void AGameDialog::SetHUDComponents(AGUIGameHUD::HUDComponents components)
{
    m_eHUDComponents = components;
}

void AGameDialog::SetLocation(AGUISystem::DialogLocation location)
{
    m_eLocation = location;
}

void AGameDialog::UpdateVoiceChoice()
{
    m_iVoice = ChooseVoice();
}

Toshi::TPCString AGameDialog::GetBackgroundPicture() const
{
    return m_oBackgroundPicture;
}

bool __stdcall AGameDialog::OnFlipAction(AGameDialog* self, PGUIButton* sender, Toshi::TGUIActionEvent* event)
{
    self->SwitchSide();
    return true;
}
