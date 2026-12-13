// AResearchRequirement (SimJP.exe): the base of the research requirements.
#ifndef ARESEARCHREQUIREMENT_H
#define ARESEARCHREQUIREMENT_H

#include "TNodeList.h"

class AResearchRequirement : public Toshi::TNodeList<AResearchRequirement>::TNode
{
public:
    __declspec(dllexport) AResearchRequirement() {}
    __declspec(dllexport) virtual ~AResearchRequirement() {}
    // name: caller (AResearchItem::AreRequirementsSatisfied)
    virtual bool IsSatisfied() const;
};

#endif
