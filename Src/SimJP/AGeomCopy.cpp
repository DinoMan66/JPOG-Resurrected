// AGeom: copies and intersection tests with its own transform.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AGeom.h"
#include "AGeomIntersectResult.h"
#include "TNewDelete.h"

AGeom::AGeom(const AGeom& other)
    : Toshi::TObject(other), m_pPrim(other.m_pPrim), m_oTransform(other.m_oTransform)
{
}

AGeom* AGeom::Clone() const
{
    AGeom* geom = new AGeom(m_pPrim, m_oTransform);
    geom->m_oName = m_oName;
    return geom;
}

bool AGeom::FindRayIntersect(const Toshi::TVector3& start, const Toshi::TVector3& direction, float maxDistance, AGeomRayIntersectResult& result) const
{
    return Imp_FindRayIntersect(m_oTransform, start, direction, maxDistance, result);
}

bool AGeom::FindIntersect(const AGeom* other, AGeomIntersectResult& result) const
{
    if (Imp_FindIntersect(m_oTransform, other, other->m_oTransform, result))
    {
        result.Set(this, other);
        return true;
    }
    return false;
}

void AGeom::Traverse(ConstVisitor& visitor, const ATransform& transform) const
{
    visitor.Visit(this, ATransform(transform, m_oTransform));
}
