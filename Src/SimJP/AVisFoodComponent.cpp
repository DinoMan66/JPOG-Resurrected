// AVisFoodComponent: the part of a food shop that serves visitors.
#include "AVisFoodData.h"
#include "AFoodDispComp.h"
#include "AVisFoodComponent.h"
#include "PPropertyValue.h"

extern Toshi::TLString g_8b6e80[];
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AVisFoodComponent)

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
