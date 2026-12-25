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
