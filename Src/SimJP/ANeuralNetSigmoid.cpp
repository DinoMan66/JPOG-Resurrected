// ANeuralNet: the activation function.
#include "ANeuralNet.h"
#include "TMath.h"

float ANeuralNet::Sigmoid(float value)
{
    return 1.0f / (Toshi::TMath::Exp(-value) + 1.0f);
}

// A step at 0
float ANeuralNet::SWAF(float value)
{
    if (value >= 0.0f)
    {
        return 1.0f;
    }
    return 0.0f;
}
