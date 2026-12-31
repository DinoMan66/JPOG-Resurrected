// AMissionController::LoadMissionsList: the names, files, descriptions and flags of the missions from Missions.ini.
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#include "AMissionController.h"
#include "PProperties.h"
#include "PPropertyReader.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TSystem.h"

bool AMissionController::LoadMissionsList()
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TCString fileName;
    fileName.Format("%s%s", "Data/Missions/", "Missions.ini");
    PPropertyReader reader;
    PProperties properties;
    if (!reader.Load(fileName, properties))
    {
        return false;
    }

    int i;
    const PPropertyValue* value = properties.GetProperty(pool->Get("MissionNames"));
    PPropertyValueArray* names;
    if (value == 0 || (names = value->GetArray()) == 0 || names->CanBeTypeArray(PPropertyValue::TYPE_TLSTRING, -1) == false)
    {
        return false;
    }
    m_iNumMissions = names->Count();
    m_pMissions = new AMissionInfo[m_iNumMissions];
    for (i = 0; i < m_iNumMissions; i++)
    {
        m_pMissions[i].m_strName = static_cast<const PPropertyValue&>((*names)[i]).GetTLString();
    }

    value = properties.GetProperty(pool->Get("MissionFiles"));
    PPropertyValueArray* files;
    if (value == 0 || (files = value->GetArray()) == 0 || files->CanBeTypeArray(PPropertyValue::TYPE_TPCSTRING, -1) == false)
    {
        return false;
    }
    for (i = 0; i < m_iNumMissions; i++)
    {
        m_pMissions[i].m_sFileName = static_cast<const char*>(static_cast<const PPropertyValue&>((*files)[i]).GetTPCString().GetCString());
    }

    value = properties.GetProperty(pool->Get("MissionDescriptions"));
    PPropertyValueArray* descriptions;
    if (value == 0 || (descriptions = value->GetArray()) == 0 || descriptions->CanBeTypeArray(PPropertyValue::TYPE_TLSTRING, -1) == false)
    {
        return false;
    }
    for (i = 0; i < m_iNumMissions; i++)
    {
        m_pMissions[i].m_strDescription = static_cast<const PPropertyValue&>((*descriptions)[i]).GetTLString();
    }

    value = properties.GetProperty(pool->Get("MissionFlags"));
    PPropertyValueArray* flags;
    if (value == 0 || (flags = value->GetArray()) == 0 || flags->CanBeTypeArray(PPropertyValue::TYPE_INT, -1) == false)
    {
        return false;
    }
    m_puiMissionFlags = new unsigned int[m_iNumMissions];
    for (i = 0; i < m_iNumMissions; i++)
    {
        m_puiMissionFlags[i] = (*flags)[i].GetUINT32();
    }
    return true;
}
