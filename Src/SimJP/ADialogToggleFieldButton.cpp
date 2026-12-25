// ADialogToggleField: the field follows its button.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogToggleField.h"
#include "AGameDialog.h"
#include "PGUIDialog.h"
#include "PGUIToggleButton.h"

ADialogToggleField::ADialogToggleField()
    : m_pButton(0)
{
}

ADialogToggleField::ADialogToggleField(const char* name)
    : ADialogField(name, 0),
      m_pButton(0)
{
}

ADialogToggleField::~ADialogToggleField()
{
}

void ADialogToggleField::Connect(AGameDialog* dialog)
{
    m_pDialog = dialog;
    m_pButton = static_cast<PGUIButton*>(dialog->GetGUIDialog()->FindNamedChild(GetGUIName()));
    m_oActionListener.Connect(&m_pButton->m_oActionEmitter, this, OnActionEvent, 0);
}

bool ADialogToggleField::OnActionEvent(ADialogToggleField* field, PGUIButton* button, Toshi::TGUIActionEvent*)
{
    bool isToggled = button->IsState(PGUIToggleButton::STATE_TOGGLED);
    PPropertyValue value;
    value.SetBoolean(isToggled);
    field->m_pDialog->OnChangeField(*field, value);
    return true;
}

void ADialogToggleField::UpdateImpl(const PPropertyValue& value, bool, bool)
{
    PGUIToggleButton* button = static_cast<PGUIToggleButton*>(m_pButton);
    button->SetToggled(value.GetBoolean());
}
