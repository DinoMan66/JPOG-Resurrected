// AMessagePopup: a popup that asks the player to choose a command. Base classes are not declared yet, so the
// leading padding also covers their members.
#include "AMessagePopup.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AMessagePopup)

AGUICommands::eSimJPCommandEnum AMessagePopup::GetCommand()
{
    return m_eCommand;
}

void AMessagePopup::ClearSelection()
{
    m_eCommand = static_cast<AGUICommands::eSimJPCommandEnum>(-1);
}

bool AMessagePopup::WasCommandSelected()
{
    return m_eCommand != -1;
}

bool AMessagePopup::IsShowButtonIcons() const
{
    return m_bShowButtonIcons;
}

void AMessagePopup::SetShowButtonIcons(bool show)
{
    m_bShowButtonIcons = show;
}

void AMessagePopup::UpdateFields()
{
}

bool AMessagePopup::OnUpdate(float deltaTime)
{
    return AGameDialog::OnUpdate(deltaTime);
}

bool AMessagePopup::OnDeactivate()
{
    m_eCommand = (AGUICommands::eSimJPCommandEnum)-1;
    return AGameDialog::OnDeactivate();
}
