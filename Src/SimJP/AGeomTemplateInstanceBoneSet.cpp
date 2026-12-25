// AGeomTemplateInstance::BoneGeomInstance: setting and copying.
#include "AGeomTemplate.h"

void AGeomTemplateInstance::BoneGeomInstance::Set(const AGeom* geom, int bone)
{
    m_pGeom = geom;
    m_iBone = bone;
    m_pPrim = 0;
}

AGeomTemplateInstance::BoneGeomInstance::BoneGeomInstance(const BoneGeomInstance& other)
    : AGeom(other), m_pGeom(other.m_pGeom), m_iBone(other.m_iBone)
{
}

AGeomTemplateInstance::BoneGeomInstance::BoneGeomInstance(const AGeom* geom, int bone)
    : m_pGeom(geom), m_iBone(bone)
{
}
