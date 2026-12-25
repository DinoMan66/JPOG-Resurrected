// AFossilHuntDigSite: construction.
#include "AFossilHuntDigSite.h"
#include "TNewDelete.h"

AFossilHuntDigSite::AFossilHuntDigSite(AFossilHuntGround* ground)
    : m_pDigTexture(0)
    , m_pHuntGround(ground)
    , m_aiContentRatings(0)
    , m_iNumContents(0)
    , m_iMaxTeams(2)
    , m_iAllocatedTeams(0)
    , m_bHaveDug(false)
    , m_fSiteCost(100.0f)
    , m_fDigStartTime(0.0f)
    , m_fCompletionTime(0.0f)
    , m_fDigProgress(0.0f)
    , m_eLocationType(static_cast<LocationType>(3))
    , m_unk54(0)
    , m_bDiggingEnabled(true)
{
}

AFossilHuntDigSite::~AFossilHuntDigSite()
{
    if (m_aiContentRatings)
    {
        delete[] m_aiContentRatings;
    }
}
