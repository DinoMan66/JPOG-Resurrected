// AKinematicsObstructionArray: destruction.
#include "AKinematicsObstructionArray.h"
#include "AKinematicsObstructions.h"
#include "TMemory.h"
#include "TNewDelete.h"

void AKinematicsObstructionArray::DeleteAll()
{
    int size = m_iSize;
    for (int i = 0; i < size; i++)
    {
        if (m_ppObstructions[i])
        {
            delete m_ppObstructions[i];
            m_ppObstructions[i] = 0;
        }
    }
    if (m_ppObstructions)
    {
        tfree(m_ppObstructions);
    }
    m_ppObstructions = 0;
    m_unk08 = 0;
    m_iSize = 0;
}
