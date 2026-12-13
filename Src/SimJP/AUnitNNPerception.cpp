// AUnitNNPerception: the inputs of the neural network of a unit.
#include "AUnitNNPerception.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitNNPerception)

bool AUnitNNPerception::Save()
{
    return false;
}

bool AUnitNNPerception::AreInputsZero()
{
    return m_pNetwork->m_bInputsZero;
}

const NNOutputs* AUnitNNPerception::GetOutputs()
{
    return m_pNetwork->m_pOutputs;
}

const float* AUnitNNPerception::GetInputs()
{
    return m_pNetwork->m_pfInputs;
}
