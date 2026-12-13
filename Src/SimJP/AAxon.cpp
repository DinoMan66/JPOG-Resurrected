// AAxon: one connection of the neural network.
#include "AAxon.h"
#include "ASoma.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AAxon)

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
    return m_fWeight * m_pTarget->GetError();
}

float AAxon::ComputeActivationInput()
{
    return m_fWeight * m_pSource->GetActivation();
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
    if (m_pSource != NULL)
        m_fWeight = weight;
    return oldWeight;
}

ASoma* AAxon::Source()
{
    return m_pSource;
}
