// AMissionController (SimJP.exe): runs the missions and their objectives.
#ifndef AMISSIONCONTROLLER_H
#define AMISSIONCONTROLLER_H
#include "TObject.h"
#include "TLString.h"

using Toshi::TClass;
using Toshi::TObject;

extern int g_852e40;

class AMissionController;
extern AMissionController* g_852e44;

struct AMissionInfo
{
    /* 0x00 */ Toshi::TLString m_strName;
    /* 0x04 */ Toshi::TLString m_strDescription;
    /* 0x08 */ unsigned char m_unk08[8];
};

class AMissionController : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AMissionController)

public:
    struct AObjectiveInfo
    {
        /* 0x00 */ bool m_bComplete;
        /* 0x01 */ unsigned char m_unk01[0x23];
        /* 0x24 */ Toshi::TLString m_strName;
        /* 0x28 */ unsigned char m_unk28[0x14];
        /* 0x3C */ Toshi::TLString m_strTip;
        /* 0x40 */ unsigned char m_unk40[0x28];
    };
    Toshi::TLString GetObjectiveName(int objective);
    Toshi::TLString GetObjectiveTip(int objective);

public:
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual bool IsSerialiseable();
    int GetMissionIndex();
    bool IsMissionRunning();
    bool IsPaused();
    static AMissionController* GetInstance();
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

    bool IsWorldBuilderGame();
    bool IsMissionTutorial(int mission) const;
    bool IsMissionAction(int mission) const;

    void f6a3e90(int mission, int won);

private:
    /* 0x04 */ unsigned char m_unk04[0x20];
    /* 0x24 */ int m_iMission;
    /* 0x28 */ unsigned char m_unk28[0x30];
    /* 0x58 */ Toshi::TLString m_strIntroMsg;
    /* 0x5C */ unsigned char m_unk5C[4];
    /* 0x60 */ Toshi::TLString m_strVictoryMsg;
    /* 0x64 */ Toshi::TLString m_strFailureMsg;
    /* 0x68 */ int m_iNumMissions;
    /* 0x6C */ AMissionInfo* m_pMissions;
    /* 0x70 */ int m_iNumObjectives;
    /* 0x74 */ AObjectiveInfo* m_pObjectives;
    /* 0x78 */ unsigned int* m_puiMissionFlags;
    /* 0x7C */ unsigned char m_unk7C[0x10];
    /* 0x8C */ bool m_bRestart;

private:
    void RefreshObjectiveStrings(AObjectiveInfo& objective);
};

#endif
