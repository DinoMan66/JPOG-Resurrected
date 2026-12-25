// AAwardDinoInParkRequirement (SimJP.exe): the park needs a dinosaur of one of the given types.
#ifndef AAWARDDINOINPARKREQUIREMENT_H
#define AAWARDDINOINPARKREQUIREMENT_H
#include "AAwardRequirement.h"
#include "TArray.h"

class AAwardItem;
class AAwardManager;
class AUnitFactoryUnitType;
class PPropertyValue;

class __declspec(dllexport) AAwardDinoInParkRequirement : public AAwardRequirement
{
public:
    AAwardDinoInParkRequirement() : m_iDNA(0), m_aUnitTypes(0) {}
    static AAwardRequirement* __stdcall Create(const PPropertyValue* value, AAwardItem* item, AAwardManager* manager);
    virtual bool IsSatisfied();

private:
    /* 0x10 */ int m_iDNA;                                          // name: string "dna" (Create)
    /* 0x14 */ Toshi::TArray<AUnitFactoryUnitType*> m_aUnitTypes;   // name: string "unit" (Create)
};

#endif
