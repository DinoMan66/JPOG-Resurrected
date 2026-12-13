// ATreeManager: the park's trees.
#include "ATreeManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ATreeManager)

void ATreeManager::OnActivate()
{
}

Toshi::TLightingNode* ATreeManager::GetLightingNode()
{
    return g_85027c;
}

void ATreeManager::FillType2Cache(unsigned int first, unsigned short a, unsigned short b)
{
}

void ATreeManager::RenderCollisionBoxes(int a, int b, int c, int d)
{
}

void ATreeManager::SetAllVisibleTo(Toshi::TQList<ATreeNode>* list, unsigned int count, bool visible)
{
}

void ATreeManager::CheckVis(Toshi::TQList<ATreeNode>* list, unsigned int a, unsigned int b)
{
}

void ATreeManager::ResetVisibleTrees()
{
}
