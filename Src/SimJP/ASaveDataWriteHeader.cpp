// ASaveData: writes the header of a save file.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ASaveData.h"
#include "AMissionController.h"
#include "AParkInfo.h"
#include "AParkManager.h"
#include "AParkTime.h"
#include "APlayerInfo.h"
#include "PProperties.h"
#include "TDateTime.h"
#include "TSystem.h"

// A text file gets a block of properties, a binary one the values one after the other
bool ASaveData::WriteHeaderBlock()
{
    if (IsASCII())
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        PPropertyValue value;
        Toshi::TPCString saveName;
        if (AMissionController::GetInstance()->IsMissionRunning() == true)
        {
            saveName = pool->Get(AMissionController::GetInstance()->GetCurMissionName().GetIdentifierString());
        }
        else
        {
            saveName = pool->Get("Mission/ParkName");
        }
        value = pool->Get(Toshi::TCString(m_oName));
        m_pHeaderBlock->PutProperty(sm_psName, value);
        value = sm_psOurVersion;
        m_pHeaderBlock->PutProperty(sm_psVersion, value);
        value = AParkManager::GetPlayerInfo()->GetPlayerMoney();
        m_pHeaderBlock->PutProperty(sm_psPlayerMoney, value);
        value = static_cast<int>(AParkManager::GetParkTime()->GetCalanderYear());
        m_pHeaderBlock->PutProperty(sm_psGameYear, value);
        value = static_cast<int>(AParkManager::GetParkTime()->GetCalanderMonth());
        m_pHeaderBlock->PutProperty(sm_psGameMonth, value);
        value = AParkManager::GetParkInfo()->GetCurrentESAT();
        m_pHeaderBlock->PutProperty(sm_psParkRating, value);
        value = saveName;
        m_pHeaderBlock->PutProperty(sm_psSaveName, value);
        Toshi::TDateTime now;
        Toshi::TSystem::GetLocalTime(now);
        unsigned int time;
        unsigned int date;
        now.Pack(date, time);
        value = date;
        m_pHeaderBlock->PutProperty(sm_psLocalTime1, value);
        value = time;
        m_pHeaderBlock->PutProperty(sm_psLocalTime2, value);
    }
    else
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        Toshi::TPCString saveName;
        if (AMissionController::GetInstance()->IsMissionRunning() == true)
        {
            saveName = pool->Get(AMissionController::GetInstance()->GetCurMissionName().GetIdentifierString());
        }
        else
        {
            saveName = pool->Get("Mission/ParkName");
        }
        Toshi::TDateTime now;
        Toshi::TSystem::GetLocalTime(now);
        unsigned int time;
        unsigned int date;
        now.Pack(date, time);
        PutValue("Name", m_oName);
        PutValue("Version", sm_psOurVersion);
        PutValue("PlayerMoney", AParkManager::GetPlayerInfo()->GetPlayerMoney());
        PutValue("GameYear", static_cast<int>(AParkManager::GetParkTime()->GetCalanderYear()));
        PutValue("GameMonth", static_cast<int>(AParkManager::GetParkTime()->GetCalanderMonth()));
        PutValue("ParkRating", AParkManager::GetParkInfo()->GetCurrentESAT());
        PutValue("SaveName", saveName);
        PutValue("LocalTime1", date);
        PutValue("LocalTime2", time);
    }
    return true;
}
