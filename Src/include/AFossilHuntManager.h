// AFossilHuntManager (SimJP.exe): the fossil dig sites and teams.
#ifndef AFOSSILHUNTMANAGER_H
#define AFOSSILHUNTMANAGER_H
#include "TObject.h"
#include "TTask.h"
#include "TNodeList.h"
#include "AFossilHuntGroundSet.h"
#include "AFossilHuntRegion.h"

class AFossilHuntGround;

class AFossilHuntRegion;

extern int g_8c5570;

using Toshi::TClass;
using Toshi::TObject;

class AFossilHuntManager : public Toshi::TTask
{
    friend class AFossilHuntDialog;

    TOSHI_DECLARE_CLASS(AFossilHuntManager)

public:
    AFossilHuntManager();

public:
    ~AFossilHuntManager();
    bool Load(const char* fileName);
    __declspec(dllexport) float GetBaseDigTime() const
    {
        return m_fBaseDigTime;
    }
    __declspec(dllexport) int GetBaseCRPLevel() const
    {
        return m_iBaseCRPLevel;
    }
    __declspec(dllexport) int GetMaxDinos() const
    {
        return m_iMaxDinos;
    }
    __declspec(dllexport) void SetAllocatedTeams(int teams)
    {
        m_iAllocatedTeams = teams;
    }
    __declspec(dllexport) void SetMaxTeams(int teams)
    {
        m_iMaxTeams = teams;
    }
    __declspec(dllexport) int GetAllocatedTeams() const
    {
        return m_iAllocatedTeams;
    }
    __declspec(dllexport) int GetMaxTeams() const
    {
        return m_iMaxTeams;
    }
    __declspec(dllexport) Toshi::TNodeList<AFossilHuntRegion>& GetHuntGroundList()
    {
        return m_oHuntGrounds;
    }
    float GetBonusCompensationFactor() const;
    bool IsAtStartTeamSize();
    AFossilHuntGround* FindHuntingGround(const Toshi::TPCString& name);
    AFossilHuntGroundSet* FindHuntingGroundSet(const Toshi::TPCString& name);
    AFossilHuntGroundSet* FindHuntingGroundSetForGround(AFossilHuntGround* ground);
    bool AreAllUnlockedSitesExhausted() const;
    void SetDiggingEnabled(bool enabled);
    int GetIndexForHuntingGround(AFossilHuntGround* ground);
    AFossilHuntGround* GetHuntingGroundForIndex(int index);
    int GetHuntingGroundSetNumUnlocked() const;
    bool IsAllHuntingGroundSetsUnlocked() const;
    bool IsAnyHuntingGroundSetsWaitingForUser() const;
    int GetHuntingGroundSetMaxUnlocked() const;

protected:
    virtual bool OnCreate();

private:
    /* 0x24 */ Toshi::TNodeList<AFossilHuntRegion> m_oHuntGrounds;
    /* 0x34 */ Toshi::TNodeList<AFossilHuntGroundSet> m_oGroundSets;
    /* 0x44 */ int m_iMaxTeams;
    /* 0x48 */ int m_iAllocatedTeams;
    /* 0x4C */ int m_iMaxDinos;
    /* 0x50 */ int m_iBaseCRPLevel;
    /* 0x54 */ float m_fBaseDigTime;

private:
    /* 0x58 */ unsigned char m_unk58[0x18];
protected:
    virtual bool OnUpdate(float);

public:
    void ForceStatusOpen();

public:
    bool Serialise(ASaveData&);
};

#endif
