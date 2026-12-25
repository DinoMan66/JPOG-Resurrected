// AParamNamedType: the name, type and default value of a parameter.
// the string pointer's assignment is called out of line in this file
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "TSystem.h"
#include "AParamNamedType.h"

const AParam& AParamNamedType::GetDefaultParam() const
{
    return m_oDefaultParam;
}

const Toshi::TPCString& AParamNamedType::GetNamePString() const
{
    return m_oName;
}

AParamType AParamNamedType::GetType() const
{
    return m_oDefaultParam.GetType();
}

const Toshi::TCString& AParamNamedType::GetName() const
{
    return m_oName.GetCString();
}

void AParamNamedType::AccessSet(AAutoLoadingData& data, AParam& param, const AParam& value)
{
    param = value;
}

void AParamNamedType::AccessGet(const AAutoLoadingData& data, const AParam& param, AParam& value)
{
    value = param;
}

void AParamNamedType::AccessCanModify(const AAutoLoadingData& data, const AParam& param, bool& canRead,
                                      bool& canWrite)
{
    // only int and float parameters can be modified
    canRead = canWrite = param.IsInt() ? true : param.IsFloat();
}

AParamNamedType::AParamNamedType(const unsigned short* name, const AParam& defaultParam)
{
    m_oName = Toshi::TSystem::GetCStringPool()->Get(Toshi::TCString(name));
    m_oDefaultParam = defaultParam;
}

AParamNamedType::AParamNamedType(const Toshi::TPCString& name, const AParam& defaultParam)
{
    m_oName = name;
    m_oDefaultParam = defaultParam;
}

AParamNamedType::AParamNamedType(const AParamNamedType& other) : m_oDefaultParam(other.m_oDefaultParam), m_oName(other.m_oName)
{
}

bool __stdcall operator<(const AParamNamedType& a, const AParamNamedType& b)
{
    return a.m_oName.Compare(b.m_oName) < 0;
}
