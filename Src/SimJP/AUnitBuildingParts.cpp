// AUnitBuilding: creating and removing its parts.
#include "AUnitBuilding.h"
#include "AAnimatableObject.h"
#include "AApplication.h"
#include "ABuildingAnimation.h"
#include "ABuildingExit.h"
#include "AGameController.h"
#include "AInteriorPath.h"
#include "AParkEventSystem.h"
#include "AParkManager.h"
#include "AParticleSystem.h"
#include "ARoadPoint.h"
#include "ARootTask.h"
#include "ASafariPoint.h"
#include "ASteer.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitInfoState.h"
#include "AUnitManager.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

void AUnitBuilding::OnDestroy()
{
    AParkManager::GetParkEventSystem()->AddUnitEvent(149, m_oProxy);
    RemoveAllUnitsFromBuilding(static_cast<LeaveBuildingReason>(2));
    AUnitBuilding* linked = GetLinkedBuilding();
    if (linked && !linked->IsDying())
    {
        linked->RemoveAllUnitsFromBuilding(static_cast<LeaveBuildingReason>(2));
    }
    if (m_bHasTrees == true)
    {
        AParkManager::GetTreeManager()->RemoveBuildingTrees(m_oTrees);
        m_bHasTrees = false;
    }
    DeInitialise();
    AVisibleUnit::OnDestroy();
    if (linked && !linked->IsDying())
    {
        AUnitManager::GetUnitManager()->DestroyUnit(linked);
    }
}

bool AUnitBuilding::GetPathStartOrientation(AInteriorNetworkNames::NetworkTypes type, int index, Toshi::TVector3& position, Toshi::TVector3& facing)
{
    for (int i = 0; i < m_iNumBuildingExits; i++)
    {
        AInteriorLink* link = m_pBuildingExits[i].GetInteriorLinkForNetwork(*this, type, index);
        if (link)
        {
            AInteriorPath* path = link->f4e2ed0(*this);
            if (path)
            {
                path->GetPathStartPosition(*this, position, facing);
                return true;
            }
        }
    }
    return false;
}

void AUnitBuilding::FillAccessorCollection(AAccessorCollection& collection)
{
    AUnitBuilding* building = 0;
    if (m_eBuildingType == 1)
    {
        building = GetLinkedBuilding();
    }
    if (!building)
    {
        building = this;
    }
    if (building != this)
    {
        building->FillAccessorCollection(collection);
    }
    else
    {
        AVisibleUnit::FillAccessorCollection(collection);
    }
}

void AUnitBuilding::GetHelipadPosition(Toshi::TVector3& position, Toshi::TVector3& facing, int index) const
{
    if (index >= m_iNumHelipads)
    {
        m_pSteer->GetPosition(position);
        m_pSteer->GetFacingDir(facing);
    }
    else
    {
        position = m_pHelipads[index].m_oPosition;
        facing = m_pHelipads[index].m_oFacing;
    }
}

void AUnitBuilding::SetVisible(bool visible)
{
    if (visible == m_pAnimatableObject->IsVisible())
    {
        return;
    }
    SetRender(visible);
    AVisibleUnit::SetVisible(visible);
}

void AUnitBuilding::OnRenderChange(bool enabled)
{
    AVisibleUnit::OnRenderChange(enabled);
    for (int i = 0; i < m_iNumBuildingAnimations; i++)
    {
        m_ppBuildingAnimations[i]->OnRenderChange(enabled);
    }
}

void AUnitBuilding::AttachSafariPaths(FacingDirection direction)
{
    Toshi::TVector2 position;
    for (int i = 0; i < m_iNumBuildingExits; i++)
    {
        ABuildingExit& buildingExit = m_pBuildingExits[i];
        if (buildingExit.IsFlagSafariRest() == true)
        {
            DetermineRelativeRoadPosition(i, position, direction);
            m_oRestPoint = position;
        }
        else if (buildingExit.IsSafariRoadPoint())
        {
            DetermineRelativeRoadPosition(i, position, direction);
            ASafariPoint* point = static_cast<ASafariPoint*>(ASafariPoint::m_sClass.CreateObject());
            point->SetPos(position);
            point->BuildDecals();
            m_pBuildingExits[i].SetSafariPoint(this, point);
        }
    }
}

ARootState* AUnitBuilding::CreateJumpToUnitState()
{
    return new AUnitInfoState(m_oProxy);
}

void AUnitBuilding::DeInitialise()
{
    PlaceFootPrintUIFlags(false, static_cast<FacingDirection>(1));
    for (int i = 0; i < m_iNumBuildingExits; i++)
    {
        if (m_pBuildingExits[i].GetRoadPoint())
        {
            m_pBuildingExits[i].GetRoadPoint()->RemoveBuilding(*this);
        }
        if (m_pBuildingExits[i].GetSafariPoint())
        {
            m_pBuildingExits[i].GetSafariPoint()->Destroy();
        }
    }
    DestroyBuildingTrees();
    DenitialiseUnitSpecific();
    if (m_pParticles)
    {
        g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem()->StopParticles(m_pParticles);
        m_pParticles = 0;
    }
    m_iNumBuildingExits = 0;
}

void AUnitBuilding::CreateBuildingAnimations(const PProperties* properties)
{
    m_iNumBuildingAnimations = 0;
    AUnitFactoryUnitType::GetUnitAttribute(m_iNumBuildingAnimations, "NumBuildingAnimations", properties);
    if (m_iNumBuildingAnimations > 0)
    {
        m_ppBuildingAnimations = new ABuildingAnimation*[m_iNumBuildingAnimations];
        for (int i = 0; i < m_iNumBuildingAnimations; i++)
        {
            m_ppBuildingAnimations[i] = ABuildingAnimation::CreateBuildingAnimation(*this, i, AUnitFactoryUnitType::GetSubSection("Anim", i, properties));
        }
    }
}

void AUnitBuilding::DestroyBuildingTrees()
{
    g_oTheApp.GetRootTask()->GetAnimationSystem();
    ATreeManager::ATreeNode* node;
    while ((node = m_oTrees.RemoveTail()) != 0)
    {
        delete node;
    }
}

void AUnitBuilding::SendBuildingEvent(int event)
{
    AParkEventSystem* events = AParkManager::GetParkEventSystem();
    events->AddUnitEvent(149, m_oProxy);
    if (events->GetParkEventInfo(event)->m_unk24 == 0)
    {
        events->AddUnitEvent(event, m_oProxy);
    }
    else
    {
        const Toshi::TLString& screenName = m_pTypeInfo->m_oScreenName;
        PPropertyValue name(screenName);
        PPropertyValue number(GetUnitCountIdentifier());
        events->AddUnitEvent(event, m_oProxy, name, number);
    }
}
