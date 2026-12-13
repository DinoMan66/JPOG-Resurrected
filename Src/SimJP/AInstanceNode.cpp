// AInstanceNode: a node holding a model instance.
#include "AInstanceNode.h"

Toshi::TGFXFileInstanceObject* AInstanceNode::GetInstance()
{
    return m_pModel->m_pInstance;
}
