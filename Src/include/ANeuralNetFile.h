// ANeuralNetFile (SimJP.exe): a neural network as stored on disk.
#ifndef ANEURALNETFILE_H
#define ANEURALNETFILE_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class ANeuralNet;

class ANeuralNetFile : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ANeuralNetFile)

public:
    ANeuralNetFile();
    bool ContainsWeights();
    float GetWeight(int index);
    int GetLearningIterations();
    int GetWeightCount();
    int GetLayerSize(int layer);
    int GetLayerCount();

private:
    /* 0x04 */ int m_iLayerCount;
    /* 0x08 */ int* m_pLayerSizes;
    /* 0x0C */ float* m_pWeights;
    /* 0x10 */ int m_iWeightCount;
    /* 0x14 */ int m_iLearningIterations;

public:
    void SetWeight(int index, float weight);

public:
    virtual ~ANeuralNetFile();
    bool Assume(ANeuralNet* net);
    bool Read(const char* fileName);
    bool Write(const char* fileName);
    void CreateNetFile(int layerCount, int* layerSizes);

private:
    void Clear();
};

#endif
