// AGeomRayIntersectResult: where a ray hits a collision shape.
#include "AGeomRayIntersectResult.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AGeomRayIntersectResult)

float AGeomRayIntersectResult::GetTime() const
{
    return m_fTime;
}

const AGeom* AGeomRayIntersectResult::GetGeom() const
{
    return m_pGeom;
}

void AGeomRayIntersectResult::Set(const AGeom* geom, float time)
{
    if (m_pGeom == 0 || m_fTime > time)
    {
        m_pGeom = geom;
        m_fTime = time;
    }
}
