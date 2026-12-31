// AParkManager: the state of the park and the terrain in a save.
#include "AParkManager.h"
#include "AApplication.h"
#include "AMissionController.h"
#include "AParkInfo.h"
#include "ARootTask.h"
#include "ASaveData.h"
#include "ASimJPTerrain.h"
#include "ASoundManager.h"
#include "AUnitManager.h"
#include "PPropertyValue.h"
#include "TCString.h"
#include "TFile.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

unsigned int __stdcall f5cbef0(unsigned int flags);     // squeezes the four user interface values of a section into 16 bits

// The units are told when an emergency (state 4) or the closing of the park (state 3) begins or ends
bool AParkManager::SetParkState(ParkState state)
{
    ParkState oldState = m_eParkState;
    if (oldState == state)
    {
        return false;
    }
    Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
    Toshi::TNodeList<AUnit>::Iterator first = units.Begin();
    m_eParkState = state;
    m_pParkInfo->UpdateParkState(state);
    if (m_eParkState == 4)
    {
        for (Toshi::TNodeList<AUnit>::Iterator it = first; it != units.End(); ++it)
        {
            if (!it->IsDying())
            {
                it->OnParkEmergencyModeChange(true);
            }
        }
        PlayEmergencyVO();
        if (!g_oTheApp.GetRootTask()->GetMissionController()->IsMissionRunning() || !g_oTheApp.GetRootTask()->GetMissionController()->IsMissionAction(-1))
        {
            m_iEmergencySiren = ASoundManager::GetInstance()->PlaySound(7);
        }
    }
    else if (oldState == 4)
    {
        for (Toshi::TNodeList<AUnit>::Iterator it = first; it != units.End(); ++it)
        {
            if (!it->IsDying())
            {
                it->OnParkEmergencyModeChange(false);
            }
        }
        StopParkEmergencySiren();
    }
    if (m_eParkState == 3)
    {
        for (Toshi::TNodeList<AUnit>::Iterator it = first; it != units.End(); ++it)
        {
            if (!it->IsDying())
            {
                it->OnParkClosingChange(true);
            }
        }
    }
    else if (oldState == 3)
    {
        for (Toshi::TNodeList<AUnit>::Iterator it = first; it != units.End(); ++it)
        {
            if (!it->IsDying())
            {
                it->OnParkClosingChange(false);
            }
        }
    }
    if (!m_bPlayedOpenMovie && m_eParkState == 2)
    {
        m_unk86 = true;
        m_bPlayedOpenMovie = true;
    }
    ParkStateEvent event(oldState, m_eParkState);
    m_oParkStateEmitter.Throw(event);
    return true;
}

// The terrain goes into one file, what stands on it into another: two sections in each number
bool AParkManager::SerialiseTerrain(ASaveData& data)
{
    Toshi::TCString terrainName("terrain");
    Toshi::TFile* file = data.CreateBinarySubFile(terrainName);
    if (!file)
    {
        return false;
    }
    m_pSimJPTerrain->Serialise(file);
    data.AddSaveSize(file);
    Toshi::TFile::Destroy(file);
    Toshi::TSystem::GetCStringPool();
    PPropertyValue value;
    Toshi::THeightField* heightField = m_pSimJPTerrain->GetHeightField();
    unsigned int mask = (1 << (ASimJPTerrain::s_uiNumBitsPerUI * 4)) - 1;
    Toshi::TCString flagsName("UISave");
    file = data.CreateBinarySubFile(flagsName);
    if (!file)
    {
        return false;
    }
    for (unsigned int z = 0; z < heightField->GetFieldSectionsZ(); z++)
    {
        for (unsigned int x = 0; x < heightField->GetFieldSectionsX(); x += 2)
        {
            unsigned int flags = f5cbef0((m_pSimJPTerrain->GetSectionFlags(x, z) >> ASimJPTerrain::s_uiTLUIShift) & mask);
            if (x + 1 < heightField->GetFieldSectionsX())
            {
                unsigned int nextFlags = m_pSimJPTerrain->GetSectionFlags(x + 1, z);
                flags |= f5cbef0((nextFlags >> ASimJPTerrain::s_uiTLUIShift) & mask) << 16;
            }
            file->Write(&flags, sizeof(flags));
        }
    }
    data.AddSaveSize(file);
    Toshi::TFile::Destroy(file);
    return true;
}
