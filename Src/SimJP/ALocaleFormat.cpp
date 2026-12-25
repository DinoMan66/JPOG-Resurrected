// ALocale: distances, dates, times, money and temperatures as text for the user interface.
#include "ALocale.h"
#include "TLString.h"
#include "TSystem.h"

Toshi::TLString ALocale::FormatDistance(float distance)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TWString text;
    FormatDistance(distance, text);
    return locale->GetTemporary(text);
}

Toshi::TLString ALocale::FormatDistanceLong(float distance)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TWString text;
    FormatDistanceLong(distance, text);
    return locale->GetTemporary(text);
}

Toshi::TLString ALocale::FormatDate(Toshi::TDateTime& date)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TWString text;
    FormatDate(date, text);
    return locale->GetTemporary(text);
}

Toshi::TLString ALocale::FormatTime(float time)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TWString text;
    FormatTime(time, text);
    return locale->GetTemporary(text);
}

Toshi::TLString ALocale::FormatMoney(int money)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TWString text;
    FormatMoney(money, text);
    return locale->GetTemporary(text);
}

Toshi::TLString ALocale::FormatTemperature(float temperature)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TWString text;
    FormatTemperature(temperature, text);
    return locale->GetTemporary(text);
}
