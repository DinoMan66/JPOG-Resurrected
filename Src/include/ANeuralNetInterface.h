// ANeuralNetInterface (SimJP.exe): the inputs and outputs of a neural network.
#ifndef ANEURALNETINTERFACE_H
#define ANEURALNETINTERFACE_H
#include "ANeuralNet.h"
#include "ANeuralNetFile.h"
#include "TCString.h"

using Toshi::TClass;
using Toshi::TObject;

class ANeuralNetInterface : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ANeuralNetInterface)

public:
    ANeuralNetInterface();
    virtual ~ANeuralNetInterface();
    void __cdecl CreateNet(int numInputs, int numOutputs, int numHiddenLayers, ...);
    void CreateNet(int numInputs, int numOutputs, int numHiddenLayers, const int* layerSizes);
    void DestroyNet();
    bool LoadNet(const Toshi::TCString& fileName);
    bool LoadNet(ANeuralNetFile& file);
    ANeuralNetFile* ReadNet(const Toshi::TCString& fileName);
    void SaveNet(const Toshi::TCString& fileName);
    void ClearOutputArray();

public:
    float* GetOutputArray();
    float* GetInputArray();
    int GetNumOutputs();
    int GetNumInputs();
    int GetIterations();
    void ClearInputArray();
    void Compute(float* outputs);
    void Compute();
    void LearnIteration();

private:
    /* 0x04 */ ANeuralNetFile* m_pFile;             // name: caller (LoadNet, SaveNet)
    /* 0x08 */ ANeuralNet* m_pNeuralNet;
    /* 0x0C */ int m_iNumInputs;
    /* 0x10 */ int m_iNumOutputs;
    /* 0x14 */ float* m_pfInputs;
    /* 0x18 */ float* m_pfOutputs;
};

#endif
