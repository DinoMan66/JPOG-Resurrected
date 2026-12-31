// AAwardTrophyEffect: made from the effect's entry in Data/Awards.ini.
#include "AAwardTrophyEffect.h"
#include "AGUISystem.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TGUIInterface.h"
#include "TGUITextureSection.h"
#include "TNewDelete.h"
#include "TSystem.h"

AAwardEffect* AAwardTrophyEffect::Create(const PPropertyValue* value, AAwardItem* item, AAwardManager* manager)
{
    AAwardTrophyEffect* effect = new AAwardTrophyEffect;
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString s_oIcon = pool->Get("icon");
    if (value->GetType() == PPropertyValue::TYPE_PROPS)
    {
        const PPropertyValue* icon = value->GetProperties()->GetRequiredProperty(s_oIcon, PPropertyValue::TYPE_TPCSTRING);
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
    }
    return effect;
}
