// ASoma: the body of a neuron.
#include "ASoma.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ASoma)

ASoma::ASoma()
{
}

float ASoma::GetError()
{
    return m_fError;
}

float ASoma::SetError(float error)
{
    float previous = m_fError;
    m_fError = error;
    return previous;
}

float ASoma::GetActivation()
{
    return m_fActivation;
}

float ASoma::SetActivation(float activation)
{
    float previous = m_fActivation;
    m_fActivation = activation;
    return previous;
}

void ASoma::Create(float activation)
{
    m_fActivation = activation;
    m_fError = 0.0f;
}

float ASoma::ComputeDeltaError(float target)
{
    return (1.0f - m_fActivation) * m_fActivation * (target - m_fActivation);
}
