// AResearchDiseaseFoundRequirement (SimJP.exe)
#ifndef ARESEARCHDISEASEFOUNDREQUIREMENT_H
#define ARESEARCHDISEASEFOUNDREQUIREMENT_H
#include "AResearchRequirement.h"
#include "AUnitDinosaur.h"

class AResearchItem;
class AResearchManager;
class PPropertyValue;

class AResearchDiseaseFoundRequirement : public AResearchRequirement
{
public:
    __declspec(dllexport) AResearchDiseaseFoundRequirement(DISEASE_TYPES eDisease)
    {
        m_eDisease = eDisease;
    }
    static AResearchRequirement* __stdcall Create(const PPropertyValue* value, AResearchItem* item, AResearchManager* manager);
    virtual ~AResearchDiseaseFoundRequirement();
    virtual bool IsSatisfied();

private:
    /* 0x10 */ DISEASE_TYPES m_eDisease;
};

#endif
