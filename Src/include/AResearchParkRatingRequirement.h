// AResearchParkRatingRequirement (SimJP.exe): the park rating a research item needs.
#ifndef ARESEARCHPARKRATINGREQUIREMENT_H
#define ARESEARCHPARKRATINGREQUIREMENT_H

#include "AResearchRequirement.h"

class AResearchItem;
class AResearchManager;
class PPropertyValue;

class AResearchParkRatingRequirement : public AResearchRequirement
{
public:
    virtual ~AResearchParkRatingRequirement();
    virtual bool IsSatisfied();

public:
    __declspec(dllexport) AResearchParkRatingRequirement() {}

    static AResearchRequirement* __stdcall Create(const PPropertyValue* values, AResearchItem* item,
                                                  AResearchManager* manager);

private:
    /* 0x10 */ int m_unk10;
};

#endif
