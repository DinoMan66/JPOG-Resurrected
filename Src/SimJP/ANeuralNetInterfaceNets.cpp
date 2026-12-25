// ANeuralNetInterface: making, loading and saving the network; calls DestroyNet of ANeuralNetInterfaceDestroy.cpp out of line.
#include "ANeuralNetInterface.h"
#include <stdarg.h>
#include "TNewDelete.h"

ANeuralNetInterface::~ANeuralNetInterface()
{
    DestroyNet();
    if (m_pFile)
    {
        delete m_pFile;
        m_pFile = 0;
    }
}

// The sizes of the hidden layers follow as arguments.
void __cdecl ANeuralNetInterface::CreateNet(int numInputs, int numOutputs, int numHiddenLayers, ...)
{
    DestroyNet();
    m_iNumInputs = numInputs;
    m_iNumOutputs = numOutputs;
    m_pfInputs = new float[numInputs];
    m_pfOutputs = new float[m_iNumOutputs];
    int numLayers = numHiddenLayers + 2;
    int* sizes = new int[numLayers];
    va_list arguments;
    va_start(arguments, numHiddenLayers);
    int layer = 0;
    sizes[layer++] = m_iNumInputs;
    for (int i = 0; i < numHiddenLayers; i++)
    {
        sizes[layer++] = va_arg(arguments, int);
    }
    sizes[layer] = m_iNumOutputs;
    if (m_pFile == 0)
    {
        m_pFile = new ANeuralNetFile;
    }
    m_pFile->CreateNetFile(numLayers, sizes);
    m_pNeuralNet = new ANeuralNet;
    m_pNeuralNet->Create(m_pFile);
    delete m_pFile;
    m_pFile = 0;
    delete[] sizes;
}

void ANeuralNetInterface::CreateNet(int numInputs, int numOutputs, int numHiddenLayers, const int* layerSizes)
{
    DestroyNet();
    m_iNumInputs = numInputs;
    m_iNumOutputs = numOutputs;
    m_pfInputs = new float[numInputs];
    m_pfOutputs = new float[m_iNumOutputs];
    int numLayers = numHiddenLayers + 2;
    int* sizes = new int[numLayers];
    int layer = 0;
    sizes[layer++] = m_iNumInputs;
    for (int i = 0; i < numHiddenLayers; i++)
    {
        sizes[layer++] = layerSizes[i];
    }
    sizes[layer] = m_iNumOutputs;
    if (m_pFile == 0)
    {
        m_pFile = new ANeuralNetFile;
    }
    m_pFile->CreateNetFile(numLayers, sizes);
    m_pNeuralNet = new ANeuralNet;
    m_pNeuralNet->Create(m_pFile);
    delete m_pFile;
    m_pFile = 0;
    delete[] sizes;
}

bool ANeuralNetInterface::LoadNet(const Toshi::TCString& fileName)
{
    DestroyNet();
    if (m_pFile == 0)
    {
        m_pFile = new ANeuralNetFile;
    }
    if (!m_pFile->Read(fileName.GetString(0)))
    {
        delete m_pFile;
        m_pFile = 0;
        return false;
    }
    m_pNeuralNet = new ANeuralNet;
    m_pNeuralNet->Create(m_pFile);
    m_iNumInputs = m_pFile->GetLayerSize(0);
    m_iNumOutputs = m_pFile->GetLayerSize(m_pFile->GetLayerCount() - 1);
    m_pfInputs = new float[m_iNumInputs];
    m_pfOutputs = new float[m_iNumOutputs];
    delete m_pFile;
    m_pFile = 0;
    return true;
}

bool ANeuralNetInterface::LoadNet(ANeuralNetFile& file)
{
    DestroyNet();
    m_pNeuralNet = new ANeuralNet;
    m_pNeuralNet->Create(&file);
    m_iNumInputs = file.GetLayerSize(0);
    m_iNumOutputs = file.GetLayerSize(file.GetLayerCount() - 1);
    m_pfInputs = new float[m_iNumInputs];
    m_pfOutputs = new float[m_iNumOutputs];
    return true;
}

ANeuralNetFile* ANeuralNetInterface::ReadNet(const Toshi::TCString& fileName)
{
    ANeuralNetFile* file = new ANeuralNetFile;
    if (!file->Read(fileName.GetString(0)))
    {
        delete file;
        return 0;
    }
    return file;
}

void ANeuralNetInterface::SaveNet(const Toshi::TCString& fileName)
{
    if (m_pNeuralNet)
    {
        if (m_pFile == 0)
        {
            m_pFile = new ANeuralNetFile;
        }
        m_pFile->Assume(m_pNeuralNet);
        m_pFile->Write(fileName.GetString(0));
        delete m_pFile;
        m_pFile = 0;
    }
}
