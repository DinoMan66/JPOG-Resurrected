// AUnitNNManager: finds the network of a kind of unit.
#include "ANeuralNetInterface.h"
#include "TNewDelete.h"
#include "AUnitNNManager.h"
#include "AUnitManager.h"
#include "AUnitFactoryUnitType.h"
#include "TSystem.h"
#include "NNOutputs.h"

extern const unsigned int g_cf770c[2];
extern const char* const g_83dc40[10];       // the perception inputs, as the unit files spell them: "PInput_Organic" ...
extern const char* const g_83dc68[10];       // the kinds of units, as the unit files spell them: "POutput_Large_Carnivore_" ...
extern const char* const g_83dc90[5];        // the drives: "Food", "Drink", "Social", "Threat", "Competitor"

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

// What a unit of each kind means to the network, by the drives: from the unit type's entries "PerceptionOutputs"
bool AUnitNNManager::LoadUnitInput(AUnitNNNode& node)
{
    AUnitManager* manager = AUnitManager::GetUnitManager();
    AUnitFactoryUnitType* type = manager->GetUnitType(static_cast<const char*>(node.m_oName));
    if (!manager)
    {
        return false;
    }
    node.m_pfInputs = static_cast<float*>(tmalloc(10 * sizeof(float), 0, -1));
    bool loaded;
    for (int i = 0; i < 10; i++)
    {
        loaded = type->GetUnitAttribute(node.m_pfInputs[i], g_83dc40[i], "PerceptionInputs");
        if (!loaded)
        {
            break;
        }
    }
    // The inputs count as zero when none of them is above 0.01.
    node.m_bInputsZero = false;
    if (loaded)
    {
        bool zero = true;
        for (int j = 0; j < 10; j++)
        {
            if (node.m_pfInputs[j] > 0.01f)
            {
                zero = false;
                break;
            }
        }
        if (zero == true)
        {
            node.m_bInputsZero = true;
        }
    }
    else
    {
        tfree(node.m_pfInputs);
        node.m_pfInputs = 0;
        node.m_bInputsZero = true;
    }
    return loaded;
}

bool AUnitNNManager::LoadUnitOutput(AUnitNNNode& node)
{
    Toshi::TCString section;
    AUnitManager* manager = AUnitManager::GetUnitManager();
    AUnitFactoryUnitType* type = manager->GetUnitType(static_cast<const char*>(node.m_oName));
    if (!manager)
    {
        return false;
    }
    NNOutputs* outputs = new NNOutputs;
    node.m_pOutputs = outputs;
    bool loaded;
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            section.Format("%s%s", g_83dc68[i], g_83dc90[j]);
            loaded = type->GetUnitAttribute(node.m_pOutputs->m_afOutputs[i][j], section.GetString(0), "PerceptionOutputs");
            if (!loaded)
            {
                break;
            }
        }
        if (!loaded)
        {
            break;
        }
    }
    if (!loaded)
    {
        delete node.m_pOutputs;
        node.m_pOutputs = 0;
    }
    return loaded;
}
