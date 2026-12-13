// APhotoAnalyser: scores the photographs the player takes.
#include "APhotoAnalyser.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(APhotoAnalyser)

const float& APhotoAnalyser::GetAnalyserRange()
{
    return m_fAnalyserRange;
}

void APhotoAnalyser::SetScoreWeightsFromConstants()
{
}

const ADinoAnalyserComponent& APhotoAnalyser::GetDinoAnalyser() const
{
    return *m_pDinoAnalyser;
}

APhotoAlbum* APhotoAnalyser::GetParentAlbum()
{
    return m_pParentAlbum;
}

void APhotoAnalyser::SetDefaultScoreWeights()
{
    m_fWeight10 = 0.7f;
    m_fWeight0C = 0.1f;
    m_fWeight14 = 0.1f;
    m_fWeight18 = 0.1f;
}
