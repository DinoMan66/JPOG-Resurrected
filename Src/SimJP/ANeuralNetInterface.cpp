// ANeuralNetInterface: the inputs and outputs of a neural network.
#include "ANeuralNetInterface.h"
#include "ANeuralNet.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ANeuralNetInterface)

float* ANeuralNetInterface::GetOutputArray()
{
    return m_pfOutputs;
}

float* ANeuralNetInterface::GetInputArray()
{
    return m_pfInputs;
}

int ANeuralNetInterface::GetNumOutputs()
{
    return m_iNumOutputs;
}

int ANeuralNetInterface::GetNumInputs()
{
    return m_iNumInputs;
}

int ANeuralNetInterface::GetIterations()
{
    return m_pNeuralNet->GetLearningIterations();
}

void ANeuralNetInterface::ClearInputArray()
{
    for (int i = 0; i < m_iNumInputs; i++)
        m_pfInputs[i] = 0.0f;
}

void ANeuralNetInterface::Compute(float* outputs)
{
    m_pNeuralNet->Compute(m_pfInputs, outputs);
}

void ANeuralNetInterface::Compute()
{
    m_pNeuralNet->Compute(m_pfInputs, m_pfOutputs);
}

void ANeuralNetInterface::LearnIteration()
{
    m_pNeuralNet->Train(m_pfInputs, m_pfOutputs);
}
