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
extern Toshi::TPCString g_8b64a4[2];         // the names of the measurement systems

ALocale::MeasurementSystem __stdcall ALocale::GetMeasurementSystem()
{
    return g_8b64a0;
}

void __stdcall ALocale::SetMeasurementSystem(MeasurementSystem system)
{
    g_8b64a0 = system;
}

ALocale::MeasurementSystem __stdcall ALocale::FindMeasurementSystem(const Toshi::TPCString& name)
{
    for (int i = 0; i < 2; i++)
    {
        if (name == g_8b64a4[i])
        {
            return static_cast<MeasurementSystem>(i);
        }
    }
    return static_cast<MeasurementSystem>(-1);
}

Toshi::TPCString __stdcall ALocale::GetMeasurementSystemName(MeasurementSystem system)
{
    return g_8b64a4[system];
}
