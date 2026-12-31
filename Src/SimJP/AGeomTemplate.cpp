// AGeomTemplate: the collision shapes of a kind of unit, some of them attached to bones.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AGeomTemplate.h"
#include "TNewDelete.h"

AGeomTemplate::AGeomTemplate()
    : m_iRevision(-1), m_aGeoms(10), m_aBoneGeoms(10)
{
}

// The shapes are deleted here: the template owns them.
AGeomTemplate::~AGeomTemplate()
{
    for (Toshi::TArray<AGeom*>::Iterator it = m_aGeoms.Begin(); it != Toshi::TArray<AGeom*>::Iterator(&m_aGeoms); ++it)
    {
        delete *it.operator->();
        *it.operator->() = 0;
    }
    m_aGeoms.SetCount(0);
    for (Toshi::TArray<BoneGeom>::Iterator bone = m_aBoneGeoms.Begin(); bone != Toshi::TArray<BoneGeom>::Iterator(&m_aBoneGeoms); ++bone)
    {
        delete bone.operator->()->m_pGeom;
        bone.operator->()->m_pGeom = 0;
    }
    m_aBoneGeoms.SetCount(0);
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
