// ADNAItem: saving and loading.
#include "ADNAItem.h"
#include "ASaveData.h"
#include "ADNAManager.h"

extern ADNAManager* g_850064;

bool ADNAItem::Serialise(ASaveData& data)
{
    int itemType = m_eType;
    data.PutValue("ItemType", itemType);
    data.PutValue("DinoType", m_iDinoIndex);
    data.PutValue("CRP", m_iCRP);
    data.PutValue("Location", reinterpret_cast<int&>(m_eLocation));
    data.PutValue("ExpiryTime", m_fExpiryTime);
    data.PutValue("MoneyValue", m_iSellValue);
    data.PutValue("Flags", m_uiFlags);
    return true;
}

bool ADNAItem::Deserialise(ASaveData& data)
{
    int itemType = 0;
    data.GetValue("ItemType", itemType);
    m_eType = static_cast<ADinoConstants::ItemType>(itemType);
    data.GetValue("DinoType", m_iDinoIndex);
    data.GetValue("CRP", m_iCRP);
    data.GetValue("Location", reinterpret_cast<int&>(m_eLocation));
    data.GetValue("ExpiryTime", m_fExpiryTime);
    data.GetValue("MoneyValue", m_iSellValue);
    data.GetValue("Flags", m_uiFlags);
    m_pIcon = g_850064->GetItemIcon(this);
    return true;
}
