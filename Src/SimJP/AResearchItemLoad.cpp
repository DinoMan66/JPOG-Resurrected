// AResearchItem: reads an item from the research file.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AResearchItem.h"
#include "AApplication.h"
#include "AGUISystem.h"
#include "AResearchEffect.h"
#include "AResearchRequirement.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TGUIInterface.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

// Without a name or a description in the file the text is the item's identifier
bool AResearchItem::Load(const Toshi::TPCString& identifier, int uid, PProperties* properties, AResearchManager* manager)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString s_oTime = pool->Get("time");
    static Toshi::TPCString s_oPrice = pool->Get("price");
    static Toshi::TPCString s_oIcon = pool->Get("icon");
    static Toshi::TPCString s_oRetractable = pool->Get("retractable");
    static Toshi::TPCString s_oRequirement = pool->Get("requirement");
    static Toshi::TPCString s_oEffect = pool->Get("effect");
    static Toshi::TPCString s_oCategory = pool->Get("category");
    static Toshi::TPCString s_oName = pool->Get("name");
    static Toshi::TPCString s_oDescription = pool->Get("description");
    static Toshi::TPCString s_oVoiceOver = pool->Get("voiceover");
    static Toshi::TPCString s_oMailAvailable = pool->Get("mailavailable");
    static Toshi::TPCString s_oMailComplete = pool->Get("mailcomplete");
    m_oName = identifier;
    m_iUID = uid;
    const PPropertyValue* time = properties->GetRequiredProperty(s_oTime, PPropertyValue::TYPE_INT);
    if (time)
    {
        m_iTimeCost = time->GetInteger();
    }
    else
    {
        m_iTimeCost = 0;
    }
    const PPropertyValue* price = properties->GetRequiredProperty(s_oPrice, PPropertyValue::TYPE_INT);
    if (price)
    {
        m_iPriceCost = price->GetInteger();
    }
    else
    {
        m_iPriceCost = 0;
    }
    const PPropertyValue* retractable = properties->GetOptionalProperty(s_oRetractable, PPropertyValue::TYPE_BOOL);
    if (retractable)
    {
        m_bRetractable = retractable->GetBoolean();
    }
    else
    {
        m_bRetractable = false;
    }
    const PPropertyValue* mailAvailable = properties->GetOptionalProperty(s_oMailAvailable, PPropertyValue::TYPE_BOOL);
    if (mailAvailable)
    {
        m_bSendMailOnAvailable = mailAvailable->GetBoolean();
    }
    else
    {
        m_bSendMailOnAvailable = false;
    }
    const PPropertyValue* mailComplete = properties->GetOptionalProperty(s_oMailComplete, PPropertyValue::TYPE_BOOL);
    if (mailComplete)
    {
        m_bSendMailOnReceive = mailComplete->GetBoolean();
    }
    else
    {
        m_bSendMailOnReceive = false;
    }
    const PPropertyValue* name = properties->GetRequiredProperty(s_oName, PPropertyValue::TYPE_TLSTRING);
    if (name)
    {
        m_oScreenName = name->GetTLString();
    }
    else
    {
        m_oScreenName = Toshi::TSystem::GetLocale()->GetTemporary(Toshi::TWString(m_oName.GetCString().GetString(0)));
    }
    const PPropertyValue* description = properties->GetOptionalProperty(s_oDescription, PPropertyValue::TYPE_TLSTRING);
    if (description)
    {
        m_oDescription = description->GetTLString();
    }
    else
    {
        m_oDescription = Toshi::TSystem::GetLocale()->GetTemporary(Toshi::TWString(m_oName.GetCString().GetString(0)));
    }
    const PPropertyValue* voiceOver = properties->GetOptionalProperty(s_oVoiceOver, PPropertyValue::TYPE_TPCSTRING);
    if (voiceOver)
    {
        Toshi::TPCString soundName;
        soundName = voiceOver->GetTPCString();
        m_iReceiveSound = g_oTheApp.GetRootTask()->GetSoundSystem()->FindSampleByEnumName(soundName);
    }
    else
    {
        m_iReceiveSound = -1;
    }
    const PPropertyValue* category = properties->GetRequiredProperty(s_oCategory, PPropertyValue::TYPE_TPCSTRING);
    if (category)
    {
        m_eCategory = manager->FindItemCategory(category->GetTPCString());
    }
    const PPropertyValue* icon = properties->GetRequiredProperty(s_oIcon, PPropertyValue::TYPE_TPCSTRING);
    if (icon)
    {
        m_pIcon = AGUISystem::GetGUISystem()->GetGUIInterface()->FindTextureSection(icon->GetTPCString());
    }
    else
    {
        m_pIcon = 0;
    }

    const PProperties::PProperty* property;
    Toshi::TQList<PProperties::PProperty>::Iterator it;
    it = properties->Begin();
    while ((property = properties->FindProperty(s_oRequirement, it)) != 0)
    {
        m_oRequirements.InsertTail(manager->CreateRequirement(property->GetName().GetSubName(), property->GetValue(), this));
    }
    it = properties->Begin();
    while ((property = properties->FindProperty(s_oEffect, it)) != 0)
    {
        m_oEffects.InsertTail(manager->CreateEffect(property->GetName().GetSubName(), property->GetValue(), this));
    }
    return true;
}
