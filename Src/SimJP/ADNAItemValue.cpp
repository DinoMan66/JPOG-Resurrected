// ADNAItem: construction and value.
#include "ADNAItem.h"
#include "ADNAManager.h"
#include "ADinoList.h"
#include "AApplication.h"
#include "AParkManager.h"
#include "AParkTime.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

extern double g_8c52b0;

extern int g_8c5514;

extern int g_8c5518;

extern int g_8c551c;

extern int g_8c5520;

extern int g_8c55c4;

extern int g_8c55c8;

extern int g_8c55cc;

extern int g_8c55d0;

extern int g_8c55d4;

extern int g_8c55d8;

extern int g_8c55dc;

extern int g_8c55e0;

extern int g_8c55e4;

extern int g_8c55e8;

extern int g_8c55fc;

ADNAItem::ADNAItem()
    : m_eType(static_cast<ADinoConstants::ItemType>(0)), m_iDinoIndex(0), m_iCRP(0), m_eLocation(static_cast<ADinoConstants::Location>(0)),
      m_fExpiryTime(0.0f), m_iSellValue(0), m_uiFlags(0), m_pIcon(0)
{
    m_iUID = ms_iNextUID++;
}

ADNAItem::ADNAItem(ADinoConstants::ItemType type, int dinoIndex, int crp, int location)
    : m_eType(type), m_iDinoIndex(dinoIndex), m_iCRP(crp), m_eLocation(static_cast<ADinoConstants::Location>(location)), m_fExpiryTime(0.0f),
      m_iSellValue(0), m_uiFlags(0)
{
    CalculateMoneyValue();
    m_pIcon = AParkManager::GetDNAManager()->GetItemIcon(this);
    m_iUID = ms_iNextUID++;
}

ADNAItem& ADNAItem::operator=(const ADNAItem& other)
{
    m_eType = other.m_eType;
    m_iDinoIndex = other.m_iDinoIndex;
    m_iCRP = other.m_iCRP;
    m_eLocation = other.m_eLocation;
    m_fExpiryTime = other.m_fExpiryTime;
    m_iSellValue = other.m_iSellValue;
    return *this;
}

void ADNAItem::Create(const ADinoList& dinosaurs)
{
    int minimum;
    int maximum;
    if (g_8c52b0 >= g_oTheApp.GetRootTask()->GetRandom().GetFloat())
    {
        m_eType = static_cast<ADinoConstants::ItemType>(1);
        minimum = g_8c551c;
        maximum = g_8c5520;
    }
    else
    {
        m_eType = static_cast<ADinoConstants::ItemType>(0);
        minimum = g_8c5514;
        maximum = g_8c5518;
    }
    m_iDinoIndex = dinosaurs.GetDinoTypeForAcquisition(m_eType);
    m_eLocation = dinosaurs.GetDinoInfo(m_iDinoIndex)->GetRandAcqLocation();
    m_iCRP = g_oTheApp.GetRootTask()->GetRandom().GetInt(minimum, maximum + 1);
    m_fExpiryTime = AParkManager::GetParkTime()->GetTotalParkTime() + 10.0f;
    CalculateMoneyValue();
    m_pIcon = AParkManager::GetDNAManager()->GetItemIcon(this);
}

ADinoConstants::ItemScore ADNAItem::GetQuality() const
{
    switch (m_eType)
    {
    case 0:
        if (m_iCRP == g_8c5514)
        {
            return static_cast<ADinoConstants::ItemScore>(1);
        }
        if (m_iCRP == g_8c5518)
        {
            return static_cast<ADinoConstants::ItemScore>(3);
        }
        return static_cast<ADinoConstants::ItemScore>(2);
    case 1:
    {
        float quality = static_cast<float>(m_iCRP - g_8c551c) / static_cast<float>(g_8c5520 - g_8c551c);
        return static_cast<ADinoConstants::ItemScore>(static_cast<int>(quality * 4.0f + 1.0f));
    }
    }
    return static_cast<ADinoConstants::ItemScore>(0);
}

void ADNAItem::CalculateMoneyValue()
{
    int base = 0;
    int perCRP = 0;
    int bonus = 0;
    switch (m_eType)
    {
    case 2:
        base = g_8c55c4;
        perCRP = g_8c55c8;
        bonus = 0;
        break;
    case 3:
        base = g_8c55cc;
        perCRP = g_8c55d0;
        bonus = 0;
        break;
    case 4:
        base = g_8c55d4;
        perCRP = g_8c55d8;
        bonus = 0;
        break;
    case 0:
        base = g_8c55dc;
        perCRP = g_8c55e0;
        bonus = AParkManager::GetDNAManager()->GetDinoList()->GetDinoInfo(m_iDinoIndex)->GetWorth() * g_8c55fc;
        break;
    case 1:
        base = g_8c55e4;
        perCRP = g_8c55e8;
        bonus = 0;
        break;
    }
    m_iSellValue = base + (perCRP + bonus) * m_iCRP;
}
