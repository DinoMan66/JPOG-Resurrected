// AResearchUpgradeUnitEffect: the effect of a research item that upgrades a unit type.
// The original calls the string destructors of this file out of line
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AResearchUpgradeUnitEffect.h"
#include "AParkEventSystem.h"
#include "AParkManager.h"
#include "AResearchItem.h"
#include "AUnit.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "AActiveUnit.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AResearchUpgradeUnitEffect)

void AResearchUpgradeUnitEffect::OnRetract(AResearchItem* item, bool silent)
{
    SendUnitMessages(item, false);
}

void AResearchUpgradeUnitEffect::OnAvailable(AResearchItem* item, bool immediate)
{
    if (immediate && m_bSendMail)
    {
        AParkManager::GetParkEventSystem()->AddEvent(0x6F, item->GetScreenName(), m_pUnitType->GetScreenName(), false, 0, 0.0f);
    }
}

void AResearchUpgradeUnitEffect::OnReceive(AResearchItem* item, bool immediate)
{
    if (immediate && m_bSendMail)
    {
        AParkManager::GetParkEventSystem()->AddEvent(0x71, item->GetScreenName(), m_pUnitType->GetScreenName(), false, 0, 0.0f);
    }
    SendUnitMessages(item, true);
}

void AResearchUpgradeUnitEffect::SendUnitMessages(AResearchItem* item, bool unlocked)
{
    Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != units.End(); ++it)
    {
        if (!(it->GetUnitFlags() & AUnit::UNITFLAG_DYING) && m_pUnitType == it->GetTypeInfo())
        {
            static_cast<AVisibleUnit*>(it.Get())->SetResearchUpgradeEffect(item, unlocked);
        }
    }
}

void AResearchUpgradeUnitEffect::OnApplyToUnit(AResearchItem* item, AUnit* unit)
{
    if (unit->GetTypeInfo() == m_pUnitType)
    {
        static_cast<AVisibleUnit*>(unit)->SetResearchUpgradeEffect(item, true);
    }
}
