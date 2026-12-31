// ASoma (SimJP.exe): the body of a neuron.
#ifndef ASOMA_H
#define ASOMA_H
#include "TObject.h"
#include "TNodeList.h"
class AAxon;

using Toshi::TClass;
using Toshi::TObject;

// An axon in the list of a soma's inputs or outputs
class AAxonNode : public Toshi::TNodeList<AAxonNode>::TNode
{
public:
    AAxonNode() : m_pAxon(0) {}
    ~AAxonNode() {}

    /* 0x0C */ AAxon* m_pAxon;
};

class ASoma : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASoma)

public:
    float ComputeDeltaError(float target);
    float ComputeActivationSum();
    ASoma();
    virtual ~ASoma();
    float GetError();
    float SetError(float error);
    float GetActivation();
    float SetActivation(float activation);

private:
    /* 0x04 */ float m_fActivation;
    /* 0x08 */ float m_fError;
    /* 0x0C */ Toshi::TNodeList<AAxonNode> m_oInputs;       // name: caller (AddInput)
    /* 0x1C */ Toshi::TNodeList<AAxonNode> m_oOutputs;      // name: caller (AddOutput)

public:
    void Create(float activation);

public:
    void AddInput(AAxon *);
    void AddOutput(AAxon *);

public:
    float* StoreInputWeights(float*);

public:
    void DeleteOutputAxons();

public:
    void AdjustInputWeights(float rate, float momentum);
};

#endif
