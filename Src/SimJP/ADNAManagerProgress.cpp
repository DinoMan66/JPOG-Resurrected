// ADNAManager: how far the sequencing of the current item is.
#include "ADNAManager.h"
#include "AParkManager.h"
#include "AParkTime.h"

// From 0 to 1, or -1 when nothing is sequenced
float ADNAManager::GetSequencingProgress() const
{
    if (m_pSequenceItem)
    {
        return 1.0f - (m_fSequenceEndTime - AParkManager::GetParkTime()->GetTotalParkTime()) / m_fSequenceDuration;
    }
    return -1.0f;
}
