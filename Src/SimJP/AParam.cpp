// AParam: one typed value passed to or from a script action.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TVECTOR_IMPLICIT_COPY
#include "AParam.h"
#include "AParams.h"
#include "ASaveData.h"
#include "PPropertyValue.h"
#include "TVector.h"
#include "TNewDelete.h"
#include "TCString.h"

#include "TPString.h"
#include "TLString.h"

const AParams& AParam::GetParams() const
{
    return *m_pParams;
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

const Toshi::TVector4& AParam::GetVector4() const
{
    return *m_pVector4;
}

AParam::AParam()
{
    m_eType = PARAM_TYPE_NONE;
    m_pValue = 0;
}

AParam::AParam(const AParam& other)
{
    m_eType = PARAM_TYPE_NONE;
    m_pValue = 0;
    *this = other;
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

AParam::~AParam()
{
    Clear();
}

bool AParam::Serialise(ASaveData& data)
{
    data.PutValue("ParamType", m_eType);
    switch (m_eType) {
    case PARAM_TYPE_NONE:
        break;
    case PARAM_TYPE_BOOL:
        data.PutValue("ParamValue", m_bValue);
        break;
    case PARAM_TYPE_INT:
        data.PutValue("ParamValue", m_iValue);
        break;
    case PARAM_TYPE_FLOAT:
        data.PutValue("ParamValue", m_fValue);
        break;
    case PARAM_TYPE_VECTOR2:
        data.PutValue("ParamValue", *m_pVector2);
        break;
    case PARAM_TYPE_VECTOR3:
        data.PutValue("ParamValue", *m_pVector3);
        break;
    case PARAM_TYPE_VECTOR4:
        data.PutValue("ParamValue", &m_pVector4->x, 4);
        break;
    case PARAM_TYPE_STRING:
        data.PutValue("ParamValue", *m_pString);
        break;
    case PARAM_TYPE_WSTRING:
        data.PutValue("ParamValue", *m_pWString);
        break;
    case PARAM_TYPE_PCSTRING:
        // The original passes the string handle to the signed char overload, so only its
        // first byte is saved (a bug in the game, kept as it is).
        data.PutValue("ParamValue", reinterpret_cast<const signed char&>(m_pValue));
        break;
    case PARAM_TYPE_LSTRING:
        // Same as PARAM_TYPE_PCSTRING.
        data.PutValue("ParamValue", reinterpret_cast<const signed char&>(m_pValue));
        break;
    case PARAM_TYPE_VOIDPTR:
        break;
    case PARAM_TYPE_PARAMS:
        m_pParams->Serialise(data);
        break;
    case PARAM_TYPE_UNK13:
        break;
    }
    return true;
}

bool AParam::Deserialise(ASaveData& data)
{
    Clear();
    data.GetValue("ParamType", reinterpret_cast<int&>(m_eType));
    // Allocate the object the value is read into (vectors, strings, a parameter list).
    MakeValue(m_eType);
    switch (m_eType) {
    case PARAM_TYPE_NONE:
        break;
    case PARAM_TYPE_BOOL:
        data.GetValue("ParamValue", m_bValue);
        break;
    case PARAM_TYPE_INT:
        data.GetValue("ParamValue", m_iValue);
        break;
    case PARAM_TYPE_FLOAT:
        data.GetValue("ParamValue", m_fValue);
        break;
    case PARAM_TYPE_VECTOR2:
        data.GetValue("ParamValue", *m_pVector2);
        break;
    case PARAM_TYPE_VECTOR3:
        data.GetValue("ParamValue", *m_pVector3);
        break;
    case PARAM_TYPE_VECTOR4:
        data.GetValue("ParamValue", &m_pVector4->x, 4);
        break;
    case PARAM_TYPE_STRING:
        data.GetValue("ParamValue", *m_pString);
        break;
    case PARAM_TYPE_WSTRING:
        data.GetValue("ParamValue", *m_pWString);
        break;
    case PARAM_TYPE_PCSTRING:
        // Only one byte, as in Serialise.
        data.GetValue("ParamValue", reinterpret_cast<signed char&>(m_pValue));
        break;
    case PARAM_TYPE_LSTRING:
        data.GetValue("ParamValue", reinterpret_cast<signed char&>(m_pValue));
        break;
    case PARAM_TYPE_VOIDPTR:
        break;
    case PARAM_TYPE_PARAMS:
        m_pParams->Deserialise(data);
        break;
    case PARAM_TYPE_UNK13:
        break;
    }
    return true;
}

// AParams' array functions live in this file: they open-code AParam's default constructor (called out of
// line everywhere else), so the original compiled them in the same translation unit as AParam.
void AParams::SetNumParams(int numParams)
{
    if (m_iNumParams != numParams)
    {
        if (m_iNumParams > 0)
            delete[] m_pParams;
        m_iNumParams = numParams;
        if (numParams > 0)
            m_pParams = new AParam[numParams];
        else
            m_pParams = NULL;
    }
}

bool AParams::Serialise(ASaveData& data)
{
    data.PutValue("NumParams", m_iNumParams);
    for (int i = 0; i < m_iNumParams; i++)
        m_pParams[i].Serialise(data);
    return true;
}

bool AParams::Deserialise(ASaveData& data)
{
    if (m_iNumParams > 0)
        delete[] m_pParams;
    data.GetValue("NumParams", m_iNumParams);
    // An empty list keeps its old (already freed) pointer: m_pParams is only set when there are values.
    if (m_iNumParams > 0)
        m_pParams = new AParam[m_iNumParams];
    for (int i = 0; i < m_iNumParams; i++)
        m_pParams[i].Deserialise(data);
    return true;
}

void AParams::Clear()
{
    // Like Deserialise, this leaves m_pParams pointing at the freed array.
    if (m_iNumParams > 0) {
        delete[] m_pParams;
        m_iNumParams = 0;
    }
}

AParam::AParam(const Toshi::TVector2& value)
{
    m_pVector2 = new Toshi::TVector2(value);
    m_eType = PARAM_TYPE_VECTOR2;
}

AParam::AParam(const Toshi::TVector4& value)
{
    m_pVector4 = new Toshi::TVector4(value);
    m_eType = PARAM_TYPE_VECTOR4;
}

AParam::AParam(const Toshi::TCString& value)
{
    m_pString = new Toshi::TCString(value);
    m_eType = PARAM_TYPE_STRING;
}

AParam::AParam(const char* value)
{
    m_pString = new Toshi::TCString(value);
    m_eType = PARAM_TYPE_STRING;
}

AParam::AParam(const Toshi::TPCString& value)
{
    // The string handle lives in the value slot itself.
    new (&m_pValue) Toshi::TPCString(value);
    m_eType = PARAM_TYPE_PCSTRING;
}

AParam::AParam(const Toshi::TLString& value)
{
    // The original stores the PCSTRING type here (operator= stores LSTRING).
    new (&m_pValue) Toshi::TLString(value);
    m_eType = PARAM_TYPE_PCSTRING;
}

AParam::AParam(const AParams& value)
{
    m_pParams = new AParams(value);
    m_eType = PARAM_TYPE_PARAMS;
}

AParam& AParam::operator=(const Toshi::TCString& value)
{
    Clear();
    m_pString = new Toshi::TCString(value);
    m_eType = PARAM_TYPE_STRING;
    return *this;
}

AParam& AParam::operator=(const char* value)
{
    Clear();
    m_pString = new Toshi::TCString(value);
    m_eType = PARAM_TYPE_STRING;
    return *this;
}

AParam& AParam::operator=(const Toshi::TPCString& value)
{
    Clear();
    new (&m_pValue) Toshi::TPCString(value);
    m_eType = PARAM_TYPE_PCSTRING;
    return *this;
}

AParam& AParam::operator=(const Toshi::TLString& value)
{
    Clear();
    new (&m_pValue) Toshi::TLString(value);
    m_eType = PARAM_TYPE_LSTRING;
    return *this;
}

AParam& AParam::operator=(const AParams& value)
{
    Clear();
    m_pParams = new AParams(value);
    m_eType = PARAM_TYPE_PARAMS;
    return *this;
}

AParam::AParam(const Toshi::TWString& value)
{
    m_pWString = new Toshi::TWString(value);
    m_eType = PARAM_TYPE_WSTRING;
}

AParam::AParam(const unsigned short* value)
{
    m_pWString = new Toshi::TWString(value);
    m_eType = PARAM_TYPE_WSTRING;
}

AParam& AParam::operator=(const Toshi::TWString& value)
{
    Clear();
    m_pWString = new Toshi::TWString(value);
    m_eType = PARAM_TYPE_WSTRING;
    return *this;
}

AParam& AParam::operator=(const unsigned short* value)
{
    Clear();
    m_pWString = new Toshi::TWString(value);
    m_eType = PARAM_TYPE_WSTRING;
    return *this;
}

AParam& AParam::operator=(const void* value)
{
    Clear();
    m_pValue = value;
    m_eType = PARAM_TYPE_VOIDPTR;
    return *this;
}

AParam& AParam::operator=(const float& value)
{
    Clear();
    m_fValue = value;
    m_eType = PARAM_TYPE_FLOAT;
    return *this;
}

AParam& AParam::operator=(const int& value)
{
    Clear();
    m_iValue = value;
    m_eType = PARAM_TYPE_INT;
    return *this;
}

AParam& AParam::operator=(const bool& value)
{
    Clear();
    m_bValue = value;
    m_eType = PARAM_TYPE_BOOL;
    return *this;
}

AParam::AParam(const PPropertyValue& value)
{
    m_eType = PARAM_TYPE_NONE;
    *this = value;
}

AParam::AParam(AParamType type)
{
    m_eType = type;
    m_pValue = 0;
    MakeValue(type);
}

AParams::AParams(int numParams)
{
    m_iNumParams = numParams;
    m_pParams = 0;
    if (numParams > 0)
    {
        m_pParams = new AParam[numParams];
    }
}

AParam& AParam::operator=(const AParam& other)
{
    Clear();
    m_eType = other.m_eType;
    switch (other.m_eType)
    {
    case PARAM_TYPE_NONE:
        break;
    case PARAM_TYPE_BOOL:
        m_bValue = other.m_bValue;
        break;
    case PARAM_TYPE_INT:
        m_iValue = other.m_iValue;
        break;
    case PARAM_TYPE_FLOAT:
        m_fValue = other.m_fValue;
        break;
    case PARAM_TYPE_VECTOR2:
        m_pVector2 = new Toshi::TVector2(*other.m_pVector2);
        break;
    case PARAM_TYPE_VECTOR3:
        m_pVector3 = new Toshi::TVector3(*other.m_pVector3);
        break;
    case PARAM_TYPE_VECTOR4:
        m_pVector4 = new Toshi::TVector4(*other.m_pVector4);
        break;
    case PARAM_TYPE_STRING:
        m_pString = new Toshi::TCString(*other.m_pString);
        break;
    case PARAM_TYPE_WSTRING:
        m_pWString = new Toshi::TWString(*other.m_pWString);
        break;
    case PARAM_TYPE_PCSTRING:
        new (&m_pValue) Toshi::TPCString(other.GetTPCString());
        break;
    case PARAM_TYPE_LSTRING:
        new (&m_pValue) Toshi::TLString(other.GetTLString());
        break;
    case PARAM_TYPE_VOIDPTR:
        m_pValue = other.m_pValue;
        break;
    case PARAM_TYPE_PARAMS:
        m_pParams = new AParams(*other.m_pParams);
        break;
    case PARAM_TYPE_UNK13:
        break;
    }
    return *this;
}

AParam& AParam::operator=(const Toshi::TVector2& value)
{
    Clear();
    m_pVector2 = new Toshi::TVector2(value);
    m_eType = PARAM_TYPE_VECTOR2;
    return *this;
}

AParam& AParam::operator=(const Toshi::TVector3& value)
{
    Clear();
    m_pVector3 = new Toshi::TVector3(value);
    m_eType = PARAM_TYPE_VECTOR3;
    return *this;
}

AParam& AParam::operator=(const Toshi::TVector4& value)
{
    Clear();
    m_pVector4 = new Toshi::TVector4(value);
    m_eType = PARAM_TYPE_VECTOR4;
    return *this;
}

AParam& AParam::operator=(const PPropertyValue& value)
{
    Clear();
    const Toshi::TClass* type = value.GetType();
    if (type == PPropertyValue::TYPE_INT)
    {
        *this = value.GetInteger();
    }
    else if (type == PPropertyValue::TYPE_FLOAT)
    {
        *this = value.GetFloat();
    }
    else if (type == PPropertyValue::TYPE_BOOL)
    {
        *this = value.GetBoolean();
    }
    else if (type == PPropertyValue::TYPE_TPCSTRING)
    {
        *this = value.GetTPCString();
    }
    else if (type == PPropertyValue::TYPE_TLSTRING)
    {
        *this = value.GetTLString();
    }
    else
    {
        m_eType = PARAM_TYPE_NONE;
    }
    return *this;
}

void AParam::Clear()
{
    if (m_pValue)
    {
        switch (m_eType)
        {
        case PARAM_TYPE_VECTOR2:
            delete m_pVector2;
            break;
        case PARAM_TYPE_VECTOR3:
            delete m_pVector3;
            break;
        case PARAM_TYPE_VECTOR4:
            delete m_pVector4;
            break;
        case PARAM_TYPE_STRING:
            delete m_pString;
            break;
        case PARAM_TYPE_WSTRING:
            delete m_pWString;
            break;
        case PARAM_TYPE_PCSTRING:
            reinterpret_cast<Toshi::TPCString&>(m_pValue).Toshi::TPCString::~TPCString();
            break;
        case PARAM_TYPE_LSTRING:
            reinterpret_cast<Toshi::TLString&>(m_pValue).Toshi::TLString::~TLString();
            break;
        case PARAM_TYPE_PARAMS:
            delete m_pParams;
            break;
        }
        m_pValue = 0;
        m_eType = PARAM_TYPE_NONE;
    }
}

bool AParam::operator==(const AParam& other)
{
    if (m_eType != other.m_eType)
    {
        return false;
    }
    if (m_eType == PARAM_TYPE_BOOL)
    {
        return m_bValue == other.m_bValue;
    }
    else if (m_eType == PARAM_TYPE_INT)
    {
        return m_iValue == other.m_iValue;
    }
    else if (m_eType == PARAM_TYPE_FLOAT)
    {
        return m_fValue == other.m_fValue;
    }
    else if (m_eType == PARAM_TYPE_VOIDPTR)
    {
        return m_pValue == other.m_pValue;
    }
    else if (m_eType == PARAM_TYPE_PCSTRING)
    {
        // pooled strings with the same text are the same object
        return m_pValue == other.m_pValue;
    }
    else if (m_eType == PARAM_TYPE_LSTRING)
    {
        return m_pValue == other.m_pValue;
    }
    return false;
}

bool AParam::operator!=(const AParam& other)
{
    if (m_eType != other.m_eType)
    {
        return false;
    }
    if (m_eType == PARAM_TYPE_BOOL)
    {
        return m_bValue != other.m_bValue;
    }
    else if (m_eType == PARAM_TYPE_INT)
    {
        return m_iValue != other.m_iValue;
    }
    else if (m_eType == PARAM_TYPE_FLOAT)
    {
        return m_fValue != other.m_fValue;
    }
    else if (m_eType == PARAM_TYPE_VOIDPTR)
    {
        return m_pValue != other.m_pValue;
    }
    else if (m_eType == PARAM_TYPE_PCSTRING)
    {
        // pooled strings with the same text are the same object
        return m_pValue != other.m_pValue;
    }
    else if (m_eType == PARAM_TYPE_LSTRING)
    {
        return m_pValue != other.m_pValue;
    }
    return false;
}

bool AParam::operator<(const AParam& other)
{
    if (m_eType != other.m_eType)
    {
        return false;
    }
    if (m_eType == PARAM_TYPE_BOOL)
    {
        return m_bValue < other.m_bValue;
    }
    else if (m_eType == PARAM_TYPE_INT)
    {
        return m_iValue < other.m_iValue;
    }
    else if (m_eType == PARAM_TYPE_FLOAT)
    {
        return m_fValue < other.m_fValue;
    }
    else if (m_eType == PARAM_TYPE_PCSTRING)
    {
        return GetTPCString().Compare(other.GetTPCString()) < 0;
    }
    else if (m_eType == PARAM_TYPE_LSTRING)
    {
        return GetTLString().Compare(other.GetTLString()) < 0;
    }
    return false;
}

bool AParam::operator<=(const AParam& other)
{
    if (m_eType != other.m_eType)
    {
        return false;
    }
    if (m_eType == PARAM_TYPE_BOOL)
    {
        return m_bValue <= other.m_bValue;
    }
    else if (m_eType == PARAM_TYPE_INT)
    {
        return m_iValue <= other.m_iValue;
    }
    else if (m_eType == PARAM_TYPE_FLOAT)
    {
        return m_fValue <= other.m_fValue;
    }
    else if (m_eType == PARAM_TYPE_PCSTRING)
    {
        return GetTPCString().Compare(other.GetTPCString()) < 0 || m_pValue == other.m_pValue;
    }
    else if (m_eType == PARAM_TYPE_LSTRING)
    {
        return GetTLString().Compare(other.GetTLString()) < 0 || m_pValue == other.m_pValue;
    }
    return false;
}

bool AParam::operator>(const AParam& other)
{
    if (m_eType != other.m_eType)
    {
        return false;
    }
    if (m_eType == PARAM_TYPE_BOOL)
    {
        return m_bValue > other.m_bValue;
    }
    else if (m_eType == PARAM_TYPE_INT)
    {
        return m_iValue > other.m_iValue;
    }
    else if (m_eType == PARAM_TYPE_FLOAT)
    {
        return m_fValue > other.m_fValue;
    }
    else if (m_eType == PARAM_TYPE_PCSTRING)
    {
        return !(GetTPCString().Compare(other.GetTPCString()) < 0 || m_pValue == other.m_pValue);
    }
    else if (m_eType == PARAM_TYPE_LSTRING)
    {
        return !(GetTLString().Compare(other.GetTLString()) < 0 || m_pValue == other.m_pValue);
    }
    return false;
}

bool AParam::operator>=(const AParam& other)
{
    if (m_eType != other.m_eType)
    {
        return false;
    }
    if (m_eType == PARAM_TYPE_BOOL)
    {
        return m_bValue >= other.m_bValue;
    }
    else if (m_eType == PARAM_TYPE_INT)
    {
        return m_iValue >= other.m_iValue;
    }
    else if (m_eType == PARAM_TYPE_FLOAT)
    {
        return m_fValue >= other.m_fValue;
    }
    else if (m_eType == PARAM_TYPE_PCSTRING)
    {
        return GetTPCString().Compare(other.GetTPCString()) >= 0;
    }
    else if (m_eType == PARAM_TYPE_LSTRING)
    {
        return GetTLString().Compare(other.GetTLString()) >= 0;
    }
    return false;
}

// Makes an empty value of a type, before Deserialise reads it
void AParam::MakeValue(AParamType type)
{
    switch (type)
    {
    case PARAM_TYPE_NONE:
        break;
    case PARAM_TYPE_BOOL:
        m_bValue = true;
        break;
    case PARAM_TYPE_INT:
        m_iValue = 0;
        break;
    case PARAM_TYPE_FLOAT:
        m_fValue = 0.0f;
        break;
    case PARAM_TYPE_VECTOR2:
        m_pVector2 = new Toshi::TVector2(Toshi::TVector2::VEC_ZERO);
        break;
    case PARAM_TYPE_VECTOR3:
        m_pVector3 = new Toshi::TVector3(Toshi::TVector3::VEC_ZERO);
        break;
    case PARAM_TYPE_VECTOR4:
        m_pVector4 = new Toshi::TVector4(Toshi::TVector4::VEC_ZERO);
        break;
    case PARAM_TYPE_STRING:
        m_pString = new Toshi::TCString;
        break;
    case PARAM_TYPE_WSTRING:
        m_pWString = new Toshi::TWString;
        break;
    case PARAM_TYPE_PCSTRING:
        new (&m_pValue) Toshi::TPCString;
        break;
    case PARAM_TYPE_LSTRING:
        new (&m_pValue) Toshi::TLString;
        break;
    case PARAM_TYPE_VOIDPTR:
        m_pValue = 0;
        break;
    case PARAM_TYPE_PARAMS:
        m_pParams = new AParams;
        break;
    case PARAM_TYPE_UNK13:
        break;
    }
}

AParam::AParam(const Toshi::TVector3& value)
{
    m_pVector3 = new Toshi::TVector3(value);
    m_eType = PARAM_TYPE_VECTOR3;
}
