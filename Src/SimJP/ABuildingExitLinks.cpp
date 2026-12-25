// ABuildingExit: the links to the paths inside the building.
#define TVECTOR_IMPLICIT_COPY
#include "ABuildingExit.h"
#include "AUnitBuilding.h"
#include "TNewDelete.h"

ABuildingExit::ABuildingExit()
    : m_oPosition(Toshi::TVector3::VEC_ZERO), m_oDirection(Toshi::TVector3::VEC_ZERO), m_pRoadPoint(0), m_pSafariPoint(0), m_iFlags(0), m_iRoadX(0),
      m_iRoadY(0)
{
}

ABuildingExit::~ABuildingExit()
{
}

void ABuildingExit::AddInteriorLink(AInteriorLink* link)
{
    m_oInteriorLinks.InsertTail(link);
}

AInteriorLink* ABuildingExit::GetInteriorLinkForNetwork(AUnitBuilding& building, AInteriorNetworkNames::NetworkTypes type, int index)
{
    int count = 0;
    for (Toshi::TNodeList<AInteriorLink>::Iterator it = m_oInteriorLinks.Begin(); it != Toshi::TNodeList<AInteriorLink>::Iterator(m_oInteriorLinks.End()); ++it)
    {
        if (building.GetInteriorNetworkForIndex(it->m_iNetwork).GetNetworkType() == type)
        {
            if (count >= index)
            {
                return it.Get();
            }
            count++;
        }
    }
    return 0;
}

AInteriorLink* ABuildingExit::GetInteriorLinkForNetworkPath(AUnitBuilding& building, AInteriorNetworkNames::NetworkTypes type, int path)
{
    for (Toshi::TNodeList<AInteriorLink>::Iterator it = m_oInteriorLinks.Begin(); it != Toshi::TNodeList<AInteriorLink>::Iterator(m_oInteriorLinks.End()); ++it)
    {
        if (building.GetInteriorNetworkForIndex(it->m_iNetwork).GetNetworkType() == type && it->m_iPath == path)
        {
            return it.Get();
        }
    }
    return 0;
}

void __stdcall ABuildingExit::AddTypeFlags(Toshi::TPCString& name, int& flags)
{
    if (!name.IsEmpty())
    {
        if (name->CompareNoCase("ArrowUp", -1) == 0)
        {
            flags |= 0x44;
        }
        if (name->CompareNoCase("ArrowLeft", -1) == 0)
        {
            flags |= 0x204;
        }
        if (name->CompareNoCase("ArrowDown", -1) == 0)
        {
            flags |= 0x104;
        }
        if (name->CompareNoCase("ArrowRight", -1) == 0)
        {
            flags |= 0x84;
        }
        if (name->CompareNoCase("Interior", -1) == 0)
        {
            flags |= 1;
        }
        if (name->CompareNoCase("SafariStart", -1) == 0)
        {
            flags |= 8;
        }
        if (name->CompareNoCase("SafariEnd", -1) == 0)
        {
            flags |= 0x10;
        }
        if (name->CompareNoCase("SafariRest", -1) == 0)
        {
            flags |= 0x20;
        }
    }
}
