// ADialogUpgradeField: a panel with the icon of the upgrade.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogUpgradeField.h"
#include "AGameDialog.h"
#include "PGUIDialog.h"
#include "PGUIPanel.h"
#include "AGUISystem.h"
#include "TGUIInterface.h"
#include "TGUITextureSection.h"
#include "TSystem.h"

ADialogUpgradeField::ADialogUpgradeField()
    : m_pPanel(0)
{
}

ADialogUpgradeField::ADialogUpgradeField(const char* name)
    : ADialogField(name, 0),
      m_pPanel(0)
{
}

ADialogUpgradeField::~ADialogUpgradeField()
{
    if (m_pPanel)
    {
        delete m_pPanel;
    }
}

void ADialogUpgradeField::Create(const Toshi::TPCString& name, Toshi::TGUITextureSection* icon)
{
    Toshi::TGUIInterface* gui = AGUISystem::GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    m_pPanel = new PGUIPanel;
    m_pPanel->SetStyle(gui->FindStyleInstance(pool->Get("tIcon")));
    m_pPanel->SetSizeMode(static_cast<Toshi::TGUIWidget::SizeMode>(1), static_cast<Toshi::TGUIWidget::SizeMode>(1));
    m_pPanel->SetParameter(0, icon);
    m_pPanel->SetEnabled(false);
    m_pPanel->SetVisible(true);
    m_oVarName = name;
}

void ADialogUpgradeField::Connect(AGameDialog* dialog)
{
    m_pDialog = dialog;
    Toshi::TGUIInterface* gui = AGUISystem::GetGUISystem()->GetGUIInterface();
    Toshi::TSystem::GetCStringPool();
    dialog->GetGUIDialog()->FindNamedChild("UpgradePanel")->AddWidget(m_pPanel, false);
}

void ADialogUpgradeField::UpdateImpl(const PPropertyValue& value, bool, bool)
{
    m_pPanel->SetEnabled(value.GetBoolean());
}
