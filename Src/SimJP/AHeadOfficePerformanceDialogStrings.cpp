// AHeadOfficePerformanceDialog: texts.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AHeadOfficePerformanceDialog.h"
#include "TSystem.h"
#include "AParkManager.h"
#include "AParkInfo.h"
#include "AHeadOfficePerformanceData.h"

void AHeadOfficePerformanceDialog::UpdateSummaryType()
{
    Toshi::TSystem::GetLocale();
    m_unk6C->SetParameter(0, AParkManager::GetParkInfo()->m_pPerformanceData->GetCurrentMessage());
}
