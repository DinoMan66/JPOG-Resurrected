// AAwardItem (SimJP.exe): one award the park can win.
#ifndef AAWARDITEM_H
#define AAWARDITEM_H
#include "TPString.h"
#include "TObject.h"
#include "TLString.h"
#include "TNodeList.h"

class AAwardEffect;
class AAwardRequirement;

class AAwardItem;

using Toshi::TClass;
using Toshi::TObject;

class AAwardManager : public Toshi::TObject
{
public:
    enum Category { };
    enum AwardStatus { };
public:
    /* 0x04 */ unsigned char m_unk04[0x4C];
    /* 0x50 */ Toshi::TNodeList<AAwardItem> m_oAvailableItems;
    /* 0x60 */ Toshi::TNodeList<AAwardItem> m_oCompletedItems;
    /* 0x70 */ Toshi::TPCString m_aoCategoryNames[4];
    Toshi::TNodeList<AAwardItem>& GetCompletedItems();
    Toshi::TNodeList<AAwardItem>& GetAvailableItems();
    const Toshi::TPCString& GetCategoryName(AAwardManager::Category category) const;

    TOSHI_DECLARE_CLASS(AAwardManager)

public:
    AAwardManager();

private:
    /* 0x80 */ unsigned char m_unk80[0x14];

public:
    AAwardManager::AwardStatus GetItemStatus(AAwardItem const*) const;

public:
    AAwardItem* FindItemByName(const Toshi::TPCString& name) const;
    AAwardItem* FindItemByUID(int uid) const;

protected:
    AAwardItem* FindItemByName(const Toshi::TPCString& name, const Toshi::TNodeList<AAwardItem>& list) const;
    AAwardItem* FindItemByUID(int uid, const Toshi::TNodeList<AAwardItem>& list) const;

public:
    Category FindItemCategory(const Toshi::TPCString& name) const;
};

using Toshi::TClass;
using Toshi::TObject;

extern AAwardManager* g_85007c;

class AAwardItem : public Toshi::TObject, public Toshi::TNodeList<AAwardItem>::TNode
{
    TOSHI_DECLARE_CLASS(AAwardItem)

public:
    ~AAwardItem();
    const Toshi::TNodeList<AAwardEffect>& GetEffects() const;
    const Toshi::TNodeList<AAwardRequirement>& GetRequirements() const;
    bool IsRetractable() const;
    AAwardManager::Category GetCategory() const;
    int GetUID() const;

private:
    /* 0x10 */ Toshi::TPCString m_oName;
    /* 0x14 */ int m_iUID;
    /* 0x18 */ Toshi::TLString m_oScreenName;
    /* 0x1C */ Toshi::TLString m_oDescription;
    /* 0x20 */ AAwardManager::Category m_eCategory;
    /* 0x24 */ bool m_bRetractable;
    /* 0x25 */ unsigned char m_unk25[3];
    /* 0x28 */ Toshi::TNodeList<AAwardRequirement> m_oRequirements;
    /* 0x38 */ Toshi::TNodeList<AAwardEffect> m_oEffects;

public:
    Toshi::TLString GetDescription() const;
    Toshi::TLString GetScreenName() const;
    __declspec(dllexport) Toshi::TPCString GetName() const { return m_oName; }

public:
    AAwardManager::AwardStatus GetStatus() const;

public:
    virtual bool AreRequirementsSatisfied() const;
};

#endif
