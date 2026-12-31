// AWallManager::Destroy: gives back everything that Create made.
#include "AWallManager.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AWallUnitNode.h"
#include "TGFXFileInstanceObject.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

void AWallManager::Destroy()
{
    unsigned int i;
    if (m_pRenderBufs)
    {
        for (i = 0; i < 16 * 16; i++)
        {
            m_pRenderBufs[i].f5f10c0();
        }
    }
    AWallUnitNode* node;
    if (m_pPostList)
    {
        for (i = 0; i < m_iPostListTotalLength; i++)
        {
            while ((node = m_pPostList[i].RemoveTail()) != 0)
            {
                node->Destroy();
                m_oFreeList.InsertHead(node);
            }
        }
    }
    while ((node = m_oWallList.RemoveTail()) != 0)
    {
        node->Destroy();
        m_oFreeList.InsertHead(node);
    }
    while (!m_oFreeList.IsEmpty())
    {
        m_oFreeList.RemoveHead();
    }
    delete[] m_pNodes;
    ARenderBuf::f5f1590();
    for (i = 0; i < NUM_WALL_MODELS; i++)
    {
        if (m_apWallModels[i])
        {
            m_apWallModels[i]->DestroyResource();
        }
        m_apWallModels[i] = 0;
    }
    g_oTheApp.GetRootTask()->UnloadMaterialLibrary(8);
}
