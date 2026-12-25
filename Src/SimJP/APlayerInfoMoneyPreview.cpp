// APlayerInfo::MoneyPreviewEvent (SimJP.exe): the preview of a payment.
#include "APlayerInfo.h"

APlayerInfo::MoneyPreviewEvent::MoneyPreviewEvent(const MoneyPreviewEvent& other)
    : m_bActive(other.m_bActive), m_iPreviewValue(other.m_iPreviewValue), m_bCanAfford(other.m_bCanAfford)
{
    m_oDescription = other.m_oDescription;
}

