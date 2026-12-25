// AUnitManager: the update of the units and of the territory markings.
#include "AUnitManager.h"
#include "AApplication.h"
#include "ADiseaseManager.h"
#include "AFlockManager.h"
#include "ARenderer.h"
#include "ARootTask.h"
#include "ASteerManager.h"
#include "ATerritoryDecalUpdate.h"
#include "AUnit.h"
#include "AVisitorInterface.h"
#include "TNewDelete.h"
#include "TRenderContext.h"
#include "TViewport.h"

extern AApplication g_oTheApp;

// Each kind of update can be switched off, and each unit takes part in the kinds its flags name.
bool AUnitManager::OnUpdate(float deltaTime)
{
    AVisitorInterface::StaticUpdate(deltaTime);
    if (m_bUnitControlUpdate)
    {
        m_pDiseaseManager->Update(deltaTime);
        for (Toshi::TNodeList<AUnit>::Iterator it = m_oUnitList.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(m_oUnitList.End()); ++it)
        {
            if (it->m_uiUnitFlags & AUnit::UNITFLAG_CONTROL)
            {
                it->Imp_UpdateControl(deltaTime);
            }
        }
    }
    if (m_bUnitMovementUpdate == true)
    {
        for (Toshi::TNodeList<AUnit>::Iterator it = m_oUnitList.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(m_oUnitList.End()); ++it)
        {
            if (it->m_uiUnitFlags & AUnit::UNITFLAG_MOVEMENT)
            {
                if (it->Imp_UpdateMovement(deltaTime) && (it->m_uiUnitFlags & AUnit::UNITFLAG_HASHING) && !(it->m_uiUnitFlags & AUnit::UNITFLAG_DYING))
                {
                    m_oUnitHash.UnitHash(*it.Get(), it->IsHashException());
                }
            }
        }
    }
    if (m_bUnitAestheticUpdate == true)
    {
        Toshi::TPlane planes[6];
        g_oTheApp.GetRootTask()->GetARenderer()->GetViewport()->GetRenderContext()->GetWorldPlanes(planes, 6);
        for (int i = 0; i < 6; i++)
        {
            planes[i].AsVector4().Negate4();
        }
        for (Toshi::TNodeList<AUnit>::Iterator it = m_oUnitList.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(m_oUnitList.End()); ++it)
        {
            if (it->m_uiUnitFlags & AUnit::UNITFLAG_AESTHETICS)
            {
                it->Imp_UpdateAesthetics(deltaTime);
            }
        }
    }
    UpdateTerritoryDecals(deltaTime);
    if (m_bUnitMovementUpdate == true)
    {
        m_pFlockManager->Update(deltaTime);
        ASteerManager::GetSteerManager()->OnUpdate(deltaTime);
    }
    ForceRemoveDyingUnits();
    m_pFlockManager->RenderDebugData();
    return Toshi::TTask::OnUpdate(deltaTime);
}
