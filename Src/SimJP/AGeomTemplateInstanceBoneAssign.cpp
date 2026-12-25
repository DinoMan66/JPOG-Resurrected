// AGeomTemplateInstance::BoneGeomInstance: assignment, which calls Set out of line.
#include "AGeomTemplate.h"

AGeomTemplateInstance::BoneGeomInstance& AGeomTemplateInstance::BoneGeomInstance::operator=(const BoneGeomInstance& other)
{
    if (this != &other)
    {
        m_pPrim = other.m_pPrim;
        m_oTransform.f64cc00(other.m_oTransform);
        Set(other.m_pGeom, other.m_iBone);
    }
    return *this;
}
