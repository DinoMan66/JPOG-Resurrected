// AKinematicsObstructionArray: an array of obstructions.
#include "AKinematicsObstructionArray.h"

AKinematicsObstructionArray::AKinematicsObstructionArray()
{
    m_iSize = 0;
    m_unk00 = 10;
    m_unk08 = 0;
    m_ppObstructions = 0;
}

int AKinematicsObstructionArray::Size() const
{
    return m_iSize;
}

AKinematicsObstruction* AKinematicsObstructionArray::operator[](int index)
{
    return m_ppObstructions[index];
}
