// AQualities
#include "AActionValues.h"

float __stdcall AQualities::GetOONumTypes()
{
    return 1.0f / NUM_QUALITIES;
}

float AQualities::GetValue(AQualities::QualityTypes type) const
{
    return m_afValues[type];
}

unsigned int AQualities::GetDinoSeenMask() const
{
    return m_uiDinoSeenMask;
}

AQualities::AQualities()
{
    m_uiDinoSeenMask = 0;
    m_afValues[0] = 0.0f;
    m_afValues[1] = 0.0f;
    m_afValues[2] = 0.0f;
}

AQualities::~AQualities()
{
}
