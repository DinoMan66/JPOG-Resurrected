// ATreeManager: one new tree.
#include "ATreeManager.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;
extern bool g_840bc0;     // the trees are drawn

ATreeManager::ATreeNode* ATreeManager::CreateTree(const Toshi::TCString& name)
{
    // the root task is fetched and then not used, in the original too
    g_oTheApp.GetRootTask();
    return new ATreeNode();
}

void ATreeManager::Render(Toshi::TPlane* planes, unsigned int numPlanes)
{
    if (!IsCreated() || !g_840bc0)
    {
        return;
    }
    m_uiNumPlanes = numPlanes;
    m_unk9D4 = 0.0f;
    m_unk9D8 = 0.0f;
    m_unk9DC = 0.0f;
    m_unk9E0 = 0.0f;
    m_unk9E4 = 0.0f;
}
