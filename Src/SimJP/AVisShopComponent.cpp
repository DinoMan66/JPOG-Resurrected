// AVisShopComponent: the part of a shop that serves visitors.
#include "AVisFoodData.h"
#include "AFoodDispComp.h"
#include "AVisShopComponent.h"
#include "PPropertyValue.h"

extern Toshi::TLString g_8b6ce0[];
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AVisShopComponent)

AVisitorInterface::VisitorAttractionTypes AVisShopComponent::GetVisitorAttractionType(int index)
{
    return static_cast<AVisitorInterface::VisitorAttractionTypes>(6);
}

int AVisShopComponent::GetNumAttractionTypes() const
{
    return 1;
}

AVisitorInterface::VisitorDrive AVisShopComponent::GetPrimaryVisitorDrive() const
{
    return static_cast<AVisitorInterface::VisitorDrive>(6);
}

void AVisShopComponent::CanModifyBonusType(bool& visible, bool& enabled)
{
    visible = m_iBonusState != 3;
    enabled = m_iBonusState != 2;
}

void AVisShopComponent::GetBonusChoiceIndex(PPropertyValue& value)
{
    value = m_iBonusState;
}

void AVisShopComponent::GetMainChoiceIndex(PPropertyValue& value)
{
    value = m_iCurrentSouvenirType;
}

void AVisShopComponent::GetBonusTypeScreenName(PPropertyValue& value)
{
    value = g_8b6ce0[m_iBonusState];
}

void AVisShopComponent::SetUpgradeUmbrellas(const PPropertyValue& value)
{
    m_bUpgradeUmbrellas = value.GetBoolean();
}

const Toshi::TClass* AVisShopComponent::GetStaticDataClass()
{
    return &AVisFoodData::m_sClass;
}

AAccessorTable* __stdcall AVisShopComponent::StaticGetAccessorTable()
{
    return &sm_oAccessorTable;
}

AAccessorTable* AVisShopComponent::GetAccessorTable()
{
    return &sm_oAccessorTable;
}

float AVisShopComponent::GetServiceQuality() const
{
    return ((const AVisFoodData*)const_cast<AVisShopComponent*>(this)->GetUnitStaticData())->GetFoodTypeQuality(m_iCurrentSouvenirType);
}

AVisShopComponent::~AVisShopComponent()
{
}

AVisFoodData* AVisShopComponent::GetFoodData()
{
    return (AVisFoodData*)GetUnitStaticData();
}
