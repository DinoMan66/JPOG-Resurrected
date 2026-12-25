// ASaveData: strings and property values.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ASaveData.h"
#include "PProperties.h"
#include "TFile.h"
#include "TSystem.h"

bool ASaveData::GetValue(const char* name, Toshi::TLString& value)
{
    if (IsASCII())
    {
        TestCurValueLabel(name);
        value = m_itCurValue->GetValue()->GetTLString();
        ++m_itCurValue;
        return true;
    }
    // the length of the identifier, or a negative number and the index of the string
    int length;
    if (m_pFile->Read(&length, 4) == 4)
    {
        if (length >= 0)
        {
            char text[256];
            if (m_pFile->Read(text, length) != length)
            {
                return false;
            }
            text[length] = 0;
            value = Toshi::TSystem::GetLocale()->Get(text);
            return true;
        }
        int index;
        if (m_pFile->Read(&index, 4) == 4)
        {
            value = Toshi::TSystem::GetLocale()->Get(index);
            return true;
        }
    }
    return false;
}

bool ASaveData::GetValue(const char* name, Toshi::TCString& value)
{
    if (IsASCII())
    {
        TestCurValueLabel(name);
        value = m_itCurValue->GetValue()->GetTPCString().GetCString();
        ++m_itCurValue;
        return true;
    }
    int length;
    if (m_pFile->Read(&length, 4) != 4)
    {
        return false;
    }
    char text[256];
    if (length != m_pFile->Read(text, length))
    {
        return false;
    }
    text[length] = 0;
    value.Format("%s", text);
    return true;
}

bool ASaveData::GetValue(const char* name, Toshi::TPCString& value)
{
    if (IsASCII())
    {
        TestCurValueLabel(name);
        value = m_itCurValue->GetValue()->GetTPCString();
        ++m_itCurValue;
        return true;
    }
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    int length;
    if (m_pFile->Read(&length, 4) != 4)
    {
        return false;
    }
    char text[256];
    if (length != m_pFile->Read(text, length))
    {
        return false;
    }
    text[length] = 0;
    value = pool->Get(text);
    return true;
}

bool ASaveData::GetValue(const char* name, Toshi::TWString& value)
{
    if (IsASCII())
    {
        TestCurValueLabel(name);
        value = m_itCurValue->GetValue()->GetTPWString().GetWString();
        ++m_itCurValue;
        return true;
    }
    int size;
    if (m_pFile->Read(&size, 4) != 4)
    {
        return false;
    }
    Toshi::TWChar text[256];
    if (size != m_pFile->Read(text, size))
    {
        return false;
    }
    text[size / 2] = 0;
    value.Format(L"%s", text);
    return true;
}

bool ASaveData::GetValue(const char* name, Toshi::TPWString& value)
{
    if (IsASCII())
    {
        TestCurValueLabel(name);
        value = m_itCurValue->GetValue()->GetTPWString();
        ++m_itCurValue;
        return true;
    }
    int size;
    if (m_pFile->Read(&size, 4) != 4)
    {
        return false;
    }
    Toshi::TWChar text[256];
    if (size != m_pFile->Read(text, size))
    {
        return false;
    }
    text[size] = 0;
    value = Toshi::TSystem::GetWStringPool()->Get(text);
    return true;
}

bool ASaveData::GetValue(const char* name, PPropertyValue& value)
{
    if (IsASCII())
    {
        TestCurValueLabel(name);
        value = *m_itCurValue->GetValue();
        ++m_itCurValue;
    }
    else
    {
        // the type of the value comes first
        int type;
        if (m_pFile->Read(&type, 4) != 4)
        {
            return false;
        }
        switch (type)
        {
        case 0:
        {
            int number;
            GetValue(0, number);
            value.SetInteger(number);
            break;
        }
        case 1:
        {
            unsigned int number;
            GetValue(0, number);
            value.SetUINT32(number);
            break;
        }
        case 2:
        {
            float number;
            GetValue(0, number);
            value.SetFloat(number);
            break;
        }
        case 3:
        {
            bool flag;
            GetValue(0, flag);
            value.SetBoolean(flag);
            break;
        }
        case 4:
        {
            Toshi::TPCString text;
            GetValue(0, text);
            value.SetTPCString(text);
            break;
        }
        case 5:
        {
            Toshi::TLString text;
            GetValue(0, text);
            value.SetTLString(text);
            break;
        }
        default:
            return false;
        }
    }
    return true;
}

void ASaveData::PutValue(const char* name, const Toshi::TLString& value)
{
    if (!IsASCII())
    {
        // the length of the identifier, or -1 and the index of the string
        int index = value.GetIndex();
        int length;
        if (index != -1)
        {
            length = -1;
            m_pFile->Write(&length, 4);
            m_pFile->Write(&index, 4);
        }
        else
        {
            length = value.GetIdentifier().GetCString().Length();
            m_pFile->Write(&length, 4);
            m_pFile->Write(value.GetIdentifier().GetCString().GetString(0), length);
        }
    }
    else
    {
        m_pProperties->PutProperty(Toshi::TSystem::GetCStringPool()->Get(name), PPropertyValue(value));
    }
}

void ASaveData::PutValue(const char* name, const Toshi::TCString& value)
{
    if (IsASCII())
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        m_pProperties->PutProperty(pool->Get(name), PPropertyValue(pool->Get(value.GetString(0))));
    }
    else
    {
        int length = value.Length();
        m_pFile->Write(&length, 4);
        m_pFile->Write(value.GetString(0), length);
    }
}

void ASaveData::PutValue(const char* name, const Toshi::TPCString& value)
{
    if (IsASCII())
    {
        m_pProperties->PutProperty(Toshi::TSystem::GetCStringPool()->Get(name), PPropertyValue(value));
    }
    else
    {
        int length = value.GetCString().Length();
        m_pFile->Write(&length, 4);
        m_pFile->Write(value.GetCString().GetString(0), length);
    }
}

void ASaveData::PutValue(const char* name, const Toshi::TWString& value)
{
    if (IsASCII())
    {
        m_pProperties->PutProperty(Toshi::TSystem::GetCStringPool()->Get(name),
                                   PPropertyValue(Toshi::TSystem::GetWStringPool()->Get(value.GetString(0))));
    }
    else
    {
        int size = value.Length() * 2;
        m_pFile->Write(&size, 4);
        m_pFile->Write(value.GetString(0), size);
    }
}

void ASaveData::PutValue(const char* name, const Toshi::TPWString& value)
{
    if (IsASCII())
    {
        m_pProperties->PutProperty(Toshi::TSystem::GetCStringPool()->Get(name), PPropertyValue(value));
    }
    else
    {
        int size = value.GetWString().Length() * 2;
        m_pFile->Write(&size, 4);
        m_pFile->Write(value.GetWString().GetString(0), size);
    }
}

void ASaveData::PutValue(const char* name, const PPropertyValue& value)
{
    if (!IsASCII())
    {
        // the type of the value comes first
        const Toshi::TClass* valueType = value.GetType();
        int type = 6;
        if (valueType == PPropertyValue::TYPE_INT)
        {
            type = 0;
        }
        else if (valueType == PPropertyValue::TYPE_UINT32)
        {
            type = 1;
        }
        else if (valueType == PPropertyValue::TYPE_FLOAT)
        {
            type = 2;
        }
        else if (valueType == PPropertyValue::TYPE_BOOL)
        {
            type = 3;
        }
        else if (valueType == PPropertyValue::TYPE_TPCSTRING)
        {
            type = 4;
        }
        else if (valueType == PPropertyValue::TYPE_TLSTRING)
        {
            type = 5;
        }
        m_pFile->Write(&type, 4);
        switch (type)
        {
        case 0:
            PutValue(0, value.GetInteger());
            break;
        case 1:
            PutValue(0, value.GetUINT32());
            break;
        case 2:
            PutValue(0, value.GetFloat());
            break;
        case 3:
            PutValue(0, value.GetBoolean());
            break;
        case 4:
            PutValue(0, value.GetTPCString());
            break;
        case 5:
            PutValue(0, value.GetTLString());
            break;
        }
    }
    else
    {
        m_pProperties->PutProperty(Toshi::TSystem::GetCStringPool()->Get(name), value);
    }
}
