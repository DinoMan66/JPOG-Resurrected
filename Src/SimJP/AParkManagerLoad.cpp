// AParkManager: reading the park from a saved game.
#include "AParkManager.h"
#include "AActualStaffControllerList.h"
#include "AApplication.h"
#include "ARegisteredClasses.h"
#include "AMinimap.h"
#include "AMissionController.h"
#include "ARoadNetwork.h"
#include "ARootTask.h"
#include "ASaveData.h"
#include "ASimJPTerrain.h"
#include "ASteerManager.h"
#include "ATreeManager.h"
#include "AWeatherManager.h"
#include "TCString.h"
#include "TFile.h"
#include "TKernelInterface.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

// The flags of a section are saved with four bits less space between them: bits 0-3, 4-7, 8-11 and 12-15 move to
// 0-3, 5-8, 10-13 and 15-18. Not decompiled here, because the original calls it.
unsigned int __stdcall f5cbf60(unsigned int flags);

bool AParkManager::DeserialiseTerrain(ASaveData& data)
{
    data.GetClassVersionMajor(ASimJPTerrain::m_sClass);
    Toshi::TCString terrainName("terrain");
    Toshi::TFile* terrainFile = data.OpenBinarySubFile(terrainName);
    if (!terrainFile)
    {
        return false;
    }
    m_pSimJPTerrain->Deserialise(terrainFile);
    Toshi::TFile::Destroy(terrainFile);
    Toshi::TSystem::GetCStringPool();
    Toshi::TCString flagsName("UISave");
    Toshi::TFile* flagsFile = data.OpenBinarySubFile(flagsName);
    if (!flagsFile)
    {
        return false;
    }

    // Four bytes hold the flags of two sections
    Toshi::THeightField* heightField = m_pSimJPTerrain->GetHeightField();
    unsigned int mask = (1 << (ASimJPTerrain::s_uiNumBitsPerUI * 4)) - 1;
    Toshi::TCString name;
    for (unsigned int z = 0; z < heightField->GetFieldSectionsZ(); z++)
    {
        for (unsigned int x = 0; x < heightField->GetFieldSectionsX(); x += 2)
        {
            unsigned int packedFlags = 0;
            flagsFile->Read(&packedFlags, 4);
            unsigned int uiFlags = f5cbf60(packedFlags);
            unsigned int sectionFlags = m_pSimJPTerrain->GetSectionFlags(x, z);
            sectionFlags &= ~(mask << ASimJPTerrain::s_uiTLUIShift);
            sectionFlags |= (uiFlags & mask) << ASimJPTerrain::s_uiTLUIShift;
            m_pSimJPTerrain->SetSectionFlags(x, z, sectionFlags);
            m_pSimJPTerrain->GetSection(x, z)->SetDirty(true);
            if (x + 1 < heightField->GetFieldSectionsX())
            {
                uiFlags = f5cbf60(packedFlags >> 16);
                sectionFlags = m_pSimJPTerrain->GetSectionFlags(x + 1, z);
                sectionFlags &= ~(mask << ASimJPTerrain::s_uiTLUIShift);
                sectionFlags |= (uiFlags & mask) << ASimJPTerrain::s_uiTLUIShift;
                m_pSimJPTerrain->SetSectionFlags(x + 1, z, sectionFlags);
                m_pSimJPTerrain->GetSection(x + 1, z)->SetDirty(true);
            }
        }
    }
    Toshi::TFile::Destroy(flagsFile);

    // The buildings are put on the terrain again when their units are read, except on Site B
    AMissionController* missionController = AMissionController::GetInstance();
    if (missionController->IsMissionRunning() == true && !missionController->IsMissionSiteB(-1))
    {
        for (unsigned int x = 0; x < m_pSimJPTerrain->GetHeightField()->GetFieldSizeX(); x += ASimJPTerrain::s_uiTerrainUIBlockSize)
        {
            for (unsigned int z = 0; z < m_pSimJPTerrain->GetHeightField()->GetFieldSizeZ(); z += ASimJPTerrain::s_uiTerrainUIBlockSize)
            {
                if (ASimJPTerrain::IsBuildingFlag(m_pSimJPTerrain->GetUIFlags(x, z)) == true)
                {
                    m_pSimJPTerrain->SetUIFlags(x, z, 0);
                }
            }
        }
    }
    m_pMiniMap->Refresh(0, 0, m_pSimJPTerrain->GetHeightField()->GetFieldSizeX() - 1, m_pSimJPTerrain->GetHeightField()->GetFieldSizeZ() - 1);
    return true;
}

// The time is taken after every part; nothing of the released game shows it.
bool AParkManager::Deserialise(ASaveData& data)
{
    Toshi::THPTimer timer;
    int minorVersion = data.GetClassVersionMinor(m_sClass);
    timer.Update();
    timer.GetCurrent();
    m_pRoadNetwork->DestroyRoads();
    m_pTreeManager->ResetEntireCache();
    m_pBuildingAnimSys->RemoveAllAnims();
    timer.Update();
    timer.GetCurrent();
    timer.Update();
    timer.GetCurrent();
    Toshi::TCString section;
    section = "UIFlags";
    data.StartSubSection(section);
    DeserialiseTerrain(data);
    data.EndSubSection(section);
    timer.Update();
    timer.GetCurrent();
    g_oTheApp.GetRootTask()->IncrementLoadingProgress(1.0f, 0, -1);
    int parkState = 0;
    data.GetValue("ParkState", parkState);
    m_eParkState = static_cast<ParkState>(5);
    SetParkState(static_cast<ParkState>(parkState));
    if (minorVersion >= 2)
    {
        data.GetValue("PlayedOpenMovie", m_bPlayedOpenMovie);
        data.GetValue("IsNewGame", m_bNewGame);
    }
    m_unk86 = false;
    timer.Update();
    timer.GetCurrent();
    ASteerManager::GetSteerManager()->Initialise();
    timer.Update();
    timer.GetCurrent();
    int numStaffControllerLists = 0;
    data.GetValue("NumStaffControllerLists", numStaffControllerLists);
    timer.Update();
    timer.GetCurrent();
    data.f5d31b0(static_cast<ACleanerControllerList*>(m_oStaffControllerLists[0]));
    timer.Update();
    timer.GetCurrent();
    timer.Update();
    timer.GetCurrent();
    data.f5d3120(static_cast<ARangerControllerList*>(m_oStaffControllerLists[1]));
    timer.Update();
    timer.GetCurrent();
    timer.Update();
    timer.GetCurrent();
    data.f5d3090(m_oStaffControllerLists[2]);
    timer.Update();
    timer.GetCurrent();
    timer.Update();
    timer.GetCurrent();
    data.f5d3000(GetRoadNetwork());
    timer.Update();
    timer.GetCurrent();
    timer.Update();
    timer.GetCurrent();
    data.f5d2f70(GetParkTime());
    timer.Update();
    timer.GetCurrent();
    timer.Update();
    timer.GetCurrent();
    data.f5d2ee0(GetParkInfo());
    timer.Update();
    timer.GetCurrent();
    timer.Update();
    timer.GetCurrent();
    data.f5d2e50(GetPlayerInfo());
    timer.Update();
    timer.GetCurrent();
    timer.Update();
    timer.GetCurrent();
    data.f5d2dc0(GetCorporateInfo());
    timer.Update();
    timer.GetCurrent();
    timer.Update();
    timer.GetCurrent();
    data.f5d2d30(GetDNAManager());
    timer.Update();
    timer.GetCurrent();
    timer.Update();
    timer.GetCurrent();
    data.f5d2ca0(GetResearchManager());
    timer.Update();
    timer.GetCurrent();
    timer.Update();
    timer.GetCurrent();
    data.f5d2c10(GetAwardManager());
    timer.Update();
    timer.GetCurrent();
    timer.Update();
    timer.GetCurrent();
    data.f5d2b80(GetFossilHuntManager());
    timer.Update();
    timer.GetCurrent();
    timer.Update();
    timer.GetCurrent();
    data.f5d2af0(GetWallManager());
    timer.Update();
    timer.GetCurrent();
    data.f5d2a60(GetPhotoAlbum());
    if (minorVersion > 0)
    {
        data.f5d29d0(GetTriggerManager());
        data.f5d2940(GetParkEventSystem());
    }
    int weatherMajorVersion = data.GetClassVersionMajor(AWeatherManager::m_sClass);
    int weatherMinorVersion = data.GetClassVersionMinor(AWeatherManager::m_sClass);
    if (weatherMajorVersion > 0 && weatherMinorVersion > 0)
    {
        data.f5d28b0(GetWeatherManager());
    }
    if (minorVersion >= 3)
    {
        data.f5d2820(GetMiniGameController());
    }
    if (minorVersion >= 4)
    {
        data.f5d2790(GetParkStats());
    }
    if (minorVersion >= 5)
    {
        data.f5d2700(GetScriptMoveManager());
    }
    if (minorVersion >= 6)
    {
        data.GetValue("m_bRecievedVisitorFatalityWarning", m_bRecievedVisitorWarning);
    }
    int count = m_oStaffControllerLists.Count();
    for (int i = 0; i < count; i++)
    {
        m_oStaffControllerLists[i]->UpdateAllServiceTargetPriorityModifiers();
    }
    return true;
}
