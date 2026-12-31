// AInteriorNetworkData::Create: reads the paths of a network. Apart from the functions it calls out of line (TU-split rule).
// This file calls the TPCString assignment out of line
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "TNewDelete.h"
#include "AInteriorNetworkData.h"
#include "AInteriorPath.h"
#include "AUnitBuilding.h"
#include "AUnitFactoryUnitType.h"
#include "TCString.h"
#include "TPString.h"
#include "TSystem.h"

// A path has a class of its own when the properties name one; "special" is short for AInteriorSpecialPath
void AInteriorNetworkData::Create(AUnitBuilding& building, int network, const PProperties* properties)
{
    m_iNetworkNumber = network;
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TPCString value;
    if (AUnitFactoryUnitType::GetUnitAttribute(value, "Name", properties))
    {
        m_eNetworkType = AInteriorNetworkNames::GetType(value.GetCString().GetString(0));
    }
    m_iNumPaths = 0;
    AUnitFactoryUnitType::GetUnitAttribute(m_iNumPaths, "NumPaths", properties);
    m_ppPathData = new AInteriorPathData*[m_iNumPaths];
    int i;
    for (i = 0; i < m_iNumPaths; i++)
    {
        m_ppPathData[i] = 0;
    }
    for (i = 0; i < m_iNumPaths; i++)
    {
        const PProperties* pathProperties = AUnitFactoryUnitType::GetSubSection("Path", i, properties);
        value = pool->Get("AInteriorPath");
        AUnitFactoryUnitType::GetUnitAttribute(value, "Type", pathProperties);
        Toshi::TCString className(value.GetCString().GetString(0));
        if (className == "special")
        {
            className = "AInteriorSpecialPath";
        }
        className += "Data";
        const Toshi::TClass* pathClass = Toshi::TClass::Find(className.GetString(0), &AInteriorPathData::m_sClass);
        if (pathClass == 0)
        {
            pathClass = &AInteriorPathData::m_sClass;
        }
        m_ppPathData[i] = static_cast<AInteriorPathData*>(pathClass->CreateObject());
        m_ppPathData[i]->Create(building, pathProperties, network, m_eNetworkType, i, m_iNumPaths);
    }
}
