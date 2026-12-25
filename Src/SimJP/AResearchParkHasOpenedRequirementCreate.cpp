// AResearchParkHasOpenedRequirement (SimJP.exe): creation from the research data.
#include "TNewDelete.h"
#include "AResearchParkHasOpenedRequirement.h"

AResearchRequirement* __stdcall AResearchParkHasOpenedRequirement::Create(const PPropertyValue* values, AResearchItem* item,
    AResearchManager* manager)
{
    return new AResearchParkHasOpenedRequirement;
}
