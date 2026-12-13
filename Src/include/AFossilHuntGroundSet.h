// AFossilHuntGroundSet (SimJP.exe): a group of fossil hunting grounds that are unlocked together.
#ifndef AFOSSILHUNTGROUNDSET_H
#define AFOSSILHUNTGROUNDSET_H
#include "TObject.h"
#include "TNodeList.h"
#include "TPString.h"
#include "TArray.h"

class AFossilHuntGround;

using Toshi::TClass;
using Toshi::TObject;

class AFossilHuntGroundSet : public Toshi::TObject, public Toshi::TNodeList<AFossilHuntGroundSet>::TNode
{
    TOSHI_DECLARE_CLASS(AFossilHuntGroundSet)

public:
    friend class AFossilHuntManager;
    enum Status { };

    ~AFossilHuntGroundSet();
    int GetMaxUnlocked();
    int GetNumUnlocked();
    Status GetStatus() const;
    Toshi::TArray<AFossilHuntGround*>& GetHuntingGrounds();
    void Activate();

private:
    /* 0x10 */ Toshi::TPCString m_oName;
    /* 0x14 */ int m_unk14[10];
    /* 0x3C */ Status m_eStatus;
    /* 0x40 */ Toshi::TArray<AFossilHuntGround*> m_oHuntingGrounds;
    /* 0x50 */ int m_iNumUnlocked;
    /* 0x54 */ int m_iMaxUnlocked;

public:
    Toshi::TPCString GetName() const;
public:
    void ForceStatusOpen();
};

#endif
