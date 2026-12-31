// AVisitorAllTypes: a visitor's name as the player reads it.
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AVisitorInterface.h"
#include "ALocale.h"
#include "PPropertyValue.h"
#include "TSystem.h"

Toshi::TLString AVisitorAllTypes::GetVisitorName(const AVisitorNameInfo& name, bool male, AVisitorNameInfo::Style style)
{
    Toshi::TLString result;
    if (style == AVisitorNameInfo::STYLE_FULL_NAME)
    {
        static Toshi::TLString s_oFirstNameLastName = Toshi::TSystem::GetLocale()->Get("FieldFormat_FirstNameLastName");
        result = ALocale::FormatTags(s_oFirstNameLastName, PPropertyValue(GetFirstVisitorName(name, male)), PPropertyValue(GetSecondVisitorName(name, male)));
    }
    else if (style == AVisitorNameInfo::STYLE_NAME_AND_LOCATION)
    {
        static Toshi::TLString s_oFirstNameLocation = Toshi::TSystem::GetLocale()->Get("FieldFormat_FirstNameLocation");
        result = ALocale::FormatTags(s_oFirstNameLocation, PPropertyValue(GetFirstVisitorName(name, male)), PPropertyValue(GetVisitorLocationName(name, male)));
    }
    return result;
}
