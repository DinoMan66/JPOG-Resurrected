// ANeuralNetInterface: letting go of the network.
#include "ANeuralNetInterface.h"
#include "TNewDelete.h"

void ANeuralNetInterface::DestroyNet()
{
    if (m_pNeuralNet)
    {
        delete m_pNeuralNet;
        m_pNeuralNet = 0;
    }
    if (m_pfInputs)
    {
        delete[] m_pfInputs;
        m_pfInputs = 0;
    }
    if (m_pfOutputs)
    {
        delete[] m_pfOutputs;
        m_pfOutputs = 0;
    }
}

void ANeuralNetInterface::ClearOutputArray()
{
    for (int i = 0; i < m_iNumOutputs; i++)
    {
        m_pfOutputs[i] = 0.0f;
    }
}
