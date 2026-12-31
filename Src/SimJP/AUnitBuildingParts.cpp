// AUnitBuilding: creating and removing its parts.
#include "AUnitBuilding.h"
#include "AAnimatableObject.h"
#include "AApplication.h"
#include "ABuildingAnimation.h"
#include "ABuildingExit.h"
#include "AGameController.h"
#include "AInteriorPath.h"
#include "ALocator.h"
#include "ALocatorSet.h"
#include "AParkEventSystem.h"
#include "AParkManager.h"
#include "AParticleSystem.h"
#include "ARoadPoint.h"
#include "ARootTask.h"
#include "ASafariPoint.h"
#include "ASteer.h"
#include "AUnitFactoryUnitType.h"
#include "ASimJPTerrain.h"
#include "PPropertyValue.h"
#include "TSystem.h"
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
    if (index >= m_aHelipads.Count())
    {
        m_pSteer->GetPosition(position);
        m_pSteer->GetFacingDir(facing);
    }
    else
    {
        position = m_aHelipads[index].m_oPosition;
        facing = m_aHelipads[index].m_oFacing;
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

// The unit file gives the footprint's obstruction as one value per cell, row by row as the building faces 0;
// the mask for another facing walks the same values turned to that facing. A footprint cell is half a UI cell.
ATerrainFootprintObstructionData* AUnitBuilding::LoadObstructionMask(FacingDirection facing)
{
    if (facing > 3)
    {
        return 0;
    }
    AUnitFactoryUnitType* type = m_pTypeInfo;
    if (type->m_abCalcFootprintData[facing])
    {
        return type->m_apFootprintData[facing];
    }
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TPCString key = pool->Get("ObstructionMask");
    Toshi::TPCString section = pool->Get("Building");
    const PPropertyValue* value = m_pTypeInfo->GetUnitAttribute(key, section);
    PPropertyValueArray* values;
    if (value && (values = value->GetArray()) != 0)
    {
        ATerrainFootprintObstructionData* mask = static_cast<ATerrainFootprintObstructionData*>(tmalloc(sizeof(ATerrainFootprintObstructionData), 0, -1));
        m_pTypeInfo->m_apFootprintData[facing] = mask;
        m_pTypeInfo->m_abCalcFootprintData[facing] = true;
        bool* cells = &mask->m_aabObstructed[0][0];
        for (int cell = 0; cell < 16 * 16; cell++)
        {
            cells[cell] = false;
        }
        int startX = 0;
        int startY = 0;
        int columnStepX = 0;
        int columnStepY = 0;
        int rowStepX = 0;
        int rowStepY = 0;
        int rows = 0;
        int columns = 0;
        if (facing == 2)
        {
            columns = m_iUIFootPrintX * 2;
            startX = m_iUIFootPrintX * 2 - 1;
            startY = 0;
            columnStepX = -1;
            columnStepY = 0;
            rowStepX = 0;
            rowStepY = 1;
            rows = m_iUIFootPrintY * 2;
        }
        else if (facing == 1)
        {
            startX = 0;
            startY = 0;
            columnStepX = 0;
            columnStepY = 1;
            rowStepX = 1;
            rowStepY = 0;
            rows = m_iUIFootPrintX * 2;
            columns = m_iUIFootPrintY * 2;
        }
        else if (facing == 0)
        {
            rows = m_iUIFootPrintY * 2;
            startX = 0;
            startY = m_iUIFootPrintY * 2 - 1;
            columnStepX = 1;
            columnStepY = 0;
            rowStepX = 0;
            rowStepY = -1;
            columns = m_iUIFootPrintX * 2;
        }
        else if (facing == 3)
        {
            rows = m_iUIFootPrintX * 2;
            columns = m_iUIFootPrintY * 2;
            startX = m_iUIFootPrintX * 2 - 1;
            startY = m_iUIFootPrintY * 2 - 1;
            columnStepX = 0;
            rowStepX = -1;
            columnStepY = -1;
            rowStepY = 0;
        }
        int index = 0;
        for (int row = 0; row < rows; row++)
        {
            int x = startX;
            int y = startY;
            startX += rowStepX;
            startY += rowStepY;
            for (int column = 0; column < columns; column++)
            {
                if ((*values)[index].GetInteger())
                {
                    mask->m_aabObstructed[x][y] = true;
                }
                x += columnStepX;
                index++;
                y += columnStepY;
            }
        }
        return mask;
    }
    type->m_apFootprintData[facing] = 0;
    type->m_abCalcFootprintData[facing] = true;
    return 0;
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
    if (events->GetParkEventInfo(event)->m_aParams.Count() == 0)
    {
        events->AddUnitEvent(event, m_oProxy);
    }
    else
    {
        const Toshi::TLString& screenName = m_pTypeInfo->GetScreenName();
        PPropertyValue name(screenName);
        PPropertyValue number(GetUnitCountIdentifier());
        events->AddUnitEvent(event, m_oProxy, name, number);
    }
}

// The locators of the model give the places where a helicopter lands. The arguments are not used
void AUnitBuilding::UpdateHelipadList(const Toshi::TVector3&, const Toshi::TVector3&)
{
    m_aHelipads.Clear();
    int numHelipads;
    for (numHelipads = 0; numHelipads < 2; numHelipads++)
    {
        if (m_aiHelipadLocators[numHelipads] == -1)
        {
            break;
        }
    }
    if (numHelipads == 0)
    {
        return;
    }
    ALocatorSet* locators = GetAnimatableObject()->GetLocatorSet();
    for (int i = 0; i < numHelipads; i++)
    {
        ALocator* locator = locators->GetLocator(m_aiHelipadLocators[i]);
        HelipadPosition helipad;
        locator->GetTranslate(helipad.m_oPosition);
        locator->GetForwardX(helipad.m_oFacing);
        m_aHelipads.Add(helipad);
    }
}
