// AFossilHuntRegion: one region of the fossil hunting map.
#include "AFossilHuntRegion.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AFossilHuntRegion)

const Toshi::TVector2& AFossilHuntRegion::GetPosition() const
{
    return m_oPosition;
}

Toshi::TLString AFossilHuntRegion::GetTitle() const
{
    return m_oTitle;
}

Toshi::TPCString AFossilHuntRegion::GetName() const
{
    return m_oName;
}
