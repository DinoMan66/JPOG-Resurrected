// AHeadOfficePerformanceDialog: keeping the report up to date.
#include "AHeadOfficePerformanceDialog.h"
#include "AParkManager.h"
#include "AParkStatistics.h"

bool AHeadOfficePerformanceDialog::OnDeactivate()
{
    m_oFocusListener.Disconnect();
    return AFullScreenDialog::OnDeactivate();
}

bool AHeadOfficePerformanceDialog::OnUpdate(float deltaTime)
{
    int quarter = AParkManager::GetParkStats()->m_iQuartersCount;
    if (quarter != m_iShownQuarter)
    {
        m_iShownQuarter = quarter;
        RefreshReport();
    }
    return AGameDialog::OnUpdate(deltaTime);
}
