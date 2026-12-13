// AParamNamedTypeArray (SimJP.exe): the types of a set of named parameters.
#ifndef APARAMNAMEDTYPEARRAY_H
#define APARAMNAMEDTYPEARRAY_H
#include "TObject.h"

class AParamNamedType;

using Toshi::TClass;
using Toshi::TObject;

class AParamNamedTypeArray : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AParamNamedTypeArray)

public:
    AParamNamedType* GetRealType(int index);
    int GetTotalNumVariableTypes() const;
    int GetNumFakeVariables() const;
    int GetNumRealVariables() const;

private:
    /* 0x04 */ int m_iNumRealVariables;
    /* 0x08 */ unsigned char m_unk08[0x4];
    /* 0x0C */ AParamNamedType** m_ppRealTypes;
    /* 0x10 */ unsigned char m_unk10[0x4];
    /* 0x14 */ int m_iNumFakeVariables;
};

#endif
