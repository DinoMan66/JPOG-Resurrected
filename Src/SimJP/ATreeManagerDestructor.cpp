// ATreeManager: destruction.
#include "ATreeManager.h"
#include "TCString.h"
#include "TNewDelete.h"

ATreeManager::~ATreeManager()
{
    Destroy();
    ATreeNode* node;
    for (int i = 0; i < m_usNumCacheSquares; i++)
    {
        while ((node = m_pType2Cache[i].RemoveTail()) != 0)
        {
            delete node;
        }
    }
    while ((node = m_pFreeType2Trees->RemoveTail()) != 0)
    {
        delete node;
    }
    BurningSquare* square;
    while ((square = m_oBurningSquares.RemoveTail()) != 0)
    {
        delete square;
    }
    while ((square = m_oFreeBurningSquares.RemoveTail()) != 0)
    {
        delete square;
    }
    if (m_ppTreeModels)
    {
        for (int model = 0; model < 16; model++)
        {
            tfree(m_ppTreeModels[model]);
        }
        tfree(m_ppTreeModels);
    }
    delete[] m_pTreeNames;
    delete[] m_pUnk7C;
    delete[] m_pGroupNames;
    for (int group = 0; group < NUM_TREEGROUPS; group++)
    {
        delete[] m_apGroupTrees[group];
    }
    delete[] m_unk94;
    delete[] m_unk98;
    delete[] m_unk9C;
    delete[] m_pType1Cache;
    delete[] m_unkA0;
    delete[] m_pType2Cache;
    delete[] m_pFreeType2Trees;
    delete[] m_pSteepness;
    delete[] m_pType1Squares;
    delete[] m_pType2Squares;
    delete[] m_pDensity;
}
