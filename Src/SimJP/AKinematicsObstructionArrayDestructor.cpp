// AKinematicsObstructionArray: the destructor calls DeleteAll out of line.
#include "AKinematicsObstructionArray.h"
#include "TNewDelete.h"

AKinematicsObstructionArray::~AKinematicsObstructionArray()
{
    DeleteAll();
}
