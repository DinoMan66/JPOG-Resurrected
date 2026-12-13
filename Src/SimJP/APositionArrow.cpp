// APositionArrow: the arrow that marks a position on the ground.
#include "APositionArrow.h"
#include "AAnimatableObject.h"
#include "TVector.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(APositionArrow)

void APositionArrow::SetWaveFreq(const float& frequency)
{
    m_fWaveFreq = frequency;
}

void APositionArrow::SetWaveAmplitude(const float& amplitude)
{
    m_fWaveAmplitude = amplitude;
}

void APositionArrow::SetTerrainHeightOffset(const float& offset)
{
    m_fTerrainHeightOffset = offset;
}

const Toshi::TVector2& APositionArrow::GetPosition()
{
    return m_oPosition;
}

void APositionArrow::SetVisible(const bool& visible)
{
    m_pAnimObject->SetVisible(visible);
    m_pAnimObject->SetRender(visible, false);
}

void APositionArrow::SetPosition(const Toshi::TVector3& position)
{
    Toshi::TVector2 position2D;
    position2D.SetXZFromVector3(position);
    m_oPosition = position2D;
}
