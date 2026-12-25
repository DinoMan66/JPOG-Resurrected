// AResearchParkHasOpenedRequirement (SimJP.exe)
#ifndef ARESEARCHPARKHASOPENEDREQUIREMENT_H
#define ARESEARCHPARKHASOPENEDREQUIREMENT_H
#include "AResearchRequirement.h"

class AResearchItem;
class AResearchManager;
class PPropertyValue;

class AResearchParkHasOpenedRequirement : public AResearchRequirement
{
public:
    virtual ~AResearchParkHasOpenedRequirement();

public:
    __declspec(dllexport) AResearchParkHasOpenedRequirement() {}

    static AResearchRequirement* __stdcall Create(const PPropertyValue* values, AResearchItem* item,
                                                  AResearchManager* manager);

private:
    /* 0x10 */ int m_unk10;

public:
    virtual bool IsSatisfied();
};

#endif
