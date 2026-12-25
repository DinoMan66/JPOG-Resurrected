// AFoodDispComp: a feeder that spawns food on a timer.
#include "AAccessorTable.h"
#include "ABaseAccessor.h"
#include "AFoodDispComp.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TSystem.h"
#include "TLString.h"

TOSHI_DEFINE_CLASS_FACTORY_CONCRETE(AFoodDispComp)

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
    return &g_8b6bd0;
}

void AFoodDispComp::UnitExitedPath(AUnit& unit, int path)
{
    m_fDelayForDoorClosed = m_unk58;
    m_fDelayForNextRelease = m_unk54;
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

void AFoodDispComp::GetDispenseCost(PPropertyValue& value)
{
    const AVisFoodData* data = reinterpret_cast<const AVisFoodData*>(static_cast<const AFoodDispComp*>(this)->GetUnitStaticData());
    value = data->GetFoodTypeCost(m_iFoodType);
}

void AFoodDispComp::GetFrequency(PPropertyValue& value)
{
    value = m_fFrequency;
}

void AFoodDispComp::GetCurrentFoodTypeScreenName(PPropertyValue& value)
{
    AVisFoodData* data = reinterpret_cast<AVisFoodData*>(GetUnitStaticData());
    value = data->GetFoodTypeScreenName(m_iFoodType);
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

// The named properties that the dialogs read and change.
void __stdcall AFoodDispComp::InitialiseStatic()
{
    g_8b6bd0.Initialise(0);
    g_8b6bd0.AddAccessor("FoodName",
        static_cast<AAccessor::GetFunction>(&AFoodDispComp::GetCurrentFoodTypeScreenName),
        0,
        static_cast<AAccessor::CanModifyFunction>(&AFoodDispComp::CanModifyFoodType),
        static_cast<AAccessor::SetFunction>(&AFoodDispComp::ModifyFoodType));
    g_8b6bd0.AddAccessor("Frequency",
        static_cast<AAccessor::GetFunction>(static_cast<void (AFoodDispComp::*)(PPropertyValue&)>(&AFoodDispComp::GetFrequency)),
        static_cast<AAccessor::SetFunction>(&AFoodDispComp::SetFrequency),
        static_cast<AAccessor::CanModifyFunction>(&AFoodDispComp::CanModifyFrequency));
    g_8b6bd0.AddAccessor("DispenseMode",
        static_cast<AAccessor::GetFunction>(&AFoodDispComp::GetDispenseMode),
        0,
        static_cast<AAccessor::CanModifyFunction>(&AFoodDispComp::CanModifyDispenseMode),
        static_cast<AAccessor::SetFunction>(&AFoodDispComp::ModifyDispenseMode));
    g_8b6bd0.AddAccessor("DispenseNow",
        0,
        0,
        static_cast<AAccessor::CanModifyFunction>(&AFoodDispComp::CanDispenseNow),
        static_cast<AAccessor::SetFunction>(&AFoodDispComp::DispenseNow));
    g_8b6bd0.AddAccessor("PerUseCost",
        static_cast<AAccessor::GetFunction>(&AFoodDispComp::GetDispenseCost));
    g_8b6bd0.AddAccessor(new AUpgradeAccessor("ViewDomeFeedingSystem",
        static_cast<AAccessor::SetFunction>(&AFoodDispComp::SetUpgradeEnableFeedingSystem)));
}

void AFoodDispComp::UpdateReleaseTime()
{
    ResetReleaseTime();
}

void AFoodDispComp::GetDispenseMode(PPropertyValue& value)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    static Toshi::TLString modeNames[2] = { locale->Get(0x1039), locale->Get(0x103A) };
    value = modeNames[m_iDispenseMode];
}
