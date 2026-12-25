// AGameDialog: base class of the in-game dialogs.
#include "AGameDialog.h"
#include "TNewDelete.h"
#include "PGUIToggleButton.h"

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

bool __stdcall AGameDialog::OnFlipAction(AGameDialog* self, PGUIButton* sender, Toshi::TGUIActionEvent* event)
{
    self->SwitchSide();
    return true;
}

// Sets a toggle button field on or off (the widget is expected to be a toggle button)
void AGameDialog::SetToggleField(Toshi::TGUIWidget* widget, bool toggled)
{
    if (widget && !widget->IsA(PGUIToggleButton::m_sClass))
    {
        widget = 0;
    }
    static_cast<PGUIToggleButton*>(widget)->SetState(PGUIToggleButton::STATE_TOGGLED, toggled);
}
