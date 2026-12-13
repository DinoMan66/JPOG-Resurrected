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
    virtual void OnApplyToUnit(AResearchItem* item, AUnit* unit);
    __declspec(dllexport) virtual ~AResearchEffect() {}
};

#endif
