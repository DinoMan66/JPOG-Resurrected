// AResearchVaccineFoundEffect (SimJP.exe): the effect of finding a vaccine by research.
#ifndef ARESEARCHVACCINEFOUNDEFFECT_H
#define ARESEARCHVACCINEFOUNDEFFECT_H
#include "AResearchEffect.h"
#include "TObject.h"

class AResearchItem;

using Toshi::TClass;
using Toshi::TObject;

class AResearchVaccineFoundEffect : public AResearchEffect
{
    TOSHI_DECLARE_CLASS(AResearchVaccineFoundEffect)

public:
    virtual ~AResearchVaccineFoundEffect();

public:
    virtual void OnRetract(AResearchItem* item, bool immediate);
    virtual void OnAvailable(AResearchItem* item, bool immediate);
};

#endif
