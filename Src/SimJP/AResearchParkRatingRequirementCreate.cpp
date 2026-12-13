// AResearchParkRatingRequirement (SimJP.exe): creation from the research data.
#include "TNewDelete.h"
#include "AResearchParkRatingRequirement.h"

AResearchRequirement* __stdcall AResearchParkRatingRequirement::Create(const PPropertyValue* values, AResearchItem* item,
    AResearchManager* manager)
{
    return new AResearchParkRatingRequirement;
}
