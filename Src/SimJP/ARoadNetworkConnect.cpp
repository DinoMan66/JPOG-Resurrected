// ARoadNetwork: connecting and drawing the road points.
#include "ARoadNetwork.h"
#include "ARoadPoint.h"
#include "ARoadAddonType.h"
#include "ARoadSegment.h"
#include "ASimJPTerrain.h"
#include "ASaveData.h"
#include "TTerrainInterface.h"
#include "TNewDelete.h"

void ARoadNetwork::AddRoadSegment(const Toshi::TVector2& start, const Toshi::TVector2& end, bool update)
{
    ARoadPoint* startPoint = CreateRoadPoint(start, false);
    ARoadPoint* endPoint = CreateRoadPoint(end, false);
    AddRoadSegment(*startPoint, *endPoint, update);
}

void ARoadNetwork::Render(Toshi::TPlane* planes, unsigned int count, Toshi::TTerrainSection* section)
{
    ARoadPoint::StartUpdateRenderPoints();
    while (section)
    {
        unsigned int x;
        unsigned int z;
        section->GetPos(x, z);
        x *= 16;
        z *= 16;
        ARoadPoint* roadPoint = GetRoadPoint(x + 4, z + 4);
        if (roadPoint)
        {
            roadPoint->RenderAddon();
        }
        roadPoint = GetRoadPoint(x + 12, z + 4);
        if (roadPoint)
        {
            roadPoint->RenderAddon();
        }
        roadPoint = GetRoadPoint(x + 12, z + 12);
        if (roadPoint)
        {
            roadPoint->RenderAddon();
        }
        roadPoint = GetRoadPoint(x + 4, z + 12);
        if (roadPoint)
        {
            roadPoint->RenderAddon();
        }
        section = section->NextSection();
    }
    ARoadPoint::EndUpdateRenderPoints();
}

void ARoadNetwork::DeserialiseRoadPointPtr(ASaveData& data, ARoadPoint*& roadPoint)
{
    unsigned char x;
    unsigned char z;
    data.GetValue("RoadPointX", x);
    data.GetValue("RoadPointZ", z);
    if (x != 255)
    {
        roadPoint = GetRoadPoint(x * 8 + ASimJPTerrain::s_uiTerrainUIBlockSize / 2, z * 8 + ASimJPTerrain::s_uiTerrainUIBlockSize / 2);
    }
    else
    {
        roadPoint = 0;
    }
}

bool ARoadNetwork::ConnectRoadPointToNeighbours(ARoadPoint* roadPoint)
{
    ARoadPoint::RoadPosition offsets[4] = { { -8, 0 }, { 8, 0 }, { 0, -8 }, { 0, 8 } };
    bool connected = false;
    for (int i = 0; i < 4; i++)
    {
        ARoadPoint* neighbour = GetRoadPoint(roadPoint->GetPosition().m_sX + offsets[i].m_sX, roadPoint->GetPosition().m_sY + offsets[i].m_sY);
        if (neighbour && !roadPoint->IsConnected(neighbour))
        {
            ARoadSegment* segment = new ARoadSegment(roadPoint, neighbour);
            if (roadPoint->AddSegment(segment, true))
            {
                neighbour->AddSegment(segment, true);
                connected = true;
            }
            else
            {
                delete segment;
            }
        }
    }
    if (connected)
    {
        roadPoint->UpdateAddonPosition();
    }
    return connected;
}
