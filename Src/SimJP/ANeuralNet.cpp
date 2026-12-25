// ANeuralNet: the neural network behind a dinosaur's decisions.
#include "ANeuralNet.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ANeuralNet)

ANeuralNet::ANeuralNet()
{
    m_unk08 = &m_unk04;
    m_unk0C = &m_unk04;
    m_unk04 = 0;
    m_unk10 = 0;
}

float ANeuralNet::GetLearningRate(int layer)
{
    return m_fLearningRate;
}

int ANeuralNet::GetLearningIterations()
{
    return m_iLearningIterations;
}

int ANeuralNet::IncreaseLearningIterations()
{
    return m_iLearningIterations++;
}

int ANeuralNet::SetLearningIterations(int iterations)
{
    int previous = m_iLearningIterations;
    m_iLearningIterations = iterations;
    return previous;
}

float ANeuralNet::SetMomentum(float momentum)
{
    float previous = m_fMomentum;
    m_fMomentum = momentum;
    return previous;
}

float ANeuralNet::SetLearningRate(float rate)
{
    float previous = m_fLearningRate;
    m_fLearningRate = rate;
    return previous;
}
