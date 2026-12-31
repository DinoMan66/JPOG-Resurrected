// AVisShopComponent and AVisFoodComponent: construction. The original calls the assignment and the destructor of the names out of line here.
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AVisFoodComponent.h"
#include "AVisShopComponent.h"
#include "TLString.h"
#include "TSystem.h"

AVisShopComponent::AVisShopComponent()
{
    m_iCurrentSouvenirType = 0;
    m_iBonusState = 3;
    m_bUpgradeUmbrellas = false;
    if (!sm_bInitialisedBonusNames)
    {
        sm_bInitialisedBonusNames = true;
        Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
        sm_aBonusNames[3] = locale->Get("UnitData_ShopBonusNeutral");
        sm_aBonusNames[0] = locale->Get("UnitData_ShopBonusViolent");
        sm_aBonusNames[1] = locale->Get("UnitData_ShopBonusNonViolent");
        sm_aBonusNames[2] = locale->Get("UnitData_ShopBonusEnvironmental");
    }
}

AVisFoodComponent::AVisFoodComponent()
{
    m_iCurrentFoodType = 0;
    m_iBonusState = 3;
    if (!sm_bInitialisedBonusNames)
    {
        sm_bInitialisedBonusNames = true;
        Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
        sm_aBonusNames[3] = locale->Get("UnitData_KioskBonusNeutral");
        sm_aBonusNames[0] = locale->Get("UnitData_KioskBonusViolent");
        sm_aBonusNames[1] = locale->Get("UnitData_KioskBonusNonViolent");
        sm_aBonusNames[2] = locale->Get("UnitData_KioskBonusEnvironmental");
    }
}
