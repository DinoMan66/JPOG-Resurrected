// ANeuralNet (SimJP.exe): the neural network behind a dinosaur's decisions.
#ifndef ANEURALNET_H
#define ANEURALNET_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class ANeuralNetFile;

class ANeuralNet : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ANeuralNet)

public:
    ANeuralNet();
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
    /* 0x04 */ int m_unk04;
    /* 0x08 */ int* m_unk08;
    /* 0x0C */ int* m_unk0C;
    /* 0x10 */ int m_unk10;
    /* 0x14 */ float m_fLearningRate;
    /* 0x18 */ float m_fMomentum;
    /* 0x1C */ int m_iLearningIterations;

private:
    float Sigmoid(float);

public:
    virtual ~ANeuralNet();
    void Create(ANeuralNetFile* file);

private:
    float SWAF(float value);
};

#endif
