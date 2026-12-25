// ANeuralNetFile: the sizes of the layers of a new network.
#include "ANeuralNetFile.h"
#include "TNewDelete.h"

// A network has at least three layers.
void ANeuralNetFile::CreateNetFile(int layerCount, int* layerSizes)
{
    Clear();
    if (layerCount <= 2)
    {
        return;
    }
    m_iLayerCount = layerCount;
    m_pLayerSizes = new int[layerCount];
    if (m_pLayerSizes == 0)
    {
        Clear();
        return;
    }
    for (int i = 0; i < layerCount; i++)
    {
        m_pLayerSizes[i] = layerSizes[i];
    }
}
