// AScrollingState: a game state in which the camera can be scrolled.
#include "AScrollingState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AScrollingState)

void AScrollingState::SetAllowRotate(bool allow)
{
    m_bAllowRotate = allow;
}

void AScrollingState::SetAllowZoom(bool allow)
{
    m_bAllowZoom = allow;
}

void AScrollingState::SetAllowTranslate(bool allow)
{
    m_bAllowTranslate = allow;
}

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
