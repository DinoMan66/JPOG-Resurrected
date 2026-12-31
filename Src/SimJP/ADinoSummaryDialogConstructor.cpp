// ADinoSummaryDialog: construction.
#include "ADialogClasses.h"
#include "AGUISystem.h"
#include "PGUIDialog.h"
#include "PGUITableBox.h"
#include "TSystem.h"

ADinoSummaryDialog::ADinoSummaryDialog()
    : AGameDialog("ADinoSummaryDialog", static_cast<AGUISystem::DialogLocation>(2), static_cast<AGUIGameHUD::HUDComponents>(0x4604B)),
      m_unk70(0)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TSystem::GetLocale();
    m_pTable = static_cast<PGUITableBox*>(m_pDialog->FindNamedChild(pool->Get("Table")));
    m_oRowChangeListener.Connect(m_pTable->GetRowChangeEmitter(), this, OnRowChange, 0);
    m_oRowSelectListener.Connect(m_pTable->GetRowSelectEmitter(), this, OnRowSelect, 0);
    m_pGotoAction = AGUIInputContext::AddWidgetAction(m_pTable, 0x1000B, static_cast<AGUICommands::eSimJPCommandEnum>(0x92));
    m_pInfoAction = AGUIInputContext::AddWidgetAction(m_pTable, 0x1000A, static_cast<AGUICommands::eSimJPCommandEnum>(0x3D));
    m_pTable->SetHoverSelectMode(true);
    m_pTable->Initialise();
}
