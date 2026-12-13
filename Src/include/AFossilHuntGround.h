// AFossilHuntGround (SimJP.exe): a place where fossils can be dug up.
#ifndef AFOSSILHUNTGROUND_H
#define AFOSSILHUNTGROUND_H
#include "TObject.h"
#include "TVector.h"
#include "TNodeList.h"
#include "TLString.h"
#include "TPString.h"
#include "ADinoInfo.h"
#include "TArray.h"

namespace Toshi
{
class TGUITextureSection;
}
class AFossilHuntRegion;

using Toshi::TClass;
using Toshi::TObject;

class AFossilHuntGround : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AFossilHuntGround)

public:
    ~AFossilHuntGround();
    static void StartDeserialisation();
    bool IsLinkedToGroundSet() const;
    int GetUnlockCost() const;
    bool IsUnlocked() const;
    bool IsEnabled() const;
    Toshi::TNodeList<AFossilHuntRegion>& GetDigSites();
    Toshi::TArray<int>& GetOptionalDinos();
    Toshi::TArray<int>& GetChosenDinos();
    Toshi::TLString GetDescription() const;
    const Toshi::TVector2& GetPosition() const;
    ADinoConstants::Location GetLocation() const;
    ADinoConstants::Period GetPeriod() const;
    Toshi::TPCString GetName() const;
    Toshi::TGUITextureSection* GetBackground() const;
private:
    void UndoUnlockGround();
public:
    void DisableGround();
    bool CanEnter() const;

private:
    /* 0x04 */ unsigned char m_unk04[0xC];
    /* 0x10 */ Toshi::TPCString m_oName;
    /* 0x14 */ unsigned char m_unk14[4];
    /* 0x18 */ Toshi::TVector2 m_oPosition;
    /* 0x20 */ unsigned char m_unk20[4];
    /* 0x24 */ Toshi::TGUITextureSection* m_pBackground;
    /* 0x28 */ ADinoConstants::Period m_ePeriod;
    /* 0x2C */ ADinoConstants::Location m_eLocation;
    /* 0x30 */ Toshi::TLString m_oDescription;
    /* 0x34 */ Toshi::TArray<int> m_aChosenDinos;
    /* 0x44 */ Toshi::TArray<int> m_aOptionalDinos;
    /* 0x54 */ unsigned char m_unk54[0x10];
    /* 0x64 */ Toshi::TNodeList<AFossilHuntRegion> m_oDigSites;
    /* 0x74 */ bool m_bEnabled;
    /* 0x75 */ bool m_bUnlocked;
    /* 0x76 */ bool m_bLinkedToGroundSet;
    /* 0x77 */ unsigned char m_unk77[5];
    /* 0x7C */ int m_iUnlockCost;
};

#endif
