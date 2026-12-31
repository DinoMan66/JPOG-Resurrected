// AParkEventSystem: construction and destruction.
#include "AParkEventSystem.h"
#include "TNewDelete.h"

AParkEventSystem::AParkEventSystem()
    : m_oEventAddedEmitter(this),
      m_oEventRemovedEmitter(this),
      m_oFolderAddedEmitter(this),
      m_oFolderRemovedEmitter(this),
      m_fUntilExpiryCheck(0.0f),
      m_pParkEventInfos(0)
{
}

AParkEventSystem::~AParkEventSystem()
{
    m_oFolders.DeleteAll();
    m_oFolderRemovedEmitter.Throw(0);
    if (m_pParkEventInfos)
    {
        delete[] m_pParkEventInfos;
    }
}
