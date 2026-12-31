// ASaveData: a save file being read or written.
#include "ASaveData.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "TNewDelete.h"
#include "PProperties.h"
#include "TFile.h"
#include "TSystem.h"
#include "PPropertyReader.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ASaveData)





int ASaveData::GetSaveSize() const
{
    return m_iSaveSize;
}

void ASaveData::PutValue(const char* name, const unsigned short& value)
{
    PutValue(name, static_cast<unsigned int>(value));
}

void ASaveData::PutValue(const char* name, const unsigned char& value)
{
    PutValue(name, static_cast<unsigned int>(value));
}

void ASaveData::PutValue(const char* name, const signed char& value)
{
    PutValue(name, static_cast<int>(value));
}

void ASaveData::PutValue(const char* name, const bool& value)
{
    PutValue(name, static_cast<int>(value));
}

void ASaveData::PutValue(const char* name, const Toshi::TQuaternion& value)
{
    PutValue(name, &value.x, 4);
}

bool ASaveData::GetValue(const char* name, Toshi::TQuaternion& value)
{
    return GetValue(name, &value.x, 4);
}

bool ASaveData::GetValue(const char* name, unsigned short& value)
{
    unsigned int temp;
    if (GetValue(name, temp))
    {
        value = static_cast<unsigned short>(temp);
        return true;
    }
    return false;
}

bool ASaveData::GetValue(const char* name, unsigned char& value)
{
    unsigned int temp;
    if (GetValue(name, temp))
    {
        value = static_cast<unsigned char>(temp);
        return true;
    }
    return false;
}

bool ASaveData::GetValue(const char* name, signed char& value)
{
    int temp;
    if (GetValue(name, temp))
    {
        value = static_cast<signed char>(temp);
        return true;
    }
    return false;
}

bool ASaveData::GetValue(const char* name, bool& value)
{
    int temp;
    if (GetValue(name, temp))
    {
        value = temp != 0;
        return true;
    }
    return false;
}

unsigned short ASaveData::GetClassVersionMajor(const Toshi::TClass& c)
{
    return static_cast<unsigned short>(GetClassVersion(c) >> 16);
}

unsigned short ASaveData::GetClassVersionMinor(const Toshi::TClass& c)
{
    return static_cast<unsigned char>(GetClassVersion(c));
}

void ASaveData::PutValue(const char* name, const unsigned int& value)
{
    if (IsASCII())
    {
        m_pProperties->PutProperty(Toshi::TSystem::GetCStringPool()->Get(name), PPropertyValue(value));
    }
    else
    {
        m_pFile->Write(&value, 4);
    }
}

void ASaveData::PutValue(const char* name, const int& value)
{
    if (IsASCII())
    {
        m_pProperties->PutProperty(Toshi::TSystem::GetCStringPool()->Get(name), PPropertyValue(value));
    }
    else
    {
        m_pFile->Write(&value, 4);
    }
}

void ASaveData::PutValue(const char* name, const float& value)
{
    if (IsASCII())
    {
        m_pProperties->PutProperty(Toshi::TSystem::GetCStringPool()->Get(name), PPropertyValue(value));
    }
    else
    {
        m_pFile->Write(&value, 4);
    }
}

bool ASaveData::IsEndOfSubSection()
{
    if (!m_eFileType)
    {
        return m_itCurValue == m_pProperties->End();
    }
    return false;
}


// In a text save the value comes from the current property, which then moves on; a binary save reads it from the file
bool ASaveData::GetValue(const char* name, int& value)
{
    if (IsASCII())
    {
        TestCurValueLabel(name);
        value = m_itCurValue->GetValue()->GetInteger();
        ++m_itCurValue;
        return true;
    }
    return m_pFile->Read(&value, 4) == 4;
}

bool ASaveData::GetValue(const char* name, unsigned int& value)
{
    if (IsASCII())
    {
        TestCurValueLabel(name);
        value = m_itCurValue->GetValue()->GetInteger();
        ++m_itCurValue;
        return true;
    }
    return m_pFile->Read(&value, 4) == 4;
}

bool ASaveData::GetValue(const char* name, float& value)
{
    if (IsASCII())
    {
        TestCurValueLabel(name);
        value = m_itCurValue->GetValue()->GetFloat();
        ++m_itCurValue;
        return true;
    }
    return m_pFile->Read(&value, 4) == 4;
}

bool ASaveData::GetValue(const char* name, Toshi::TVector3& value)
{
    if (IsASCII())
    {
        TestCurValueLabel(name);
        m_itCurValue->GetValue()->GetArray()->GetTVector3(value);
        ++m_itCurValue;
        return true;
    }
    return m_pFile->Read(&value, sizeof(Toshi::TVector3)) == sizeof(Toshi::TVector3);
}

bool ASaveData::GetValue(const char* name, float* values, int count)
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
            values[i] = (*array)[i].GetFloat();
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
    size *= sizeof(float);
    return m_pFile->Read(values, size) == size;
}

bool ASaveData::GetValue(const char* name, int* values, int count)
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
    size *= sizeof(int);
    return m_pFile->Read(values, size) == size;
}

bool ASaveData::GetValue(const char* name, bool* values, int count)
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
            values[i] = (*array)[i].GetBoolean();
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
    size *= sizeof(bool);
    return m_pFile->Read(values, size) == size;
}

bool ASaveData::TransferFile(Toshi::TFile* source, Toshi::TFile* destination, int size, unsigned char* buffer)
{
    bool success = true;
    if (source && destination)
    {
        unsigned char* data = buffer ? buffer : static_cast<unsigned char*>(tmalloc(size, 0, -1));
        int fileSize = source->GetSize();
        int written = 0;
        int read;
        do
        {
            read = source->Read(data, size);
            if (read > 0)
            {
                written += destination->Write(data, read);
            }
        } while (read == size);
        if (written != fileSize)
        {
            success = false;
        }
        if (!buffer)
        {
            tfree(data);
        }
    }
    else
    {
        success = false;
    }
    return success;
}

bool ASaveData::Serialise()
{
    PutObject(*g_oTheApp.GetRootTask());
    return true;
}

// The version of a class in the file, 0 when the file does not know the class
unsigned int ASaveData::GetClassVersion(const Toshi::TClass& c)
{
    if (m_bClassVersionsAvailable)
    {
        unsigned int version = 0;
        Toshi::TPCString name = Toshi::TSystem::GetCStringPool()->Get(c.GetName());
        Toshi::TMap<Toshi::TPCString, unsigned int, Toshi::TComparator<Toshi::TPCString> >::Iterator it = m_oClassVersions.FindKey(name);
        if (it.IsValid())
        {
            version = it->m_oValue;
        }
        return version;
    }
    return c.GetVersion();
}

// Reads the blocks after the header, then the root task with all that belongs to it
bool ASaveData::Deserialise()
{
    Toshi::TWString text;
    if (m_eFileType != 0)
    {
        if (m_bClassVersionsAvailable)
        {
            ReadClassBlock();
        }
    }
    else
    {
        Toshi::TPCString name;
        m_pReader->LoadBlockHeader(name);
        m_pClassBlock = m_pReader->LoadPropertyBlock();
        ReadClassBlock();
        m_pReader->LoadBlockHeader(name);
        m_pDataBlock = m_pReader->LoadPropertyBlock();
        m_pProperties = m_pDataBlock;
        m_itCurValue = m_pProperties->Begin();
        OuterSection* section = new OuterSection;
        section->m_itCurValue = m_itCurValue;
        m_oOuterSections.InsertHead(section);
    }
    f483160(g_oTheApp.GetRootTask());
    return true;
}
