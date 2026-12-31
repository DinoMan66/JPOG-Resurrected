// AAwardManager
#include "AAwardItem.h"
#include "TNewDelete.h"

Toshi::TNodeList<AAwardItem>& AAwardManager::GetCompletedItems()
{
    return m_oCompletedItems;
}

Toshi::TNodeList<AAwardItem>& AAwardManager::GetAvailableItems()
{
    return m_oAvailableItems;
}

const Toshi::TPCString& AAwardManager::GetCategoryName(AAwardManager::Category category) const
{
    return m_aoCategoryNames[category];
}

void __stdcall AAwardManager::DeinitialiseStatic()
{
}

void __stdcall AAwardManager::InitialiseStatic()
{
}

Toshi::TObject* __stdcall AAwardManager::CreateObjectInPlace(void* memory)
{
    return new (memory) AAwardManager;
}

Toshi::TObject* __stdcall AAwardManager::CreateObject()
{
    return new AAwardManager;
}

AAwardManager::AwardStatus AAwardManager::GetItemStatus(const AAwardItem* item) const
{
    if (item->GetList() == &m_oAvailableItems)
        return static_cast<AwardStatus>(0);
    return static_cast<AwardStatus>(1);
}

bool AAwardManager::OnUpdate(float deltaTime)
{
    TTask::OnUpdate(deltaTime);
    return true;
}

AAwardManager::~AAwardManager()
{
}
