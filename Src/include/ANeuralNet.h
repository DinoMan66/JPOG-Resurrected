// ANeuralNet (SimJP.exe): the neural network behind a dinosaur's decisions.
#ifndef ANEURALNET_H
#define ANEURALNET_H
#include "TObject.h"
#include "TNodeList.h"
#include "ASoma.h"

using Toshi::TClass;
using Toshi::TObject;

class ANeuralNetFile;

// A soma in the list of a layer
class ASomaNode : public Toshi::TNodeList<ASomaNode>::TNode
{
public:
    ASomaNode() : m_pSoma(0) {}
    ~ASomaNode()
    {
        if (m_pSoma)
        {
            delete m_pSoma;
        }
    }

    /* 0x0C */ ASoma* m_pSoma;
};

// A layer in the list of a net
class ALayerNode : public Toshi::TNodeList<ALayerNode>::TNode
{
public:
    ALayerNode() : m_pSomas(0) {}
    ~ALayerNode()
    {
        if (m_pSomas)
        {
            delete m_pSomas;
        }
    }

    /* 0x0C */ Toshi::TNodeList<ASomaNode>* m_pSomas;
};

class ANeuralNet : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ANeuralNet)

    friend class ANeuralNetFile;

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
    // The first soma of every layer but the last has the constant activation 1
    /* 0x04 */ Toshi::TNodeList<ALayerNode> m_oLayers;      // name: caller (Create makes one for each layer of the file)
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
