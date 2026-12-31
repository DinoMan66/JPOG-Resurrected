// ANeuralNetFile: the sizes of the layers of a new network.
#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include "ANeuralNetFile.h"
#include "HPrivateProfile.h"
#include "ANeuralNet.h"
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

// The shape and the weights of a net
bool ANeuralNetFile::Assume(ANeuralNet* net)
{
    Clear();
    bool assumed = false;
    bool failed = false;
    if (net != 0)
    {
        m_iLearningIterations = net->GetLearningIterations();
        m_iLayerCount = net->m_oLayers.Count();
        m_pLayerSizes = new int[m_iLayerCount];
        if (m_pLayerSizes != 0)
        {
            int i = 0;
            for (Toshi::TNodeList<ALayerNode>::Iterator layer = net->m_oLayers.Begin(); layer != Toshi::TNodeList<ALayerNode>::Iterator(net->m_oLayers.End()); ++layer, i++)
            {
                m_pLayerSizes[i] = layer->m_pSomas->Count();
                if (layer->m_pSomas != net->m_oLayers.Tail()->m_pSomas)
                {
                    m_pLayerSizes[i]--;
                }
            }
        }
        else
        {
            failed = true;
        }
        if (m_pLayerSizes != 0 && !failed)
        {
            m_iWeightCount = 0;
            for (int i = 0; i < m_iLayerCount - 1; i++)
            {
                m_iWeightCount += (m_pLayerSizes[i] + 1) * m_pLayerSizes[i + 1];
            }
            m_pWeights = new float[m_iWeightCount];
            if (m_pWeights != 0)
            {
                float* weights = m_pWeights;
                for (Toshi::TNodeList<ALayerNode>::Iterator layer = net->m_oLayers.Begin(); layer->m_pSomas != net->m_oLayers.Tail()->m_pSomas; ++layer)
                {
                    for (Toshi::TNodeList<ASomaNode>::Iterator soma = layer->m_pSomas->Begin(); soma != Toshi::TNodeList<ASomaNode>::Iterator(layer->m_pSomas->End()); ++soma)
                    {
                        weights = soma->m_pSoma->StoreInputWeights(weights);
                    }
                    assumed = true;
                }
            }
            else
            {
                failed = true;
            }
        }
        if (failed)
        {
            Clear();
        }
    }
    return assumed;
}

// Reads the net from the section "NeuralNet" of an .ini file. The weight count is not stored.
bool ANeuralNetFile::Read(const char* fileName)
{
    bool read = false;
    bool failed = false;
    Clear();
    if (fileName != 0)
    {
        char value[256];
        char key[256];
        HGetPrivateProfileString("NeuralNet", "LearningIters", "", value, 0x100, fileName);
        m_iLearningIterations = atoi(value);
        if (HGetPrivateProfileString("NeuralNet", "Layers", "", value, 0x100, fileName) == 0)
        {
            HUnloadFile();
            return false;
        }
        m_iLayerCount = atoi(value);
        if (m_iLayerCount > 2)
        {
            m_pLayerSizes = new int[m_iLayerCount];
            if (m_pLayerSizes == 0)
            {
                failed = true;
            }
            else
            {
                for (int i = 0; i < m_iLayerCount; i++)
                {
                    sprintf(key, "LayerSize%d", i);
                    HGetPrivateProfileString("NeuralNet", key, "0", value, 0x100, fileName);
                    m_pLayerSizes[i] = atoi(value);
                    if (m_pLayerSizes[i] == 0)
                    {
                        failed = true;
                        break;
                    }
                }
                HUnloadFile();
            }
            if (m_pLayerSizes != 0 && !failed)
            {
                int weightCount = 0;
                for (int layer = 0; layer < m_iLayerCount - 1; layer++)
                {
                    weightCount += (m_pLayerSizes[layer] + 1) * m_pLayerSizes[layer + 1];
                }
                m_pWeights = new float[weightCount];
                if (m_pWeights == 0)
                {
                    failed = true;
                }
                else
                {
                    for (int weight = 0; weight < weightCount; weight++)
                    {
                        sprintf(key, "W%d", weight);
                        HGetPrivateProfileString("NeuralNet", key, "0.0f", value, 0x100, fileName);
                        m_pWeights[weight] = atof(value);
                    }
                    HUnloadFile();
                    read = true;
                }
            }
        }
    }
    if (failed)
    {
        Clear();
    }
    return read;
}

// Writes the net into the section "NeuralNet" of an .ini file; false even when that works
bool ANeuralNetFile::Write(const char* fileName)
{
    if (m_iLayerCount > 2 && m_pLayerSizes && m_pWeights && fileName)
    {
        char value[256];
        char key[256];
        sprintf(value, "%d", m_iLearningIterations);
        WritePrivateProfileStringA("NeuralNet", "LearningIters", value, fileName);
        sprintf(value, "%d", m_iLayerCount);
        WritePrivateProfileStringA("NeuralNet", "Layers", value, fileName);
        for (int i = 0; i < m_iLayerCount; i++)
        {
            sprintf(value, "%d", m_pLayerSizes[i]);
            sprintf(key, "LayerSize%d", i);
            WritePrivateProfileStringA("NeuralNet", key, value, fileName);
        }
        int weightCount = 0;
        for (int layer = 0; layer < m_iLayerCount - 1; layer++)
        {
            weightCount += (m_pLayerSizes[layer] + 1) * m_pLayerSizes[layer + 1];
        }
        for (int weight = 0; weight < weightCount; weight++)
        {
            sprintf(value, "%f", m_pWeights[weight]);
            sprintf(key, "W%d", weight);
            WritePrivateProfileStringA("NeuralNet", key, value, fileName);
        }
    }
    return false;
}
