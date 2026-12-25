// AParkManager: only one of the three warnings is up at a time.
#include "AParkManager.h"
#include "AParkInfo.h"
#include "ARegisteredClasses.h"
#include "AVisitorInterface.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AGameController.h"

void AParkManager::TriggerFenceBreakPopup()
{
    m_pDinoRampagePopup->ForceStopTrigger();
    m_pTornadoPopup->ForceStopTrigger();
    m_pFenceBreakPopup->Trigger();
    GetParkInfo()->ChangeSecurity(-0.1f);
}

void AParkManager::TriggerDinoRampagePopup()
{
    m_pFenceBreakPopup->ForceStopTrigger();
    m_pTornadoPopup->ForceStopTrigger();
    m_pDinoRampagePopup->Trigger();
    GetParkInfo()->ChangeSecurity(-0.15f);
}

void AParkManager::TriggerTornadoPopup()
{
    m_pDinoRampagePopup->ForceStopTrigger();
    m_pFenceBreakPopup->ForceStopTrigger();
    m_pTornadoPopup->Trigger();
}

void AParkManager::CreateInitialVisitors()
{
    g_oApplication.GetRootTask()->GetGameController()->GetParkManager();
    AVisitorInterface::SpawnNewVisitor(200, -1);
}
