// AResearchVaccineFoundEffect (SimJP.exe): the effect of finding a vaccine by research.
#ifndef ARESEARCHVACCINEFOUNDEFFECT_H
#define ARESEARCHVACCINEFOUNDEFFECT_H
#include "AResearchEffect.h"
#include "TObject.h"

class AResearchItem;
class AResearchManager;
class PPropertyValue;

using Toshi::TClass;
using Toshi::TObject;

class AResearchVaccineFoundEffect : public AResearchEffect
{
    TOSHI_DECLARE_CLASS(AResearchVaccineFoundEffect)

public:
    __declspec(dllexport) AResearchVaccineFoundEffect(unsigned int vaccine) : m_uiVaccine(vaccine)
    {
    }
    static AResearchEffect* __stdcall Create(const PPropertyValue* value, AResearchItem* item, AResearchManager* manager);
    virtual ~AResearchVaccineFoundEffect();

public:
    virtual void OnRetract(AResearchItem* item, bool immediate);
    virtual void OnAvailable(AResearchItem* item, bool immediate);
    virtual void OnReceive(AResearchItem* item, bool immediate);
private:
    /* 0x10 */ unsigned int m_uiVaccine;      // name: guess (what the constructor is given)
};

#endif
