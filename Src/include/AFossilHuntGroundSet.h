// AFossilHuntGroundSet (SimJP.exe): a group of fossil hunting grounds that are unlocked together.
#ifndef AFOSSILHUNTGROUNDSET_H
#define AFOSSILHUNTGROUNDSET_H
#include "TObject.h"
#include "TNodeList.h"
#include "TPString.h"
#include "TArray.h"

class PProperties;
class AFossilHuntManager;
class ASaveData;

class AFossilHuntGround;

using Toshi::TClass;
using Toshi::TObject;

class AFossilHuntGroundSet : public Toshi::TObject, public Toshi::TNodeList<AFossilHuntGroundSet>::TNode
{
    TOSHI_DECLARE_CLASS(AFossilHuntGroundSet)

public:
    AFossilHuntGroundSet();

public:
    friend class AFossilHuntManager;
    enum Status { };

    ~AFossilHuntGroundSet();
    __declspec(dllexport) int GetMaxUnlocked()
    {
        return m_iMaxUnlocked;
    }
    __declspec(dllexport) int GetNumUnlocked()
    {
        return m_iNumUnlocked;
    }
    __declspec(dllexport) Status GetStatus() const
    {
        return m_eStatus;
    }
    __declspec(dllexport) Toshi::TArray<AFossilHuntGround*>& GetHuntingGrounds()
    {
        return m_oHuntingGrounds;
    }
    void Activate();
    bool OnUpdate(float deltaTime);
    bool IsGroundInSet(AFossilHuntGround* ground) const;
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);

private:
    /* 0x10 */ Toshi::TPCString m_oName;
    /* 0x14 */ int m_aiStarRatingToUnlock[10];
    /* 0x3C */ Status m_eStatus;
    /* 0x40 */ Toshi::TArray<AFossilHuntGround*> m_oHuntingGrounds;
    /* 0x50 */ int m_iNumUnlocked;
    /* 0x54 */ int m_iMaxUnlocked;

public:
    __declspec(dllexport) Toshi::TPCString GetName() const
    {
        return m_oName;
    }
public:
    void ForceStatusOpen();
    void UserChosen(AFossilHuntGround* ground);

private:
    /* 0x58 */ AFossilHuntGround* m_apInitialGrounds[3];     // name: caller (GiveInitialSite unlocks one of them)

public:
    void GiveInitialSite();
    bool Load(const Toshi::TPCString& name, PProperties* properties, AFossilHuntManager* manager);
};

#endif
