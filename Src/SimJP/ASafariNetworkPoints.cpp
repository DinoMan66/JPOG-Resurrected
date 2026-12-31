// ASafariNetwork: the points of the route.
#include "ASafariNetwork.h"
#include "TMath.h"
#include "AParkManager.h"
#include "ASafariNetworkManager.h"
#include "ASafariPoint.h"
#include "ASaveData.h"
#include "TNewDelete.h"

void ASafariNetwork::ResetNetwork()
{
    m_bNetworkComplete = false;
    if (m_oPoints.IsEmpty())
    {
        return;
    }
    Toshi::TNodeList<ASafariPoint>::Iterator it = m_oPoints.Begin();
    while (it != Toshi::TNodeList<ASafariPoint>::Iterator(m_oPoints.End()))
    {
        ASafariPoint* point = it.Get();
        ++it;
        point->RemoveFromTerrain();
        m_oPoints.Remove(point);
        m_oFreePoints.InsertTail(point);
    }
    RemoveUndoList();
    RemoveAllSegments();
    AParkManager::GetSafariNetworkManager()->RemoveOwnersReferencedGates(this);
    m_iPathLength = 0;
}

ASafariPoint* ASafariNetwork::GetNextRoadPoint(bool& end)
{
    end = false;
    ++m_oCurrentPoint;
    m_iIteratorIndex++;
    if (m_oCurrentPoint == m_oPoints.End())
    {
        end = true;
    }
    return m_oCurrentPoint.Get();
}

bool ASafariNetwork::IsNextPointEnd()
{
    ++m_oCurrentPoint;
    bool end = m_oCurrentPoint == m_oPoints.End();
    --m_oCurrentPoint;
    return end;
}

ASafariPoint* ASafariNetwork::GetPreviousPoint()
{
    ASafariPoint* point = m_oCurrentPoint.Get();
    if (point != m_oPoints.Head() && !m_oPoints.IsEmpty())
    {
        if (point)
        {
            point = point->Prev();
        }
        return point;
    }
    return 0;
}

ASafariPoint* ASafariNetwork::GetSafariPoint(int index, bool& end)
{
    end = false;
    if (!m_oPoints.IsEmpty())
    {
        int i = 0;
        Toshi::TNodeList<ASafariPoint>::Iterator it = m_oPoints.Begin();
        do
        {
            if (i == index)
            {
                end = it == m_oPoints.End() ? true : false;
                return it.Get();
            }
            i++;
            ++it;
        } while (it != m_oPoints.End());
    }
    end = true;
    return 0;
}

void ASafariNetwork::RefreshTerrainFlags()
{
    for (Toshi::TNodeList<ASafariPoint>::Iterator it = m_oPoints.Begin(); it != m_oPoints.End(); ++it)
    {
        it->RefreshFlags();
    }
}

bool ASafariNetwork::Serialise(ASaveData& data)
{
    data.PutValue("LastDirection", m_uiLastKnownDir);
    data.PutValue("BlockCount", m_oPoints.Count());
    data.PutValue("NetworkComplete", m_bNetworkComplete);
    for (Toshi::TNodeList<ASafariPoint>::Iterator it = m_oPoints.Begin(); it != Toshi::TNodeList<ASafariPoint>::Iterator(m_oPoints.End()); ++it)
    {
        data.f61ed30(it.Get());
    }
    data.PutValue("IteratorPosition", m_iIteratorIndex);
    return true;
}

void ASafariNetwork::AddSegment(Toshi::TVector2& from, Toshi::TVector2& to)
{
    ValidatePoint(from);
    ValidatePoint(to);
    CreateRoadPoint(from, false);
    CreateRoadPoint(to, false);
    RemoveTrees(from, to);
}

void ASafariNetwork::AddGateToUndoList(const Toshi::TVector2& position)
{
    AGateNode* gate = new AGateNode;
    gate->m_oPosition = position;
    m_oUndoGates.InsertTail(gate);
    m_oUndoList.Tail()->m_iNumGates++;
}

void ASafariNetwork::CreateAllSegments()
{
    for (Toshi::TNodeList<ASafariPoint>::Iterator it = m_oPoints.Begin(); it != Toshi::TNodeList<ASafariPoint>::Iterator(m_oPoints.End()); ++it)
    {
        if (it.Get())
        {
            it->SetDecalVisible(false);
        }
    }
}

void ASafariNetwork::InsertFreeUndoNode(ASafariUndoNode* node)
{
    node->m_unk10 = 0;
    node->m_iNumGates = 0;
    m_oFreeUndoNodes.InsertTail(node);
}

void ASafariNetwork::RemoveUndoList()
{
    m_oUndoList.DeleteAll();
    m_oUndoGates.DeleteAll();
}

ASafariPoint* ASafariNetwork::GetCurrentPoint()
{
    if (!m_oPoints.IsEmpty())
    {
        return m_oCurrentPoint.Get();
    }
    return 0;
}

extern "C" double __cdecl fabs(double value);

ASafariPoint* ASafariNetwork::GetRoadPoint(Toshi::TVector2 point, bool unk)
{
    for (Toshi::TNodeList<ASafariPoint>::Iterator it = m_oPoints.Begin(); it != Toshi::TNodeList<ASafariPoint>::Iterator(m_oPoints.End()); ++it)
    {
        const Toshi::TVector2& position = it->GetPosition();
        if (static_cast<float>(fabs(position.x - point.x)) <= Toshi::TMath::FLOATEPSILON
            && static_cast<float>(fabs(position.y - point.y)) <= Toshi::TMath::FLOATEPSILON)
        {
            return it.Get();
        }
    }
    return 0;
}

bool ASafariNetwork::Deserialise(ASaveData& data)
{
    data.GetValue("LastDirection", m_uiLastKnownDir);
    int count;
    data.GetValue("BlockCount", count);
    data.GetValue("NetworkComplete", m_bNetworkComplete);
    for (int i = 0; i < count; i++)
    {
        ASafariPoint* point;
        if (!m_oFreePoints.IsEmpty())
        {
            point = m_oFreePoints.RemoveTail();
            data.GetObject(*point);
        }
        else
        {
            point = static_cast<ASafariPoint*>(ASafariPoint::m_sClass.CreateObject());
            data.GetObject(*point);
        }
        point->BuildDecals();
        m_oPoints.InsertTail(point);
    }
    if (m_bNetworkComplete)
    {
        CreateAllSegments();
    }
    data.GetValue("IteratorPosition", m_iIteratorIndex);
    m_oCurrentPoint = m_oPoints.Begin();
    for (int step = 0; step < m_iIteratorIndex; step++)
    {
        ++m_oCurrentPoint;
    }
    return true;
}
