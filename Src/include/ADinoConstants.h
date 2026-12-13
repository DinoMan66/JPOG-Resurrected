// ADinoConstants (SimJP.exe): names of the fixed dinosaur and item categories.
#ifndef ADINOCONSTANTS_H
#define ADINOCONSTANTS_H
#include "TLString.h"

// Localised string numbers, one per enum value.
extern int g_d3390c[];
extern int g_d33914[];
extern int g_d3393c[];
extern int g_d33950[];
extern int g_d33964[];
extern int g_d3397c[];

class ADinoConstants
{
public:
    enum DinoClass { };
    enum DinoClassSizeGroup { };
    enum ItemType { };
    enum Location { };
    enum Period { };

    static Toshi::TLString __stdcall GetDinoClassSizeGroupName(DinoClassSizeGroup group);
    static Toshi::TLString __stdcall GetDinoClassName(DinoClass dinoClass);
    static Toshi::TLString __stdcall GetItemTypeNameLong(ItemType type);
    static Toshi::TLString __stdcall GetItemTypeName(ItemType type);
    static Toshi::TLString __stdcall GetLocationName(Location location);
    static Toshi::TLString __stdcall GetPeriodName(Period period);

public:
    ADinoConstants& operator=(const ADinoConstants& other);
};
#endif
