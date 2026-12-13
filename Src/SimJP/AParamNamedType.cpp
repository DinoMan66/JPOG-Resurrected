// AParamNamedType: the name, type and default value of a parameter.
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
    return *m_oName;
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
    AParamType type = param.m_eType;
    bool canModify;
    if (type == 2)
        canModify = true;
    else if (type == 3)
        canModify = true;
    else
        canModify = false;
    canWrite = canModify;
    canRead = canModify;
}
