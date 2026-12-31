// The research requirements that hold a list (SimJP.exe): other research items, or units in the park.
#ifndef ARESEARCHLISTREQUIREMENTS_H
#define ARESEARCHLISTREQUIREMENTS_H
#include "AResearchRequirement.h"
#include "TArray.h"

class AResearchItem;
class AResearchManager;
class AUnitFactoryUnitType;
class PPropertyValue;

// One of the items has to be researched already
class __declspec(dllexport) AResearchItemRequirement : public AResearchRequirement
{
public:
    AResearchItemRequirement() : m_aItems(0) {}
    virtual ~AResearchItemRequirement() {}
    virtual bool IsSatisfied();
    static AResearchRequirement* __stdcall Create(const PPropertyValue* values, AResearchItem* item,
                                                  AResearchManager* manager);

private:
    /* 0x10 */ Toshi::TArray<AResearchItem*> m_aItems;
};

// The park has to have a unit of one of the types
class __declspec(dllexport) AResearchUnitInParkRequirement : public AResearchRequirement
{
public:
    AResearchUnitInParkRequirement() : m_aUnitTypes(0) {}
    virtual ~AResearchUnitInParkRequirement() {}
    virtual bool IsSatisfied();
    static AResearchRequirement* __stdcall Create(const PPropertyValue* values, AResearchItem* item,
                                                  AResearchManager* manager);

private:
    /* 0x10 */ Toshi::TArray<AUnitFactoryUnitType*> m_aUnitTypes;
};

#endif
