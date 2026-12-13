// ADNAItem: a fossil or amber sample in the park's collection.
#include "ADNAItem.h"

bool ADNAItem::IsAutoSequence() const
{
    return (m_uiFlags & 1) != 0;
}

Toshi::TGUITextureSection* ADNAItem::GetIcon() const
{
    return m_pIcon;
}

unsigned int ADNAItem::GetFlags() const
{
    return m_uiFlags;
}

int ADNAItem::GetCRP() const
{
    return m_iCRP;
}

int ADNAItem::GetSellValue() const
{
    return m_iSellValue;
}

float ADNAItem::GetExpiryTime() const
{
    return m_fExpiryTime;
}

int ADNAItem::GetDinoIndex() const
{
    return m_iDinoIndex;
}

ADinoConstants::ItemType ADNAItem::GetType() const
{
    return m_eType;
}

int ADNAItem::GetUID() const
{
    return m_iUID;
}

Toshi::TFreeList& ADNAItem::GetFreeList()
{
    return ms_oFreelist;
}

bool ADNAItem::IsFossilOrAmber() const
{
    if (m_eType == 1 || m_eType == 0)
    {
        return true;
    }
    return false;
}

void ADNAItem::SetAutoSequence(bool autoSequence)
{
    m_uiFlags = (m_uiFlags & ~1) | (autoSequence == true ? 1 : 0);
}

Toshi::TLString ADNAItem::GetLocationName() const
{
    return ADinoConstants::GetLocationName(m_eLocation);
}

void ADNAItem::operator delete(void* p)
{
    ms_oFreelist.Delete(p);
}

void* ADNAItem::operator new(size_t size, void* p)
{
    return p;
}

void* ADNAItem::operator new(size_t size)
{
    return ms_oFreelist.New(size);
}

void* ADNAItem::operator new(size_t size, char* file, int line)
{
    return ms_oFreelist.New(size);
}
