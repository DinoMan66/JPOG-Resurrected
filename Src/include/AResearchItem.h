// AResearchItem (SimJP.exe): one thing that can be researched.
#ifndef ARESEARCHITEM_H
#define ARESEARCHITEM_H
#include "TObject.h"
#include "TNodeList.h"
#include "TLString.h"
#include "TPString.h"
#include "AResearchManager.h"

namespace Toshi
{
class TGUITextureSection;
}
class AResearchEffect;
class AResearchRequirement;

using Toshi::TClass;
using Toshi::TObject;

class AResearchItem : public Toshi::TObject, public Toshi::TNodeList<AResearchItem>::TNode
{
    TOSHI_DECLARE_CLASS(AResearchItem)

public:
    ~AResearchItem();
    void SetPaidFor(bool paidFor);
    const Toshi::TNodeList<AResearchEffect>& GetEffects() const;
    const Toshi::TNodeList<AResearchRequirement>& GetRequirements() const;
    AResearchManager::Category GetCategory() const;
    bool IsSendMailOnRecieve() const;
    bool IsSendMailOnAvail() const;
    bool IsRetractable() const;
    bool IsPaidFor() const;
    float GetProgress() const;
    Toshi::TGUITextureSection* GetIcon() const;
    int GetPriceCost() const;
    int GetTimeCost() const;
    Toshi::TLString GetDescription() const;
    Toshi::TLString GetScreenName() const;
    int GetUID() const;
    __declspec(dllexport) Toshi::TPCString GetName() const { return m_oName; }
    void SetProgress(float progress);
    AResearchManager::ResearchStatus GetStatus() const;

private:
    /* 0x10 */ Toshi::TPCString m_oName;
    /* 0x14 */ int m_iUID;
    /* 0x18 */ Toshi::TLString m_oScreenName;
    /* 0x1C */ Toshi::TLString m_oDescription;
    /* 0x20 */ int m_iTimeCost;
    /* 0x24 */ int m_iPriceCost;
    /* 0x28 */ Toshi::TGUITextureSection* m_pIcon;
    /* 0x2C */ AResearchManager::Category m_eCategory;
    /* 0x30 */ bool m_bRetractable;
    /* 0x31 */ bool m_bSendMailOnAvailable;
    /* 0x32 */ bool m_bSendMailOnReceive;
    /* 0x34 */ Toshi::TNodeList<AResearchRequirement> m_oRequirements;
    /* 0x44 */ Toshi::TNodeList<AResearchEffect> m_oEffects;
    /* 0x54 */ unsigned char m_unk54[4];
    /* 0x58 */ float m_fProgress;
    /* 0x5C */ bool m_bPaidFor;

public:
    bool operator==(const AResearchItem& other) const;

public:
    virtual bool AreRequirementsSatisfied() const;
};

#endif
