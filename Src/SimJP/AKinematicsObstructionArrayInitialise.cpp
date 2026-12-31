// AKinematicsObstructionArray: the obstructions that a building's properties describe.
// This file calls the destructor of the pooled strings out of line
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AKinematicsObstructionArray.h"
#include "AKinematicsObstructions.h"
#include "AUnitFactoryUnitType.h"
#include "PProperties.h"
#include "TNewDelete.h"
#include "TPString.h"
#include "TSystem.h"

bool AKinematicsObstructionArray::Initialise(const Toshi::TVector3& position, const Toshi::TVector3& facing, const PProperties* properties)
{
    if (properties == 0)
    {
        return false;
    }
    Toshi::TQuaternion rotation;
    rotation.SetVectorDirection(facing, Toshi::TVector3::VEC_POSX);
    int numObstructions = 0;
    bool result = true;
    AUnitFactoryUnitType::GetUnitAttribute(numObstructions, "NumObstructions", properties);
    m_oObstructions.SetCount(numObstructions);
    for (int i = 0; i < numObstructions; i++)
    {
        m_oObstructions[i] = 0;
        const PProperties* section = AUnitFactoryUnitType::GetSubSection("Obstruction", i, properties);
        if (section == 0)
        {
            result = false;
            continue;
        }
        Toshi::TPCString className;
        AUnitFactoryUnitType::GetUnitAttribute(className, "Type", section);
        const Toshi::TClass* obstructionClass = Toshi::TClass::Find(className->GetString(0), &AKinematicsObstruction::m_sClass);
        if (obstructionClass == 0)
        {
            result = false;
            continue;
        }
        m_oObstructions[i] = static_cast<AKinematicsObstruction*>(obstructionClass->CreateObject());
        if (!m_oObstructions[i]->Initialise(position, rotation, section))
        {
            result = false;
        }
    }
    if (!result)
    {
        DeleteAll();
    }
    return result;
}
