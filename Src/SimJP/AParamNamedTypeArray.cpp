// AParamNamedTypeArray: the types of a set of named parameters.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AParamNamedTypeArray.h"
#include "TNewDelete.h"

AParamNamedType* AParamNamedTypeArray::GetRealType(int index)
{
    return m_apRealTypes.m_data[index];
}

int AParamNamedTypeArray::GetTotalNumVariableTypes() const
{
    return m_apFakeTypes.m_count + m_apRealTypes.m_count;
}

int AParamNamedTypeArray::GetNumFakeVariables() const
{
    return m_apFakeTypes.m_count;
}

int AParamNamedTypeArray::GetNumRealVariables() const
{
    return m_apRealTypes.m_count;
}

AParamNamedTypeArray::AParamNamedTypeArray() : m_apRealTypes(10), m_apFakeTypes(10)
{
}

AParamNamedTypeArray::~AParamNamedTypeArray()
{
    ClearArray(m_apRealTypes);
    ClearArray(m_apFakeTypes);
}

void AParamNamedTypeArray::Initialise(AParamNamedTypeArray& other, int numRealVariables)
{
    CopyArray(m_apRealTypes, other.m_apRealTypes);
    CopyArray(m_apFakeTypes, other.m_apFakeTypes);
    if (numRealVariables > other.m_apRealTypes.m_count)
    {
        m_apRealTypes.SetCapacity(numRealVariables);
    }
}

void AParamNamedTypeArray::Initialise(int numRealVariables)
{
    if (numRealVariables > 0)
    {
        m_apRealTypes.SetCapacity(numRealVariables);
    }
}

AParamNamedType* AParamNamedTypeArray::FindType(const Toshi::TPCString& name)
{
    AParamNamedTypeFake key(name);
    AParamNamedType* type = FindTypeInArray(&key, m_apRealTypes);
    if (!type)
    {
        type = FindTypeInArray(&key, m_apFakeTypes);
    }
    return type;
}

void AParamNamedTypeArray::ClearArray(TypeArray& types)
{
    int count = types.m_count;
    for (int i = 0; i < count; i++)
    {
        delete types.m_data[i];
    }
    types.Clear();
}

void AParamNamedTypeArray::CopyArray(TypeArray& types, const TypeArray& other)
{
    ClearArray(types);
    int count = other.m_count;
    for (int i = 0; i < count; i++)
    {
        types.Add(other.m_data[i]->Clone());
    }
}

AParamNamedType* AParamNamedTypeArray::FindTypeInArray(AParamNamedType* type, TypeArray& types)
{
    TypeArray::Iterator it = types.Find(type);
    return it.m_index != -1 ? *it : 0;
}

void AParamNamedTypeArray::AddFake(AParamNamedType* type)
{
    m_apFakeTypes.Add(type);
}

void AParamNamedTypeArray::AddReal(int index, AParamNamedType* type)
{
    type->SetIndex(index);
    m_apRealTypes.Add(type);
}
