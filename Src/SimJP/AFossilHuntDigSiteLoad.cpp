// AFossilHuntDigSite: one dig as the fossil hunt file describes it.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AFossilHuntDigSite.h"
#include "AFossilHuntManager.h"
#include "AParkManager.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TLString.h"
#include "TSystem.h"

bool AFossilHuntDigSite::Load(const Toshi::TPCString& name, PProperties* properties, AFossilHuntManager* manager)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString s_oDino = pool->Get("dino");
    static Toshi::TPCString s_oGold = pool->Get("gold");
    static Toshi::TPCString s_oPosition = pool->Get("position");
    static Toshi::TPCString s_oTitle = pool->Get("title");
    static Toshi::TPCString s_oType = pool->Get("type");
    static Toshi::TPCString s_oTexture = pool->Get("texture");
    static Toshi::TPCString s_oTeams = pool->Get("teams");
    static Toshi::TPCString s_oDigTime = pool->Get("digtime");
    m_oName = name;
    const PPropertyValue* value = properties->GetOptionalProperty(s_oGold, PPropertyValue::TYPE_INT);
    if (value)
    {
        m_unk54 = value->GetInteger();
    }
    value = properties->GetOptionalProperty(s_oTeams, PPropertyValue::TYPE_INT);
    if (value)
    {
        m_iMaxTeams = value->GetInteger();
    }
    // The file gives the dig time as a multiple of the base dig time.
    value = properties->GetOptionalProperty(s_oDigTime, PPropertyValue::TYPE_FLOAT);
    if (value)
    {
        m_fSiteCost = value->GetFloat();
        m_fSiteCost *= AParkManager::GetFossilHuntManager()->GetBaseDigTime();
    }
    value = properties->GetRequiredProperty(s_oType, PPropertyValue::TYPE_TPCSTRING);
    if (value)
    {
        int type;
        for (type = 0; type < 3; type++)
        {
            if (value->GetTPCString().GetCString().Compare(sm_aLocationNames[type], -1) == 0)
            {
                break;
            }
        }
        if (type == 3)
        {
            return false;
        }
        m_eLocationType = static_cast<LocationType>(type);
        m_oTitle = Toshi::TSystem::GetLocale()->Get(sm_aLocationStrings[type]);
    }
    value = properties->GetRequiredProperty(s_oTexture, PPropertyValue::TYPE_TPCSTRING);
    if (value)
    {
        m_oTextureName = value->GetTPCString();
        m_pDigTexture = 0;
    }
    value = properties->GetRequiredProperty(s_oPosition, PPropertyValue::TYPE_ARRAY);
    if (value)
    {
        if (!value->GetArray()->GetTVector2(m_oPosition))
        {
            return false;
        }
    }
    return true;
}
