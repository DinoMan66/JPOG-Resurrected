// AResearchSerumFoundEffect (SimJP.exe): the effect of finding a serum by research.
#ifndef ARESEARCHSERUMFOUNDEFFECT_H
#define ARESEARCHSERUMFOUNDEFFECT_H
#include "AResearchEffect.h"
#include "TObject.h"

class AResearchItem;

using Toshi::TClass;
using Toshi::TObject;

class AResearchSerumFoundEffect : public AResearchEffect
{
    TOSHI_DECLARE_CLASS(AResearchSerumFoundEffect)

public:
    virtual ~AResearchSerumFoundEffect();

public:
    virtual void OnRetract(AResearchItem* item, bool immediate);
    virtual void OnReceive(AResearchItem* item, bool immediate);
    virtual void OnAvailable(AResearchItem* item, bool immediate);
};

#endif
