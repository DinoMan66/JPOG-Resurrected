// AAwardItem (SimJP.exe): one award the park can win.
#ifndef AAWARDITEM_H
#define AAWARDITEM_H
#include "TPString.h"
#include "TObject.h"
#include "TTask.h"
#include "TLString.h"
#include "TNodeList.h"
#include "TMap.h"

class AAwardEffect;
class AAwardRequirement;
class ASaveData;
class PPropertyValue;

class AAwardItem;

using Toshi::TClass;
using Toshi::TObject;

class AAwardManager : public Toshi::TTask
{
public:
    enum Category { };
    enum AwardStatus { };
public:
    // Create functions of the requirement and effect classes, by the name that Awards.ini uses
    typedef AAwardRequirement* (__stdcall *RequirementCreator)(const PPropertyValue* value, AAwardItem* item, AAwardManager* manager);
    typedef AAwardEffect* (__stdcall *EffectCreator)(const PPropertyValue* value, AAwardItem* item, AAwardManager* manager);
    struct AwardEvent
    {
    };

    /* 0x24 */ Toshi::TEmitter<AAwardManager, AwardEvent> m_oAwardEmitter;                                         // name: guess
    /* 0x30 */ Toshi::TMap<Toshi::TPCString, RequirementCreator, Toshi::TPCString::Comparator> m_oRequirementCreators;   // names: caller
    /* 0x40 */ Toshi::TMap<Toshi::TPCString, EffectCreator, Toshi::TPCString::Comparator> m_oEffectCreators;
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
    /* 0x80 */ Toshi::TListener<AAwardManager, AAwardManager, AwardEvent> m_unk80;       // what it listens to is not known yet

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

protected:
    virtual bool OnCreate();
    virtual bool OnUpdate(float deltaTime);

public:
    bool Load(char const *);
    bool Serialise(ASaveData &);
    bool SerialiseAwardList(ASaveData &, char const *, Toshi::TNodeList<AAwardItem> &, int *);
    bool Deserialise(ASaveData &);
    bool DeserialiseAwardList(ASaveData &, char const *, Toshi::TNodeList<AAwardItem> &);
    void RegisterRequirement(Toshi::TPCString const &, AAwardRequirement * (*)(PPropertyValue const *, AAwardItem *, AAwardManager *));
    AAwardRequirement * CreateRequirement(Toshi::TPCString const &, PPropertyValue const *, AAwardItem *);
    void RegisterEffect(Toshi::TPCString const &, AAwardEffect * (*)(PPropertyValue const *, AAwardItem *, AAwardManager *));
    AAwardEffect * CreateEffect(Toshi::TPCString const &, PPropertyValue const *, AAwardItem *);
    void UpdateItems();
    void GiveItem(AAwardItem *);
    void CheatGiveAllAward();
};

using Toshi::TClass;
using Toshi::TObject;

extern AAwardManager* g_85007c;

class PProperties;

class AAwardItem : public Toshi::TObject, public Toshi::TNodeList<AAwardItem>::TNode
{
    TOSHI_DECLARE_CLASS(AAwardItem)

public:
    AAwardItem();

public:
    ~AAwardItem();
    const Toshi::TNodeList<AAwardEffect>& GetEffects() const;
    const Toshi::TNodeList<AAwardRequirement>& GetRequirements() const;
    bool IsRetractable() const;
    AAwardManager::Category GetCategory() const;
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) int GetUID() const
    {
        return m_iUID;
    }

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


private:
    /* 0x48 */ int m_iTimesReceived;                // name: caller (OnReceive)

    // virtual functions in the original vtable order
public:
    virtual bool Load(Toshi::TPCString const &, int, PProperties *, AAwardManager *);
    virtual bool AreRequirementsSatisfied() const;
    virtual void OnReceive(void);
    virtual void OnRetract(void);
};

#endif
