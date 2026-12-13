// AAwardRequirement (SimJP.exe): one condition an award has to meet.
#ifndef AAWARDREQUIREMENT_H
#define AAWARDREQUIREMENT_H
#include "TNodeList.h"

class AAwardRequirement : public Toshi::TNodeList<AAwardRequirement>::TNode
{
public:
    virtual ~AAwardRequirement();
    // name: caller (AAwardItem::AreRequirementsSatisfied)
    virtual bool IsSatisfied() const;
};

#endif
