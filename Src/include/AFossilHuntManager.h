// AFossilHuntManager (SimJP.exe): the fossil dig sites and teams.
#ifndef AFOSSILHUNTMANAGER_H
#define AFOSSILHUNTMANAGER_H
#include "TObject.h"
#include "TNodeList.h"
#include "AFossilHuntGroundSet.h"
#include "AFossilHuntRegion.h"

class AFossilHuntGround;

class AFossilHuntRegion;

extern int g_8c5570;

using Toshi::TClass;
using Toshi::TObject;

class AFossilHuntManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AFossilHuntManager)

public:
    ~AFossilHuntManager();
    float GetBaseDigTime() const;
    int GetBaseCRPLevel() const;
    int GetMaxDinos() const;
    void SetAllocatedTeams(int teams);
    void SetMaxTeams(int teams);
    int GetAllocatedTeams() const;
    int GetMaxTeams() const;
    Toshi::TNodeList<AFossilHuntRegion>& GetHuntGroundList();
    float GetBonusCompensationFactor() const;
    bool IsAtStartTeamSize();
    int GetIndexForHuntingGround(AFossilHuntGround* ground);
    AFossilHuntGround* GetHuntingGroundForIndex(int index);
    int GetHuntingGroundSetNumUnlocked() const;
    bool IsAllHuntingGroundSetsUnlocked() const;
    bool IsAnyHuntingGroundSetsWaitingForUser() const;
    int GetHuntingGroundSetMaxUnlocked() const;

private:
    /* 0x04 */ unsigned char m_unk04[0x20];
    /* 0x24 */ Toshi::TNodeList<AFossilHuntRegion> m_oHuntGrounds;
    /* 0x34 */ Toshi::TNodeList<AFossilHuntGroundSet> m_oGroundSets;
    /* 0x44 */ int m_iMaxTeams;
    /* 0x48 */ int m_iAllocatedTeams;
    /* 0x4C */ int m_iMaxDinos;
    /* 0x50 */ int m_iBaseCRPLevel;
    /* 0x54 */ float m_fBaseDigTime;
};

#endif
