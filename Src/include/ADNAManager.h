// ADNAManager (SimJP.exe): the park's fossils, amber and the DNA extracted from them.
#ifndef ADNAMANAGER_H
#define ADNAMANAGER_H
#include "TObject.h"
#include "TNodeList.h"
#include "ADinoConstants.h"
#include "TLString.h"

namespace Toshi
{
class TGUITextureSection;
}
class ADNAItem;
class ADinoList;
class ADinoInfo;
class ASaveData;

using Toshi::TClass;
using Toshi::TObject;

class ADNAManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADNAManager)

public:
    ADNAManager();

public:
    struct SequencingCompletedEvent
    {
    };
    struct MarketUpdateEvent
    {
        int m_iChange;          // name: caller (RemoveMarketFossils: minus the number of removed items)
    };
    struct AcquisitionEvent
    {
        int m_iChange;          // name: guess (1 when an item is added, -1 when one is sold)
    };

    ~ADNAManager();
    __declspec(dllexport) Toshi::TEmitter<ADNAManager, SequencingCompletedEvent>* GetSequencingCompletedEmitter()
    {
        return &m_oSequencingCompletedEmitter;
    }
    __declspec(dllexport) Toshi::TEmitter<ADNAManager, MarketUpdateEvent>* GetMarketUpdateEmitter()
    {
        return &m_oMarketUpdateEmitter;
    }
    __declspec(dllexport) Toshi::TEmitter<ADNAManager, AcquisitionEvent>* GetAcquisitionEmitter()
    {
        return &m_oAcquisitionEmitter;
    }
    __declspec(dllexport) bool IsQueueFull() const
    {
        return m_oItemsQueued.Count() >= m_iMaxQueued;
    }
    __declspec(dllexport) bool IsStorageFull() const
    {
        return m_oItemsStored.Count() >= m_iMaxStored;
    }
    __declspec(dllexport) ADNAItem* GetSequenceItem() const
    {
        return m_pSequenceItem;
    }
    __declspec(dllexport) ADinoList* GetDinoList()
    {
        return reinterpret_cast<ADinoList*>(m_aDinoList);
    }
    __declspec(dllexport) Toshi::TNodeList<ADNAItem>& GetMarketItems()
    {
        return m_oMarketItems;
    }
    Toshi::TGUITextureSection* GetItemIcon(const ADNAItem* item);
    __declspec(dllexport) Toshi::TNodeList<ADNAItem>& GetItemsStored()
    {
        return m_oItemsStored;
    }
    __declspec(dllexport) Toshi::TNodeList<ADNAItem>& GetItemsQueued()
    {
        return m_oItemsQueued;
    }
    void Create();

private:
    /* 0x004 */ Toshi::TEmitter<ADNAManager, AcquisitionEvent> m_oAcquisitionEmitter;
    /* 0x010 */ Toshi::TEmitter<ADNAManager, MarketUpdateEvent> m_oMarketUpdateEmitter;
    /* 0x01C */ Toshi::TEmitter<ADNAManager, SequencingCompletedEvent> m_oSequencingCompletedEmitter;
    /* 0x028 */ unsigned char m_aDinoList[0xA1C];
    /* 0xA44 */ Toshi::TNodeList<ADNAItem> m_oItemsQueued;
    /* 0xA54 */ Toshi::TNodeList<ADNAItem> m_oItemsStored;
    /* 0xA64 */ Toshi::TNodeList<ADNAItem> m_oMarketItems;
public:
    float GetSequencingProgress() const;

private:
    /* 0xA74 */ ADNAItem* m_pSequenceItem;
    /* 0xA78 */ float m_fSequenceDuration;       // names: caller (StartSequencing adds it to the park time)
    /* 0xA7C */ float m_fSequenceEndTime;
    /* 0xA80 */ int m_iMaxQueued;
    /* 0xA84 */ int m_iMaxStored;
    /* 0xA88 */ int m_unkA88;
    /* 0xA8C */ unsigned char m_unkA8C;
    /* 0xA8D */ unsigned char m_unkA8D[0x3];
    /* 0xA90 */ float m_afMarketPriceScale[5];   // one per item type; name: caller (GetSellValue, GetSellPriceDescription)
    /* 0xAA4 */ Toshi::TGUITextureSection* m_apFossilIcons[2][3];    // by eating group and score. name: function (GetFossilIcon)
    /* 0xABC */ Toshi::TGUITextureSection* m_apAmberIcons[3];

public:
    Toshi::TGUITextureSection* GetAmberIcon(int index);

private:
    /* 0xAC8 */ Toshi::TGUITextureSection* m_unkAC8;
    /* 0xACC */ Toshi::TGUITextureSection* m_unkACC;
    /* 0xAD0 */ Toshi::TGUITextureSection* m_unkAD0;

public:
    void UpdateSequencingQueue();

private:
    void StartSequencing(ADNAItem *);
    ADNAItem * ChooseNextSequencingItem();

public:
    Toshi::TGUITextureSection * GetFossilIcon(ADinoConstants::DinoClassEatGroup, ADinoConstants::ItemScore);
    bool AddStoredItem(ADNAItem *);
    bool Purchase(ADNAItem *);
    void MoveUp(ADNAItem *);
    void Sell(ADNAItem *);
    void Sequence(ADNAItem *);
    int GetSellValue(ADNAItem *);
    Toshi::TLString GetSellPriceDescription(ADNAItem *);

private:
    void RemoveOldestItem(Toshi::TNodeList<ADNAItem> &);
    void SellAllFossils(Toshi::TNodeList<ADNAItem> &, ADinoInfo const *, int &, int &);
    void SerialiseItems(ASaveData &, Toshi::TNodeList<ADNAItem> &, char *);
    void DeserialiseItems(ASaveData &, Toshi::TNodeList<ADNAItem> &, char *);
    void StorageFullChanged(bool);

private:
    void RemoveMarketFossils(const ADinoInfo*);

public:
    void UpdateFossilMarket(int);
};

#endif
