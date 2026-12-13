// ACollider2D: a flat area bounded by points.
#include "ACollider2D.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ACollider2D)

const Toshi::TVector2& ACollider2D::GetPosition(const int& index)
{
    return m_aPoints[index].m_oPosition;
}

void ACollider2D::Debug_DrawCollisionObject(const Toshi::TVector3& offset)
{
}

ACollider2D::ACollider2D()
{
}

ACollider2D::~ACollider2D()
{
}
