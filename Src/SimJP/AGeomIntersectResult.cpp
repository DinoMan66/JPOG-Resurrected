// AGeomIntersectResult: where two collision shapes touch.
#include "AGeomIntersectResult.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AGeomIntersectResult)

const AGeom* AGeomIntersectResult::GetGeomB() const
{
    return m_pGeomB;
}

const AGeom* AGeomIntersectResult::GetGeomA() const
{
    return m_pGeomA;
}

void AGeomIntersectResult::Set(const AGeom* geomA, const AGeom* geomB)
{
    m_pGeomA = geomA;
    m_pGeomB = geomB;
}
