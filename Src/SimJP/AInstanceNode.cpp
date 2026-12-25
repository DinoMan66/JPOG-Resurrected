// AInstanceNode: a node holding a model instance.
#include "AInstanceNode.h"
#include "AModelRepos.h"

bool AInstanceNode::IsVisible()
{
    return m_pModel->m_pOwnerList == &m_pOwnerModel->m_oVisibleInstances;
}
