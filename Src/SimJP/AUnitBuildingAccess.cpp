// AUnitBuilding: what the building's dialog reads and sets, and leaving the building.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AUnitBuilding.h"
#include "AAnimatableObject.h"
#include "AApplication.h"
#include "ACommonBuildingComponent.h"
#include "AFollowState.h"
#include "AGameDialog.h"
#include "AGUISystem.h"
#include "ARoadPoint.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "AStateClasses.h"
#include "ASteer.h"
#include "AUnitAestheticBoostEffect.h"
#include "AUnitFactoryUnitType.h"
#include "ABuildingParticles.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TSystem.h"
#include "ASaveData.h"
#include "AUnitManager.h"
#include "ABuildingAnimation.h"

extern AApplication g_oTheApp;

// A unit that is thrown out of the building (reasons 2 and 3) is put on the road first.
void AUnitBuilding::UnitExitBuilding(AUnit& unit, AUnit::LeaveBuildingReason reason)
{
    if (IsDying())
    {
        return;
    }
    AUnitBuilding* building = this;             // the unit may come out of the linked building
    bool isDying = unit.IsDying();
    if (reason == 2 || reason == 3)
    {
        if (unit.IsVisitor() && !isDying)
        {
            ARoadPoint* roadPoint = building->GetRandomRoadPoint();
            if (roadPoint == 0)
            {
                AUnitBuilding* linkedBuilding = building->GetLinkedBuilding();
                if (linkedBuilding != 0)
                {
                    roadPoint = linkedBuilding->GetFirstRoadPoint();
                    building = linkedBuilding;
                }
            }
            if (roadPoint != 0)
            {
                Toshi::TVector3 position((float)roadPoint->m_oPosition.m_sX, 0.0f, (float)roadPoint->m_oPosition.m_sY);
                unit.GetSteer().SetPosition(position);
            }
        }
        if (!isDying && unit.IsA(AVisibleUnit::m_sClass))
        {
            AAnimatableObject* animatableObject = static_cast<AVisibleUnit&>(unit).GetAnimatableObject();
            animatableObject->StopAllUserAnimationsInstant(false);
            animatableObject->SetAutoBlend(true);
        }
    }
    if (!isDying)
    {
        unit.UnitHasExitedBuilding(*building, reason);
    }
    building->GetCommonBuildingComponent()->UnitExitedBuilding(unit);
}

// The second building of a linked pair shows the dialog of the first.
AGameDialog* AUnitBuilding::GetDialog() const
{
    const AUnitBuilding* building = this;
    if (m_eBuildingType == 1)
    {
        const AUnitBuilding* linkedBuilding = const_cast<AUnitBuilding*>(this)->GetLinkedBuilding();
        if (linkedBuilding != 0)
        {
            building = linkedBuilding;
        }
    }
    if (this != building)
    {
        return building->GetDialog();
    }

    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    Toshi::TPCString dialogName;
    const Toshi::TClass* dialogClass = 0;
    if (m_pTypeInfo->GetUnitAttribute(dialogName, "GUIDialog", "Unit") == true)
    {
        dialogClass = Toshi::TClass::Find(dialogName->GetString(0), &AGameDialog::m_sClass);
    }
    AGameDialog* dialog;
    if (dialogClass != 0)
    {
        dialog = guiSystem->GetCachedGameDialog(dialogClass);
    }
    else
    {
        dialog = guiSystem->GetCachedBuildingDialog(m_pTypeInfo);
    }
    return dialog;
}

void AUnitBuilding::SetAestheticEffectActive(const PPropertyValue& value)
{
    if (m_pAestheticBoostEffect != 0)
    {
        bool active = value.GetBoolean();
        m_pAestheticBoostEffect->SetActive(active);
        for (Toshi::TNodeList<ABuildingParticlesNode>::Iterator it = m_oBuildingParticles.Begin(); it != Toshi::TNodeList<ABuildingParticlesNode>::Iterator(m_oBuildingParticles.End()); ++it)
        {
            it->m_oParticles.f4e3380(active);
        }
        ASoundManager::GetInstance()->PlayVoice(static_cast<ASoundManager::VOICE>(5), static_cast<ASoundManager::VOICETYPE>(6));
    }
}

// Selects the other building of a linked pair.
void AUnitBuilding::JumpToLinkedBuilding(const PPropertyValue& value)
{
    AUnitBuilding* linkedBuilding = static_cast<AUnitBuilding*>(AUnit::GetUnitFromProxy(m_oLinkedBuilding));
    if (linkedBuilding != 0 && this != linkedBuilding)
    {
        ARootState& state = g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState();
        if (state.IsA(AFollowState::m_sClass))
        {
            AFollowState& followState = static_cast<AFollowState&>(state);
            AUnit* selectedUnit = followState.GetSelectedUnit();
            if (this == selectedUnit)
            {
                followState.SetSelectedUnit(linkedBuilding);
            }
            else if (linkedBuilding == selectedUnit)
            {
                followState.SetSelectedUnit(this);
            }
        }
    }
}

void AUnitBuilding::TriggerDamagedStopWorkingPopup()
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    AMessagePopupState* popup = new AMessagePopupState(locale->Get(0x105F), locale->Get(0x1060), true,
                                                       static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                       static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                       false, 60.0f);
    ARootStateController::GetRootStateController()->GetCurrentGameState().TransferControl(popup);
}

void AUnitBuilding::Imp_UpdateAesthetics(float deltaTime)
{
    AVisibleUnit::Imp_UpdateAesthetics(deltaTime);
    for (Toshi::TNodeList<ABuildingParticlesNode>::Iterator it = m_oBuildingParticles.Begin(); it != Toshi::TNodeList<ABuildingParticlesNode>::Iterator(m_oBuildingParticles.End()); ++it)
    {
        it->m_oParticles.f4e3090(deltaTime);
    }
}

// The name of the type and the number of the building.
Toshi::TLString AUnitBuilding::Imp_GetScreenName() const
{
    PPropertyValue value;
    Toshi::TWString name;
    name.Format(L"%s %i", m_pTypeInfo->GetScreenName()->GetString(0), const_cast<AUnitBuilding*>(this)->GetUnitCountIdentifier());
    return Toshi::TSystem::GetLocale()->GetTemporary(name);
}

void AUnitBuilding::GetBuildingHeading(PPropertyValue& value)
{
    value.SetTLString(GetScreenName());
}

void AUnitBuilding::GetAestheticEffectMonthlyCost(PPropertyValue& value)
{
    value = m_pAestheticBoostEffect == 0 ? 0.0f : m_pAestheticBoostEffect->GetMonthlyCost();
}

void AUnitBuilding::GetAestheticEffectActive(PPropertyValue& value)
{
    value = m_pAestheticBoostEffect == 0 ? false : m_pAestheticBoostEffect->IsActive();
}

bool AUnitBuilding::Serialise(ASaveData& data)
{
    AVisibleUnit::Serialise(data);
    data.PutValue("Pos", GetSteer().GetPosition());
    data.PutValue("Dir", GetSteer().GetFacingDir());
    data.PutValue("BuildingClosed", m_bClosed);
    data.PutValue("UpdateTempTime", m_fUpdateTempTime);
    data.PutValue("OverrideStatus", static_cast<unsigned char>(m_ucOverrideFlags));
    data.PutValue("AestheticEffectOn", m_pAestheticBoostEffect == 0 ? false : m_pAestheticBoostEffect->IsActive());
    AUnitManager::GetUnitManager()->SerialiseUnitProxy(data, m_oLinkedBuilding);
    for (int i = 0; i < m_iNumInteriorNetworks; i++)
    {
        data.StartSubSection("InteriorNetwork");
        GetInteriorNetworkForIndex(i).Serialise(data);
        data.EndSubSection("InteriorNetwork");
    }
    for (int animation = 0; animation < m_iNumBuildingAnimations; animation++)
    {
        ABuildingAnimation& buildingAnimation = GetBuildingAnimation(animation);
        if (buildingAnimation.DoesSerialise())
        {
            data.f4c97c0(&buildingAnimation);
        }
    }
    SerialiseComponents(data);
    return true;
}
