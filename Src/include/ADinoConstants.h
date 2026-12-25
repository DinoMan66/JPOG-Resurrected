// ADinoConstants (SimJP.exe): names of the fixed dinosaur and item categories.
#ifndef ADINOCONSTANTS_H
#define ADINOCONSTANTS_H
#include "TLString.h"
#include "TPString.h"

// The English names that the Translate functions read; file statics, not exported.
extern const char* g_840d40[];      // 3 rarity names
extern const char* g_840d4c[];      // 2 period names
extern const char* g_840d54[];      // 4 location names

class ADinoConstants
{
public:
    enum DinoClass { };
    enum DinoClassEatGroup { };
    enum DinoClassSizeGroup { };
    enum DinoWorth { };
    enum ItemType { };
    enum Location { };
    enum Period { };
    enum Rarity { };

    static Toshi::TLString __stdcall GetDinoClassSizeGroupName(DinoClassSizeGroup group);
    static Toshi::TLString __stdcall GetDinoClassName(DinoClass dinoClass);
    static Toshi::TLString __stdcall GetItemTypeNameLong(ItemType type);
    static Toshi::TLString __stdcall GetItemTypeName(ItemType type);
    static Toshi::TLString __stdcall GetLocationName(Location location);
    static Toshi::TLString __stdcall GetPeriodName(Period period);
    static Rarity __stdcall TranslateRarityName(const Toshi::TPCString& name);
    static Period __stdcall TranslatePeriodName(const Toshi::TPCString& name);
    static Location __stdcall TranslateLocationName(const Toshi::TPCString& name);

    // localised string numbers, one per enum value
    static const int RarityNames[];
    static const int PeriodNames[];
    static const int LocationNames[];
    static const int ItemTypeNames[];
    static const int ItemTypeNamesLong[];
    static const int DinoClassNames[];
    static const int DinoClassEatGroupNames[];
    static const int DinoClassSizeGroupNames[];

public:
    ADinoConstants& operator=(const ADinoConstants& other);

public:
    static Toshi::TLString __stdcall GetDinoClassEatGroupName(DinoClassEatGroup);
    enum ItemScore { };
    static const int ItemScoreNames[];
    static Toshi::TLString __stdcall GetItemScoreName(ItemScore);

public:
    static Toshi::TLString __stdcall GetRarityName(ADinoConstants::Rarity rarity);
};
#endif
