// ASoma: the axons that lead into it and out of it.
#include "ASoma.h"
#include "AAxon.h"
#include "TNewDelete.h"

void ASoma::AddInput(AAxon* axon)
{
    AAxonNode* node = new AAxonNode;
    node->m_pAxon = axon;
    m_oInputs.InsertTail(node);
}

void ASoma::AddOutput(AAxon* axon)
{
    AAxonNode* node = new AAxonNode;
    node->m_pAxon = axon;
    m_oOutputs.InsertTail(node);
}

float* ASoma::StoreInputWeights(float* weights)
{
    for (Toshi::TNodeList<AAxonNode>::Iterator it = m_oOutputs.Begin(); it != Toshi::TNodeList<AAxonNode>::Iterator(m_oOutputs.End()); ++it)
    {
        *weights++ = it->m_pAxon->GetWeight();
    }
    return weights;
}

void ASoma::DeleteOutputAxons()
{
    for (Toshi::TNodeList<AAxonNode>::Iterator it = m_oOutputs.Begin(); it != Toshi::TNodeList<AAxonNode>::Iterator(m_oOutputs.End());)
    {
        AAxon* axon = it->m_pAxon;
        ASoma* target = axon->m_pTarget;
        for (Toshi::TNodeList<AAxonNode>::Iterator input = target->m_oInputs.Begin(); input != Toshi::TNodeList<AAxonNode>::Iterator(target->m_oInputs.End()); ++input)
        {
            if (axon == input->m_pAxon)
            {
                input->m_pAxon = 0;
                break;
            }
        }
        Toshi::TNodeList<AAxonNode>::Iterator next = it;
        ++next;
        delete m_oOutputs.Remove(it.Get());
        it = next;
    }
}
