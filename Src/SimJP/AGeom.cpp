// AGeom: a collision primitive placed in space.
#include "AGeom.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AGeom)

const APrim* AGeom::GetPrim() const
{
    return m_pPrim;
}

const ATransform& AGeom::GetTransform() const
{
    return *reinterpret_cast<const ATransform*>(m_aTransform);
}

const Toshi::TVector3& AGeom::GetTranslate() const
{
    return m_oTranslate;
}

void AGeom::UpdateGeom()
{
}

const Toshi::TPCString& AGeom::GetName() const
{
    return reinterpret_cast<const Toshi::TPCString&>(m_pName);
}
