// AAwardRequirement (SimJP.exe): one condition an award has to meet.
#ifndef AAWARDREQUIREMENT_H
#define AAWARDREQUIREMENT_H
#include "TArray.h"
#include "TNodeList.h"

class AAwardItem;
class AAwardManager;
class AUnitFactoryUnitType;
class PPropertyValue;

class AAwardRequirement : public Toshi::TNodeList<AAwardRequirement>::TNode
{
public:
    __declspec(dllexport) AAwardRequirement() {}
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) virtual ~AAwardRequirement() {}
    // name: AAwardVisitorEntryRequirement::IsSatisfied (the base's slot is pure)
    virtual bool IsSatisfied() = 0;

protected:
    static bool __stdcall GetUnitList(const PPropertyValue* value, Toshi::TArray<AUnitFactoryUnitType*>& unitTypes);
};

#endif
