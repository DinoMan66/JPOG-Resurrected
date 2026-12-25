// AParamNamedTypeArray (SimJP.exe): the types of a set of named parameters.
#ifndef APARAMNAMEDTYPEARRAY_H
#define APARAMNAMEDTYPEARRAY_H
#include "AParamNamedType.h"
#include "TSortedArray.h"
#include "TObject.h"

namespace Toshi { class TPCString; }

using Toshi::TClass;
using Toshi::TObject;

class AParamNamedTypeArray
{
public:
    typedef Toshi::TSortedArray<AParamNamedType*, AParamNamedType::Comparator> TypeArray;

    AParamNamedTypeArray();
    ~AParamNamedTypeArray();
    void Initialise(int numRealVariables);
    void Initialise(AParamNamedTypeArray& other, int numRealVariables);
    void AddFake(AParamNamedType* type);
    void AddReal(int index, AParamNamedType* type);
    AParamNamedType* GetRealType(int index);
    AParamNamedType* FindType(const Toshi::TPCString& name);
    int GetTotalNumVariableTypes() const;
    int GetNumFakeVariables() const;
    int GetNumRealVariables() const;

private:
    friend class AAutoLoadingData;     // Initialise reads the array of real types directly

    AParamNamedType* FindTypeInArray(AParamNamedType* type, TypeArray& types);
    void ClearArray(TypeArray& types);
    void CopyArray(TypeArray& types, const TypeArray& other);

    /* 0x00 */ TypeArray m_apRealTypes;
    /* 0x10 */ TypeArray m_apFakeTypes;
};

#endif
