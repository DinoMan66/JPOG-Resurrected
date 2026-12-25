// ALocale: the texts with tags that values fill in.
#include "ALocale.h"
#include "PPropertyValue.h"
#include "TSystem.h"

Toshi::TLString __stdcall ALocale::FormatTags(const Toshi::TLString& text, const PPropertyValue& value)
{
    PPropertyValue values[1];
    values[0] = value;
    return FormatTags(text, 1, values);
}

Toshi::TLString __stdcall ALocale::FormatTags(const Toshi::TLString& text, const PPropertyValue& first, const PPropertyValue& second)
{
    PPropertyValue values[2];
    values[0] = first;
    values[1] = second;
    return FormatTags(text, 2, values);
}

Toshi::TLString __stdcall ALocale::FormatTags(const Toshi::TLString& text, const PPropertyValue& first, const PPropertyValue& second, const PPropertyValue& third)
{
    PPropertyValue values[3];
    values[0] = first;
    values[1] = second;
    values[2] = third;
    return FormatTags(text, 3, values);
}

Toshi::TLString __stdcall ALocale::FormatTags(int textId)
{
    return FormatTags(Toshi::TSystem::GetLocale()->Get(textId), 0, 0);
}

Toshi::TLString __stdcall ALocale::FormatTags(int textId, const PPropertyValue& value)
{
    PPropertyValue values[1];
    values[0] = value;
    return FormatTags(Toshi::TSystem::GetLocale()->Get(textId), 1, values);
}

Toshi::TLString __stdcall ALocale::FormatTags(int textId, const PPropertyValue& first, const PPropertyValue& second)
{
    PPropertyValue values[2];
    values[0] = first;
    values[1] = second;
    return FormatTags(Toshi::TSystem::GetLocale()->Get(textId), 2, values);
}

Toshi::TLString __stdcall ALocale::FormatTags(int textId, const PPropertyValue& first, const PPropertyValue& second, const PPropertyValue& third)
{
    PPropertyValue values[3];
    values[0] = first;
    values[1] = second;
    values[2] = third;
    return FormatTags(Toshi::TSystem::GetLocale()->Get(textId), 3, values);
}
