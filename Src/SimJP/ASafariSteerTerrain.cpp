// ASafariSteer: where the vehicles of the safari cannot go.
#include "ASafariSteer.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"

bool __stdcall ASafariSteer::IsMountain(const unsigned int& x, const unsigned int& z, float& height)
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    Toshi::TVector3 position(static_cast<float>(x), 0.0f, static_cast<float>(z));
    terrain->GetLODHeightWithOffset(position);
    height = position.y;
    return position.y <= -ms_fImpassableMountainHeight;
}

bool __stdcall ASafariSteer::IsDeepWater(const unsigned int& x, const unsigned int& z, float& height)
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    Toshi::TVector3 position(static_cast<float>(x), 0.0f, static_cast<float>(z));
    terrain->GetLODHeightWithOffset(position);
    height = position.y;
    return position.y >= ms_fImpassableWaterDepth;
}

bool ASafariSteer::IsAreaObstructed(Toshi::TVector3& position)
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    unsigned int x = static_cast<unsigned int>(position.x);
    unsigned int z = static_cast<unsigned int>(position.z);
    if (terrain->IsBuilding(x, z) == true)
    {
        return true;
    }
    if (terrain->IsTree(x, z) == true)
    {
        return true;
    }
    if (terrain->IsFence(x, z) == true)
    {
        return true;
    }
    return false;
}
