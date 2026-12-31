// AResearchManager: comparing the versions of save files. Apart from its caller, which calls it out of line.
#include "AResearchManager.h"

// The high word counts first, then the low byte
bool AResearchManager::f609950(unsigned int version, unsigned int wanted)
{
    if ((version >> 16) > (wanted >> 16))
    {
        return true;
    }
    return (version >> 16) == (wanted >> 16) && static_cast<unsigned char>(version) >= static_cast<unsigned char>(wanted);
}
