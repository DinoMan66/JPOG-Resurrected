// ASafariNetwork: a new point at the end of the route.
#define TVECTOR_IMPLICIT_COPY
#include "ASafariNetwork.h"
#include "ASafariPoint.h"
#include "TNewDelete.h"

ASafariPoint* ASafariNetwork::CreateRoadPoint(Toshi::TVector2& point, bool unk)
{
    GetRoadPoint(point, false);
    if (m_oPoints.Tail() != 0 && m_oPoints.Tail()->GetPosition().IsEqual(point))
    {
        return 0;
    }
    m_bNetworkComplete = false;
    ASafariPoint* roadPoint;
    if (m_oFreePoints.IsEmpty() == true)
    {
        roadPoint = new ASafariPoint(point);
    }
    else
    {
        roadPoint = m_oFreePoints.RemoveTail();
        roadPoint->SetPos(point);
    }
    roadPoint->BuildDecals();
    m_oPoints.InsertTail(roadPoint);
    // the step that the player can take back has one more point
    m_oUndoList.Tail()->m_unk10++;
    return roadPoint;
}