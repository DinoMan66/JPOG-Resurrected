// AUnitProxy
#include "AUnitManager.h"
#include "AUnit.h"
#include "TNewDelete.h"

void AUnitProxy::SetUIDMap(AUIDMap& map)
{
    m_pUIDMap = &map;
}

void AUnitProxy::SetUnit(AUnit* unit)
{
    m_pUnit = unit;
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

Toshi::TObject* __stdcall AUnitProxy::CreateObjectInPlace(void* memory)
{
    return new (memory) AUnitProxy;
}

Toshi::TObject* __stdcall AUnitProxy::CreateObject()
{
    return new AUnitProxy;
}

void AUnitProxy::Delete()
{
    m_pUIDMap->DeleteProxy(*this);
}
