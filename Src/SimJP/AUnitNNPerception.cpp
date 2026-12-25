// AUnitNNPerception: the inputs of the neural network of a unit.
#include "AUnitNNPerception.h"
#include "TNewDelete.h"
#include "AUnitManager.h"
#include "AUnitNNManager.h"
#include "AUnit.h"
#include "ANeuralNetInterface.h"
#include "TSystem.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitNNPerception)

AUnitNNPerception::AUnitNNPerception()
    : m_pNetwork(0),
      m_pNeuralNet(0),
      m_uiFlags(0)
{
}

bool AUnitNNPerception::Save()
{
    return false;
}

bool AUnitNNPerception::AreInputsZero()
{
    return m_pNetwork->m_bInputsZero;
}

const NNOutputs* AUnitNNPerception::GetOutputs()
{
    return m_pNetwork->m_pOutputs;
}

const float* AUnitNNPerception::GetInputs()
{
    return m_pNetwork->m_pfInputs;
}

bool AUnitNNPerception::Create(const Toshi::TCString& name, bool shared)
{
    AUnitNNManager::AUnitNNNode* node = AUnitManager::GetUnitManager()->GetNNetManager()->CreateUnitNNNode(name, true, shared);
    m_pNetwork = node;
    m_pNeuralNet = node->m_pNeuralNet;
    return true;
}

bool AUnitNNPerception::ComputeNNOutputs(const AUnit& unit, float* outputs)
{
    if (unit.GetNNPerception()->m_pNetwork->m_bInputsZero != true && m_pNeuralNet)
    {
        const float* inputs = unit.GetNNPerception()->m_pNetwork->m_pfInputs;
        if (m_pNetwork->m_pfInputs && inputs)
        {
            Toshi::TSystem::MemCopy(m_pNeuralNet->GetInputArray(), inputs, 0x28);
            m_pNeuralNet->Compute(outputs);
            return true;
        }
    }
    return false;
}
