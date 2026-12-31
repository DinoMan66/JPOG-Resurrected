// The performance and objectives dialogs of the head office: construction.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "AGUISystem.h"
#include "AHeadOfficePerformanceDialog.h"
#include "PGUIDialog.h"
#include "PGUITableBox.h"
#include "TGUIInterface.h"
#include "TSystem.h"

AHeadOfficePerformanceDialog::AHeadOfficePerformanceDialog()
    : AFullScreenDialog("AHeadOfficePerformanceDialog")
{
    m_oBackgroundPicture = Toshi::TSystem::GetCStringPool()->Get("Data/Matlibs/bkg_boardrm.tml");
    Toshi::TSystem::GetCStringPool();
    AGUISystem::GetGUISystem()->GetGUIInterface();
    static Toshi::TLString s_sMoneyFormat = Toshi::TSystem::GetLocale()->Get("FieldFormat_Money");
    static Toshi::TLString s_sNumberFormat = Toshi::TSystem::GetLocale()->Get("FieldFormat_Number");
    m_unk6C = m_pDialog->FindNamedChild("ReportSummary");
    m_pReportHeading = m_pDialog->FindNamedChild("ReportDateName");
    m_pPagePanel = m_pDialog->FindNamedChild("PagePanel");
    m_pDialog->Layout(-1, -1);
    m_pDialog->Pack();
    m_iShownQuarter = -1;
}

AHeadOfficeObjectivesDialog::AHeadOfficeObjectivesDialog()
    : AFullScreenDialog("AHeadOfficeObjectivesDialog")
{
    m_oBackgroundPicture = Toshi::TSystem::GetCStringPool()->Get("Data/Matlibs/bkg_boardrm.tml");
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    m_pTable = static_cast<PGUITableBox*>(m_pDialog->FindNamedChild(pool->Get("Table")));
    m_pTable->Initialise();
    m_pTable->SetSelectionMode(static_cast<PGUITableBox::SelectionMode>(0));
    Toshi::TGUIInterface* gui = AGUISystem::GetGUISystem()->GetGUIInterface();
    m_pCompleteTexture = gui->FindTextureSection(pool->Get("TickYes"));
    m_pIncompleteTexture = gui->FindTextureSection(pool->Get("TickNothing"));
    m_oRowChangeListener.Connect(m_pTable->GetRowChangeEmitter(), this, OnRowChange, 0);
}
