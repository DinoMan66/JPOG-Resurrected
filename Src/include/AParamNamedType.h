// AParamNamedType (SimJP.exe): the name, type and default value of a parameter.
#ifndef APARAMNAMEDTYPE_H
#define APARAMNAMEDTYPE_H
#include "AParam.h"
#include "TPString.h"

class AParamNamedType
{

public:
    AParamNamedType(const unsigned short* name, const AParam& defaultParam);
    AParamNamedType(const Toshi::TPCString& name, const AParam& defaultParam);
    AParamNamedType(const AParamNamedType& other);
    virtual ~AParamNamedType();
    virtual AParamNamedType* Clone() const = 0;             // name: guess (the overrides return a new copy)
    virtual bool IsReal() const = 0;                        // names: guess (AParamNamedTypeArray::AddReal, AddFake)
    virtual int GetIndex() const = 0;
    virtual void SetIndex(int index) = 0;

    // The order of the types in an AParamNamedTypeArray
    struct Comparator
    {
        static int Compare(const AParamNamedType* a, const AParamNamedType* b)
        {
            return a->m_oName.Compare(b->m_oName);
        }
    };

public:
    const AParam& GetDefaultParam() const;
    const Toshi::TPCString& GetNamePString() const;
    AParamType GetType() const;
    virtual void AccessSet(class AAutoLoadingData& data, AParam& param, const AParam& value);
    virtual void AccessGet(const class AAutoLoadingData& data, const AParam& param, AParam& value);
    virtual void AccessCanModify(const class AAutoLoadingData& data, const AParam& param, bool& canRead,
                                 bool& canWrite);
    const Toshi::TCString& GetName() const;

private:
    friend class AAutoLoadingData;     // SetVariable reads the default and the name directly
    friend __declspec(dllexport) bool __stdcall operator<(const AParamNamedType& a, const AParamNamedType& b);
    /* 0x04 */ AParam m_oDefaultParam;
    /* 0x0C */ Toshi::TPCString m_oName;
};

// A parameter that is not stored in the table: only its name counts. name: guess (AParamNamedTypeArray::AddFake)
class AParamNamedTypeFake : public AParamNamedType
{
public:
    AParamNamedTypeFake(Toshi::TPCString name) : AParamNamedType(name, AParam(0)) {}
    virtual AParamNamedType* Clone() const;
    virtual bool IsReal() const;
    virtual int GetIndex() const;
    virtual void SetIndex(int index);
};

#endif
