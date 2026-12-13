// ANeuralNetInterface (SimJP.exe): the inputs and outputs of a neural network.
#ifndef ANEURALNETINTERFACE_H
#define ANEURALNETINTERFACE_H
#include "ANeuralNet.h"

using Toshi::TClass;
using Toshi::TObject;

class ANeuralNetInterface : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ANeuralNetInterface)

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
    /* 0x04 */ unsigned char m_unk04[4];
    /* 0x08 */ ANeuralNet* m_pNeuralNet;
    /* 0x0C */ int m_iNumInputs;
    /* 0x10 */ int m_iNumOutputs;
    /* 0x14 */ float* m_pfInputs;
    /* 0x18 */ float* m_pfOutputs;
};

#endif
