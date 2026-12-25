// AUnit: construction and destruction.
#include "AUnit.h"
#include "AUnitManager.h"
#include "TNewDelete.h"

AUnit::AUnit()
    : m_pSteer(0), m_uiUnitFlags(0), m_usUnitFlagID(0), m_pfTraits(0), m_bSelectable(true), m_pTypeInfo(0)
{
    if (m_pUnitManager == 0)
    {
        m_pUnitManager = AUnitManager::GetUnitManager();
    }
    m_uiUnitFlags |= 0x1E0;
}

AUnit::~AUnit()
{
    delete[] m_pfTraits;
}
