// AEQualities (SimJP.exe): construction and destruction.
#include "AVisitorInterface.h"

float AEQualities::GetDinosaurExperience(const AExperienceModifiers& modifiers) const
{
    ExpQualityComments comment;
    return CalculateDinosaurExperience(modifiers, comment);
}
