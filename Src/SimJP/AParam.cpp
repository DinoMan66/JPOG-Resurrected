// AParam: one typed value passed to or from a script action.
#include "AParam.h"

const AParams& AParam::GetParams() const
{
    return *m_pParams;
}

const void* AParam::GetVoidPtr() const
{
    return m_pValue;
}

const Toshi::TWString& AParam::GetWString() const
{
    return *m_pWString;
}

const Toshi::TWString& AParam::GetTString() const
{
    return *m_pWString;
}

const Toshi::TVector2& AParam::GetVector2() const
{
    return *m_pVector2;
}

const Toshi::TVector3& AParam::GetVector3() const
{
    return *m_pVector3;
}

const Toshi::TVector4& AParam::GetVector4() const
{
    return *m_pVector4;
}

const Toshi::TLString& AParam::GetTLString() const
{
    return reinterpret_cast<const Toshi::TLString&>(m_pValue);
}

const Toshi::TPCString& AParam::GetTPCString() const
{
    return reinterpret_cast<const Toshi::TPCString&>(m_pValue);
}

AParamType AParam::GetType() const
{
    return m_eType;
}

AParam::AParam()
{
    m_eType = PARAM_TYPE_NONE;
    m_pValue = 0;
}

AParam::AParam(const bool& value)
{
    m_bValue = value;
    m_eType = PARAM_TYPE_BOOL;
}

AParam::AParam(const int& value)
{
    m_iValue = value;
    m_eType = PARAM_TYPE_INT;
}

AParam::AParam(const float& value)
{
    m_fValue = value;
    m_eType = PARAM_TYPE_FLOAT;
}

AParam::AParam(const void* value)
{
    m_pValue = value;
    m_eType = PARAM_TYPE_VOIDPTR;
}
