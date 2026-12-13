// ASaveData: a save file being read or written.
#include "ASaveData.h"
#include "TNewDelete.h"
#include "PProperties.h"
#include "TFile.h"
#include "TSystem.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ASaveData)

bool ASaveData::IsClassVersionsAvailable() const
{
    return m_bClassVersionsAvailable;
}

bool ASaveData::IsASCII() const
{
    return m_eFileType == 0;
}

ASaveData::SAVEDATA_ERROR ASaveData::GetLastError()
{
    return m_eLastError;
}

ASaveData::SAVEFILE_TYPE ASaveData::GetFileType() const
{
    return m_eFileType;
}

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
