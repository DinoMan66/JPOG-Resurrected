// AFlockManager (SimJP.exe): constructor and destructor, kept apart from the class factories in AFlockManager.cpp so that they call
// the constructor out of line, as the original does.
#include "AFlockManager.h"
#include "AFlock.h"
#include "TNewDelete.h"

AFlockManager::AFlockManager()
{
    m_bRenderDebugData = false;
}

// Deletes every flock; the list's own destructor then finds it empty.
AFlockManager::~AFlockManager()
{
    m_oFlocks.DeleteAll();
}

bool AFlockManager::DestroyFlock(AFlock* flock)
{
    m_oFlocks.Remove(flock);
    delete flock;
    return true;
}
