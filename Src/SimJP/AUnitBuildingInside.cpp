// AUnitBuilding: exits, roads and the units inside.
#include "AUnitBuilding.h"
#include "ABuildingExit.h"
#include "ABuildingSteer.h"
#include "ACommonBuildingComponent.h"
#include "AInteriorPath.h"
#include "ARoadPoint.h"
#include "ASteer.h"
#include "AUnitManager.h"
#include "AVisComponent.h"
#include "AVisitorInterface.h"
#include "TNodeWrapper.h"
#include "TNewDelete.h"
#include "ABuildingAnimation.h"

Toshi::TQList<ATreeManager::ATreeNode>& AUnitBuilding::GetTreeList()
{
    return m_oTrees;
}

bool AUnitBuilding::ShouldAddTemptationForRoadPoint(ARoadPoint* roadPoint)
{
    if (m_bVisitorsAllowed)
    {
        ABuildingExit* buildingExit = GetBuildingExitForRoad(*roadPoint);
        if (buildingExit)
        {
            if (buildingExit->DoesHaveAnyInteriorLinks() == true)
            {
                return true;
            }
            return false;
        }
    }
    return false;
}

const ARoadPoint* AUnitBuilding::GetRoadPointForNetwork(AInteriorNetworkNames::NetworkTypes type)
{
    for (int i = 0; i < m_iNumBuildingExits; i++)
    {
        if (m_pBuildingExits[i].GetInteriorLinkForNetwork(*this, type, 0))
        {
            const ARoadPoint* roadPoint = m_pBuildingExits[i].GetRoadPoint();
            if (roadPoint)
            {
                return roadPoint;
            }
        }
    }
    return 0;
}

int AUnitBuilding::GetBuildingExitIndexForRoad(const ARoadPoint* roadPoint) const
{
    for (int i = 0; i < m_iNumBuildingExits; i++)
    {
        if (roadPoint == m_pBuildingExits[i].GetRoadPoint())
        {
            return i;
        }
    }
    return -1;
}

bool AUnitBuilding::UnitEnterBuildingFromRoad(AUnit& unit, AInteriorNetworkNames::NetworkTypes type)
{
    const ARoadPoint* roadPoint = unit.GetSteer().GetCurrentRoadPoint();
    if (!roadPoint)
    {
        return false;
    }
    ABuildingExit* buildingExit = GetBuildingExitForRoad(*roadPoint);
    if (!buildingExit)
    {
        return false;
    }
    AInteriorLink* link = buildingExit->GetInteriorLinkForNetwork(*this, type, 0);
    if (!link)
    {
        return false;
    }
    return UnitEnterBuilding(unit, *buildingExit, *link);
}

bool AUnitBuilding::UnitEnterBuildingNetwork(AUnit& unit, AInteriorNetworkNames::NetworkTypes type, int index)
{
    for (int i = 0; i < m_iNumBuildingExits; i++)
    {
        AInteriorLink* link = m_pBuildingExits[i].GetInteriorLinkForNetwork(*this, type, index);
        if (!link)
        {
            continue;
        }
        return UnitEnterBuilding(unit, m_pBuildingExits[i], *link);
    }
    return false;
}

bool AUnitBuilding::UnitEnterBuildingNetworkPath(AUnit& unit, AInteriorNetworkNames::NetworkTypes type, int index)
{
    for (int i = 0; i < m_iNumBuildingExits; i++)
    {
        AInteriorLink* link = m_pBuildingExits[i].GetInteriorLinkForNetworkPath(*this, type, index);
        if (!link)
        {
            continue;
        }
        return UnitEnterBuilding(unit, m_pBuildingExits[i], *link);
    }
    return false;
}

AInteriorNetwork* AUnitBuilding::GetInteriorNetworkForType(AInteriorNetworkNames::NetworkTypes type)
{
    for (int i = 0; i < m_iNumInteriorNetworks; i++)
    {
        if (type == m_pInteriorNetworks[i].GetNetworkType())
        {
            return &m_pInteriorNetworks[i];
        }
    }
    return 0;
}

bool AUnitBuilding::IsBuildingFull() const
{
    AUnitBuilding* linked = const_cast<AUnitBuilding*>(this)->GetLinkedBuilding();
    if (GetCommonBuildingComponent()->IsFull())
    {
        return true;
    }
    if (linked)
    {
        return linked->GetCommonBuildingComponent()->IsFull() ? true : false;
    }
    return false;
}

bool AUnitBuilding::IsBuildingComponentFull(AUnitComponent& component) const
{
    return component.IsFull() || IsBuildingFull();
}

Toshi::TVector2 AUnitBuilding::GetFootPrintCentre()
{
    Toshi::TVector3 position;
    m_pSteer->GetPosition(position);
    Toshi::TVector2 centre;
    centre.x = position.x + m_unkF8.x;
    centre.y = position.z + m_unkF8.y;
    return centre;
}

void AUnitBuilding::UpdateBuildingTemptations()
{
    if (m_iNumBuildingExits > 0)
    {
        AVisitorTemptation temptation;
        int count = GetNumComponents();
        for (int i = 0; i < count; i++)
        {
            GetComponent(i)->AffectTemptation(temptation);
        }
        bool changed = false;
        if (m_oTemptation.Set(temptation, changed))
        {
            for (int j = 0; j < m_iNumBuildingExits; j++)
            {
                ARoadPoint* roadPoint = m_pBuildingExits[j].GetRoadPoint();
                if (roadPoint)
                {
                    roadPoint->SafeDirtyTemptation();
                }
            }
        }
    }
}

void AUnitBuilding::RemoveAllUnitsFromBuilding(LeaveBuildingReason reason)
{
    Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> > units;
    m_pUnitManager->FindUnitsInBuilding(*this, units);
    for (Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >::Iterator it = units.Begin(); it != Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >::Iterator(units.End()); ++it)
    {
        if (!it->GetObject()->IsDying())
        {
            UnitExitBuilding(*it->GetObject(), reason);
        }
    }
    units.DeleteAll();
}

void AUnitBuilding::RemoveAllUnitsFromBuildingNetwork(LeaveBuildingReason reason, AInteriorNetworkNames::NetworkTypes type)
{
    Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> > units;
    m_pUnitManager->FindUnitsInBuilding(*this, units);
    for (Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >::Iterator it = units.Begin(); it != Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >::Iterator(units.End()); ++it)
    {
        if (!it->GetObject()->IsDying() && static_cast<ABuildingSteer&>(it->GetObject()->GetSteer()).GetNetworkType() == type)
        {
            UnitExitBuilding(*it->GetObject(), reason);
        }
    }
    units.DeleteAll();
}

void AUnitBuilding::RemoveAllUnitsFromBuildingExempt(LeaveBuildingReason reason, AInteriorNetworkNames::NetworkTypes type)
{
    Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> > units;
    m_pUnitManager->FindUnitsInBuilding(*this, units);
    for (Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >::Iterator it = units.Begin(); it != Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >::Iterator(units.End()); ++it)
    {
        if (!it->GetObject()->IsDying() && static_cast<ABuildingSteer&>(it->GetObject()->GetSteer()).GetNetworkType() != type)
        {
            UnitExitBuilding(*it->GetObject(), reason);
        }
    }
    units.DeleteAll();
}

bool AUnitBuilding::UnitEnterBuilding(AUnit& unit, ABuildingExit& buildingExit, AInteriorLink& link)
{
    ABuildingSteer* steer = new ABuildingSteer();
    if (!steer->Create(unit, unit.GetSimLOD(), *this, buildingExit, link))
    {
        return false;
    }
    unit.SwitchToSteering(steer);
    unit.UnitHasEnteredBuilding(*this);
    static_cast<ACommonBuildingComponent*>(GetComponent(0))->UnitEnteredBuilding(unit);
    if (unit.IsVisitor() == true)
    {
        AUnitBuilding* building = this;
        if (m_eBuildingType == 1)
        {
            AUnitBuilding* linked = GetLinkedBuilding();
            if (linked)
            {
                building = linked;
            }
        }
        const AVisComponent* component = static_cast<const AVisComponent*>(building->GetComponent(AVisComponent::m_sClass));
        AVisitorInterface& visitor = static_cast<AVisitorInterface&>(unit);
        if (component)
        {
            visitor.SetExpectedPayment(component->GetVisitorFee());
        }
        else
        {
            visitor.SetExpectedPayment(0);
        }
    }
    return true;
}

void AUnitBuilding::SetLightingNodeAux(Toshi::TLightingNode* node)
{
    AVisibleUnit::SetLightingNode(node);
    for (int i = 0; i < m_iNumBuildingAnimations; i++)
    {
        m_ppBuildingAnimations[i]->SetLightingNode(node);
    }
}
