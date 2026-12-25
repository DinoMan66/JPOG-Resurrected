// ACorporateInfo: destruction.
#include "AMission.h"

ACorporateInfo::~ACorporateInfo()
{
}

void ACorporateInfo::TimeUpdate(float deltaTime, float time)
{
    if (time > m_fNextUpdateTime)
    {
        UpdateCPHIL(deltaTime, time);
    }
}
