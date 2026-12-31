// ASaveData: reads the header of a save file.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ASaveData.h"
#include "PProperties.h"
#include "TSystem.h"
#include "TCString.h"
#include "TDateTime.h"

int ASaveData::GetHeaderPlayerMoney() const
{
    if (IsASCII())
    {
        Toshi::TSystem::GetCStringPool();
        const PPropertyValue* value = m_pHeaderBlock->GetRequiredProperty(sm_psPlayerMoney, PPropertyValue::TYPE_INT);
        if (value)
        {
            return value->GetInteger();
        }
        return 0;
    }
    return m_iPlayerMoney;
}

int ASaveData::GetHeaderGameYear() const
{
    if (IsASCII())
    {
        Toshi::TSystem::GetCStringPool();
        const PPropertyValue* value = m_pHeaderBlock->GetRequiredProperty(sm_psGameYear, PPropertyValue::TYPE_INT);
        if (value)
        {
            return value->GetInteger();
        }
        return 0;
    }
    return m_iGameYear;
}

int ASaveData::GetHeaderGameMonth() const
{
    if (IsASCII())
    {
        Toshi::TSystem::GetCStringPool();
        const PPropertyValue* value = m_pHeaderBlock->GetRequiredProperty(sm_psGameMonth, PPropertyValue::TYPE_INT);
        if (value)
        {
            return value->GetInteger();
        }
        return 0;
    }
    return m_iGameMonth;
}

float ASaveData::GetHeaderParkRating() const
{
    if (IsASCII())
    {
        Toshi::TSystem::GetCStringPool();
        const PPropertyValue* value = m_pHeaderBlock->GetRequiredProperty(sm_psParkRating, PPropertyValue::TYPE_FLOAT);
        if (value)
        {
            return value->GetFloat();
        }
        return 0.0f;
    }
    return m_fParkRating;
}

Toshi::TPWString ASaveData::GetHeaderDisplayName() const
{
    if (IsASCII())
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        Toshi::TWStringPool* widePool = Toshi::TSystem::GetWStringPool();
        const PPropertyValue* value = m_pHeaderBlock->GetRequiredProperty(pool->Get("Name"), PPropertyValue::TYPE_TPCSTRING);
        return widePool->Get(Toshi::TWString(value->GetTPCString().GetCString()));
    }
    return Toshi::TSystem::GetWStringPool()->Get(m_oDisplayName);
}

Toshi::TLString ASaveData::GetHeaderSaveType() const
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    if (IsASCII())
    {
        const PPropertyValue* value = m_pHeaderBlock->GetRequiredProperty(sm_psSaveName, PPropertyValue::TYPE_TPCSTRING);
        if (value)
        {
            return locale->Get(value->GetTPCString());
        }
        return locale->Get("");
    }
    return locale->Get(m_oSaveName);
}

bool ASaveData::GetHeaderSaveDate(Toshi::TDateTime& date) const
{
    if (!IsASCII())
    {
        date = m_oSaveDate;
    }
    else
    {
        Toshi::TSystem::GetCStringPool();
        const PPropertyValue* value = m_pHeaderBlock->GetRequiredProperty(sm_psLocalTime1, PPropertyValue::TYPE_UINT32);
        if (!value)
        {
            return false;
        }
        unsigned int packedDate = value->GetUINT32();
        value = m_pHeaderBlock->GetRequiredProperty(sm_psLocalTime2, PPropertyValue::TYPE_UINT32);
        if (!value)
        {
            return false;
        }
        unsigned int packedTime = value->GetUINT32();
        date.UnPack(packedDate, packedTime);
    }
    return true;
}

// Reads the values that the load dialog shows. The class versions are only in files from version "...C" on
bool ASaveData::ReadHeaderBlock()
{
    if (m_eFileType == 0)
    {
        Toshi::TSystem::GetCStringPool();
    }
    else
    {
        Toshi::TCString version;
        if (!GetValue("Name", m_oDisplayName))
        {
            return false;
        }
        if (!GetValue("Version", version))
        {
            return false;
        }
        if (version.Length() >= 8)
        {
            m_bClassVersionsAvailable = version[8] == 'C';
        }
        if (!GetValue("PlayerMoney", m_iPlayerMoney))
        {
            return false;
        }
        if (!GetValue("GameYear", m_iGameYear))
        {
            return false;
        }
        if (!GetValue("GameMonth", m_iGameMonth))
        {
            return false;
        }
        if (!GetValue("ParkRating", m_fParkRating))
        {
            return false;
        }
        if (!GetValue("SaveName", m_oSaveName))
        {
            return false;
        }
        unsigned int date;
        if (!GetValue("LocalTime1", date))
        {
            return false;
        }
        unsigned int time;
        if (!GetValue("LocalTime2", time))
        {
            return false;
        }
        m_oSaveDate.UnPack(date, time);
    }
    return true;
}
