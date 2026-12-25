// APathfindingNetwork: one path finding network.
#include "APathfindingNetwork.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(APathfindingNetwork)

APathfindingNetwork::APathfindingNetwork()
    : m_pParent(0)
{
}

void APathfindingNetwork::SetParent(APathfindingNetwork* parent)
{
    m_pParent = parent;
}

APathfindingNetwork* APathfindingNetwork::GetParent()
{
    return m_pParent;
}

APathfindingNetwork::~APathfindingNetwork()
{
}
