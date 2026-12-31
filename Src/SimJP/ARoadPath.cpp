// ARoadPath: a path along the road points.
#include "ARoadPath.h"
#include "AParkManager.h"
#include "ARoadNetwork.h"
#include "ARoadPoint.h"
#include "ASaveData.h"
#include "TNewDelete.h"

// The constructor and destructor are in ARoadPathConstructor.cpp: ICC would inline a same-file constructor into the factories.
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ARoadPath)

const ARoadPoint* ARoadPath::GetLastRoadPoint()
{
    return m_oPath.Tail()->m_pRoadPoint;
}

const ARoadPoint* ARoadPath::GetCurrentRoadPoint()
{
    return m_oPath.Head()->m_pRoadPoint;
}

void ARoadPath::DrawPath(const Toshi::TVector3& position)
{
}

bool ARoadPath::IsLast() const
{
    if (m_oPath.Count() != 1)
    {
        return false;
    }
    return true;
}

bool ARoadPath::Serialise(ASaveData& data)
{
    data.PutValue("PathSize", m_oPath.Count());
    ARoadNetwork* roadNetwork = AParkManager::GetRoadNetwork();
    typedef Toshi::TNodeList<ARoadPathStep>::Iterator Iterator;
    for (Iterator it = m_oPath.Begin(); it != Iterator(m_oPath.End()); ++it)
        roadNetwork->SerialiseRoadPointPtr(data, it->m_pRoadPoint);
    return true;
}

bool ARoadPath::Deserialise(ASaveData& data)
{
    int pathSize = 0;
    data.GetValue("PathSize", pathSize);
    ARoadNetwork* roadNetwork = AParkManager::GetRoadNetwork();
    for (int i = 0; i < pathSize; i++)
    {
        ARoadPoint* roadPoint;
        roadNetwork->DeserialiseRoadPointPtr(data, roadPoint);
        m_oPath.InsertTail(new ARoadPathStep(roadPoint));
    }
    return true;
}

Toshi::TVector3 ARoadPath::GetCurrent(const Toshi::TVector3& position)
{
    const ARoadPoint* roadPoint = GetCurrentRoadPoint();
    return Toshi::TVector3((float)roadPoint->m_oPosition.m_sX, 0.0f, (float)roadPoint->m_oPosition.m_sY);
}

// Drops the current road point; true when the path is finished.
bool ARoadPath::Pop()
{
    delete m_oPath.RemoveHead();
    return m_oPath.IsEmpty();
}

// Builds the path from the last node of the search back to the first.
void ARoadPath::CreatePath(ARoadPathNode& lastNode)
{
    ARoadPathNode* node = &lastNode;
    while (node != 0)
    {
        Push(*node->m_pRoadPoint);
        node = node->m_pParent;
    }
}
