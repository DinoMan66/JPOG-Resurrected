// ANeuralNet (SimJP.exe): the neural network behind a dinosaur's decisions.
#ifndef ANEURALNET_H
#define ANEURALNET_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class ANeuralNet : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ANeuralNet)

public:
    float GetLearningRate(int layer);
    int GetLearningIterations();
    void Compute(float* inputs, float* outputs);
    void Train(float* inputs, float* targets);

private:
    int IncreaseLearningIterations();
    int SetLearningIterations(int iterations);
    float SetMomentum(float momentum);
    float SetLearningRate(float rate);

private:
    /* 0x04 */ unsigned char m_unk04[0x10];
    /* 0x14 */ float m_fLearningRate;
    /* 0x18 */ float m_fMomentum;
    /* 0x1C */ int m_iLearningIterations;
};

#endif
