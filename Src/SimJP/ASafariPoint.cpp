// ASafariPoint: one node of the safari tour route.
#include "ASafariPoint.h"
#include "ASimJPTerrain.h"
#include "AParkManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ASafariPoint)

bool ASafariPoint::IsLinkedToGate()
{
    return (m_ucFlags & 0x20) == 0x20;
}

bool ASafariPoint::VehicleShouldReduceSpeed()
{
    return (m_ucFlags & 8) == 8;
}

void ASafariPoint::BuildDecals()
{
    m_ucFlags &= ~0x10;
    m_ucFlags |= 0x80;
}

void ASafariPoint::Destroy()
{
    delete this;
}

void ASafariPoint::RemoveFlag(unsigned char flag)
{
    m_ucFlags &= ~flag;
}

void ASafariPoint::SetValid(bool valid)
{
    if (valid)
    {
        m_ucFlags &= ~0x10;
    }
    else
    {
        m_ucFlags |= 0x10;
    }
}

void ASafariPoint::SetLinkedToGate(bool linked)
{
    if (linked)
    {
        m_ucFlags |= 0x20;
    }
    else
    {
        m_ucFlags &= ~0x20;
    }
}

void ASafariPoint::SetVehicleShouldReduceSpeed(bool reduce)
{
    if (reduce)
    {
        m_ucFlags |= 8;
    }
    else
    {
        m_ucFlags &= ~8;
    }
}

void ASafariPoint::SetFlag(unsigned char flag)
{
    m_ucFlags |= flag;
}

bool ASafariPoint::HasExistingFlag(const unsigned int& x, const unsigned int& z)
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    return terrain->IsRoad(x, z) == true || terrain->IsFence(x, z) == true || terrain->IsBuilding(x, z) == true;
}
