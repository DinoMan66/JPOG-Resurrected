// AMissionController: loading, starting and ending the missions.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AMissionController.h"
#include "ACheatActivator.h"
#include "ALocale.h"
#include "AMission.h"
#include "ASaveData.h"
#include "AGUISystem.h"
#include "AGUIMenuItem.h"
#include "AToolbarHudElement.h"
#include "PGUIMenuBar.h"
#include "AMissionFnMap.h"
#include "AMissionParser.h"
#include "AOptions.h"
#include "AParkManager.h"
#include "APlayerInfo.h"
#include "AFeatureInfo.h"
#include "ARootTask.h"
#include "TNewDelete.h"
#include "TSystem.h"

void AMissionController::OnDestroy()
{
    SerialiseOptions(*AOptions::GetOptions());
    g_oApplication.GetRootTask()->GetOptions()->SaveOptions();
    m_oOptionLoadListener.Disconnect();
}

void AMissionController::Flush()
{
    delete[] m_pObjectives;
    m_pObjectives = 0;
    m_iNumObjectives = 0;
    m_strIntroMsg = Toshi::TLString();
    m_unk5C = Toshi::TLString();
    m_strVictoryMsg = Toshi::TLString();
    m_strFailureMsg = Toshi::TLString();
    ClearFossilGrounds();
    s_iPauseCount = 0;
}

Toshi::TCString AMissionController::GetMissionFilename(int mission) const
{
    Toshi::TCString fileName;
    fileName.Format("%s%s", "Data/Missions/Islands/", m_pMissions[mission].m_sFileName.GetString(0));
    return fileName;
}

// The mission's file name without its extension names the preview picture
Toshi::TCString AMissionController::GetMissionPreviewName(int mission) const
{
    Toshi::TCString fileName;
    fileName.Format("%s%s%s", "Data/Matlibs/bkg_",
                    m_pMissions[mission].m_sFileName.Mid(0, m_pMissions[mission].m_sFileName.Length() - 4).GetString(0), ".tml");
    return fileName;
}

void AMissionController::SetMissionParameters(int count, PPropertyValue* values)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TCString name("Mission_");
    name.Concat(m_pMissions[m_iMission].m_sFileName.Mid(0, m_pMissions[m_iMission].m_sFileName.Length() - 4), -1);
    name.Concat("_I", -1);
    m_strIntroMsg = ALocale::FormatTags(locale->Get(name.GetString(0)), count, values);
}

// A negative number means the mission being played. Any completed mission opens the last one after "Mission_Safari4".
void AMissionController::SetMissionComplete(int mission, bool complete)
{
    int index = 0;
    if (mission >= 0)
    {
        index = mission;
    }
    else if (m_iMission > 0)
    {
        index = m_iMission;
    }
    if (complete == true)
    {
        m_puiMissionFlags[index] |= MISSIONFLAG_COMPLETE;
    }
    else
    {
        m_puiMissionFlags[index] &= ~MISSIONFLAG_COMPLETE;
    }
    if (m_pMissions[m_iMission].m_strName.Compare(Toshi::TSystem::GetLocale()->Get("Mission_Safari4")) == 0)
    {
        m_puiMissionFlags[m_iNumMissions - 1] |= MISSIONFLAG_OPEN;
    }
}

Toshi::TLString AMissionController::GetObjectiveDescription(int objective, int page)
{
    RefreshObjectiveStrings(m_pObjectives[objective]);
    return m_pObjectives[objective].m_astrDescriptions[page];
}

void AMissionController::SetObjectiveParameters(int objective, int count, PPropertyValue* values)
{
    m_pObjectives[objective].m_bHasParameters = true;
    m_pObjectives[objective].m_iNumParameters = count;
    for (int i = 0; i < count; i++)
    {
        m_pObjectives[objective].m_aParameters[i] = values[i];
    }
}

bool AMissionController::SetCurrentMission(int mission)
{
    Toshi::TCString fileName;
    m_bRestart = false;
    EndCurrentMission();
    m_iMission = mission;
    fileName.Format("%s%s", "Data/Missions/", m_pMissions[mission].m_sFileName.GetString(0));
    return LoadMission(fileName);
}

bool AMissionController::StartCurrentMission(bool resumed)
{
    AMissionFSM* fsm = GetMissionFSM(m_iMission);
    if (!fsm)
    {
        return false;
    }
    AMission* mission = new AMission(resumed);
    mission->Create(fsm);
    m_oMissions.InsertTail(mission);

    // The victory and failure texts are "Mission_<file>_V" and "Mission_<file>_F"
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TCString name("Mission_");
    name = "Mission_";
    name.Concat(m_pMissions[m_iMission].m_sFileName.Mid(0, m_pMissions[m_iMission].m_sFileName.Length() - 4), -1);
    name.Concat("_V", -1);
    m_strVictoryMsg = locale->Get(name.GetString(0));
    name = "Mission_";
    name.Concat(m_pMissions[m_iMission].m_sFileName.Mid(0, m_pMissions[m_iMission].m_sFileName.Length() - 4), -1);
    name.Concat("_F", -1);
    m_strFailureMsg = locale->Get(name.GetString(0));

    AFeatureInfo* featureInfo = g_oApplication.GetRootTask()->GetFeatureInfo();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    if (!IsMissionAction(-1) && !IsMissionSiteB(-1))
    {
        featureInfo->SetFeatureAllowed(pool->Get("AHeadOfficeObjectivesDialog"), true);
    }
    else
    {
        featureInfo->SetFeatureAllowed(pool->Get("AHeadOfficePerformanceDialog"), false);
    }
    bool usesMoney = !IsMissionSiteB(-1);
    AParkManager::GetPlayerInfo()->SetMoneySystemEnabled(usesMoney);
    if (IsMissionSiteB(-1) == true)
    {
        // cheat 14; the cheats' names are not known yet
        g_oApplication.GetRootTask()->GetGameController()->GetCheatActivator()->ActivateCheat(static_cast<ACheatActivator::Cheats>(14));
    }
    return true;
}

bool AMissionController::EndCurrentMission()
{
    m_iMission = 0;
    m_oMissions.DeleteAll();
    m_oFSMs.DeleteAll();
    m_iNextTrack = 1;
    m_fTrackWait = 0.0f;
    m_bFirstTrackPlayed = false;
    return true;
}

bool AMissionController::HasResumed()
{
    bool resumed = false;
    if (m_iMission > 0 && m_oMissions.Begin() != m_oMissions.End())
    {
        resumed = m_oMissions.Begin()->HasResumed();
    }
    return resumed;
}

bool AMissionController::AddSubMission(const char* name)
{
    Toshi::TCString fileName;
    fileName.Format("%s%s", "Data/Missions/", name);
    if (!LoadMission(fileName))
    {
        return false;
    }
    AMissionFSM* fsm = GetFSM(fileName);
    if (fsm)
    {
        AMission* mission = new AMission(false);
        mission->Create(fsm);
        m_oMissions.InsertTail(mission);
        return true;
    }
    return false;
}

int AMissionController::FindMissionForFilename(const Toshi::TCString& fileName)
{
    for (int i = 0; i < m_iNumMissions; i++)
    {
        if (fileName.CompareNoCase(m_pMissions[i].m_sFileName, -1) == 0)
        {
            return i;
        }
    }
    return -1;
}

int AMissionController::FindMissionForName(const Toshi::TLString& name)
{
    for (int i = 0; i < m_iNumMissions; i++)
    {
        if (name.Compare(m_pMissions[i].m_strName) == 0)
        {
            return i;
        }
    }
    return -1;
}

bool AMissionController::IsFossilGroundUnlocked(const Toshi::TPCString& name)
{
    bool unlocked = false;
    Toshi::TArray<UnlockedGround>& grounds = m_aUnlockedGrounds;
    UnlockedGround ground;
    ground.m_sName = name;
    if (grounds.Find(ground).m_index != -1)
    {
        unlocked = true;
    }
    return unlocked;
}

AMissionFnMap* AMissionController::RegisterMissionActionFn(const char* name, const AMissionFnPtrWrapper& function)
{
    AMissionFnMap* map = GetFunctionMap(name);
    if (map)
    {
        return map;
    }
    map = new AMissionFnMap;
    map->m_sName = name;
    map->m_oFunction = function;
    m_oFunctions.InsertTail(map);
    return map;
}

AMissionFnMap* AMissionController::GetFunctionMap(const char* name)
{
    for (Toshi::TNodeList<AMissionFnMap>::Iterator it = m_oFunctions.Begin(); it != m_oFunctions.End(); ++it)
    {
        if (it->m_sName.CompareNoCase(name, -1) == 0)
        {
            return it.Get();
        }
    }
    return 0;
}

AMissionFSM* AMissionController::GetFSM(const char* name)
{
    for (Toshi::TNodeList<AMissionFSM>::Iterator it = m_oFSMs.Begin(); it != m_oFSMs.End(); ++it)
    {
        if (it->m_sName.CompareNoCase(name, -1) == 0)
        {
            return it.Get();
        }
    }
    return 0;
}

AMissionFSM* AMissionController::GetMissionFSM(int mission)
{
    Toshi::TNodeList<AMissionFSM>::Iterator it = m_oFSMs.Begin();
    Toshi::TCString fileName;
    fileName.Format("%s%s", "Data/Missions/", m_pMissions[mission].m_sFileName.GetString(0));
    for (; it != m_oFSMs.End(); ++it)
    {
        if (it->m_sFileName.CompareNoCase(fileName.GetString(0), -1) == 0)
        {
            return it.Get();
        }
    }
    return 0;
}

bool AMissionController::LoadMission(const Toshi::TCString& fileName)
{
    if (!GetFSM(fileName.GetString(0)))
    {
        AMissionParser parser;
        AMissionFSM* fsm = new AMissionFSM;
        if (!parser.LoadMissionFile(this, fileName, fsm))
        {
            delete fsm;
            return false;
        }
        m_oFSMs.InsertTail(fsm);
    }
    return true;
}

// The functions behind the dot commands of a mission file (AMissionParser)
bool AMissionController::RegisterInternalFunctions()
{
    AMissionFnPtrWrapper function;
    function.m_pFunction = &AMission::SysInternalInfoFn;
    RegisterMissionActionFn("SysInternalInfoFn", function);
    function.m_pFunction = &AMission::SysInternalSystemActiveFn;
    RegisterMissionActionFn("SysInternalSystemActiveFn", function);
    function.m_pFunction = &AMission::SysInternalGetParamVarFn;
    RegisterMissionActionFn("SysInternalGetParamVarFn", function);
    function.m_pFunction = &AMission::SysInternalGetParamOneFn;
    RegisterMissionActionFn("SysInternalGetParamOneFn", function);
    function.m_pFunction = &AMission::SysInternalFeatureDisableFn;
    RegisterMissionActionFn("SysInternalFeatureDisableFn", function);
    function.m_pFunction = &AMission::SysInternalFeatureEnableFn;
    RegisterMissionActionFn("SysInternalFeatureEnableFn", function);
    function.m_pFunction = &AMission::SysInternalFossilsEnableFn;
    RegisterMissionActionFn("SysInternalFossilsEnableFn", function);
    function.m_pFunction = &AMission::SysInternalResearchDisableFn;
    RegisterMissionActionFn("SysInternalResearchDisableFn", function);
    function.m_pFunction = &AMission::SysInternalMailDisableFn;
    RegisterMissionActionFn("SysInternalMailDisableFn", function);
    function.m_pFunction = &AMission::SysInternalObjParamFn;
    RegisterMissionActionFn("SysInternalObjParamFn", function);
    function.m_pFunction = &AMission::SysInternalMisParamFn;
    RegisterMissionActionFn("SysInternalMisParamFn", function);
    return true;
}

// Fills the objective's parameters into its texts
void AMissionController::RefreshObjectiveStrings(AObjectiveInfo& objective)
{
    if (objective.m_bHasParameters)
    {
        Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
        objective.m_strName = ALocale::FormatTags(locale->Get(objective.m_sNameTag), objective.m_iNumParameters, objective.m_aParameters);
        for (int i = 0; i < objective.m_iNumPages; i++)
        {
            objective.m_astrDescriptions[i] = ALocale::FormatTags(locale->Get(objective.m_asDescriptionTags[i]), objective.m_iNumParameters,
                                                                  objective.m_aParameters);
        }
        objective.m_strTip = ALocale::FormatTags(locale->Get(objective.m_sTipTag), objective.m_iNumParameters, objective.m_aParameters);
    }
}

// The music of the flight over the island before a mission
AMusic::MUSICID AMissionController::GetFlybyMusic()
{
    int track = -1;
    if (m_iMission > 0)
    {
        if (m_iMission < 10)
        {
            track = 26;     // the track of all missions before number 10
        }
        else
        {
            track = s_aMissionMusic[m_iMission - 10][0];
        }
    }
    return static_cast<AMusic::MUSICID>(track);
}

void AMissionController::ClearFossilGrounds()
{
    m_aUnlockedGrounds.Clear();
}

void AMissionController::UnlockFossilGround(const Toshi::TPCString& name)
{
    Toshi::TArray<UnlockedGround>& grounds = m_aUnlockedGrounds;
    bool found = false;
    UnlockedGround ground(name, true);
    Toshi::TArray<UnlockedGround>::Iterator position = grounds.FindSorted(ground, found);
    grounds.InsertAt(position.m_index, 1);
    m_aUnlockedGrounds[position] = ground;
}

bool AMissionController::Serialise(ASaveData& data)
{
    int subMissionCount = 0;
    int* flags = static_cast<int*>(tmalloc(m_iNumMissions * sizeof(int), 0, -1));
    // A park saved as a mission saves all the mission flags as clear
    if (AParkManager::GetParkManager()->SaveAsMission() == true)
    {
        Toshi::TSystem::MemSet(flags, 0, m_iNumMissions * sizeof(int));
    }
    else
    {
        Toshi::TSystem::MemCopy(flags, m_puiMissionFlags, m_iNumMissions * sizeof(int));
    }
    subMissionCount = m_oMissions.Count();
    data.PutValue("StatusFlags", flags, m_iNumMissions);
    tfree(flags);
    data.PutValue("SubMissionCount", subMissionCount);
    if (subMissionCount > 0)
    {
        data.PutValue("CurrentMission", m_iMission);
        Toshi::TCString section("CurrentMissionInfo");
        data.StartSubSection(section);
        data.PutValue("ObjectiveCount", m_iNumObjectives);
        bool* status = static_cast<bool*>(tmalloc(m_iNumObjectives, 0, -1));
        for (int i = 0; i < m_iNumObjectives; i++)
        {
            status[i] = m_pObjectives[i].m_bComplete;
        }
        data.PutValue("ObjectivesStatus", status, m_iNumObjectives);
        data.EndSubSection(section);
        tfree(status);
        section = "SubMissions";
        data.StartSubSection(section);
        for (Toshi::TNodeList<AMission>::Iterator it = m_oMissions.Begin(); it != Toshi::TNodeList<AMission>::Iterator(m_oMissions.End()); ++it)
        {
            data.PutObject(*it.Get());
        }
        data.EndSubSection(section);
    }
    return true;
}

bool AMissionController::Deserialise(ASaveData& data)
{
    int version = data.GetClassVersionMajor(m_sClass);
    int count;
    if (version < 2)
    {
        data.GetValue("StatusFlags", reinterpret_cast<int*>(m_puiMissionFlags), m_iNumMissions, count);
    }
    // Newer saves keep only two of the flags of each mission
    if (version > 3)
    {
        int* flags = static_cast<int*>(tmalloc(m_iNumMissions * sizeof(int), 0, -1));
        data.GetValue("StatusFlags", flags, m_iNumMissions, count);
        for (int i = 0; i < count; i++)
        {
            m_puiMissionFlags[i] |= flags[i] & 0x22;
        }
        tfree(flags);
    }
    int subMissionCount;
    data.GetValue("SubMissionCount", subMissionCount);
    if (subMissionCount > 0)
    {
        data.GetValue("CurrentMission", m_iMission);
        Toshi::TCString section;
        section = "CurrentMissionInfo";
        data.StartSubSection(section);
        int objectiveCount;
        data.GetValue("ObjectiveCount", objectiveCount);
        SetObjectiveCount(objectiveCount);
        bool* status = static_cast<bool*>(tmalloc(objectiveCount, 0, -1));
        data.GetValue("ObjectivesStatus", status, m_iNumObjectives);
        for (int j = 0; j < objectiveCount; j++)
        {
            m_pObjectives[j].m_bComplete = status[j];
            m_pObjectives[j].m_bHasParameters = false;
        }
        data.EndSubSection(section);
        tfree(status);
        SetCurrentMission(m_iMission);
        StartCurrentMission(true);
        section = "SubMissions";
        data.StartSubSection(section);
        for (Toshi::TNodeList<AMission>::Iterator it = m_oMissions.Begin(); it != Toshi::TNodeList<AMission>::Iterator(m_oMissions.End()); ++it)
        {
            data.GetObject(*it.Get());
        }
        data.EndSubSection(section);
    }
    AToolbarHudElement* toolbar = static_cast<AToolbarHudElement*>(AGUISystem::GetGUISystem()->FindHudElement(&AToolbarHudElement::m_sClass));
    AGUIMenu* menu = AGUISystem::GetGUISystem()->GetMenu();
    AGUIMenuItem* actions = menu->FindItemByCommand(Toshi::TSystem::GetCStringPool()->Get("ParkManager_Toolbar"), true)->FindChildItem(Toshi::TSystem::GetCStringPool()->Get("Actions"), true);
    if (AMissionController::GetInstance()->IsMissionSiteB(-1))
    {
        actions->RemoveState(1);
    }
    else
    {
        actions->AddState(1);
    }
    toolbar->GetMenuBar()->UpdateMenu();
    return true;
}
