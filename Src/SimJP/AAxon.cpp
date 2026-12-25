// AAxon: one connection of the neural network.
#include "AAxon.h"
#include "ASoma.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AAxon)

AAxon::AAxon()
    : m_pSource(0),
      m_pTarget(0)
{
}

float AAxon::GetWeight()
{
    return m_fWeight;
}

ASoma* AAxon::Target()
{
    return m_pTarget;
}

float AAxon::ComputeErrorInput()
{
    return m_pTarget->GetError() * m_fWeight;
}

float AAxon::ComputeActivationInput()
{
    return m_pSource->GetActivation() * m_fWeight;
}

void AAxon::Create(ASoma* source, ASoma* target)
{
    m_pSource = source;
    m_pTarget = target;
    Init(0.1f);
}

float AAxon::SetWeight(float weight)
{
    float oldWeight = m_fWeight;
    if (m_pSource == NULL)
        return oldWeight;
    m_fWeight = weight;
    return oldWeight;
}

ASoma* AAxon::Source()
{
    return m_pSource;
}
