// ADNAManager: the park's fossils, amber and the DNA extracted from them.
#include "ADNAManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ADNAManager)

Toshi::TEmitter<ADNAManager, ADNAManager::SequencingCompletedEvent>* ADNAManager::GetSequencingCompletedEmitter()
{
    return &m_oSequencingCompletedEmitter;
}

Toshi::TEmitter<ADNAManager, ADNAManager::MarketUpdateEvent>* ADNAManager::GetMarketUpdateEmitter()
{
    return &m_oMarketUpdateEmitter;
}

Toshi::TEmitter<ADNAManager, ADNAManager::AcquisitionEvent>* ADNAManager::GetAcquisitionEmitter()
{
    return &m_oAcquisitionEmitter;
}

ADNAItem* ADNAManager::GetSequenceItem() const
{
    return m_pSequenceItem;
}

ADinoList* ADNAManager::GetDinoList()
{
    return reinterpret_cast<ADinoList*>(m_aDinoList);
}

Toshi::TNodeList<ADNAItem>& ADNAManager::GetMarketItems()
{
    return m_oMarketItems;
}

Toshi::TNodeList<ADNAItem>& ADNAManager::GetItemsStored()
{
    return m_oItemsStored;
}

Toshi::TNodeList<ADNAItem>& ADNAManager::GetItemsQueued()
{
    return m_oItemsQueued;
}

void ADNAManager::Create()
{
}

bool ADNAManager::IsQueueFull() const
{
    return m_oItemsQueued.Count() >= m_iMaxQueued;
}

bool ADNAManager::IsStorageFull() const
{
    return m_oItemsStored.Count() >= m_iMaxStored;
}

Toshi::TGUITextureSection* ADNAManager::GetAmberIcon(int index)
{
    return m_apAmberIcons[index % 3];
}
