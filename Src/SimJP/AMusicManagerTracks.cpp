// AMusicManager: tracks.
#include "AMusicManager.h"
#include "TNewDelete.h"

void AMusicManager::EndCurrentTrack()
{
    SetMode(static_cast<AMusicManager::MUSICMODE>(0x10), 1.5f);
}
