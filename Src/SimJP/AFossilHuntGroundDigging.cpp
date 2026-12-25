// AFossilHuntGround: switching the digging of all sites on or off.
#include "AFossilHuntGround.h"
#include "AFossilHuntDigSite.h"

void AFossilHuntGround::SetDiggingEnabled(bool enabled)
{
    for (Toshi::TNodeList<AFossilHuntRegion>::Iterator it = m_oDigSites.Begin(); it != m_oDigSites.End(); ++it)
    {
        static_cast<AFossilHuntDigSite*>(it.Get())->SetDiggingEnabled(enabled);
    }
}
