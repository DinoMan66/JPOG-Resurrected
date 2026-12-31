// AUnitNNPerception: teaches the neural network the behaviour that suits the state of a unit.
#include "AUnitNNPerception.h"
#include "AUnitNNManager.h"
#include "AUnit.h"
#include "ANeuralNetInterface.h"
#include "NNOutputs.h"

extern unsigned int g_cf76e4[10];           // for each output of the table: which inputs have to be in range
extern float g_cf73c0[10][10][2];           // the lowest and the highest value of each input

// The first row of the table whose ranges hold all the inputs is what the network should answer
void AUnitNNPerception::Learn(const AUnit& unit)
{
    if (m_pNeuralNet && m_pNetwork->m_pOutputs)
    {
        const float* inputs = unit.GetNNPerception()->GetInputs();
        if (m_pNetwork->m_pfInputs && inputs)
        {
            float* netInputs = m_pNeuralNet->GetInputArray();
            float* netOutputs = m_pNeuralNet->GetOutputArray();
            const float* unitInputs = unit.GetNNPerception()->GetInputs();
            for (int input = 0; input < 10; input++)
            {
                netInputs[input] = unitInputs[input];
            }

            bool inRange;
            int row;
            for (row = 0; row < 10; row++)
            {
                inRange = true;
                unsigned int used = g_cf76e4[row];
                for (int column = 0; column < 10; column++)
                {
                    if (used & 1)
                    {
                        if (netInputs[column] < g_cf73c0[row][column][0])
                        {
                            inRange = false;
                        }
                        if (netInputs[column] > g_cf73c0[row][column][1])
                        {
                            inRange = false;
                        }
                    }
                    used >>= 1;
                }
                if (inRange)
                {
                    break;
                }
            }
            if (inRange)
            {
                for (int output = 0; output < 5; output++)
                {
                    netOutputs[output] = m_pNetwork->m_pOutputs->m_afOutputs[row][output];
                }
                m_pNeuralNet->LearnIteration();
            }
        }
    }
}
