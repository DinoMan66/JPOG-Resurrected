// AKinematicsObstructionArray: an array of obstructions.
#include "AKinematicsObstructionArray.h"
#include "AKinematicsObstructions.h"
#include "AUnitFactoryUnitType.h"
#include "PProperties.h"
#include "TNewDelete.h"
#include "TSystem.h"

AKinematicsObstructionArray::AKinematicsObstructionArray() : m_oObstructions(10) {}

AKinematicsObstruction* AKinematicsObstructionArray::operator[](int index)
{
    return m_oObstructions[index];
}
