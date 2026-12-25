// AUnitComponent: small functions.
#include "AUnitComponent.h"

bool AUnitComponent::IsFull() const
{
    int capacity = GetCapacity();
    int population = GetPopulation();
    if (!capacity)
    {
        return false;
    }
    return population >= capacity;
}
