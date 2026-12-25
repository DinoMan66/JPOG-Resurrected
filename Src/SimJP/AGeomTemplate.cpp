// AGeomTemplate: the collision shapes of a kind of unit, some of them attached to bones.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AGeomTemplate.h"
#include "TNewDelete.h"

AGeomTemplate::AGeomTemplate()
    : m_iRevision(-1), m_aGeoms(10), m_aBoneGeoms(10)
{
}

void AGeomTemplate::AddBoneGeom(AGeom* geom, const Toshi::TPCString& boneName)
{
    m_iRevision++;
    BoneGeom bone;
    bone.m_pGeom = geom;
    bone.m_oBoneName = boneName;
    bone.m_iBone = -1;
    m_aBoneGeoms.Add(bone);
}

void AGeomTemplate::AddGeom(AGeom* geom)
{
    m_aGeoms.Add(geom);
}

AGeomTemplateInstance* AGeomTemplate::CreateInstance(AAnimatableObject* object) const
{
    return new AGeomTemplateInstance(this, object);
}
