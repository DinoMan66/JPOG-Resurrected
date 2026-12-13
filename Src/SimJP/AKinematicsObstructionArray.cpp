// AKinematicsObstructionArray: an array of obstructions.
#include "AKinematicsObstructionArray.h"

int AKinematicsObstructionArray::Size() const
{
    return m_iSize;
}

AKinematicsObstruction* AKinematicsObstructionArray::operator[](int index)
{
    return m_ppObstructions[index];
}
