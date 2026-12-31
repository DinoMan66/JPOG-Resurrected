// ATreeDistribution: clearing the trees.
#include "ATreeDistribution.h"
#include "TNewDelete.h"

void ATreeDistribution::Destroy()
{
    delete[] m_pType1Points;
    delete[] m_pType2Points;
    delete[] m_pfUnk10;
    delete[] m_pType1Squares;
    delete[] m_pType2Squares;
    m_pType1Points = 0;
    m_pType2Points = 0;
    m_pfUnk10 = 0;
    m_pType1Squares = 0;
    m_pType2Squares = 0;
}
