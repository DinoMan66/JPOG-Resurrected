// AUIDMap
#include "AUnitManager.h"
#include "TNewDelete.h"
#include "AUnit.h"

const unsigned int AUIDMap::HashMap(unsigned int uid)
{
    return uid & 0x7FF;
}

void AUIDMap::Create(AUnitManager& manager)
{
    m_pUnitManager = &manager;
}

void __stdcall AUIDMap::DeinitialiseStatic()
{
}

void __stdcall AUIDMap::InitialiseStatic()
{
}

Toshi::TClass& AUIDMap::GetClass() const
{
    return m_sClass;
}

Toshi::TObject* __stdcall AUIDMap::CreateObjectInPlace(void* memory)
{
    return new (memory) AUIDMap;
}

Toshi::TObject* __stdcall AUIDMap::CreateObject()
{
    return new AUIDMap;
}

void AUIDMap::Store(AUnit& unit, Toshi::TManagedPtr<AUnitProxy>& proxy)
{
    Store(&unit, unit.GetUID(), proxy);
}
