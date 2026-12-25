// TGUIComponentCache: the data blocks of the components. The original file name is not in the binary's strings.
#define TGUIINTERFACE_EXPORTS
#include "TGUIComponentCache.h"
#include "TGUIComponent.h"
#include "TNewDelete.h"

namespace Toshi {

void TGUIComponentCache::SetData(const TGUIComponent* component, void* data)
{
    Data* entry = FindData(component);
    if (entry != 0) {
        if (entry->m_pData != 0) {
            component->DestroyCache(entry->m_pData);
        }
    } else {
        entry = new Data;
        entry->m_pComponent = component;
        m_oData.InsertHead(entry);
    }
    entry->m_pData = data;
}

void TGUIComponentCache::Invalidate()
{
    while (!m_oData.IsEmpty()) {
        Data* entry = m_oData.Head();
        entry->m_pComponent->DestroyCache(entry->m_pData);
        entry->Remove();
        delete entry;
    }
}

void* TGUIComponentCache::GetData(const TGUIComponent* component) const
{
    Data* entry = FindData(component);
    return entry == 0 ? 0 : entry->m_pData;
}

TGUIComponentCache::Data* TGUIComponentCache::FindData(const TGUIComponent* component) const
{
    for (Data* entry = m_oData.Begin(); entry != m_oData.End(); entry = entry->Next()) {
        if (entry->m_pComponent == component) {
            return entry;
        }
    }
    return 0;
}

} // namespace Toshi
