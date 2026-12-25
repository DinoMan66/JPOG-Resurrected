// ASecurityManager: watches the park for breakouts.
#include "ASecurityManager.h"
#include "TNewDelete.h"
#include "ASecurityCameraComponent.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ASecurityManager)

ASecurityManager::ASecurityManager()
{
}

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

void ASecurityManager::AlertBreakout(const Toshi::TVector2& position, const Toshi::TManagedPtr<AUnitProxy>& unit)
{
    for (Toshi::TNodeList<ASecurityCameraNode>::Iterator it = m_oCameras.Begin(); it != Toshi::TNodeList<ASecurityCameraNode>::Iterator(m_oCameras.End()); ++it)
    {
        if (it->m_pCamera->AlertBreakout(position, unit))
        {
            return;
        }
    }
}
