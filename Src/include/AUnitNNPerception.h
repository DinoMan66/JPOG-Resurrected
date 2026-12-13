// AUnitNNPerception (SimJP.exe): the inputs of the neural network of a unit.
#ifndef AUNITNNPERCEPTION_H
#define AUNITNNPERCEPTION_H
#include "TObject.h"

struct NNOutputs;

struct AUnitNNPerceptionData
{
    /* 0x00 */ unsigned char m_unk00[0x1C];
    /* 0x1C */ const float* m_pfInputs;
    /* 0x20 */ const NNOutputs* m_pOutputs;
    /* 0x24 */ bool m_bInputsZero;
};

using Toshi::TClass;
using Toshi::TObject;

class AUnitNNPerception : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitNNPerception)

public:
    bool Save();
    bool AreInputsZero();
    const NNOutputs* GetOutputs();
    const float* GetInputs();

private:
    /* 0x04 */ AUnitNNPerceptionData* m_pNetwork;
};

#endif
