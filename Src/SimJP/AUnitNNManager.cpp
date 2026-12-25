// AUnitNNManager: the manager of the unit neural networks.
#include "AUnitNNManager.h"
#include "TNewDelete.h"
#include "ANeuralNetFile.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitNNManager)

AUnitNNManager::AUnitNNManager()
{
}

void AUnitNNManager::Create()
{
}

bool AUnitNNManager::LoadNetFile(AUnitNNManager::AUnitNNNode& node)
{
    Toshi::TCString path;
    if (node.m_pNetFile)
    {
        return true;
    }
    path.Format("%s%s.nwt", "Data/Units/", node.m_oName.GetString(0));
    node.m_pNetFile = new ANeuralNetFile;
    if (!node.m_pNetFile->Read(path))
    {
        delete node.m_pNetFile;
        node.m_pNetFile = 0;
        return false;
    }
    return true;
}
