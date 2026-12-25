// ACollider2D: a flat area bounded by points.
#include "ACollider2D.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ACollider2D)

void ACollider2D::Debug_DrawCollisionObject(const Toshi::TVector3& offset)
{
}

ACollider2D::ACollider2D()
{
}

ACollider2D::~ACollider2D()
{
}

void ACollider2D::CreateBoundingBox(Toshi::TVector2* points)
{
    m_aLines[0].m_oStart = points[0];
    m_aLines[0].m_oEnd = points[1];
    m_aLines[1].m_oStart = points[1];
    m_aLines[1].m_oEnd = points[2];
    m_aLines[2].m_oStart = points[2];
    m_aLines[2].m_oEnd = points[3];
    m_aLines[3].m_oStart = points[3];
    m_aLines[3].m_oEnd = points[0];
}
