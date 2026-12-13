// AUnitProxy
#include "AUnitManager.h"
#include "AUnit.h"

void AUnitProxy::SetUIDMap(AUIDMap& map)
{
    m_pUIDMap = &map;
}

void AUnitProxy::SetUnit(AUnit* unit)
{
    m_pUnit = unit;
}

AUnit* AUnitProxy::GetUnit()
{
    return m_pUnit;
}

void __stdcall AUnitProxy::DeinitialiseStatic()
{
}

void __stdcall AUnitProxy::InitialiseStatic()
{
}

Toshi::TClass& AUnitProxy::GetClass() const
{
    return m_sClass;
}

void AUnitProxy::Delete()
{
    m_pUIDMap->DeleteProxy(*this);
}
