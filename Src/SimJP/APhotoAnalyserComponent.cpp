// APhotoAnalyserComponent: one part of the scoring of a photograph.
#include "APhotoAnalyserComponent.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(APhotoAnalyserComponent)

APhotoAnalyserComponent::APhotoAnalyserComponent()
{
    m_pOwner = 0;
    m_fScoreMultiplier = 200.0f;
    m_fAnalyserRange = 100.0f;
}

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

APhotoAnalyserComponent::APhotoAnalyserComponent(float range, APhotoAnalyser* analyser)
{
    m_fAnalyserRange = range;
    m_fScoreMultiplier = 200.0f;
    m_pOwner = analyser;
}
