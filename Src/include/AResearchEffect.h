// AResearchEffect (SimJP.exe): something that a finished research item does.
#ifndef ARESEARCHEFFECT_H
#define ARESEARCHEFFECT_H
#include "TObject.h"
#include "TNodeList.h"

class AResearchItem;
class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class AResearchEffect : public Toshi::TObject, public Toshi::TNodeList<AResearchEffect>::TNode
{
    TOSHI_DECLARE_CLASS(AResearchEffect)

public:
    __declspec(dllexport) AResearchEffect() {}
    virtual void OnAvailable(AResearchItem* item, bool immediate) = 0;
    virtual void OnReceive(AResearchItem* item, bool immediate) = 0;
    virtual void OnRetract(AResearchItem* item, bool immediate) = 0;
    virtual void OnApplyToUnit(AResearchItem* item, AUnit* unit);
    __declspec(dllexport) virtual ~AResearchEffect() {}
};

#endif
