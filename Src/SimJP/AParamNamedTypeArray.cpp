// AParamNamedTypeArray: the types of a set of named parameters.
#include "AParamNamedTypeArray.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AParamNamedTypeArray)

AParamNamedType* AParamNamedTypeArray::GetRealType(int index)
{
    return m_ppRealTypes[index];
}

int AParamNamedTypeArray::GetTotalNumVariableTypes() const
{
    return m_iNumFakeVariables + m_iNumRealVariables;
}

int AParamNamedTypeArray::GetNumFakeVariables() const
{
    return m_iNumFakeVariables;
}

int AParamNamedTypeArray::GetNumRealVariables() const
{
    return m_iNumRealVariables;
}
