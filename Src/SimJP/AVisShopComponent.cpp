// AVisShopComponent: the part of a shop that serves visitors.
#include "AAccessorTable.h"
#include "ABaseAccessor.h"
#include "AVisFoodData.h"
#include "AFoodDispComp.h"
#include "AVisShopComponent.h"
#include "PPropertyValue.h"

extern Toshi::TLString g_8b6ce0[];
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FACTORY_CONCRETE(AVisShopComponent)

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

// The named properties that the dialogs read and change.
void __stdcall AVisShopComponent::InitialiseStatic()
{
    sm_oAccessorTable.Initialise(&g_8b6f10);
    sm_oAccessorTable.AddAccessor("MenuName",
        static_cast<AAccessor::GetFunction>(&AVisShopComponent::GetSouvenirTypeScreenName),
        0,
        static_cast<AAccessor::CanModifyFunction>(&AVisShopComponent::CanModifySouvenirType),
        static_cast<AAccessor::SetFunction>(&AVisShopComponent::ModifySouvenirType));
    sm_oAccessorTable.AddAccessor("SpecialMenuName",
        static_cast<AAccessor::GetFunction>(&AVisShopComponent::GetBonusTypeScreenName),
        0,
        static_cast<AAccessor::CanModifyFunction>(&AVisShopComponent::CanModifyBonusType),
        static_cast<AAccessor::SetFunction>(&AVisShopComponent::ModifyBonusType));
    sm_oAccessorTable.AddAccessor("MainChoiceIndex",
        static_cast<AAccessor::GetFunction>(&AVisShopComponent::GetMainChoiceIndex));
    sm_oAccessorTable.AddAccessor("BonusChoiceIndex",
        static_cast<AAccessor::GetFunction>(&AVisShopComponent::GetBonusChoiceIndex));
    sm_oAccessorTable.AddAccessor(new AUpgradeAccessor("ParkEntranceUmbrellas",
        static_cast<AAccessor::SetFunction>(&AVisShopComponent::SetUpgradeUmbrellas)));
}

void AVisShopComponent::Initialise(AUnit& unit, const PProperties* properties)
{
    AVisComponent::Initialise(unit, properties);
    m_iVisitorCost = GetFoodData()->GetFoodTypeCost(m_iCurrentSouvenirType);
}

void AVisShopComponent::GetSouvenirTypeScreenName(PPropertyValue& value)
{
    value = GetFoodData()->GetFoodTypeScreenName(m_iCurrentSouvenirType);
}

void AVisShopComponent::CanModifySouvenirType(bool& canDecrease, bool& canIncrease)
{
    GetUnitStaticData();
    canDecrease = m_iCurrentSouvenirType > 0;
    canIncrease = m_iCurrentSouvenirType != 1;
}

void AVisShopComponent::ModifySouvenirType(const PPropertyValue& value)
{
    const AVisFoodData* data = static_cast<const AVisFoodData*>(GetUnitStaticData());
    if (value.GetInteger() > 0)
    {
        if (m_iCurrentSouvenirType == 0)
        {
            m_iCurrentSouvenirType = 2;
        }
        else if (m_iCurrentSouvenirType == 2)
        {
            m_iCurrentSouvenirType = 1;
        }
    }
    else
    {
        switch (m_iCurrentSouvenirType)
        {
        case 1:
            m_iCurrentSouvenirType = 2;
            break;
        case 2:
            m_iCurrentSouvenirType = 0;
            break;
        }
    }
    m_iVisitorCost = data->GetFoodTypeCost(m_iCurrentSouvenirType);
}

void AVisShopComponent::ModifyBonusType(const PPropertyValue& value)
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
