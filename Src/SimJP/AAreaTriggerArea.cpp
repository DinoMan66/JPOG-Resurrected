// AAreaTrigger: construction and the area.
#include "AAreaTrigger.h"
#include "TNewDelete.h"

AAreaTrigger::AAreaTrigger()
    : m_apParticles(10)
    , m_oTargetPos(Toshi::TVector2::VEC_ZERO)
{
}

AAreaTrigger::~AAreaTrigger()
{
    DestroyParticles();
}

void AAreaTrigger::SetTriggerArea(Toshi::TVector2* points, int version)
{
    m_oAreaTrigger.CreateBoundingBox(points);
    bool visible = m_apParticles.Count() > 0;
    DestroyParticles();
    SetVisible(visible);
    if (m_oTargetPos.IsEqual(Toshi::TVector2::VEC_ZERO))
    {
        SetTargetPosToCenterOfArea();
    }
}

bool AAreaTrigger::IsPositionInArea(const Toshi::TVector2& position)
{
    return m_oAreaTrigger.IsInsideBox(position, 0.0f, Toshi::TVector2::VEC_ZERO);
}
