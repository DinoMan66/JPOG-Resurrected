// AUnitFactory
#include "AUnitManager.h"
#include "TNewDelete.h"

Toshi::TNodeList<AUnitFactoryUnitType>& AUnitFactory::GetUnitList()
{
    return m_oUnitList;
}

bool AUnitFactory::Create(const char* file)
{
    return true;
}

void __stdcall AUnitFactory::DeinitialiseStatic()
{
}

void __stdcall AUnitFactory::InitialiseStatic()
{
}

Toshi::TClass& AUnitFactory::GetClass() const
{
    return m_sClass;
}

Toshi::TObject* __stdcall AUnitFactory::CreateObjectInPlace(void* memory)
{
    return new (memory) AUnitFactory;
}

Toshi::TObject* __stdcall AUnitFactory::CreateObject()
{
    return new AUnitFactory;
}
