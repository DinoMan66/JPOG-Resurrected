// AUnitBuilding: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "AUnitBuilding.h"
#include "ABuildingAnimation.h"
#include "ABuildingParticles.h"

AUnitBuilding* AUnitBuilding::GetMasterBuilding()
{
    if (m_eBuildingType == 1)
    {
        AUnitBuilding* linked = GetLinkedBuilding();
        if (linked)
        {
            return linked;
        }
    }
    return this;
}

AUnitBuilding::AUnitBuilding()
    : m_pBuildingExits(0),
      m_iNumBuildingExits(0),
      m_pInteriorNetworks(0),
      m_iNumInteriorNetworks(0),
      m_ppBuildingAnimations(0),
      m_iNumBuildingAnimations(0),
      m_oHalfFootPrint(Toshi::TVector2::VEC_ZERO),
      m_iUIFootPrintX(0),
      m_iUIFootPrintY(0),
      m_eBuildingType(static_cast<BuildingType>(0)),
      m_bHasTrees(false),
      m_pParticles(0),
      m_uiUnitCountIdentifier(0),
      m_bClosed(false),
      m_bOnFence(false),
      m_bDeserialising(false),
      m_fUpdateTempTime(0.0f),
      m_pAestheticBoostEffect(0),
      m_unkF8(Toshi::TVector2::VEC_ZERO),
      m_ucOverrideFlags(0),
      m_bVisitorsAllowed(false),
      m_aHelipads(10)
{
    SetAutoSerialiseComponents(false);
    m_aiHelipadLocators[0] = -1;
    m_aiHelipadLocators[1] = -1;
}

AUnitBuilding::~AUnitBuilding()
{
    if (m_pBuildingExits)
    {
        delete[] m_pBuildingExits;
    }
    if (m_pInteriorNetworks)
    {
        delete[] m_pInteriorNetworks;
    }
    if (m_ppBuildingAnimations)
    {
        for (int i = 0; i < m_iNumBuildingAnimations; i++)
        {
            if (m_ppBuildingAnimations[i])
            {
                delete m_ppBuildingAnimations[i];
            }
        }
        delete[] m_ppBuildingAnimations;
    }
    if (m_pAestheticBoostEffect)
    {
        delete m_pAestheticBoostEffect;
    }
    m_oBuildingParticles.DeleteAll();
}
