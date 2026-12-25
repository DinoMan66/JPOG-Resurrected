// AResearchSerumFoundEffect (SimJP.exe): the effect of finding a serum by research.
#ifndef ARESEARCHSERUMFOUNDEFFECT_H
#define ARESEARCHSERUMFOUNDEFFECT_H
#include "AResearchEffect.h"
#include "TObject.h"

class AResearchItem;

class AResearchManager;
class AUnitFactoryUnitType;
class PPropertyValue;

using Toshi::TClass;
using Toshi::TObject;

class AResearchSerumFoundEffect : public AResearchEffect
{
    TOSHI_DECLARE_CLASS(AResearchSerumFoundEffect)

public:
    __declspec(dllexport) AResearchSerumFoundEffect(unsigned int serum) : m_uiSerum(serum)
    {
    }
    virtual ~AResearchSerumFoundEffect();

public:
    virtual void OnRetract(AResearchItem* item, bool immediate);
    virtual void OnReceive(AResearchItem* item, bool immediate);
    virtual void OnAvailable(AResearchItem* item, bool immediate);
private:
    /* 0x10 */ unsigned int m_uiSerum;      // name: guess (what the constructor is given)

public:
    static AResearchEffect* __stdcall Create(const PPropertyValue* value, AResearchItem* item, AResearchManager* manager);
};

#endif
