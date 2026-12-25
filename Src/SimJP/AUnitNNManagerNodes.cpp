// AUnitNNManager: finds the network of a kind of unit.
#include "ANeuralNetInterface.h"
#include "TNewDelete.h"
#include "AUnitNNManager.h"

extern const unsigned int g_cf770c[2];

AUnitNNManager::AUnitNNNode* AUnitNNManager::GetUnitNNNode(const Toshi::TCString& name)
{
    for (Toshi::TNodeList<AUnitNNNode>::Iterator it = m_oNodes.Begin(); it != m_oNodes.End(); ++it)
    {
        if (it->m_oName.CompareNoCase(name, -1) == 0)
        {
            return it.Get();
        }
    }
    return 0;
}

AUnitNNManager::AUnitNNNode* AUnitNNManager::CreateUnitNNNode(const Toshi::TCString& name, bool createNet, bool unk)
{
    AUnitNNNode* node = GetUnitNNNode(name);
    if (!node)
    {
        node = new AUnitNNNode();
        node->m_oName = static_cast<const char*>(name);
        if (LoadUnitInput(*node))
        {
            LoadUnitOutput(*node);
        }
        m_oNodes.InsertTail(node);
    }
    if (createNet && node->m_pOutputs != 0 && node->m_pNeuralNet == 0)
    {
        node->m_pNeuralNet = CreateNet(*node);
    }
    return node;
}

ANeuralNetInterface* AUnitNNManager::CreateNet(AUnitNNNode& node)
{
    ANeuralNetInterface* net = new ANeuralNetInterface();
    if (!LoadNetFile(node))
    {
        net->CreateNet(10, 5, 2, g_cf770c);
    }
    else
    {
        net->LoadNet(*node.m_pNetFile);
    }
    return net;
}

AUnitNNManager::~AUnitNNManager()
{
    m_oNodes.DeleteAll();
}
