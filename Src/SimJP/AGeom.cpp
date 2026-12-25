// AGeom: a collision primitive placed in space.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AGeom.h"
#include "TNewDelete.h"
#include "APrim.h"
#include "AGeomRayIntersectResult.h"
#include "AGeomIntersectResult.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AGeom)

const APrim* AGeom::GetPrim() const
{
    return m_pPrim;
}

const Toshi::TVector3& AGeom::GetTranslate() const
{
    return m_oTransform.GetTranslate();
}

void AGeom::UpdateGeom()
{
}

AGeom::AGeom(const APrim* prim, const ATransform& transform)
    : m_pPrim(const_cast<APrim*>(prim)), m_oTransform(transform)
{
}

void AGeom::SetTranslate(const Toshi::TVector3& translate)
{
    m_oTransform.f64f4a0(translate);
}

AGeom& AGeom::operator=(const AGeom& other)
{
    if (this != &other)
    {
        m_pPrim = other.m_pPrim;
        m_oTransform.f64cc00(other.m_oTransform);
    }
    return *this;
}

bool AGeom::Imp_FindRayIntersect(const ATransform& transform, const Toshi::TVector3& start, const Toshi::TVector3& direction,
                                 float maxDistance, AGeomRayIntersectResult& result) const
{
    bool hit = false;
    if (m_pPrim != 0)
    {
        float time = APrim::FindPrimRayIntersect(m_pPrim, &transform, start, direction, maxDistance);
        if (time >= 0.0f)
        {
            hit = true;
            result.Set(this, time);
        }
    }
    return hit;
}

bool AGeom::Imp_FindIntersect(const ATransform& transform, const AGeom* other, const ATransform& otherTransform,
                              AGeomIntersectResult& result) const
{
    bool hit = false;
    if (other->m_pPrim != 0 && m_pPrim != 0)
    {
        hit = APrim::FindPrimIntersect(m_pPrim, &transform, other->m_pPrim, &otherTransform, result);
    }
    return hit;
}
