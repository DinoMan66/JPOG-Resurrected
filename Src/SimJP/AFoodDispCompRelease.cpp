// AFoodDispComp: the buttons of the feeder dialog and the release of food.
#include "AFoodDispComp.h"
#include "ASoundManager.h"
#include "AUnitBuilding.h"
#include "PPropertyValue.h"
#include "TMath.h"
#include "TPString.h"
#include "AUnitFactoryUnitType.h"
#include "TRandom.h"
#include "AVisFoodData.h"
#include "ASteer.h"
#include "AApplication.h"
#include "AUnitManager.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

AFoodDispComp::AFoodDispComp()
    : AUnitComponent(true), m_iFoodType(0), m_fFrequency(0.5f), m_iNumSpawned(0), m_fNextReleaseTime(0.0f), m_iDispenseMode(1), m_iDoorAnimation(-1),
      m_unk2C(0.0f), m_unk30(false), m_unk31(false), m_fThrowInitialSpeed(0.0f), m_fThrowVarInitialSpeed(0.0f), m_fThrowInitialUp(0.0f), m_fThrowVarInitialUp(0.0f), m_fThrowInitialYPos(0.0f),
      m_fDelayForNextRelease(0.0f), m_fDelayForDoorClosed(0.0f), m_fNextReleaseDelay(3.0f), m_fDoorClosedDelay(1.0f)
{
    m_ucFlags = 0x21;
}

int AFoodDispComp::GetPathCodeForName(const Toshi::TPCString& name)
{
    int code;
    if (name->CompareNoCase("Splitter1", -1) == 0)
    {
        code = 0;
        m_ucFlags |= 0x40;
    }
    else if (name->CompareNoCase("Splitter2", -1) == 0)
    {
        code = 1;
        m_ucFlags |= 0x40;
    }
    else if (name->CompareNoCase("Finish", -1) == 0)
    {
        code = 2;
    }
    else
    {
        code = 3;
    }
    return code;
}

void AFoodDispComp::CanModifyFoodType(bool& canDecrease, bool& canIncrease)
{
    if (m_ucFlags & 2)
    {
        canIncrease = canDecrease = false;
        return;
    }
    canDecrease = m_iFoodType > 0;
    canIncrease = m_iFoodType < GetFoodDispData()->m_iNumTypes - 1;
}

void AFoodDispComp::ModifyFoodType(const PPropertyValue& value)
{
    if (m_ucFlags & 2)
    {
        return;
    }
    if (value.GetInteger() >= 0)
    {
        m_iFoodType = Toshi::TMath::Min(GetFoodDispData()->m_iNumTypes - 1, m_iFoodType + 1);
    }
    else
    {
        m_iFoodType = Toshi::TMath::Max(0, m_iFoodType - 1);
    }
    ResetReleaseTime();
}

void AFoodDispComp::CanDispenseNow(bool& canDecrease, bool& canIncrease)
{
    bool canDispense;
    if (m_iNumSpawned >= GetFoodDispData()->m_iMaxReleasedHardLimit)
    {
        canDispense = false;
    }
    else
    {
        canDispense = !(m_ucFlags & 2);
    }
    if (canDispense && (m_ucFlags & 0x20))
    {
        canDispense = !IsChuteObstructed();
    }
    canDecrease = canIncrease = canDispense;
}

void AFoodDispComp::DispenseNow(const PPropertyValue& value)
{
    if (!static_cast<AUnitBuilding*>(m_pOwner->m_pUnit)->IsDamagedStopWorking())
    {
        StartReleaseFood();
        ASoundManager::GetInstance()->PlayVoice(static_cast<ASoundManager::VOICE>(1), static_cast<ASoundManager::VOICETYPE>(6));
    }
    else
    {
        AUnitBuilding::TriggerDamagedStopWorkingPopup();
    }
}

void AFoodDispComp::StartReleaseFood()
{
    if (static_cast<AUnitBuilding*>(m_pOwner->m_pUnit)->IsDamagedStopWorking())
    {
        return;
    }
    if (m_iNumSpawned > GetFoodDispData()->m_iMaxReleasedForTrigger)
    {
        return;
    }
    int numReleased = GetFoodDispData()->m_iNumReleased;
    int hardLimit = GetFoodDispData()->m_iMaxReleasedHardLimit;
    if (m_iNumSpawned + numReleased >= hardLimit && m_iNumSpawned == hardLimit)
    {
        return;
    }
    if ((m_ucFlags & 0x20) && IsChuteObstructed())
    {
        return;
    }
    bool closing;
    if (!(m_ucFlags & 2))
    {
        closing = false;
    }
    else
    {
        closing = (m_ucFlags & 8) ? true : false;
    }
    if (!(m_ucFlags & 1) || closing)
    {
        return;
    }
    SetDoorsOpen(true);
    m_ucFlags |= 0x12;
}

void AFoodDispComp::WaitForDoor()
{
    if (IsDoorFinishedOpening())
    {
        m_ucFlags &= ~0x10;
        if (m_ucFlags & 8)
        {
            m_fDelayForNextRelease = m_fNextReleaseDelay;
        }
        ReleaseFood();
    }
}

void AFoodDispComp::CanModifyFrequency(bool& canDecrease, bool& canIncrease)
{
    canDecrease = m_fFrequency > 0.0f;
    canIncrease = m_fFrequency < 1.0f;
}

// Releases all the animals that are left at random places around the dispenser
void AFoodDispComp::DebugCreateAllSlaveUnits()
{
    AUnit* unit = m_pOwner->m_pUnit;
    if (unit->GetTypeInfo()->m_uiNumUnits > 1)
    {
        return;
    }
    const AFoodDispComp* dispenser = this;
    Toshi::TCString name(reinterpret_cast<const AVisFoodData*>(dispenser->GetUnitStaticData())->GetFoodTypeCodeName(m_iFoodType)->GetString(0));
    int count = GetFoodDispData()->m_iMaxReleasedHardLimit - m_iNumSpawned;
    Toshi::TVector3 centre;
    m_pOwner->m_pUnit->GetSteer().GetPosition(centre);
    Toshi::TRandom& random = g_oTheApp.GetRootTask()->GetRandom();
    for (int i = 0; i < count; i++)
    {
        Toshi::TVector3 position = centre;
        position.x += random.GetFloat2() * 16.0f;
        position.z += random.GetFloat2() * 16.0f;
        AUnitManager::GetUnitManager()->CreateUnit(name.GetString(0), position, Toshi::TVector3::VEC_POSX);
        m_iNumSpawned++;
    }
}
