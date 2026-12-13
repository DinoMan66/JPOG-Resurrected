// ANeuralNetFile: a neural network as stored on disk.
#include "ANeuralNetFile.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ANeuralNetFile)

bool ANeuralNetFile::ContainsWeights()
{
    if (m_pWeights != 0)
    {
        return true;
    }
    return false;
}

float ANeuralNetFile::GetWeight(int index)
{
    return m_pWeights[index];
}

int ANeuralNetFile::GetLearningIterations()
{
    return m_iLearningIterations;
}

int ANeuralNetFile::GetWeightCount()
{
    return m_iWeightCount;
}

int ANeuralNetFile::GetLayerSize(int layer)
{
    return m_pLayerSizes[layer];
}

int ANeuralNetFile::GetLayerCount()
{
    return m_iLayerCount;
}

void ANeuralNetFile::SetWeight(int index, float weight)
{
    m_pWeights[index] = weight;
}
