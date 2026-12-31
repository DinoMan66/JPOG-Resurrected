// AUnitFactory: making units, finding their types and reading the type files again.
// the string assignments are calls in this file (MATCHING_NOTES #21)
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AUnitManager.h"
#include "AUnit.h"
#include "AUnitFactoryUnitType.h"
#include "PProperties.h"
#include "PPropertyReader.h"
#include "TSystem.h"
#include "TNewDelete.h"

AUnit* AUnitFactory::CreateUnit(AUnitFactoryUnitType& type)
{
    AUnit* unit = static_cast<AUnit*>(type.GetTClass()->CreateObject());
    if (unit)
    {
        unit->m_pTypeInfo = &type;
        type.IncrUnitCount();
        if (unit->DoesHaveUnitCountIdentifier())
        {
            unit->SetUnitCountIdentifier(type.GetNumUnits());
        }
    }
    return unit;
}

void AUnitFactory::DestroyUnit(AUnit* unit)
{
    if (unit)
    {
        AUnitFactoryUnitType* type = unit->m_pTypeInfo;
        type->DecrUnitCount();
        if (unit->DoesHaveUnitCountIdentifier() && !AUnitManager::GetUnitManager()->IsDying())
        {
            type->ReassignUnitCountIdentifiers();
        }
    }
}

void AUnitFactory::ReloadIniFiles()
{
    for (Toshi::TNodeList<AUnitFactoryUnitType>::Iterator it = m_oUnitList.Begin(); it != Toshi::TNodeList<AUnitFactoryUnitType>::Iterator(m_oUnitList.End()); ++it)
    {
        if (it->m_pProperties)
        {
            delete it->m_pProperties;
            it->m_pProperties = 0;
        }
        Toshi::TCString fileName;
        PPropertyReader reader;
        fileName.Format("%s%s.ini", "Data/Units/", it->GetTypeName()->GetString(0));
        reader.Open(fileName);
        it->m_pProperties = reader.LoadPropertyBlock();
        reader.Close();
        fileName.Format("%s%s.inx", "Data/Units/", it->GetTypeName()->GetString(0));
        if (reader.Open(fileName))
        {
            reader.LoadPropertyBlock(*it->m_pProperties);
        }
        reader.Close();
        LoadUnitSteerTraits(*it.Get());
    }
}

// Type names are kept in lower case.
AUnitFactoryUnitType* AUnitFactory::FindUnitType(const Toshi::TPCString& name)
{
    Toshi::TPCString typeName(name);
    if (!name->IsAllLowerCase())
    {
        Toshi::TCString lowerName(*name.operator->());
        lowerName.MakeLower();
        typeName = Toshi::TSystem::GetCStringPool()->Get(lowerName);
    }
    for (Toshi::TNodeList<AUnitFactoryUnitType>::Iterator it = m_oUnitList.Begin(); it != Toshi::TNodeList<AUnitFactoryUnitType>::Iterator(m_oUnitList.End()); ++it)
    {
        if (typeName == it->GetTypeName())
        {
            return it.Get();
        }
    }
    return 0;
}
