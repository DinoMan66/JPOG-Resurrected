// AResearchManager: the research items from their file.
#include "AResearchItem.h"
#include "AResearchManager.h"
#include "PProperties.h"
#include "PPropertyReader.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TSystem.h"

// Every entry with a list of properties is one item; none of them is available at first
bool AResearchManager::Load(const char* fileName)
{
    PPropertyReader reader;
    PProperties properties;
    if (reader.Load(fileName, properties) == false)
    {
        return false;
    }
    m_oAvailableItems.DeleteAll();
    m_oNotAvailableItems.DeleteAll();
    m_oCompletedItems.DeleteAll();
    Toshi::TSystem::GetCStringPool();
    int uid = 1;
    for (Toshi::TQList<PProperties::PProperty>::Iterator it = properties.Begin(); it != properties.GetPropertySet().End(); ++it)
    {
        AResearchItem* item = new AResearchItem;
        const PPropertyValue* value = it->GetValue();
        if (value->GetType() == PPropertyValue::TYPE_PROPS)
        {
            item->Load(it->GetName().GetName(), uid++, const_cast<PProperties*>(value->GetProperties()), this);
            m_oNotAvailableItems.InsertTail(item);
        }
    }
    return true;
}
