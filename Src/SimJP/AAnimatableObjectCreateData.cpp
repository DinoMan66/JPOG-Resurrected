// AAnimatableObjectCreateData: the settings an animatable object is created from.
#include "AAnimatableObjectCreateData.h"

void AAnimatableObjectCreateData::SetFadeType(AFadeDist::Type type)
{
    m_eFadeType = type;
}

void AAnimatableObjectCreateData::SetRunAnimSpeed(float speed)
{
    m_fRunAnimSpeed = speed;
}

void AAnimatableObjectCreateData::SetWalkAnimSpeed(float speed)
{
    m_fWalkAnimSpeed = speed;
}

void AAnimatableObjectCreateData::SetCached(bool cached)
{
    if (cached)
        m_uiFlags |= 1;
    else
        m_uiFlags &= ~1;
}

void AAnimatableObjectCreateData::SetModelSize(float size)
{
    m_fModelSize = size;
}
