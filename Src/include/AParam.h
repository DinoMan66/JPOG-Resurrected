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
class PPropertyValue;
class ASaveData;

// Values 4 to 12 come from the constructors and assignment operators that set them, and from
// MakeValue / Clear (which allocate and free the matching objects).
enum AParamType
{
    PARAM_TYPE_NONE = 0,
    PARAM_TYPE_BOOL = 1,
    PARAM_TYPE_INT = 2,
    PARAM_TYPE_FLOAT = 3,
    PARAM_TYPE_VECTOR2 = 4,
    PARAM_TYPE_VECTOR3 = 5,
    PARAM_TYPE_VECTOR4 = 6,
    PARAM_TYPE_STRING = 7,
    PARAM_TYPE_WSTRING = 8,
    PARAM_TYPE_PCSTRING = 9,
    PARAM_TYPE_LSTRING = 10,
    PARAM_TYPE_VOIDPTR = 11,
    PARAM_TYPE_PARAMS = 12,
    // Handled by the save, load and MakeValue switches but never stored or saved; purpose unknown.
    PARAM_TYPE_UNK13 = 13
};

class AParam
{
public:
    AParam();
    AParam(const AParam& other);
    AParam(const bool& value);
    AParam(const int& value);
    AParam(const float& value);
    ~AParam();
    // Out of line in the original: AParams::SetParam and AParamNamedType::AccessGet/AccessSet call it.
    AParam& operator=(const AParam& other);

    const AParams& GetParams() const;
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) const void* GetVoidPtr() const
    {
        return m_pValue;
    }
    __declspec(dllexport) const Toshi::TCString& GetString() const
    {
        return *m_pString;
    }
    const Toshi::TWString& GetWString() const;
    const Toshi::TWString& GetTString() const;
    const Toshi::TVector2& GetVector2() const;
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) const Toshi::TVector3& GetVector3() const
    {
        return *m_pVector3;
    }
    const Toshi::TVector4& GetVector4() const;
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) const Toshi::TLString& GetTLString() const
    {
        return reinterpret_cast<const Toshi::TLString&>(m_pValue);
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) const Toshi::TPCString& GetTPCString() const
    {
        return reinterpret_cast<const Toshi::TPCString&>(m_pValue);
    }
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
    bool IsInt() const { return m_eType == PARAM_TYPE_INT ? true : false; }
    bool IsFloat() const { return m_eType == PARAM_TYPE_FLOAT ? true : false; }
    __declspec(dllexport) AParamType GetType() const
    {
        return m_eType;
    }
    void Clear();
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);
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
        AParams* m_pParams;
        Toshi::TCString* m_pString;
        Toshi::TWString* m_pWString;
        Toshi::TVector2* m_pVector2;
        Toshi::TVector3* m_pVector3;
        Toshi::TVector4* m_pVector4;
    };

    void MakeValue(AParamType type);

public:
    // Values of different types are never equal, less or greater
    bool operator==(const AParam& other);
    bool operator!=(const AParam& other);
    bool operator<(const AParam& other);
    bool operator<=(const AParam& other);
    bool operator>(const AParam& other);
    bool operator>=(const AParam& other);

public:
    AParam(const void* value);
    AParam(const Toshi::TVector2& value);
    AParam(const Toshi::TVector3& value);
    AParam(const Toshi::TVector4& value);
    AParam(const Toshi::TCString& value);
    AParam(const char* value);
    AParam(const Toshi::TPCString& value);
    AParam(const Toshi::TLString& value);
    AParam(const AParams& value);
    AParam(const Toshi::TWString& value);
    AParam(const unsigned short* value);
    AParam(const PPropertyValue& value);
    AParam(AParamType type);
    AParam& operator=(const Toshi::TVector2& value);
    AParam& operator=(const Toshi::TVector3& value);
    AParam& operator=(const Toshi::TVector4& value);
    AParam& operator=(const Toshi::TCString& value);
    AParam& operator=(const char* value);
    AParam& operator=(const Toshi::TPCString& value);
    AParam& operator=(const Toshi::TLString& value);
    AParam& operator=(const AParams& value);
    AParam& operator=(const Toshi::TWString& value);
    AParam& operator=(const unsigned short* value);
    AParam& operator=(const void* value);
    AParam& operator=(const float& value);
    AParam& operator=(const int& value);
    AParam& operator=(const bool& value);
    AParam& operator=(const PPropertyValue& value);
};

#endif
