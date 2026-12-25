// ASafariNetworkManager: the manager of the safari track networks.
#include "ASafariNetworkManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ASafariNetworkManager)

bool ASafariNetworkManager::Create()
{
    return true;
}

bool ASafariNetworkManager::CanDemolishGate(Toshi::TVector2 const& position)
{
    return FindGateOwner(position) == 0;
}
