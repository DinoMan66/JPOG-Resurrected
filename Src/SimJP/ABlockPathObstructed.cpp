// ABlockPath: the squares a path cannot go through.
#include "ABlockPath.h"
#include "AParkManager.h"
#include "ARoadNetwork.h"
#include "ASimJPTerrain.h"

// name: guess (the same test stands at nine places of IsPositionObstructed)
static inline bool IsBuildingWithoutRoad(ASimJPTerrain* terrain, unsigned int x, unsigned int z)
{
    if (terrain->IsBuilding(x, z) && !ARoadNetwork::GetRoadNetwork()->GetRoadPoint(x, z))
    {
        return true;
    }
    return false;
}

// A building stands in the way unless a road goes through it. A path can go along a diagonal between two buildings only when one
// of them leaves room, and it can cross water only in a straight line.
bool ABlockPath::IsPositionObstructed(Toshi::TVector2& position, unsigned int previousDirection, unsigned int direction, bool unk)
{
    unsigned int x = static_cast<unsigned int>(position.x);
    unsigned int z = static_cast<unsigned int>(position.y);
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    if (IsBuildingWithoutRoad(terrain, x, z) == true)
    {
        return true;
    }
    if (direction == 1)
    {
        if (IsBuildingWithoutRoad(terrain, x, z + 1)
            && IsBuildingWithoutRoad(terrain, x - 1, z))
        {
            return true;
        }
    }
    else if (direction == 7)
    {
        if (IsBuildingWithoutRoad(terrain, x, z + 1)
            && IsBuildingWithoutRoad(terrain, x + 1, z))
        {
            return true;
        }
    }
    else if (direction == 3)
    {
        if (IsBuildingWithoutRoad(terrain, x, z - 1)
            && IsBuildingWithoutRoad(terrain, x - 1, z))
        {
            return true;
        }
    }
    else if (direction == 5)
    {
        if (IsBuildingWithoutRoad(terrain, x, z - 1)
            && IsBuildingWithoutRoad(terrain, x + 1, z))
        {
            return true;
        }
    }
    unsigned int flags = terrain->GetUIFlags(x, z);
    if (flags == ASimJPTerrain::s_uiFence)
    {
        return true;
    }
    if (flags == ASimJPTerrain::s_uiWater && previousDirection != direction)
    {
        return true;
    }
    if (m_bNoIntersections == true && flags == ASimJPTerrain::s_uiRoad)
    {
        return true;
    }
    return false;
}
