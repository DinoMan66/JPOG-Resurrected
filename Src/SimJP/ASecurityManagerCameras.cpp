// ASecurityManager: the list of the security cameras.
#include "ASecurityManager.h"
#include "TNewDelete.h"

void ASecurityManager::AddCamera(ASecurityCameraComponent* camera)
{
    ASecurityCameraNode* node = new ASecurityCameraNode;
    node->m_pCamera = camera;
    m_oCameras.InsertTail(node);
}

void ASecurityManager::RemoveCamera(ASecurityCameraComponent* camera)
{
    for (Toshi::TNodeList<ASecurityCameraNode>::Iterator it = m_oCameras.Begin(); it != Toshi::TNodeList<ASecurityCameraNode>::Iterator(m_oCameras.End()); ++it)
    {
        if (it->m_pCamera == camera)
        {
            delete m_oCameras.Remove(it.Get());
            return;
        }
    }
}
