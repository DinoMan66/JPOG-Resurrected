// ADialogCommandField: the field follows its button.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogCommandField.h"
#include "AGameDialog.h"
#include "PGUIDialog.h"
#include "PGUIButton.h"

ADialogCommandField::ADialogCommandField()
    : m_pButton(0)
{
}

ADialogCommandField::ADialogCommandField(const char* name)
    : ADialogField(name, 0),
      m_pButton(0)
{
}

ADialogCommandField::~ADialogCommandField()
{
}

void ADialogCommandField::Connect(AGameDialog* dialog)
{
    m_pDialog = dialog;
    m_pButton = static_cast<PGUIButton*>(dialog->GetGUIDialog()->FindNamedChild(GetGUIName()));
    m_oActionListener.Connect(&m_pButton->m_oActionEmitter, this, OnActionEvent, 0);
}

void ADialogCommandField::Update(AUnit*)
{
    bool visible = true;
    bool enabled = true;
    m_pDialog->CanModifyField(*this, visible, enabled);
    m_pButton->SetEnabled(visible);
}

bool ADialogCommandField::OnActionEvent(ADialogCommandField* field, PGUIButton*, Toshi::TGUIActionEvent*)
{
    field->m_pDialog->OnCommandField(*field);
    return true;
}
