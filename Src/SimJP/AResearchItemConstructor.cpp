// AResearchItem: construction.
#include "AResearchItem.h"
#include "AResearchEffect.h"
#include "AResearchRequirement.h"
#include "TNewDelete.h"

AResearchItem::AResearchItem()
    : m_iUID(-1), m_iTimeCost(0), m_iPriceCost(0), m_pIcon(0), m_eCategory(static_cast<AResearchManager::Category>(0)), m_bRetractable(false),
      m_bSendMailOnAvailable(true), m_bSendMailOnReceive(true), m_iReceiveSound(-1), m_fProgress(0.0f), m_bPaidFor(false)
{
}
