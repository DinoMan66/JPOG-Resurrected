// AVisitorInteractionNode: a node where visitors interact.
#include "AVisitorInteractionNode.h"
#include "TNewDelete.h"
#include "AParkTime.h"

extern AParkTime* g_850054;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AVisitorInteractionNode)

void AVisitorInteractionNode::InteractionDestroyed(ASteerInteraction* interaction)
{
    m_iNumInteractions--;
}

void AVisitorInteractionNode::HaveCreatedNewInteraction()
{
    m_iNumInteractions++;
    m_fLastInteractionTime = g_850054->GetTotalParkTime();
}
