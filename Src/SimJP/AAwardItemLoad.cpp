// AAwardItem: reads an award from the award file.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AAwardItem.h"
#include "AAwardTrophyEffect.h"
#include "AAwardRequirement.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TSystem.h"

// Without a name or a description in the file the text is the award's identifier
bool AAwardItem::Load(const Toshi::TPCString& identifier, int uid, PProperties* properties, AAwardManager* manager)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString s_oRetractable = pool->Get("retractable");
    static Toshi::TPCString s_oRequirement = pool->Get("requirement");
    static Toshi::TPCString s_oEffect = pool->Get("effect");
    static Toshi::TPCString s_oCategory = pool->Get("category");
    static Toshi::TPCString s_oName = pool->Get("name");
    static Toshi::TPCString s_oDescription = pool->Get("description");
    static Toshi::TPCString s_oMultiple = pool->Get("multiple");
    m_oName = identifier;
    m_iUID = uid;
    const PPropertyValue* retractable = properties->GetOptionalProperty(s_oRetractable, PPropertyValue::TYPE_BOOL);
    if (retractable)
    {
        m_bRetractable = retractable->GetBoolean();
    }
    else
    {
        m_bRetractable = false;
    }
    const PPropertyValue* multiple = properties->GetOptionalProperty(s_oMultiple, PPropertyValue::TYPE_BOOL);
    if (multiple)
    {
        m_bMultiple = multiple->GetBoolean();
    }
    else
    {
        m_bMultiple = false;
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
    const PPropertyValue* description = properties->GetRequiredProperty(s_oDescription, PPropertyValue::TYPE_TLSTRING);
    if (description)
    {
        m_oDescription = description->GetTLString();
    }
    else
    {
        m_oDescription = Toshi::TSystem::GetLocale()->GetTemporary(Toshi::TWString(m_oName.GetCString().GetString(0)));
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
