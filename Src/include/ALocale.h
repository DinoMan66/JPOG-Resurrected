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

// How the measurement systems write their units; the texts come from the locale. Not exported; names: guess
class MeasurementFormats
{
public:
    void Create();

    /* 0x00 */ MeasurementSystem m_eSystem;
    /* 0x04 */ Toshi::TPCString m_aoNames[2];           // the names of the measurement systems
};

extern MeasurementFormats g_8b64a0;

MeasurementSystem __stdcall GetMeasurementSystem();
void __stdcall SetMeasurementSystem(MeasurementSystem system);
MeasurementSystem __stdcall FindMeasurementSystem(const Toshi::TPCString& name);
Toshi::TPCString __stdcall GetMeasurementSystemName(MeasurementSystem system);
Toshi::TLString __stdcall FormatMoney(int amount);
void __stdcall FormatMoney(int amount, Toshi::TWString& text);
Toshi::TLString __stdcall GetMonthNameLong(int month);
Toshi::TLString __stdcall GetMonthNameShort(int month);
Toshi::TLString __stdcall FormatDistance(float distance);
void __stdcall FormatDistance(float distance, Toshi::TWString& text);
Toshi::TLString __stdcall FormatDistanceLong(float distance);
void __stdcall FormatDistanceLong(float distance, Toshi::TWString& text);
Toshi::TLString __stdcall FormatDate(Toshi::TDateTime& date);
void __stdcall FormatDate(Toshi::TDateTime& date, Toshi::TWString& text);
Toshi::TLString __stdcall FormatTime(float time);
Toshi::TLString __stdcall MagicFormat(Toshi::TWString& format, int value);   // %$ takes money, %# a time, else a printf format
void __stdcall FormatTime(float time, Toshi::TWString& text);
Toshi::TLString __stdcall FormatTemperature(float temperature);
void __stdcall FormatTemperature(float temperature, Toshi::TWString& text);
Toshi::TLString __stdcall FormatTags(const Toshi::TLString& text);
Toshi::TLString __stdcall FormatTags(const Toshi::TLString& text, const PPropertyValue& value);
Toshi::TLString __stdcall FormatTags(const Toshi::TLString& text, const PPropertyValue& first, const PPropertyValue& second);
Toshi::TLString __stdcall FormatTags(const Toshi::TLString& text, const PPropertyValue& first, const PPropertyValue& second, const PPropertyValue& third);
Toshi::TLString __stdcall FormatTags(int textId);
Toshi::TLString __stdcall FormatTags(int textId, const PPropertyValue& value);
Toshi::TLString __stdcall FormatTags(int textId, const PPropertyValue& first, const PPropertyValue& second);
Toshi::TLString __stdcall FormatTags(int textId, const PPropertyValue& first, const PPropertyValue& second, const PPropertyValue& third);
Toshi::TLString __stdcall FormatTags(const Toshi::TLString& text, int count, PPropertyValue* values);
// The value as a text in the named format; the other values of a text use an empty name
void __stdcall FormatValue(const PPropertyValue& value, const Toshi::TCString& format, Toshi::TWString& text);
}
#endif
