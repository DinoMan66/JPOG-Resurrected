// AKinematicsObstructionArray: the destructor calls DeleteAll out of line.
#include "AKinematicsObstructionArray.h"
#include "TMemory.h"
#include "TNewDelete.h"

AKinematicsObstructionArray::~AKinematicsObstructionArray()
{
    DeleteAll();
    if (m_ppObstructions)
    {
        tfree(m_ppObstructions);
    }
}
