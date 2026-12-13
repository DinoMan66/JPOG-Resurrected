// APlayerInfo::MoneyPreviewEvent (SimJP.exe): the preview of a payment.
#include "APlayerInfo.h"

APlayerInfo::MoneyPreviewEvent::MoneyPreviewEvent(bool active, int previewValue, bool canAfford,
    const Toshi::TLString& description)
    : m_bActive(active), m_iPreviewValue(previewValue), m_bCanAfford(canAfford)
{
    m_oDescription = description;
}

APlayerInfo::MoneyPreviewEvent::MoneyPreviewEvent(const MoneyPreviewEvent& other)
    : m_bActive(other.m_bActive), m_iPreviewValue(other.m_iPreviewValue), m_bCanAfford(other.m_bCanAfford)
{
    m_oDescription = other.m_oDescription;
}

bool APlayerInfo::MoneyPreviewEvent::IsActive()
{
    return m_bActive;
}
