// AGeomTemplateInstance: the collision shapes of one object.
#include "AGeomTemplate.h"
#include "TNewDelete.h"

AGeomTemplateInstance::AGeomTemplateInstance()
    : m_pTemplate(0), m_pObject(0), m_iRevision(-1), m_aBoneGeoms(10)
{
}

AGeomTemplateInstance::AGeomTemplateInstance(const AGeomTemplate* geomTemplate, AAnimatableObject* object)
    : m_pTemplate(geomTemplate), m_pObject(object), m_iRevision(-1), m_aBoneGeoms(10)
{
    CreateBoneInstances();
}

AGeomTemplateInstance::~AGeomTemplateInstance()
{
}

void AGeomTemplateInstance::Traverse(AGeom::ConstVisitor& visitor, const ATransform& transform) const
{
    ATransform world(transform, GetTransform());
    Toshi::TArray<AGeom*>& geoms = const_cast<Toshi::TArray<AGeom*>&>(m_pTemplate->m_aGeoms);
    for (Toshi::TArray<AGeom*>::Iterator it = geoms.Begin(); it.IsValid(); ++it)
    {
        (*it)->Traverse(visitor, world);
    }
    Toshi::TArray<BoneGeomInstance>& boneGeoms = const_cast<Toshi::TArray<BoneGeomInstance>&>(m_aBoneGeoms);
    for (Toshi::TArray<BoneGeomInstance>::Iterator bone = boneGeoms.Begin(); bone.IsValid(); ++bone)
    {
        (*bone).Traverse(visitor, world);
    }
    visitor.Visit(this, world);
}
