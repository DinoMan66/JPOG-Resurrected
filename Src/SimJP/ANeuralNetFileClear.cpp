// ANeuralNetFile: letting go of the layers and the weights.
#include "ANeuralNetFile.h"
#include "TNewDelete.h"

void ANeuralNetFile::Clear()
{
    m_iLayerCount = 0;
    if (m_pLayerSizes)
    {
        delete[] m_pLayerSizes;
        m_pLayerSizes = 0;
    }
    if (m_pWeights)
    {
        delete[] m_pWeights;
        m_pWeights = 0;
    }
}
