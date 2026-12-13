// AEQualities (SimJP.exe): construction and destruction.
#include "AVisitorInterface.h"

AEQualities::AEQualities()
{
}

AEQualities::~AEQualities()
{
}

float AEQualities::GetDinosaurExperience(const AExperienceModifiers& modifiers) const
{
    ExpQualityComments comment;
    return CalculateDinosaurExperience(modifiers, comment);
}
