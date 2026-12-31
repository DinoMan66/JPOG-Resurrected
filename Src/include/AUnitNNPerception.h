// AUnitNNPerception (SimJP.exe): the inputs of the neural network of a unit.
#ifndef AUNITNNPERCEPTION_H
#define AUNITNNPERCEPTION_H
#include "TObject.h"
#include "TCString.h"
#include "AUnitNNManager.h"

class AUnit;
struct NNOutputs;
class ANeuralNetInterface;

using Toshi::TClass;
using Toshi::TObject;

enum NNPERCEPTION_OUTPUTS { };

class AUnitNNPerception : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitNNPerception)

public:
    virtual ~AUnitNNPerception();

public:
    AUnitNNPerception();
    bool Save();
    bool AreInputsZero();
    const NNOutputs* GetOutputs();
    const float* GetInputs();
    void Learn(const AUnit& unit);

private:
    /* 0x04 */ AUnitNNManager::AUnitNNNode* m_pNetwork;       // name: function CreateUnitNNNode
    /* 0x08 */ ANeuralNetInterface* m_pNeuralNet;
    /* 0x0C */ unsigned int m_uiFlags;                        // bit 0: the neural net belongs to this object

public:
    NNPERCEPTION_OUTPUTS GetOutputType(const AUnit& unit, NNPERCEPTION_OUTPUTS output, float threshold);

public:
    bool Create(const Toshi::TCString& name, bool shared);

private:
    bool ComputeNNOutputs(const AUnit& unit, float* outputs);
};

#endif
