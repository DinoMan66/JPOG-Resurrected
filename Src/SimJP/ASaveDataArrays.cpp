// ASaveData: vectors and arrays.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ASaveData.h"
#include "PProperties.h"
#include "TFile.h"
#include "TNewDelete.h"
#include "TSystem.h"

bool ASaveData::GetValue(const char* name, Toshi::TVector2& value)
{
    if (IsASCII())
    {
        TestCurValueLabel(name);
        m_itCurValue->GetValue()->GetArray()->GetTVector2(value);
        ++m_itCurValue;
        return true;
    }
    return m_pFile->Read(&value, sizeof(Toshi::TVector2)) == sizeof(Toshi::TVector2);
}

bool ASaveData::GetValue(const char* name, int* values, int maxCount, int& count)
{
    if (maxCount == 0)
    {
        return true;
    }
    if (IsASCII())
    {
        TestCurValueLabel(name);
        PPropertyValueArray* array = m_itCurValue->GetValue()->GetArray();
        int i;
        for (i = 0; i < array->Count() && i < maxCount; i++)
        {
            values[i] = (*array)[i].GetInteger();
        }
        ++m_itCurValue;
        count = i;
        return true;
    }
    if (m_pFile->Read(&count, 4) != 4)
    {
        return false;
    }
    int size = count * sizeof(int);
    return m_pFile->Read(values, size) == size;
}

bool ASaveData::GetValue(const char* name, unsigned int* values, int count)
{
    if (count == 0)
    {
        return true;
    }
    if (IsASCII())
    {
        TestCurValueLabel(name);
        PPropertyValueArray* array = m_itCurValue->GetValue()->GetArray();
        for (int i = 0; i < count; i++)
        {
            values[i] = (*array)[i].GetInteger();
        }
        ++m_itCurValue;
        return true;
    }
    // a binary save stores the element count first
    int size;
    if (m_pFile->Read(&size, 4) != 4)
    {
        return false;
    }
    size *= sizeof(unsigned int);
    return m_pFile->Read(values, size) == size;
}

bool ASaveData::GetValue(const char* name, Toshi::TPCString* values, int count)
{
    if (count == 0)
    {
        return true;
    }
    if (IsASCII())
    {
        TestCurValueLabel(name);
        PPropertyValueArray* array = m_itCurValue->GetValue()->GetArray();
        for (int i = 0; i < count; i++)
        {
            values[i] = (*array)[i].GetTPCString();
        }
        ++m_itCurValue;
    }
    else
    {
        // a binary save stores the element count first
        int size;
        if (m_pFile->Read(&size, 4) == 4)
        {
            for (int i = 0; i < count; i++)
            {
                if (!GetValue(0, values[i]))
                {
                    return false;
                }
            }
        }
        else
        {
            return false;
        }
    }
    return true;
}

void ASaveData::PutValue(const char* name, const Toshi::TVector2& value)
{
    if (IsASCII())
    {
        PPropertyValueArray* array = new PPropertyValueArray(2);
        array->Add(PPropertyValue(value.x));
        array->Add(PPropertyValue(value.y));
        m_pProperties->PutProperty(Toshi::TSystem::GetCStringPool()->Get(name), PPropertyValue(array));
    }
    else
    {
        m_pFile->Write(&value, sizeof(Toshi::TVector2));
    }
}

void ASaveData::PutValue(const char* name, const Toshi::TVector3& value)
{
    if (IsASCII())
    {
        PPropertyValueArray* array = new PPropertyValueArray(3);
        array->Add(PPropertyValue(value.x));
        array->Add(PPropertyValue(value.y));
        array->Add(PPropertyValue(value.z));
        m_pProperties->PutProperty(Toshi::TSystem::GetCStringPool()->Get(name), PPropertyValue(array));
    }
    else
    {
        m_pFile->Write(&value, sizeof(Toshi::TVector3));
    }
}

void ASaveData::PutValue(const char* name, const float* values, int count)
{
    if (count == 0)
    {
        return;
    }
    if (IsASCII())
    {
        PPropertyValueArray* array = new PPropertyValueArray(count);
        for (int i = 0; i < count; i++)
        {
            array->Add(PPropertyValue(values[i]));
        }
        m_pProperties->PutProperty(Toshi::TSystem::GetCStringPool()->Get(name), PPropertyValue(array));
    }
    else
    {
        // a binary save stores the element count first
        m_pFile->Write(&count, 4);
        m_pFile->Write(values, count * sizeof(float));
    }
}

void ASaveData::PutValue(const char* name, const int* values, int count)
{
    if (count == 0)
    {
        return;
    }
    if (IsASCII())
    {
        PPropertyValueArray* array = new PPropertyValueArray(count);
        for (int i = 0; i < count; i++)
        {
            array->Add(PPropertyValue(values[i]));
        }
        m_pProperties->PutProperty(Toshi::TSystem::GetCStringPool()->Get(name), PPropertyValue(array));
    }
    else
    {
        // a binary save stores the element count first
        m_pFile->Write(&count, 4);
        m_pFile->Write(values, count * sizeof(int));
    }
}

void ASaveData::PutValue(const char* name, const unsigned int* values, int count)
{
    if (count == 0)
    {
        return;
    }
    if (IsASCII())
    {
        PPropertyValueArray* array = new PPropertyValueArray(count);
        for (int i = 0; i < count; i++)
        {
            array->Add(PPropertyValue(values[i]));
        }
        m_pProperties->PutProperty(Toshi::TSystem::GetCStringPool()->Get(name), PPropertyValue(array));
    }
    else
    {
        // a binary save stores the element count first
        m_pFile->Write(&count, 4);
        m_pFile->Write(values, count * sizeof(unsigned int));
    }
}

void ASaveData::PutValue(const char* name, const bool* values, int count)
{
    if (count == 0)
    {
        return;
    }
    if (IsASCII())
    {
        PPropertyValueArray* array = new PPropertyValueArray(count);
        for (int i = 0; i < count; i++)
        {
            array->Add(PPropertyValue(values[i]));
        }
        m_pProperties->PutProperty(Toshi::TSystem::GetCStringPool()->Get(name), PPropertyValue(array));
    }
    else
    {
        // a binary save stores the element count first
        m_pFile->Write(&count, 4);
        m_pFile->Write(values, count * sizeof(bool));
    }
}

void ASaveData::PutValue(const char* name, const Toshi::TPCString* values, int count)
{
    if (count == 0)
    {
        return;
    }
    if (IsASCII())
    {
        PPropertyValueArray* array = new PPropertyValueArray(count);
        for (int i = 0; i < count; i++)
        {
            array->Add(PPropertyValue(values[i]));
        }
        m_pProperties->PutProperty(Toshi::TSystem::GetCStringPool()->Get(name), PPropertyValue(array));
    }
    else
    {
        // a binary save stores the element count first
        m_pFile->Write(&count, 4);
        for (int i = 0; i < count; i++)
        {
            PutValue(0, values[i]);
        }
    }
}
