// AAwardVisitorSafetyRequirement (SimJP.exe): the visitor safety an award needs.
#ifndef AAWARDVISITORSAFETYREQUIREMENT_H
#define AAWARDVISITORSAFETYREQUIREMENT_H
#include "AAwardRequirement.h"

class AAwardVisitorSafetyRequirement : public AAwardRequirement
{
public:
    __declspec(dllexport) AAwardVisitorSafetyRequirement() {}
    virtual ~AAwardVisitorSafetyRequirement();
    static AAwardRequirement* __stdcall Create(const PPropertyValue* value, AAwardItem* item, AAwardManager* manager);
    virtual bool IsSatisfied();

private:
    // size from AAwardVisitorSafetyRequirement::Create's allocation (0x14)
    /* 0x10 */ int m_iSafety;                 // name: guess (Create reads it from the value)
};

#endif
