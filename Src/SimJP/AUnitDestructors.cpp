// Destructors of units and their parts.
#include "AActualStaffController.h"
#include "AAttachmentObject.h"
#include "ABalloonSteer.h"
#include "AComponentClasses.h"
#include "AKinematicsObstructionArray.h"
#include "AParkEventLocation.h"
#include "AParkEventUnit.h"
#include "AParkManager.h"
#include "AParkStatistics.h"
#include "ARegisteredClasses.h"
#include "AServoMotor.h"
#include "AUnitBuilding.h"
#include "AUnitDinosaur.h"
#include "AUnitHelicopterCommon.h"
#include "AUnitRoadBuilding.h"
#include "AUnitStaff.h"
#include "AVisitorInterface.h"
#include "AWallBlockPath.h"
#include "TNewDelete.h"
#include "ATerritoryDecalUpdate.h"
#include "AAvoidBeaconComponent.h"
#include "ATurretComponent.h"
#include "AVisBalloonComponent.h"
#include "AUnitManager.h"
#include "AActualStaffControllerList.h"
#include "AUnitArtifact.h"
#include "AParticleSystem.h"
#include "AParticles.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AUnitNNPerception.h"
#include "ANeuralNetInterface.h"
#include "ABuildingParticles.h"

extern AApplication g_oTheApp;

AAuxAestheticComponent::~AAuxAestheticComponent()
{
}

ABalloonSteer::~ABalloonSteer()
{
}

AHelipadEntranceComponent::~AHelipadEntranceComponent()
{
    AUnitHelicopter* helicopter = GetLastHelicopter();
    if (helicopter)
    {
        helicopter->OrdersBroken();
    }
}

AParkEventLocation::~AParkEventLocation()
{
}

AParkEventUnit::~AParkEventUnit()
{
}

AServoMotor::~AServoMotor()
{
    DestroySound();
}

AUnitDinosaur::~AUnitDinosaur()
{
}

AUnitStaff::~AUnitStaff()
{
    AParkManager::GetParkStats()->AccumulateStatistic(static_cast<AParkStatistics::StatisticType>(0x23), -1.0f);
    AUnit* depot = GetDepot();
    if (depot && !depot->IsDying())
    {
        AActualStaffController* controller = static_cast<AActualStaffController*>(static_cast<AVisibleUnit*>(depot)->GetComponent(AActualStaffController::m_sClass));
        if (controller)
        {
            controller->StaffDestroyed(this);
        }
    }
}

AVisitorInterface::~AVisitorInterface()
{
    delete m_pAttachment;
}

AVisitorMemory::~AVisitorMemory()
{
}

AWallBlockPath::~AWallBlockPath()
{
}

ATerritoryDecalUpdate::~ATerritoryDecalUpdate()
{
}

AAvoidBeaconComponent::~AAvoidBeaconComponent()
{
}

ATurretComponent::~ATurretComponent()
{
    if (m_unk10C)
    {
        delete m_unk10C;
    }
    if (m_unk110)
    {
        delete m_unk110;
    }
}

AVisBalloonComponent::~AVisBalloonComponent()
{
    if (m_aoVisitorsInRide.Count() > 0)
    {
        DetachVisitorsFromRide();
    }
    AUnit* balloon = AUnit::GetUnitFromProxy(m_oBalloon);
    if (balloon)
    {
        AUnitManager::GetUnitManager()->DestroyUnit(balloon);
        m_oBalloon = 0;
    }
    DeleteWaypoints();
}

AActualStaffController::~AActualStaffController()
{
    int numStaff = m_iNumStaff;
    for (int i = 0; i < numStaff; i++)
    {
        AUnitProxy* proxy = m_aoStaff[i].Get();
        if (proxy && proxy->m_pUnit)
        {
            static_cast<AUnitStaff*>(proxy->m_pUnit)->StaffFiredByDepot();
        }
        m_pList->StaffRemoved();
    }
    delete[] m_aoStaff;
    if (m_pList)
    {
        m_pList->RemoveController(m_iStaffType);
        m_pList = 0;
    }
}

AUnitArtifact::~AUnitArtifact()
{
    if (m_pParticles)
    {
        AParticleSystem* particleSystem = g_oTheApp.GetRootTask()->GetParticleSystem();
        if (particleSystem)
        {
            particleSystem->StopParticles(m_pParticles);
            m_pParticles = 0;
        }
    }
}

AUnitNNPerception::~AUnitNNPerception()
{
    if (m_uiFlags & 1)
    {
        if (m_pNeuralNet)
        {
            delete m_pNeuralNet;
        }
    }
    m_pNeuralNet = 0;
}
