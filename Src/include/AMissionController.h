// AMissionController (SimJP.exe): runs the missions and their objectives.
#ifndef AMISSIONCONTROLLER_H
#define AMISSIONCONTROLLER_H
#include "TObject.h"
#include "TTask.h"
#include "TLString.h"
#include "AMissionFSM.h"
#include "AMusicManager.h"
#include "PPropertyValue.h"
#include "TArray.h"
#include "TCString.h"
#include "TNodeList.h"
#include "TPString.h"

using Toshi::TClass;
using Toshi::TObject;

class AOptions;
class AMission;
struct AMissionFnMap;
struct AMissionFnPtrWrapper;
class AOptionLoadEvent;

struct AMissionInfo
{
    /* 0x00 */ Toshi::TLString m_strName;
    /* 0x04 */ Toshi::TLString m_strDescription;
    /* 0x08 */ Toshi::TCString m_sFileName;
};

class ASaveData;

class AMissionController : public Toshi::TTask
{
public:
    bool AddSubMission(const char* name);
    TOSHI_DECLARE_CLASS(AMissionController)
    friend class ADemoState;

public:
    AMissionController();

public:
    struct AObjectiveInfo
    {
        /* 0x00 */ bool m_bComplete;
        /* 0x04 */ int m_iNumPages;                         // how many pages the description has
        /* 0x08 */ Toshi::TPCString m_sNameTag;
        /* 0x0C */ Toshi::TPCString m_asDescriptionTags[5];
        /* 0x20 */ Toshi::TPCString m_sTipTag;
        /* 0x24 */ Toshi::TLString m_strName;
        /* 0x28 */ Toshi::TLString m_astrDescriptions[5];
        /* 0x3C */ Toshi::TLString m_strTip;
        /* 0x40 */ bool m_bHasParameters;                  // the texts have to be filled in again
        /* 0x44 */ int m_iNumParameters;
        /* 0x48 */ PPropertyValue m_aParameters[4];
    };
    Toshi::TLString GetObjectiveName(int objective);
    Toshi::TLString GetObjectiveTip(int objective);

public:
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual bool IsSerialiseable();
    __declspec(dllexport) int GetMissionIndex()
    {
        return m_iMission;
    }
    __declspec(dllexport) bool IsMissionRunning()
    {
        return m_iMission != 0;
    }
    // No mission, or one that is neither a tutorial nor an action mission: the park's finances count.
    bool IsFreePlay()       // name: guess (AParkStatistics::TimeUpdate inlines it)
    {
        return m_iMission == 0 || (!IsMissionTutorial(m_iMission) && !IsMissionAction(m_iMission));
    }
    __declspec(dllexport) bool IsPaused()
    {
        return s_iPauseCount > 0;
    }
    __declspec(dllexport) static AMissionController* GetInstance()
    {
        return s_pInstance;
    }
    void OpenAllMissions();
    bool RestartCurrentMission();
    bool PauseCurrentMission();
    bool IsObjectiveComplete(int objective) const;
    void SetObjectiveStatus(int objective, bool complete);
    int GetObjectiveCount() const;
    void SetMissionOpen(int mission);
    Toshi::TLString GetCurMissionFailureMsg() const;
    Toshi::TLString GetCurMissionVictoryMsg() const;
    Toshi::TLString GetCurMissionIntroMsg() const;
    void SetMissionFlags(int mission, unsigned int flags);
    unsigned int GetMissionFlags(int mission) const;
    const Toshi::TLString& GetCurMissionName() const;
    const Toshi::TLString& GetMissionDescription(int mission) const;
    const Toshi::TLString& GetMissionName(int mission) const;
    int GetNumMissions() const;
    void Pause(bool pause);

    // The bits of a mission's flags. Names from the functions that test them.
    enum MissionFlag
    {
        MISSIONFLAG_ENABLED = 0x1,
        MISSIONFLAG_OPEN = 0x2,
        MISSIONFLAG_TUTORIAL = 0x4,
        MISSIONFLAG_ACTION = 0x8,
        MISSIONFLAG_SITEB = 0x10,
        MISSIONFLAG_COMPLETE = 0x20,
        MISSIONFLAG_MUSTER = 0x40,
        MISSIONFLAG_SAFARI = 0x80,
        MISSIONFLAG_ATTACK = 0x100,
        MISSIONFLAG_RESCUE = 0x200
    };

    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool IsWorldBuilderGame()
    {
        bool result;
        if (m_iMission == 0)
        {
            result = true;
        }
        else if (IsMissionTutorial(m_iMission))
        {
            result = false;
        }
        else
        {
            result = !IsMissionAction(m_iMission);
        }
        return result;
    }
    bool IsMissionTutorial(int mission) const;
    bool IsMissionAction(int mission) const;
    bool IsMissionEnabled(int mission) const;
    bool IsMissionOpen(int mission) const;
    bool IsMissionComplete(int mission) const;
    bool IsMissionSiteB(int mission) const;
    bool IsMissionRescue(int mission) const;
    bool IsMissionAttack(int mission) const;
    bool IsMissionMuster(int mission) const;
    bool IsMissionSafari(int mission) const;

    void SetMissionComplete(int mission, bool complete);
    int FindMissionForFilename(const Toshi::TCString& fileName);
    Toshi::TLString GetObjectiveDescription(int objective, int page);
    void SetMissionParameters(int count, PPropertyValue* values);
    void Flush();
    Toshi::TCString GetMissionFilename(int mission) const;
    Toshi::TCString GetMissionPreviewName(int mission) const;
    void SetObjectiveParameters(int objective, int count, PPropertyValue* values);
    void SetObjectiveCount(int count);
    bool SetCurrentMission(int mission);
    bool StartCurrentMission(bool resumed);
    bool EndCurrentMission();
    bool HasResumed();
    int FindMissionForName(const Toshi::TLString& name);
    bool IsFossilGroundUnlocked(const Toshi::TPCString& name);
    AMissionFnMap* RegisterMissionActionFn(const char* name, const AMissionFnPtrWrapper& function);
    AMissionFnMap* GetFunctionMap(const char* name);
    AMissionFSM* GetFSM(const char* name);
    AMissionFSM* GetMissionFSM(int mission);
    AMusic::MUSICID GetFlybyMusic();
    void ClearFossilGrounds();
    void UnlockFossilGround(const Toshi::TPCString& name);

private:
    // A fossil hunting ground a mission unlocks, sorted by name
    struct UnlockedGround
    {
        UnlockedGround()
        {
        }
        UnlockedGround(const Toshi::TPCString& name, bool unlocked)
            : m_sName(name),
              m_bUnlocked(unlocked)
        {
        }
        int Compare(const UnlockedGround& other) const
        {
            return m_sName.Compare(other.m_sName);
        }

        /* 0x00 */ Toshi::TPCString m_sName;
        /* 0x04 */ bool m_bUnlocked;
    };

    /* 0x24 */ int m_iMission;
    /* 0x28 */ Toshi::TNodeList<AMission> m_oMissions;          // the current mission and its sub-missions
    /* 0x38 */ Toshi::TNodeList<AMissionFnMap> m_oFunctions;
    /* 0x48 */ Toshi::TNodeList<AMissionFSM> m_oFSMs;
    /* 0x58 */ Toshi::TLString m_strIntroMsg;
    /* 0x5C */ Toshi::TLString m_unk5C;     // cleared by Flush
    /* 0x60 */ Toshi::TLString m_strVictoryMsg;
    /* 0x64 */ Toshi::TLString m_strFailureMsg;
    /* 0x68 */ int m_iNumMissions;
    /* 0x6C */ AMissionInfo* m_pMissions;
    /* 0x70 */ int m_iNumObjectives;
    /* 0x74 */ AObjectiveInfo* m_pObjectives;
    /* 0x78 */ unsigned int* m_puiMissionFlags;
    /* 0x7C */ Toshi::TArray<UnlockedGround> m_aUnlockedGrounds;
    /* 0x8C */ bool m_bRestart;
    /* 0x90 */ int m_iNextTrack;            // name: caller (OnUpdate plays the mission's five tracks in turn)
    /* 0x94 */ float m_fTrackWait;          // name: s_cfTrackWait, the seconds before the next track
    /* 0x98 */ bool m_bFirstTrackPlayed;    // name: caller (OnUpdate)
    /* 0x99 */ unsigned char m_unk99[0x3];
    /* 0x9C */ Toshi::TListener<AMissionController, AOptions, AOptionLoadEvent> m_oOptionLoadListener;

private:
    void RefreshObjectiveStrings(AObjectiveInfo& objective);
    bool RegisterInternalFunctions();
    bool LoadMissionsList();
    bool LoadMission(const Toshi::TCString& fileName);

    static const AMusic::MUSICID s_aMissionMusic[][5];       // the tracks of missions 10 and up
    static int s_iPauseCount;
    static AMissionController* s_pInstance;
    static bool __stdcall OnOptionLoad(AMissionController* controller, AOptions* options, AOptionLoadEvent* event);

public:
    virtual ~AMissionController();
    bool SerialiseOptions(AOptions& options);
    bool DeserialiseOptions(AOptions& options);

public:
    virtual bool OnCreate();
    virtual void OnDestroy();
public:
    virtual bool OnUpdate(float);

public:
    virtual bool Serialise(ASaveData &);

public:
    virtual bool Deserialise(ASaveData &);

private:
    Toshi::TPCString FindObjectiveTip(int index);

private:
    Toshi::TPCString FindObjectiveName(int);
};

#endif
