// AUnit: what a unit reads from its type, its dialog, and saving its steering object.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AUnit.h"
#include "AGUISystem.h"
#include "ASaveData.h"
#include "ASteer.h"
#include "AUnitComponent.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "AUnitTraits.h"
#include "AGameDialog.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TSystem.h"

AGameDialog* AUnit::GetDialog() const
{
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    Toshi::TPCString dialogName;
    const Toshi::TClass* dialogClass = 0;
    if (m_pTypeInfo->GetUnitAttribute(dialogName, "GUIDialog", "Unit") == true)
    {
        dialogClass = Toshi::TClass::Find(dialogName->GetString(0), &AGameDialog::m_sClass);
    }
    AGameDialog* dialog;
    if (dialogClass != 0)
    {
        dialog = guiSystem->GetCachedGameDialog(dialogClass);
    }
    else
    {
        dialog = guiSystem->GetCachedUnitDialog(m_pTypeInfo);
    }
    return dialog;
}

void AUnit::SwitchToDefaultSteering()
{
    m_pSteer->CancelSteerInteraction();
    ASteer* steer = static_cast<ASteer*>(GetSteerClass().CreateObject());
    if (steer->Create(*m_pSteer, GetSimLOD()) == true)
    {
        delete m_pSteer;
        m_pSteer = steer;
    }
    else
    {
        delete steer;
    }
}

bool AUnit::LoadUnitVariables()
{
    unsigned int flags;
    m_pTypeInfo->GetUnitAttribute(flags, "UnitFlags", "Flags");
    m_uiUnitFlags |= flags;
    unsigned int flagID;
    if (m_pTypeInfo->GetUnitAttribute(flagID, "UnitFlagsID", "Flags") == true)
    {
        m_usUnitFlagID = flagID;
    }
    return true;
}

// Every unit in range that is not inside a building panics because of this unit.
void AUnit::MakePanicRegion(AUnit* unit, float range)
{
    Toshi::TVector3 position;
    unit->m_pSteer->GetPosition(position);
    unsigned int count = 0;
    AProxUnit* units = AUnitManager::GetUnitManager()->VicinityHashCompare(position, range, count, false, 500, false, 0);
    for (unsigned int i = 0; i < count; i++)
    {
        AUnit* other = units[i].m_pUnit;
        if (other->m_pSteer->GetCurrentlyInsideBuilding() == 0)
        {
            other->MakePanic(unit);
        }
    }
}

void AUnit::GetUnitCountIdentifierString(PPropertyValue& value)
{
    unsigned int identifier = GetUnitCountIdentifier();
    unsigned int maximum = GetUnitCountMaximum();
    Toshi::TWString text;
    text.Format(L"%i/%i", identifier, maximum);
    value = Toshi::TSystem::GetWStringPool()->Get(text);
}

void AUnit::OnDestroy()
{
    m_uiUnitFlags |= UNITFLAG_DYING;
    DeleteComponents();
    if (m_pSteer != 0)
    {
        delete m_pSteer;
        m_pSteer = 0;
    }
}

void AUnit::LoadTraits()
{
    Toshi::TCString traitName;
    AUnitFactoryUnitType* typeInfo = m_pTypeInfo;
    Toshi::TCStringPool* stringPool = Toshi::TSystem::GetCStringPool();
    Toshi::TPCString section = stringPool->Get("Traits");
    int numTraits = GetNumTraits();
    if (numTraits > 0)
    {
        m_pfTraits = new float[numTraits];
        for (int i = 0; i < numTraits; i++)
        {
            m_pfTraits[i] = 0.0f;
            typeInfo->GetUnitAttribute(m_pfTraits[i], stringPool->Get(AUnitTraits::GetTraitString(i)), section);
        }
    }
}

void AUnit::SerialiseSteeringObject(ASaveData& data)
{
    data.StartSubSection("Steer");
    Toshi::TCString className(m_pSteer->GetClass().GetName());
    data.PutValue("Type", Toshi::TSystem::GetCStringPool()->Get(className));
    data.PutValue("SteerLOD", static_cast<int>(GetSimLOD()));
    m_pSteer->Serialise(data, *this, GetSimLOD());
    data.EndSubSection("Steer");
}

void AUnit::DeserialiseSteeringObject(ASaveData& data)
{
    data.StartSubSection("Steer");
    Toshi::TPCString className;
    data.GetValue("Type", className);
    int simLOD;
    data.GetValue("SteerLOD", simLOD);
    SetSimLOD(static_cast<AUnitLOD>(simLOD));
    const Toshi::TClass* steerClass = Toshi::TClass::Find(className->GetString(0), &ASteer::m_sClass);
    if (steerClass != 0)
    {
        ASteer* steer = static_cast<ASteer*>(steerClass->CreateObject());
        steer->Deserialise(data, *this, GetSimLOD());
        SwitchToSteering(steer);
    }
    data.EndSubSection("Steer");
}

void AUnit::InitialiseAllToshiStatics()
{
    if (!m_sClass.IsStaticInitialised())
    {
        m_sClass.RecurseTree(0, 0, f4c2bc0, 0);
        AUnitComponent::InitialiseAllToshiStatics();
    }
}
