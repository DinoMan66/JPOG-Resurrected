// ALocale (SimJP.exe): localised names used by the game.
#include "ALocale.h"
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

extern ALocale::MeasurementSystem g_8b64a0;

ALocale::MeasurementSystem __stdcall ALocale::GetMeasurementSystem()
{
    return g_8b64a0;
}

void __stdcall ALocale::SetMeasurementSystem(MeasurementSystem system)
{
    g_8b64a0 = system;
}
