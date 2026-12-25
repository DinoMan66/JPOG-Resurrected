// AParkManager: the values of the park that a dialog can show.
#include "AParkManager.h"
#include "AParkInfo.h"
#include "AParkStatistics.h"
#include "AAccessorCollection.h"
#include "AAccessorTable.h"

void AParkManager::FillAccessorCollection(AAccessorCollection& collection)
{
    collection.AddTable(&m_pParkInfo->m_oAccessorTable, m_pParkInfo);
    collection.AddTable(&m_pParkStats->m_oAccessorTable, m_pParkStats);
}
