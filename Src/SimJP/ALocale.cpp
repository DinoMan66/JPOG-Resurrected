// ALocale (SimJP.exe): localised names used by the game.
#include "ALocale.h"
#include "TDateTime.h"
#include "TLString.h"
#include "TMath.h"
#include "TSystem.h"

Toshi::TLString ALocale::GetMonthNameLong(int month)
{
    return Toshi::TSystem::GetLocale()->Get(month + 0x1c13);
}

Toshi::TLString ALocale::GetMonthNameShort(int month)
{
    return Toshi::TSystem::GetLocale()->Get(month + 0x1c1f);
}

Toshi::TLString __stdcall ALocale::FormatTags(const Toshi::TLString& text)
{
    return FormatTags(text, 0, NULL);
}

// The format with its first "%$" replaced by the value as money, or else its first "%#" by the value as a time;
// any other format is used as a printf format for the value
Toshi::TLString __stdcall ALocale::MagicFormat(Toshi::TWString& format, int value)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TWString text;
    int pos = format.Find(L"%$", 0);
    if (pos >= 0)
    {
        text = format.Mid(0, pos);
        text.Concat(*FormatMoney(value), -1);
        text.Concat(format.Mid(pos + 2, format.Length() - pos - 2), -1);
    }
    else
    {
        pos = format.Find(L"%#", 0);
        if (pos >= 0)
        {
            text = format.Mid(0, pos);
            text.Concat(*FormatTime(value), -1);
            text.Concat(format.Mid(pos + 2, format.Length() - pos - 2), -1);
        }
        else
        {
            text.Format(format, value);
        }
    }
    return locale->GetTemporary(text);
}

ALocale::MeasurementSystem __stdcall ALocale::GetMeasurementSystem()
{
    return g_8b64a0.m_eSystem;
}

void __stdcall ALocale::SetMeasurementSystem(MeasurementSystem system)
{
    g_8b64a0.m_eSystem = system;
}

ALocale::MeasurementSystem __stdcall ALocale::FindMeasurementSystem(const Toshi::TPCString& name)
{
    for (int i = 0; i < 2; i++)
    {
        if (name == g_8b64a0.m_aoNames[i])
        {
            return static_cast<MeasurementSystem>(i);
        }
    }
    return static_cast<MeasurementSystem>(-1);
}

Toshi::TPCString __stdcall ALocale::GetMeasurementSystemName(MeasurementSystem system)
{
    return g_8b64a0.m_aoNames[system];
}

// "day month year hour:minute:second"; the names of the months are strings 7199 to 7210 of the locale
void ALocale::FormatDate(Toshi::TDateTime& date, Toshi::TWString& text)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    text.Format(L"%d %s %d %d:%02d:%02d", date.day, (*locale->Get(Toshi::TMath::Min(11, (int)date.month) + 7199)).GetString(0),
                date.year, date.hour, date.minute, date.second);
}

// the amount with the currency in front and the thousands separated; the texts 7182 / 7183 are the currency for minus and plus
void ALocale::FormatMoney(int money, Toshi::TWString& text)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    const unsigned short* currency;
    if (money < 0)
    {
        money = -money;
        currency = (*locale->Get(7182)).GetString(0);
    }
    else
    {
        currency = (*locale->Get(7183)).GetString(0);
    }
    const unsigned short* separator = (*locale->Get(7184)).GetString(0);
    int billions = (money / 1000000000) % 1000000;
    int millions = (money / 1000000) % 1000;
    int thousands = (money / 1000) % 1000;
    int units = money % 1000;
    if (money < 1000)
    {
        text.Format(L"%s%d", currency, units);
    }
    else if (money < 1000000)
    {
        text.Format(L"%s%d%s%03d", currency, thousands, separator, units);
    }
    else if (money < 1000000000)
    {
        text.Format(L"%s%d%s%03d%s%03d", currency, millions, separator, thousands, separator, units);
    }
    else
    {
        text.Format(L"%s%d%s%03d%s%03d%s%03d", currency, billions, separator, millions, separator, thousands, separator, units);
    }
}
