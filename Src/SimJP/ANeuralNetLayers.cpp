// ANeuralNet: the layers of somas, computing and training.
#include "ANeuralNet.h"
#include "AAxon.h"
#include "ANeuralNetFile.h"
#include "TNewDelete.h"

ANeuralNet::~ANeuralNet()
{
    for (Toshi::TNodeList<ALayerNode>::Iterator layer = m_oLayers.Begin(); layer != Toshi::TNodeList<ALayerNode>::Iterator(m_oLayers.End());)
    {
        for (Toshi::TNodeList<ASomaNode>::Iterator soma = layer->m_pSomas->Begin(); soma != Toshi::TNodeList<ASomaNode>::Iterator(layer->m_pSomas->End());)
        {
            soma->m_pSoma->DeleteOutputAxons();
            Toshi::TNodeList<ASomaNode>::Iterator next = soma;
            ++next;
            delete layer->m_pSomas->Remove(soma.Get());
            soma = next;
        }
        Toshi::TNodeList<ALayerNode>::Iterator next = layer;
        ++next;
        delete m_oLayers.Remove(layer.Get());
        layer = next;
    }
}

void ANeuralNet::Create(ANeuralNetFile* file)
{
    int layerCount = file->GetLayerCount();
    for (int i = 0; i < layerCount; i++)
    {
        ALayerNode* layer = new ALayerNode;
        Toshi::TNodeList<ASomaNode>* somas = new Toshi::TNodeList<ASomaNode>;
        layer->m_pSomas = somas;
        m_oLayers.InsertTail(layer);
        int layerSize = file->GetLayerSize(i);
        for (int j = 0; j < layerSize; j++)
        {
            ASomaNode* soma = new ASomaNode;
            soma->m_pSoma = new ASoma;
            soma->m_pSoma->Create(0.0f);
            somas->InsertTail(soma);
        }
        if (i != layerCount - 1)
        {
            ASomaNode* soma = new ASomaNode;
            soma->m_pSoma = new ASoma;
            soma->m_pSoma->Create(1.0f);
            somas->InsertHead(soma);
        }
    }

    // Every soma has an axon to every soma of the next layer that is not constant
    int weight = 0;
    Toshi::TNodeList<ALayerNode>::Iterator layer = m_oLayers.Begin();
    Toshi::TNodeList<ALayerNode>::Iterator nextLayer = m_oLayers.Begin();
    for (++nextLayer; nextLayer != Toshi::TNodeList<ALayerNode>::Iterator(m_oLayers.End()); ++nextLayer)
    {
        for (Toshi::TNodeList<ASomaNode>::Iterator source = layer->m_pSomas->Begin(); source != Toshi::TNodeList<ASomaNode>::Iterator(layer->m_pSomas->End()); ++source)
        {
            Toshi::TNodeList<ASomaNode>::Iterator target = nextLayer->m_pSomas->Begin();
            if (nextLayer->m_pSomas != m_oLayers.Tail()->m_pSomas)
            {
                ++target;
            }
            for (; target != Toshi::TNodeList<ASomaNode>::Iterator(nextLayer->m_pSomas->End()); ++target, weight++)
            {
                AAxon* axon = new AAxon;
                axon->Create(source->m_pSoma, target->m_pSoma);
                source->m_pSoma->AddOutput(axon);
                target->m_pSoma->AddInput(axon);
                if (file->ContainsWeights())
                {
                    axon->SetWeight(file->GetWeight(weight));
                }
            }
        }
        layer = nextLayer;
    }
    SetLearningRate(0.35f);
    SetMomentum(0.9f);
    SetLearningIterations(file->GetLearningIterations());
}

void ANeuralNet::Compute(float* inputs, float* outputs)
{
    Toshi::TNodeList<ASomaNode>::Iterator soma = m_oLayers.Head()->m_pSomas->Begin();
    for (++soma; soma != Toshi::TNodeList<ASomaNode>::Iterator(m_oLayers.Head()->m_pSomas->End()); ++soma)
    {
        soma->m_pSoma->SetActivation(*inputs++);
    }
    Toshi::TNodeList<ALayerNode>::Iterator layer = m_oLayers.Begin();
    for (++layer; layer != Toshi::TNodeList<ALayerNode>::Iterator(m_oLayers.End()); ++layer)
    {
        soma = layer->m_pSomas->Begin();
        if (layer->m_pSomas != m_oLayers.Tail()->m_pSomas)
        {
            ++soma;
        }
        for (; soma != Toshi::TNodeList<ASomaNode>::Iterator(layer->m_pSomas->End()); ++soma)
        {
            soma->m_pSoma->SetActivation(Sigmoid(soma->m_pSoma->ComputeActivationSum()));
        }
    }
    for (soma = m_oLayers.Tail()->m_pSomas->Begin(); soma != Toshi::TNodeList<ASomaNode>::Iterator(m_oLayers.Tail()->m_pSomas->End()); ++soma)
    {
        *outputs++ = soma->m_pSoma->GetActivation();
    }
}
