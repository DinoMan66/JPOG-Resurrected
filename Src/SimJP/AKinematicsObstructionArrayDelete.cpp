// AKinematicsObstructionArray: destruction.
#include "AKinematicsObstructionArray.h"
#include "AKinematicsObstructions.h"
#include "TNewDelete.h"

void AKinematicsObstructionArray::DeleteAll()
{
    int size = m_oObstructions.Count();
    for (int i = 0; i < size; i++)
    {
        if (m_oObstructions[i])
        {
            delete m_oObstructions[i];
            m_oObstructions[i] = 0;
        }
    }
    m_oObstructions.Clear();
}
