// AVisFoodComponent: the part of a food shop that serves visitors.
#include "AAccessorTable.h"
#include "ABaseAccessor.h"
#include "AVisFoodData.h"
#include "AFoodDispComp.h"
#include "AVisFoodComponent.h"
#include "PPropertyValue.h"

extern Toshi::TLString g_8b6e80[];
#include "TNewDelete.h"
#include "AUnitBuilding.h"
#include "ACommonBuildingComponent.h"
#include "AAnimatableObject.h"

TOSHI_DEFINE_CLASS_FACTORY_CONCRETE(AVisFoodComponent)

int AVisFoodComponent::GetCurrentFoodType() const
{
    return m_iCurrentFoodType;
}

void AVisFoodComponent::CanModifyBonusType(bool& visible, bool& enabled)
{
    visible = m_iBonusState != 3;
    enabled = m_iBonusState != 2;
}

void AVisFoodComponent::GetBonusChoiceIndex(PPropertyValue& value)
{
    value = m_iBonusState;
}

void AVisFoodComponent::GetMainChoiceIndex(PPropertyValue& value)
{
    value = m_iCurrentFoodType;
}

void AVisFoodComponent::GetBonusTypeScreenName(PPropertyValue& value)
{
    value = g_8b6e80[m_iBonusState];
}

const Toshi::TClass* AVisFoodComponent::GetStaticDataClass()
{
    return &AVisFoodData::m_sClass;
}

AAccessorTable* __stdcall AVisFoodComponent::StaticGetAccessorTable()
{
    return &sm_oAccessorTable;
}

AAccessorTable* AVisFoodComponent::GetAccessorTable()
{
    return &sm_oAccessorTable;
}

float AVisFoodComponent::GetServiceQuality() const
{
    return ((const AVisFoodData*)GetUnitStaticData())->GetFoodTypeQuality(m_iCurrentFoodType);
}

float AVisFoodComponent::GetCurrentFoodQuality() const
{
    return GetFoodData()->GetFoodTypeQuality(m_iCurrentFoodType);
}

int AVisFoodComponent::GetCurrentFoodCost() const
{
    return GetFoodData()->GetFoodTypeCost(m_iCurrentFoodType);
}

float AVisFoodComponent::GetCurrentFoodDelay() const
{
    return GetFoodData()->GetFoodTypeDelay(m_iCurrentFoodType);
}

const Toshi::TLString& AVisFoodComponent::GetCurrentFoodName() const
{
    return GetFoodData()->GetFoodTypeScreenName(m_iCurrentFoodType);
}

AVisFoodData const* AVisFoodComponent::GetFoodData() const
{
    return (const AVisFoodData*)GetUnitStaticData();
}

AVisFoodComponent::~AVisFoodComponent()
{
}

AVisitorInterface::VisitorDrive AVisFoodComponent::GetPrimaryVisitorDrive() const
{
    return (AVisitorInterface::VisitorDrive)0;
}

AVisFoodData* AVisFoodComponent::GetFoodData()
{
    return (AVisFoodData*)GetUnitStaticData();
}

// The named properties that the dialogs read and change.
void __stdcall AVisFoodComponent::InitialiseStatic()
{
    sm_oAccessorTable.Initialise(&g_8b6f10);
    sm_oAccessorTable.AddAccessor("MenuName",
        static_cast<AAccessor::GetFunction>(&AVisFoodComponent::GetFoodTypeScreenName),
        0,
        static_cast<AAccessor::CanModifyFunction>(&AVisFoodComponent::CanModifyFoodType),
        static_cast<AAccessor::SetFunction>(&AVisFoodComponent::ModifyFoodType));
    sm_oAccessorTable.AddAccessor("SpecialMenuName",
        static_cast<AAccessor::GetFunction>(&AVisFoodComponent::GetBonusTypeScreenName),
        0,
        static_cast<AAccessor::CanModifyFunction>(&AVisFoodComponent::CanModifyBonusType),
        static_cast<AAccessor::SetFunction>(&AVisFoodComponent::ModifyBonusType));
    sm_oAccessorTable.AddAccessor("MainChoiceIndex",
        static_cast<AAccessor::GetFunction>(&AVisFoodComponent::GetMainChoiceIndex));
    sm_oAccessorTable.AddAccessor("BonusChoiceIndex",
        static_cast<AAccessor::GetFunction>(&AVisFoodComponent::GetBonusChoiceIndex));
}

void AVisFoodComponent::GetFoodTypeScreenName(PPropertyValue& value)
{
    value = GetCurrentFoodName();
}

void AVisFoodComponent::UpdateFoodType()
{
    m_iVisitorCost = GetCurrentFoodCost();
}

float AVisFoodComponent::GetPathExitDelay(const AUnit& unit, int path)
{
    if (GetCommonBuildingComponent()->IsDinosaurInside())
    {
        return 0.0f;
    }
    if (unit.GetUnitFlags() & 0x8000)
    {
        GetOwnerBuilding()->GetCommonBuildingComponent()->StaffAnimPlayNormal(false);
        static_cast<const AVisibleUnit&>(unit).GetAnimatableObject()->PlayAnim(sm_oVisitorServeAnim, false, false);
    }
    return static_cast<const AVisFoodData*>(static_cast<const AVisFoodComponent*>(this)->GetUnitStaticData())->GetFoodTypeDelay(m_iCurrentFoodType);
}

void AVisFoodComponent::ModifyBonusType(const PPropertyValue& value)
{
    if (value.GetInteger() >= 0)
    {
        if (m_iBonusState == 3)
        {
            m_iBonusState = 0;
        }
        else if (m_iBonusState != 2)
        {
            m_iBonusState++;
        }
    }
    else
    {
        if (m_iBonusState == 0)
        {
            m_iBonusState = 3;
        }
        else if (m_iBonusState != 3)
        {
            m_iBonusState--;
        }
    }
}
