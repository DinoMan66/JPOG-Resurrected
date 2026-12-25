// What finished research does (SimJP.exe).
#ifndef ARESEARCHEFFECTS_H
#define ARESEARCHEFFECTS_H
#include "AResearchEffect.h"
#include "TObject.h"

class ASaveData;
class AActiveUnit;
class AUnit;

class AResearchItem;
class AResearchManager;
class AUnitFactoryUnitType;
class PPropertyValue;

using Toshi::TClass;
using Toshi::TObject;

class AResearchBuildUnitEffect : public AResearchEffect
{
    TOSHI_DECLARE_CLASS(AResearchBuildUnitEffect)

public:
    __declspec(dllexport) AResearchBuildUnitEffect() {}
    static AResearchEffect* __stdcall Create(const PPropertyValue* value, AResearchItem* item, AResearchManager* manager);
    virtual ~AResearchBuildUnitEffect();
    virtual void OnAvailable(AResearchItem* item, bool immediate);
    virtual void OnReceive(AResearchItem* item, bool immediate);
    virtual void OnRetract(AResearchItem* item, bool immediate);

private:
    /* 0x10 */ AUnitFactoryUnitType* m_pUnitType;
};

class AResearchFeatureEffect : public AResearchEffect
{
    TOSHI_DECLARE_CLASS(AResearchFeatureEffect)

public:
    __declspec(dllexport) AResearchFeatureEffect() {}
    virtual ~AResearchFeatureEffect();
    virtual void OnAvailable(AResearchItem* item, bool immediate);
    virtual void OnReceive(AResearchItem* item, bool immediate);
    virtual void OnRetract(AResearchItem* item, bool immediate);

public:
    static AResearchEffect* __stdcall Create(const PPropertyValue* value, AResearchItem* item, AResearchManager* manager);
};

#endif
