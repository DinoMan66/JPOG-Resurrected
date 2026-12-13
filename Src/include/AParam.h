// AParam (SimJP.exe): one typed value passed to or from a script action.
#ifndef APARAM_H
#define APARAM_H

namespace Toshi
{
class TCString;
class TWString;
class TLString;
class TPCString;
class TVector2;
class TVector3;
class TVector4;
}

class AParams;

enum AParamType
{
    PARAM_TYPE_NONE = 0,
    PARAM_TYPE_BOOL = 1,
    PARAM_TYPE_INT = 2,
    PARAM_TYPE_FLOAT = 3,
    PARAM_TYPE_VOIDPTR = 11
};

class AParam
{
public:
    AParam();
    AParam(const bool& value);
    AParam(const int& value);
    AParam(const float& value);
    ~AParam();

    const AParams& GetParams() const;
    const void* GetVoidPtr() const;
    __declspec(dllexport) const Toshi::TCString& GetString() const
    {
        return *m_pString;
    }
    const Toshi::TWString& GetWString() const;
    const Toshi::TWString& GetTString() const;
    const Toshi::TVector2& GetVector2() const;
    const Toshi::TVector3& GetVector3() const;
    const Toshi::TVector4& GetVector4() const;
    const Toshi::TLString& GetTLString() const;
    const Toshi::TPCString& GetTPCString() const;
    __declspec(dllexport) float GetFloat() const
    {
        if (m_eType != PARAM_TYPE_INT)
        {
            return m_fValue;
        }
        return static_cast<float>(m_iValue);
    }
    __declspec(dllexport) bool GetBool() const
    {
        return m_bValue;
    }
    AParamType GetType() const;
    __declspec(dllexport) int GetInt32() const
    {
        return m_eType != PARAM_TYPE_FLOAT ? m_iValue : static_cast<int>(m_fValue);
    }

    friend class AParamNamedType;

private:
    /* 0x00 */ AParamType m_eType;
    /* 0x04 */ union
    {
        int m_iValue;
        float m_fValue;
        bool m_bValue;
        const void* m_pValue;
        const AParams* m_pParams;
        const Toshi::TCString* m_pString;
        const Toshi::TWString* m_pWString;
        const Toshi::TVector2* m_pVector2;
        const Toshi::TVector3* m_pVector3;
        const Toshi::TVector4* m_pVector4;
    };

public:
    AParam(const void* value);
};

#endif
