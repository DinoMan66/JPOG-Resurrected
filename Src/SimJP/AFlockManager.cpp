// AFlockManager: keeps the flocks of dinosaurs.
#include "AFlockManager.h"
#include "AFlock.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AFlockManager)

bool AFlockManager::GetRenderDebugData()
{
    return m_bRenderDebugData;
}

void AFlockManager::SetRenderDebugData(bool render)
{
    m_bRenderDebugData = render;
}

bool AFlockManager::Create()
{
    return true;
}

bool AFlockManager::JoinFlock(AFlock* flock, unsigned int uid)
{
    return flock->AddUnitInternal(uid);
}
