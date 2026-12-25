// AGeomTemplateInstance: the shapes that follow bones.
#include "AGeomTemplate.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AGeomTemplateInstance::BoneGeomInstance)
void AGeomTemplateInstance::CreateBoneInstances()
{
    if (m_pObject)
    {
        int numBoneGeoms = m_pTemplate->m_aBoneGeoms.Count();
        m_aBoneGeoms.SetCount(numBoneGeoms);
        for (int i = 0; i < numBoneGeoms; i++)
        {
            const AGeom* geom = m_pTemplate->m_aBoneGeoms[i].m_pGeom;
            if (geom)
            {
                m_aBoneGeoms[i].Set(geom, i);
                m_aBoneGeoms[i].SetName(geom->GetName());
            }
        }
        m_iRevision = m_pTemplate->m_iRevision;
    }
}

void AGeomTemplateInstance::BoneGeomInstance::Traverse(AGeom::ConstVisitor& visitor, const ATransform& transform) const
{
    m_pGeom->Traverse(visitor, ATransform(transform, m_oTransform));
}

bool AGeomTemplateInstance::BoneGeomInstance::Imp_FindRayIntersect(const ATransform& transform, const Toshi::TVector3& start,
                                                                   const Toshi::TVector3& direction, float maxDistance,
                                                                   AGeomRayIntersectResult& result) const
{
    ATransform world;
    world.f64cc00(transform);
    world.f64f4c0(m_pGeom->GetTransform());
    return m_pGeom->Imp_FindRayIntersect(world, start, direction, maxDistance, result);
}

bool AGeomTemplateInstance::Imp_FindIntersect(const ATransform& transform, const AGeom* other, const ATransform& otherTransform,
                                              AGeomIntersectResult& result) const
{
    bool hit = false;
    Toshi::TArray<AGeom*>& geoms = const_cast<Toshi::TArray<AGeom*>&>(m_pTemplate->m_aGeoms);
    for (Toshi::TArray<AGeom*>::Iterator it = geoms.Begin(); it.IsValid(); ++it)
    {
        ATransform world;
        world.f64cc00(transform);
        world.f64f4c0((*it)->GetTransform());
        hit |= (*it)->Imp_FindIntersect(world, other, otherTransform, result);
    }
    Toshi::TArray<BoneGeomInstance>& boneGeoms = const_cast<Toshi::TArray<BoneGeomInstance>&>(m_aBoneGeoms);
    for (Toshi::TArray<BoneGeomInstance>::Iterator bone = boneGeoms.Begin(); bone.IsValid(); ++bone)
    {
        ATransform world;
        world.f64cc00(transform);
        world.f64f4c0((*bone).GetGeom()->GetTransform());
        hit |= (*bone).GetGeom()->Imp_FindIntersect(world, other, otherTransform, result);
    }
    return hit;
}

bool AGeomTemplateInstance::BoneGeomInstance::Imp_FindIntersect(const ATransform& transform, const AGeom* other, const ATransform& otherTransform,
                                                                AGeomIntersectResult& result) const
{
    return m_pGeom->Imp_FindIntersect(transform, other, otherTransform, result);
}
