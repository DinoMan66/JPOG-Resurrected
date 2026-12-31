// AResearchManager (SimJP.exe): the park's research programme.
#ifndef ARESEARCHMANAGER_H
#define ARESEARCHMANAGER_H
#include "TObject.h"
#include "TTask.h"
#include "TNodeList.h"
#include "TLString.h"
#include "TPString.h"
#include "AFeatureInfo.h"
#include "AUnitManager.h"
#include "TMap.h"

class AResearchEffect;
class AResearchItem;
class AResearchRequirement;
class PPropertyValue;

using Toshi::TClass;
using Toshi::TObject;

class ASaveData;
class AResearchManager : public Toshi::TTask
{
    friend class AResearchDialog;

    TOSHI_DECLARE_CLASS(AResearchManager)
    friend class AUnitDialog;

public:
    AResearchManager();

public:
    void UpdateItems();

public:
    enum Category { };
    // name: guess, from GetItemStatus (not available list, available list, otherwise completed)
    enum ResearchStatus { RESEARCH_NOT_AVAILABLE, RESEARCH_AVAILABLE, RESEARCH_COMPLETED };
    // Thrown when an item becomes available
    struct NewResearchAvailableEvent
    {
    };
    struct ResearchCompletionEvent
    {
    };

    typedef AResearchRequirement* (__stdcall *RequirementCreator)(const PPropertyValue* value, AResearchItem* item, AResearchManager* manager);
    typedef AResearchEffect* (__stdcall *EffectCreator)(const PPropertyValue* value, AResearchItem* item, AResearchManager* manager);

    ~AResearchManager();
    void RegisterRequirement(const Toshi::TPCString& name, RequirementCreator create);
    void RegisterEffect(const Toshi::TPCString& name, EffectCreator create);
    AResearchRequirement* CreateRequirement(const Toshi::TPCString& name, const PPropertyValue* value, AResearchItem* item);
    AResearchEffect* CreateEffect(const Toshi::TPCString& name, const PPropertyValue* value, AResearchItem* item);
    ResearchStatus GetItemStatus(const AResearchItem* item) const;
    __declspec(dllexport) Toshi::TNodeList<AResearchItem>& GetCompletedItems()
    {
        return m_oCompletedItems;
    }
    __declspec(dllexport) Toshi::TNodeList<AResearchItem>& GetAvailableItems()
    {
        return m_oAvailableItems;
    }
    __declspec(dllexport) Toshi::TNodeList<AResearchItem>& GetNotAvailableItems()
    {
        return m_oNotAvailableItems;
    }
    __declspec(dllexport) int GetTeamSize() const
    {
        return m_iTeamSize;
    }
    __declspec(dllexport) int GetMaxTeamSize() const
    {
        return m_iMaxTeamSize;
    }
    __declspec(dllexport) int GetMinTeamSize() const
    {
        return m_iMinTeamSize;
    }
    __declspec(dllexport) float GetResearchRate() const
    {
        return m_fResearchRate;
    }
    void StartResearch(AResearchItem* item);
    __declspec(dllexport) AResearchItem* GetCurrentResearch()
    {
        return m_pCurrentResearch;
    }
    const Toshi::TLString& GetCategoryHelp(Category category) const;
    const Toshi::TPCString& GetCategoryName(Category category) const;

private:
    /* 0x24 */ Toshi::TEmitter<AResearchManager, ResearchCompletionEvent> m_oCompletionEmitter;           // name: guess
    /* 0x30 */ Toshi::TEmitter<AResearchManager, NewResearchAvailableEvent> m_oNewResearchEmitter;       // name: caller (UpdateItems)
    // The functions that make the requirements and effects, by the name in the unit files
    /* 0x3C */ Toshi::TMap<Toshi::TPCString, RequirementCreator, Toshi::TComparator<Toshi::TPCString> > m_oRequirementTypes;
    /* 0x4C */ Toshi::TMap<Toshi::TPCString, EffectCreator, Toshi::TComparator<Toshi::TPCString> > m_oEffectTypes;
    /* 0x5C */ AResearchItem* m_pCurrentResearch;
    /* 0x60 */ float m_fCurrentStart;            // name: string "CurrentStart"
    /* 0x64 */ float m_fCurrentCompletion;       // name: string "CurrentCompletion"
    /* 0x68 */ float m_fResearchRate;
    /* 0x6C */ int m_iMinTeamSize;
    /* 0x70 */ int m_iMaxTeamSize;
    /* 0x74 */ int m_iTeamSize;
    /* 0x78 */ Toshi::TNodeList<AResearchItem> m_oNotAvailableItems;
    /* 0x88 */ Toshi::TNodeList<AResearchItem> m_oAvailableItems;
    /* 0x98 */ Toshi::TNodeList<AResearchItem> m_oCompletedItems;
    /* 0xA8 */ Toshi::TPCString m_aCategoryNames[7];
    /* 0xC4 */ Toshi::TLString m_aCategoryHelp[7];

public:
    Category FindItemCategory(const Toshi::TPCString& name) const;

public:
    AResearchItem* FindItemByName(const Toshi::TPCString& name) const;
    bool Load(const char* fileName);

protected:
    AResearchItem* FindItemByName(const Toshi::TPCString& name, const Toshi::TNodeList<AResearchItem>& list) const;

private:
    /* 0xE0 */ Toshi::TListener<AResearchManager, AUnitManager, AUnitManager::AUnitCreationEvent> m_oUnitCreationListener;     // name: caller (OnUnitCreation)
    /* 0xF4 */ Toshi::TListener<AResearchManager, AFeatureInfo, AFeatureInfo::FeatureChangeEvent> m_oFeatureChangeListener;     // name: caller (OnFeatureChange)
protected:
    virtual bool OnCreate();

protected:
    virtual bool OnUpdate(float);

public:
    void SetTeamSize(int);

public:
    bool SerialiseResearchList(ASaveData &, char const *, Toshi::TNodeList<AResearchItem> &);
    static bool f609950(unsigned int version, unsigned int wanted);      // whether version is at least the wanted one
    bool DeserialiseResearchList(ASaveData& data, const char* name, Toshi::TNodeList<AResearchItem>& list);

public:
    bool Serialise(ASaveData &);
    bool Deserialise(ASaveData& data);

public:
    AResearchItem * FindItemByUID(int) const;

protected:
    void SetResearchRate(float);
    AResearchItem * FindItemByUID(int, Toshi::TNodeList<AResearchItem> const &) const;

public:
    void MakeAvailableItem(AResearchItem *);
    void GiveItem(AResearchItem *, bool);
    static bool __stdcall OnUnitCreation(AResearchManager *, AUnitManager *, AUnitManager::AUnitCreationEvent *);
    static bool __stdcall OnFeatureChange(AResearchManager *, AFeatureInfo *, AFeatureInfo::FeatureChangeEvent *);
    void CheatGiveAllResearch();
};

extern AResearchManager* g_850080;

#endif
