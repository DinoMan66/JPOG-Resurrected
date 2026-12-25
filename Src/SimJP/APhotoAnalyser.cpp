// APhotoAnalyser: scores the photographs the player takes.
#include "APhotoAnalyser.h"
#include "TNewDelete.h"
#include "ADinoAnalyserComponent.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(APhotoAnalyser)

APhotoAnalyser::APhotoAnalyser()
    : m_pParentAlbum(0),
      m_fAnalyserRange(56.0f)
{
    m_apComponents[COMPONENT_TERRAIN] = 0;
    m_apComponents[COMPONENT_DINOSAUR] = 0;
    m_apComponents[COMPONENT_TREE] = 0;
    m_apComponents[COMPONENT_WILDLIFE] = 0;
}

const float& APhotoAnalyser::GetAnalyserRange()
{
    return m_fAnalyserRange;
}

void APhotoAnalyser::SetScoreWeightsFromConstants()
{
}

const ADinoAnalyserComponent& APhotoAnalyser::GetDinoAnalyser() const
{
    return *static_cast<ADinoAnalyserComponent*>(m_apComponents[COMPONENT_DINOSAUR]);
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

float APhotoAnalyser::DeterminePhotoScore(const Toshi::TVector2& topLeft, const Toshi::TVector2& bottomRight, const float& scale)
{
    return static_cast<ADinoAnalyserComponent*>(m_apComponents[COMPONENT_DINOSAUR])->DetermineScore(topLeft, bottomRight, scale);
}

// (The spelling is the one the game exports.)
float APhotoAnalyser::GetAccumlatedWeights()
{
    float weights = 0.0f;
    weights += m_fWeight0C;
    weights += m_fWeight10;
    weights += m_fWeight14;
    weights += m_fWeight18;
    return weights;
}

APhotoAnalyser::~APhotoAnalyser()
{
    for (int i = 0; i < NUM_COMPONENTS; i++)
    {
        if (m_apComponents[i])
        {
            delete m_apComponents[i];
        }
    }
}
