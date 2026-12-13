// ACameraManager: the manager of the game cameras.
#include "ACameraManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ACameraManager)

ACamera* ACameraManager::GetActiveCamera() const
{
    return m_pActiveCamera;
}

ACameraManager::ACameraManager()
{
    m_pActiveCamera = 0;
}

ACameraManager::~ACameraManager()
{
}
