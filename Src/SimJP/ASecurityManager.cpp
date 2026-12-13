// ASecurityManager: watches the park for breakouts.
#include "ASecurityManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ASecurityManager)

void ASecurityManager::CalculateSecurityRating()
{
}

void ASecurityManager::AlertUserOfBreakout(const Toshi::TVector3& position)
{
}

bool ASecurityManager::Create()
{
    return true;
}

int ASecurityManager::GetSecurityCameraCount()
{
    return 0;
}
