// ASafariNetwork: construction and destruction.
#include "ASafariNetwork.h"
#include "AParkManager.h"
#include "ASafariNetworkManager.h"
#include "ASafariPoint.h"
#include "TNewDelete.h"

ASafariNetwork::ASafariNetwork()
    : m_uiLastKnownDir(0x63), m_oCurrentPoint(0), m_iIteratorIndex(0), m_bNetworkComplete(false), m_iPathLength(0)
{
    for (int i = 0; i < 30; i++)
    {
        m_oFreePoints.InsertTail(new ASafariPoint);
    }
    for (int j = 0; j < 10; j++)
    {
        InsertFreeUndoNode(new ASafariUndoNode);
    }
}

ASafariNetwork::~ASafariNetwork()
{
    m_oFreePoints.DeleteAll();
    RemoveAllSegments();
    m_oFreeSegments.DeleteAll();
    RemoveUndoList();
    AParkManager::GetSafariNetworkManager()->RemoveOwnersReferencedGates(this);
    m_oFreeUndoNodes.DeleteAll();
    m_oFreeSegments.DeleteAll();
}
