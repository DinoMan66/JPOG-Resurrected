// ADNAManager: the next item of the queue.
#include "ADNAManager.h"
#include "AFossilHuntManager.h"
#include "AParkEventSystem.h"
#include "AParkManager.h"

void ADNAManager::UpdateSequencingQueue()
{
    if (!m_pSequenceItem)
    {
        StartSequencing(ChooseNextSequencingItem());
    }
}

void ADNAManager::StorageFullChanged(bool full)
{
    AParkManager::GetFossilHuntManager()->SetDiggingEnabled(!full);
    if (full == true)
    {
        AParkEventSystem::GetParkEventSystem()->AddEvent(0x65, false, 0, 0.0f);
    }
}
