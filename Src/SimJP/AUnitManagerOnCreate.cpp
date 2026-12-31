// AUnitManager: creates the managers it owns.
#include "AUnitManager.h"
#include "ADiseaseManager.h"
#include "AFlockManager.h"
#include "AUnitBehaviourMgr.h"
#include "AUnitIcons.h"
#include "AUnitNNManager.h"
#include "TKernelInterface.h"
#include "TNewDelete.h"

// Every step is measured, but the times are not used
bool AUnitManager::OnCreate()
{
    Toshi::THPTimer timer;
    timer.Update();
    timer.GetCurrent();
    if (!m_pNNetManager)
    {
        m_pNNetManager = new AUnitNNManager;
        m_pNNetManager->Create();
    }
    timer.Update();
    timer.GetCurrent();
    timer.Update();
    timer.GetCurrent();
    if (!m_pBehaviourManager)
    {
        m_pBehaviourManager = new AUnitBehaviourMgr;
        m_pBehaviourManager->Create();
    }
    timer.Update();
    timer.GetCurrent();
    timer.Update();
    timer.GetCurrent();
    if (!m_pFlockManager)
    {
        m_pFlockManager = new AFlockManager;
        m_pFlockManager->Create();
    }
    timer.Update();
    timer.GetCurrent();
    timer.Update();
    timer.GetCurrent();
    if (!m_pDiseaseManager)
    {
        m_pDiseaseManager = new ADiseaseManager;
        m_pDiseaseManager->Create();
    }
    timer.Update();
    timer.GetCurrent();
    timer.Update();
    timer.GetCurrent();
    if (!m_pUnitIcons)
    {
        m_pUnitIcons = new AUnitIcons;
        m_pUnitIcons->Create();
    }
    timer.Update();
    timer.GetCurrent();
    timer.Update();
    timer.GetCurrent();
    m_oUnitFactory.Create("Data/Units");
    timer.Update();
    timer.GetCurrent();
    timer.Update();
    timer.GetCurrent();
    m_oUIDMap.Create(*this);
    timer.Update();
    timer.GetCurrent();
    timer.Update();
    timer.GetCurrent();
    m_oUnitHash.Create(*this, 1500.0f, 1500.0f, 12, 12);
    timer.Update();
    timer.GetCurrent();
    timer.Update();
    timer.GetCurrent();
    PreloadUnits();
    timer.Update();
    timer.GetCurrent();
    return Toshi::TTask::OnCreate();
}
