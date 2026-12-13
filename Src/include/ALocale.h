// ALocale (SimJP.exe): localised names used by the game.
#ifndef ALOCALE_H
#define ALOCALE_H
#include "TLString.h"

class PPropertyValue;

namespace ALocale
{
enum MeasurementSystem
{
    MEASUREMENTSYSTEM_FORCE_DWORD = 0x7FFFFFFF
};

MeasurementSystem __stdcall GetMeasurementSystem();
void __stdcall SetMeasurementSystem(MeasurementSystem system);
Toshi::TLString __stdcall GetMonthNameLong(int month);
Toshi::TLString __stdcall GetMonthNameShort(int month);
Toshi::TLString __stdcall FormatTags(const Toshi::TLString& text);
Toshi::TLString __stdcall FormatTags(const Toshi::TLString& text, int count, PPropertyValue* values);
}
#endif
