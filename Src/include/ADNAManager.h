// ADNAManager (SimJP.exe): the park's fossils, amber and the DNA extracted from them.
#ifndef ADNAMANAGER_H
#define ADNAMANAGER_H
#include "TObject.h"
#include "TNodeList.h"

namespace Toshi
{
class TGUITextureSection;
}
class ADNAItem;
class ADinoList;

using Toshi::TClass;
using Toshi::TObject;

class ADNAManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADNAManager)

public:
    struct SequencingCompletedEvent
    {
    };
    struct MarketUpdateEvent
    {
    };
    struct AcquisitionEvent
    {
    };

    ~ADNAManager();
    Toshi::TEmitter<ADNAManager, SequencingCompletedEvent>* GetSequencingCompletedEmitter();
    Toshi::TEmitter<ADNAManager, MarketUpdateEvent>* GetMarketUpdateEmitter();
    Toshi::TEmitter<ADNAManager, AcquisitionEvent>* GetAcquisitionEmitter();
    bool IsQueueFull() const;
    bool IsStorageFull() const;
    ADNAItem* GetSequenceItem() const;
    ADinoList* GetDinoList();
    Toshi::TNodeList<ADNAItem>& GetMarketItems();
    Toshi::TGUITextureSection* GetItemIcon(const ADNAItem* item);
    Toshi::TNodeList<ADNAItem>& GetItemsStored();
    Toshi::TNodeList<ADNAItem>& GetItemsQueued();
    void Create();

private:
    /* 0x004 */ Toshi::TEmitter<ADNAManager, AcquisitionEvent> m_oAcquisitionEmitter;
    /* 0x010 */ Toshi::TEmitter<ADNAManager, MarketUpdateEvent> m_oMarketUpdateEmitter;
    /* 0x01C */ Toshi::TEmitter<ADNAManager, SequencingCompletedEvent> m_oSequencingCompletedEmitter;
    /* 0x028 */ unsigned char m_aDinoList[0xA1C];
    /* 0xA44 */ Toshi::TNodeList<ADNAItem> m_oItemsQueued;
    /* 0xA54 */ Toshi::TNodeList<ADNAItem> m_oItemsStored;
    /* 0xA64 */ Toshi::TNodeList<ADNAItem> m_oMarketItems;
    /* 0xA74 */ ADNAItem* m_pSequenceItem;
    /* 0xA78 */ unsigned char m_unkA78[8];
    /* 0xA80 */ int m_iMaxQueued;
    /* 0xA84 */ int m_iMaxStored;
    /* 0xA88 */ unsigned char m_unkA88[0x34];
    /* 0xABC */ Toshi::TGUITextureSection* m_apAmberIcons[3];

public:
    Toshi::TGUITextureSection* GetAmberIcon(int index);
};

#endif
