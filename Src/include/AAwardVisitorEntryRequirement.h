// AAwardVisitorEntryRequirement (SimJP.exe): the visitor count an award needs.
#ifndef AAWARDVISITORENTRYREQUIREMENT_H
#define AAWARDVISITORENTRYREQUIREMENT_H
#include "AAwardRequirement.h"

class AAwardVisitorEntryRequirement : public AAwardRequirement
{
public:
    __declspec(dllexport) AAwardVisitorEntryRequirement() {}
    virtual ~AAwardVisitorEntryRequirement();
    static AAwardRequirement* __stdcall Create(const PPropertyValue* value, AAwardItem* item, AAwardManager* manager);
    virtual bool IsSatisfied();

private:
    // size from AAwardVisitorEntryRequirement::Create's allocation (0x18)
    /* 0x10 */ int m_iType;                 // name: string "type" (Create)
    /* 0x14 */ int m_iCount;                // name: string "count" (Create)
};

#endif
