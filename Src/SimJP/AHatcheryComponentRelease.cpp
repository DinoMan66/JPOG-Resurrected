// AHatcheryComponent: the release of the dinosaurs and the animations of the building.
#include "AHatcheryComponent.h"
#include "ADNAManager.h"
#include "ADinoList.h"
#include "ADoorAnimation.h"
#include "AComponentClasses.h"
#include "AParkManager.h"
#include "AUnitBuilding.h"
#include "TNewDelete.h"
#include "TSystem.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "ASteer.h"
#include "ATreeManager.h"
#include "AUnitDinosaur.h"

extern AApplication g_oTheApp;

AHatcheryComponent::~AHatcheryComponent()
{
    RefundDinoCost(m_iDinoCostPaid);
    m_iDinoCostPaid = 0;
    delete[] m_aDinoPopLists;
}

void AHatcheryComponent::ReleaseDinosaurBatch()
{
    Toshi::TSystem::GetLocale();
    if (m_iNumberDemanded != -1)
    {
        m_iNumberDemanded--;
    }
    m_fLastAuxPlayTime = AParkManager::GetParkTime()->GetTotalParkTime();
    ResetDinoTime(false);
    if (!m_bDinoPopControlEnabled)
    {
        m_iBatchLeft = 1;
    }
    else
    {
        m_iBatchLeft = NumPopControlDinosRequired(m_iCurrentDinoType);
    }
    if (m_iBatchLeft != 0)
    {
        ReleaseDinosaur();
    }
}

void AHatcheryComponent::ForceOpenDoors(bool open, const ADinoInfo* dinoInfo)
{
    switch (dinoInfo->GetDinoClass())
    {
    case 1:
    case 3:
        if (m_iTopGrateAnimation != -1)
        {
            ADoorAnimation& topGrate = static_cast<ADoorAnimation&>(static_cast<AUnitBuilding*>(m_pOwner->m_pUnit)->GetBuildingAnimation(m_iTopGrateAnimation));
            if (open)
            {
                topGrate.RequestDoorOpen();
            }
            else
            {
                topGrate.StopRequestingDoorOpen();
            }
        }
        break;
    }
    if (m_iMainDoorAnimation != -1)
    {
        ADoorAnimation& mainDoor = static_cast<ADoorAnimation&>(static_cast<AUnitBuilding*>(m_pOwner->m_pUnit)->GetBuildingAnimation(m_iMainDoorAnimation));
        if (open)
        {
            mainDoor.RequestDoorOpen();
        }
        else
        {
            mainDoor.StopRequestingDoorOpen();
        }
    }
}

void AHatcheryComponent::InitNextPopControlDino()
{
    for (int i = 0; i < m_iNumDinoTypes; i++)
    {
        if (IsValidDinoType(i) && NumPopControlDinosRequired(i) > 0)
        {
            m_iCurrentDinoType = i;
            m_eCurrentDinoClass = AParkManager::GetDNAManager()->GetDinoList()->GetDinoInfo(i)->GetDinoClass();
            m_iNumberDemanded = 1;
            ResetDinoTime(false);
            return;
        }
    }
}

void AHatcheryComponent::ResetDinoPopLists()
{
    for (int i = 0; i < m_iNumDinoTypes; i++)
    {
        m_aDinoPopLists[i].Clear();
    }
}

// Takes the dinosaurs that are gone or dead out of the lists
void AHatcheryComponent::UpdateDinoPopList()
{
    for (int type = 0; type < m_iNumDinoTypes; type++)
    {
        Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >& dinosaurs = m_aDinoPopLists[type];
        for (Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >::Iterator it(dinosaurs); it != -1; ++it)
        {
            bool remove = true;
            AUnitProxy* proxy = (*it).Get();
            if (proxy && proxy->m_pUnit && !proxy->m_pUnit->IsUnitDead())
            {
                remove = false;
            }
            if (remove)
            {
                if (dinosaurs.Count() == 1)
                {
                    dinosaurs.Clear();
                }
                else
                {
                    *it = dinosaurs[dinosaurs.Count() - 1];
                    dinosaurs[dinosaurs.Count() - 1] = 0;
                    dinosaurs.Pop();
                }
            }
        }
    }
}

// A helicopter lands or takes off: the trees around the hatchery move
void AHatcheryComponent::UnitEnteredPath(AUnit& unit, int path)
{
    if (path == 0)
    {
        Toshi::TVector3 position;
        m_pOwner->m_pUnit->GetSteer().GetPosition(position);
        unsigned int x = static_cast<unsigned int>(position.x);
        unsigned int z = static_cast<unsigned int>(position.z);
        AParkManager::GetTreeManager()->ApplyAnimation(x, z, static_cast<ATreeManager::TREEANIMATIONTYPE>(3), 3.0f, m_pOwner->m_pUnit->GetSteer().GetPosition(),
                                    m_pOwner->m_pUnit->GetSteer().GetFacingDir(), 3.0f);
    }
}

void AHatcheryComponent::UnitExitedPath(AUnit& unit, int path)
{
    if (path == 0)
    {
        ForceOpenDoors(false, static_cast<AUnitDinosaur&>(unit).GetDinoInfo());
    }
    else if (path == 1)
    {
        const ADinoInfo* dinoInfo = GetCurrentDinoInfo();
        if (dinoInfo && m_iNumberDemanded)
        {
            Toshi::TVector3 position;
            m_pOwner->m_pUnit->GetSteer().GetPosition(position);
            unsigned int x = static_cast<unsigned int>(position.x);
            unsigned int z = static_cast<unsigned int>(position.z);
            AParkManager::GetTreeManager()->ApplyAnimation(
                x, z, static_cast<ATreeManager::TREEANIMATIONTYPE>(3), 100.0f, m_pOwner->m_pUnit->GetSteer().GetPosition(),
                m_pOwner->m_pUnit->GetSteer().GetFacingDir(), 9.0f);
            int sound;
            switch (dinoInfo->GetFoodGroup())
            {
            case 1:
                sound = 40;
                break;
            default:
                sound = 92;
                break;
            }
            g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound3D(sound, position);
        }
    }
}
