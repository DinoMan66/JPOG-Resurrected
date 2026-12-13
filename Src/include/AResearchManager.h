// AResearchManager (SimJP.exe): the park's research programme.
#ifndef ARESEARCHMANAGER_H
#define ARESEARCHMANAGER_H
#include "TObject.h"
#include "TNodeList.h"
#include "TLString.h"
#include "TPString.h"

class AResearchItem;

using Toshi::TClass;
using Toshi::TObject;

class AResearchManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AResearchManager)

public:
    void UpdateItems();

public:
    enum Category { };
    enum ResearchStatus { };

    ~AResearchManager();
    ResearchStatus GetItemStatus(const AResearchItem* item) const;
    Toshi::TNodeList<AResearchItem>& GetCompletedItems();
    Toshi::TNodeList<AResearchItem>& GetAvailableItems();
    Toshi::TNodeList<AResearchItem>& GetNotAvailableItems();
    int GetTeamSize() const;
    int GetMaxTeamSize() const;
    int GetMinTeamSize() const;
    float GetResearchRate() const;
    AResearchItem* GetCurrentResearch();
    const Toshi::TLString& GetCategoryHelp(Category category) const;
    const Toshi::TPCString& GetCategoryName(Category category) const;

private:
    /* 0x04 */ unsigned char m_unk04[0x58];
    /* 0x5C */ AResearchItem* m_pCurrentResearch;
    /* 0x60 */ unsigned char m_unk60[8];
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

protected:
    AResearchItem* FindItemByName(const Toshi::TPCString& name, const Toshi::TNodeList<AResearchItem>& list) const;
};

extern AResearchManager* g_850080;

#endif
