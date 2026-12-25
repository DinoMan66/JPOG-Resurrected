// AVisitorAllTypes: choosing a type and the names of visitors.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AVisitorInterface.h"
#include "AApplication.h"
#include "AParkInfo.h"
#include "AParkManager.h"
#include "ARootTask.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

unsigned char AVisitorAllTypes::ChooseRandomVisitorType()
{
    AVisitorTypeInfo::VisitorExperienceType experienceType = AParkManager::GetParkInfo()->GetRandomVisitorExperienceType();
    int numChoices = 0;
    int choices[8];
    int numTypes = m_apTypeInfo.m_count;
    for (int i = 0; i < numTypes; i++)
    {
        AVisitorTypeInfo& typeInfo = *m_apTypeInfo.m_data[static_cast<unsigned char>(i)];
        if (typeInfo.m_eExperienceType == experienceType && !(typeInfo.m_ucFlags & 4))
        {
            choices[numChoices++] = i;
            if (numChoices == 8)
            {
                break;
            }
        }
    }
    return choices[g_oTheApp.GetRootTask()->GetRandom().GetInt(0, numChoices)];
}

Toshi::TLString AVisitorAllTypes::GetFirstVisitorName(const AVisitorNameInfo& name, bool male)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    if (name.m_ucFirstNameIndex >= 100)
    {
        if (male)
        {
            return locale->Get(name.m_ucFirstNameIndex + 0x3058);
        }
        return locale->Get(name.m_ucFirstNameIndex + 0x3059);
    }
    if (male)
    {
        return locale->Get(name.m_ucFirstNameIndex + 0x3028);
    }
    return locale->Get(name.m_ucFirstNameIndex + 0x3000);
}

// The names of special visitors start at 100.
Toshi::TLString AVisitorAllTypes::GetSecondVisitorName(const AVisitorNameInfo& name, bool male)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    if (name.m_ucFirstNameIndex >= 100)
    {
        return locale->Get(name.m_ucLastNameIndex + 0x305A);
    }
    return locale->Get(name.m_ucLastNameIndex + 0x3052);
}

Toshi::TLString AVisitorAllTypes::GetVisitorLocationName(const AVisitorNameInfo& name, bool male)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    if (name.m_ucFirstNameIndex >= 100)
    {
        return locale->Get(name.m_ucLocationIndex + 0x305B);
    }
    return locale->Get(name.m_ucLocationIndex + 0x307E);
}

void AVisitorAllTypes::AssignRandomVisitorName(AVisitorNameInfo& name, const AVisitorTypeInfo& typeInfo)
{
    if (typeInfo.m_ucFlags & 2)
    {
        name.m_ucFirstNameIndex = name.m_ucLastNameIndex = 100;
        name.m_ucLocationIndex = 100;
        return;
    }
    AssignRandomVisitorName(name, (typeInfo.m_ucFlags & 1) != 0);
}

// Adds the kind of visitor behind the name, in brackets
void AVisitorAllTypes::AppendNameWithTypePostfix(unsigned char type, Toshi::TWString& name)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    int texts[4] = { 0x30C1, 0x30C2, 0x30C3, 0x30C0 };
    Toshi::TWString typeName(locale->Get(texts[m_apTypeInfo.m_data[type]->m_eExperienceType]).GetLocalisedString());
    name += Toshi::TWString(L" (");
    name += typeName;
    name += Toshi::TWString(L")");
}
