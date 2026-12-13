// AResearchUpgradeUnitEffect: the effect of a research item that upgrades a unit type.
#include "AResearchUpgradeUnitEffect.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AResearchUpgradeUnitEffect)

Toshi::TGUITextureSection* AResearchUpgradeUnitEffect::GetIcon() const
{
    return m_pIcon;
}

AUnitFactoryUnitType* AResearchUpgradeUnitEffect::GetUnitType() const
{
    return m_pUnitType;
}

Toshi::TPCString AResearchUpgradeUnitEffect::GetAccessorName() const
{
    return m_oAccessorName;
}

void AResearchUpgradeUnitEffect::OnRetract(AResearchItem* item, bool silent)
{
    SendUnitMessages(item, false);
}
