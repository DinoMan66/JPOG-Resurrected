// AHeadOfficePerformanceDialog: the report of a quarter.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AHeadOfficePerformanceDialog.h"
#include "ALocale.h"

AHeadOfficePerformanceDialog::~AHeadOfficePerformanceDialog()
{
    m_unk6C->SetParameter(0, Toshi::TLString());
    m_pReportHeading->SetParameter(0, Toshi::TLString());
}

void AHeadOfficePerformanceDialog::RefreshReport()
{
    Toshi::TSystem::GetLocale();
    m_pReportHeading->SetParameter(0, ALocale::FormatTags(0x2062, PPropertyValue(m_iShownQuarter)));
    UpdateSummaryType();
    AGameDialog::UpdateFields();
}
