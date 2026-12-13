// AFoodDispComp: a feeder that spawns food on a timer.
#include "AFoodDispComp.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AFoodDispComp)

bool AFoodDispComp::GetFlag(Flags flag)
{
    return (m_ucFlags & flag) != 0;
}

void AFoodDispComp::SetFlag(Flags flag, bool value)
{
    if (value)
    {
        m_ucFlags |= flag;
    }
    else
    {
        m_ucFlags &= ~flag;
    }
}

const Toshi::TClass* AFoodDispComp::GetStaticDataClass()
{
    return reinterpret_cast<const Toshi::TClass*>(g_8b6e00);
}

AAccessorTable* AFoodDispComp::GetAccessorTable()
{
    return reinterpret_cast<AAccessorTable*>(g_8b6bd0);
}

void AFoodDispComp::UnitExitedPath(AUnit& unit, int path)
{
    m_fDelayForNextRelease = m_unk54;
    m_fDelayForDoorClosed = m_unk58;
}

bool AFoodDispComp::IsPathAllowed(const AUnit& unit, int path)
{
    bool allowed = true;
    switch (path)
    {
    case 0:
        allowed = true;
        break;
    case 1:
        allowed = false;
        break;
    }
    return allowed;
}

float AFoodDispComp::GetCurrentFoodQuality() const
{
    return GetFoodDispData()->GetFoodTypeQuality(m_iFoodType);
}

int AFoodDispComp::GetCurrentFoodCost() const
{
    return GetFoodDispData()->GetFoodTypeCost(m_iFoodType);
}

float AFoodDispComp::GetCurrentFoodDelay() const
{
    return GetFoodDispData()->GetFoodTypeDelay(m_iFoodType);
}

const Toshi::TPCString& AFoodDispComp::GetCurrentFoodCodeName() const
{
    return GetFoodDispData()->GetFoodTypeCodeName(m_iFoodType);
}

const Toshi::TLString& AFoodDispComp::GetCurrentFoodName() const
{
    return GetFoodDispData()->GetFoodTypeScreenName(m_iFoodType);
}

int AFoodDispComp::GetCurrentFoodType() const
{
    return m_iFoodType;
}

float AFoodDispComp::GetFrequency() const
{
    return m_fFrequency;
}

void AFoodDispComp::SpawnedUnitHasDied()
{
    if (m_iNumSpawned > 0)
    {
        m_iNumSpawned--;
    }
}

void AFoodDispComp::CanModifyDispenseMode(bool& canIncrease, bool& canDecrease)
{
    canIncrease = m_iDispenseMode > 0;
    canDecrease = m_iDispenseMode < 1;
}

const AVisFoodData* AFoodDispComp::GetFoodDispData() const
{
    return reinterpret_cast<const AVisFoodData*>(GetUnitStaticData());
}

AVisFoodData* AFoodDispComp::GetFoodDispData()
{
    return reinterpret_cast<AVisFoodData*>(GetUnitStaticData());
}

void AFoodDispComp::GetDispenseCost(PPropertyValue& value)
{
    value = GetFoodDispData()->GetFoodTypeCost(m_iFoodType);
}

void AFoodDispComp::GetFrequency(PPropertyValue& value)
{
    value = m_fFrequency;
}

void AFoodDispComp::GetCurrentFoodTypeScreenName(PPropertyValue& value)
{
    value = GetFoodDispData()->GetFoodTypeScreenName(m_iFoodType);
}

void AFoodDispComp::ModifyDispenseMode(const PPropertyValue& value)
{
    if (value.GetInteger() >= 0)
    {
        m_iDispenseMode++;
    }
    else
    {
        m_iDispenseMode--;
    }
    ResetReleaseTime();
}

void AFoodDispComp::SetUpgradeEnableFeedingSystem(const PPropertyValue& value)
{
    if (value.GetBoolean())
    {
        m_ucFlags |= 1;
    }
    else
    {
        m_ucFlags &= ~1;
    }
}

AFoodDispComp::~AFoodDispComp()
{
}
