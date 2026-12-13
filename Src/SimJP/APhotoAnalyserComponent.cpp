// APhotoAnalyserComponent: one part of the scoring of a photograph.
#include "APhotoAnalyserComponent.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(APhotoAnalyserComponent)

const float& APhotoAnalyserComponent::GetScoreMultiplier()
{
    return m_fScoreMultiplier;
}

void APhotoAnalyserComponent::SetScoreMultiplier(float multiplier)
{
    m_fScoreMultiplier = multiplier;
}

void APhotoAnalyserComponent::LoadAnalyserSettings()
{
}

void APhotoAnalyserComponent::SetAnalyserRange(float range)
{
    m_fAnalyserRange = range;
}

float APhotoAnalyserComponent::DetermineScore(const Toshi::TVector2& position, const Toshi::TVector2& facing, const float& distance)
{
    return 1.0f;
}

APhotoAnalyser* APhotoAnalyserComponent::GetOwner()
{
    return m_pOwner;
}

APhotoAnalyserComponent::~APhotoAnalyserComponent()
{
}
