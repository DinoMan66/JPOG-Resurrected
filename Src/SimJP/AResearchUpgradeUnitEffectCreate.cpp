// AResearchUpgradeUnitEffect (SimJP.exe): creation from the research data.
// The original has local out-of-line copies of the string assignment in this file
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AResearchUpgradeUnitEffect.h"
#include "AGUISystem.h"
#include "AResearchItem.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TGUIInterface.h"
#include "TNewDelete.h"
#include "TSystem.h"

// The value is a group: the unit type, its icon, an optional accessor name (the item's own name by default)
// and whether the park mail announces it (yes by default).
AResearchEffect* __stdcall AResearchUpgradeUnitEffect::Create(const PPropertyValue* value, AResearchItem* item, AResearchManager* manager)
{
    AResearchUpgradeUnitEffect* effect = new AResearchUpgradeUnitEffect;
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString s_oUnit = pool->Get("unit");
    static Toshi::TPCString s_oIcon = pool->Get("icon");
    static Toshi::TPCString s_oAccessor = pool->Get("accessor");
    static Toshi::TPCString s_oSendMail = pool->Get("sendmail");
    AUnitFactory* factory = AUnitManager::GetUnitManager()->GetUnitFactory();
    if (value->GetType() != PPropertyValue::TYPE_PROPS)
    {
        return 0;
    }
    PProperties* properties = value->GetProperties();
    const PPropertyValue* unit = properties->GetRequiredProperty(s_oUnit, PPropertyValue::TYPE_TPCSTRING);
    if (!unit)
    {
        delete effect;
        return 0;
    }
    AUnitFactoryUnitType* unitType = factory->GetUnitType(unit->GetTPCString());
    if (!unitType)
    {
        delete effect;
        return 0;
    }
    effect->m_pUnitType = unitType;
    const PPropertyValue* icon = properties->GetRequiredProperty(s_oIcon, PPropertyValue::TYPE_TPCSTRING);
    if (!icon)
    {
        delete effect;
        return 0;
    }
    Toshi::TGUITextureSection* section = AGUISystem::GetGUISystem()->GetGUIInterface()->FindTextureSection(icon->GetTPCString());
    if (!section)
    {
        delete effect;
        return 0;
    }
    effect->m_pIcon = section;
    const PPropertyValue* accessor = properties->GetOptionalProperty(s_oAccessor, PPropertyValue::TYPE_TPCSTRING);
    if (accessor)
    {
        effect->m_oAccessorName = accessor->GetTPCString();
    }
    else
    {
        effect->m_oAccessorName = item->GetName();
    }
    const PPropertyValue* sendMail = properties->GetOptionalProperty(s_oSendMail, PPropertyValue::TYPE_BOOL);
    if (!sendMail)
    {
        effect->m_bSendMail = true;
    }
    else
    {
        effect->m_bSendMail = sendMail->GetBoolean();
    }
    return effect;
}
