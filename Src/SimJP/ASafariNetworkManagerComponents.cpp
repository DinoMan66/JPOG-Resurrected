// ASafariNetworkManager: the list of the safari components.
#include "ASafariNetworkManager.h"
#include "TNewDelete.h"

void ASafariNetworkManager::AddSafariComponentReference(AUnitComponent* component)
{
    ASafariComponentNode* node = new ASafariComponentNode;
    node->m_pComponent = component;
    m_oSafariComponents.InsertTail(node);
}

void ASafariNetworkManager::RemoveSafariComponentReference(AUnitComponent* component)
{
    for (Toshi::TNodeList<ASafariComponentNode>::Iterator it = m_oSafariComponents.Begin(); it != Toshi::TNodeList<ASafariComponentNode>::Iterator(m_oSafariComponents.End()); ++it)
    {
        if (it->m_pComponent == component)
        {
            delete m_oSafariComponents.Remove(it.Get());
            return;
        }
    }
}
