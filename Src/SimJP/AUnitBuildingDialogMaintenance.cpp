// AUnitBuildingDialog: a dialog about a building.
#include "ADialogClasses.h"
#include "AUnitBuilding.h"
#include "ACommonBuildingComponent.h"
#include "AUnitStaticData.h"
#include "AParkManager.h"
#include "APlayerInfo.h"

AUnitBuildingDialog::AUnitBuildingDialog(const char* name)
    : AUnitDialog(name, static_cast<AGUISystem::DialogLocation>(2))
{
    m_bUnk6D = false;
    m_bUnk6C = false;
    m_unk70 = 0;
}

AUnitBuildingDialog::AUnitBuildingDialog(AUnitFactoryUnitType* unitType)
    : AUnitDialog(unitType, static_cast<AGUISystem::DialogLocation>(2))
{
    m_bUnk6D = false;
    m_bUnk6C = false;
    m_unk70 = 0;
}

AUnitBuildingDialog::~AUnitBuildingDialog()
{
}

bool AUnitBuildingDialog::OnUpdate(float deltaTime)
{
    if (!m_bUnk6C)
    {
        m_bUnk6C = true;
        ShowMaintenancePopup(true);
    }
    return AUnitDialog::OnUpdate(deltaTime);
}

void AUnitBuildingDialog::AttachUnit(Toshi::TManagedPtr<AUnitProxy> unit)
{
    if (unit != m_pAttachedUnit)
    {
        AUnitDialog::AttachUnit(unit);
        if (m_bUnk6D)
        {
            m_bUnk6C = true;
        }
        else
        {
            m_bUnk6C = false;
        }
    }
    m_bUnk6D = false;
}

bool AUnitBuildingDialog::Create()
{
    m_oFields.InsertTail(new ADialogLabelField("Heading"));
    return AUnitDialog::Create();
}

void AUnitBuildingDialog::GetBuildingHealth(AUnitBuilding* building, int& health, int& maximum)
{
    health = building->GetCommonBuildingComponent()->m_iHealth;
    maximum = building->GetCommonBuildingComponent()->GetMaxHealth();
    building = building->GetLinkedBuilding();
    if (building)
    {
        health += building->GetCommonBuildingComponent()->m_iHealth;
        maximum += building->GetCommonBuildingComponent()->GetMaxHealth();
    }
}

bool __stdcall AUnitBuildingDialog::OnMaintenancePopupResponse(AUnitBuildingDialog* dialog, AMessagePopupState* state, AMessagePopupState::ResponseEvent* event)
{
    if (event->m_eCommand == 0x12)
    {
        AParkManager::GetPlayerInfo()->HaveCost(dialog->m_unk70, static_cast<APlayerInfo::MoneyType>(5));
        dialog->m_unk70 = 0;
        AUnit* unit = AUnit::GetUnitFromProxy(dialog->m_pAttachedUnit);
        if (unit && unit->IsBuilding())
        {
            AUnitBuilding* building = static_cast<AUnitBuilding*>(unit);
            building->GetCommonBuildingComponent()->SetToFullHealth();
            AUnitBuilding* linked = building->GetLinkedBuilding();
            if (linked)
            {
                linked->GetCommonBuildingComponent()->SetToFullHealth();
            }
        }
    }
    return false;
}
