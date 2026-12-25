// AScrollingState: a game state in which the camera can be scrolled.
#include "AScrollingState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AScrollingState)




void AScrollingState::DisableLockToCenter()
{
    m_bLockToCenter = false;
}

void AScrollingState::LockToCenter(const Toshi::TVector3& center, float distance)
{
    m_bLockToCenter = true;
    m_oLockCenter = center;
    m_fLockDistance = distance;
}

void AScrollingState::OnDeactivate()
{
    AGameState::OnDeactivate();
}

void AScrollingState::OnActivate()
{
    AGameState::OnActivate();
}

AScrollingState::AScrollingState()
{
    m_bAllowTranslate = true;
    m_bAllowZoom = true;
    m_bAllowRotate = true;
    m_bLockToCenter = false;
}

AScrollingState::~AScrollingState()
{
}
