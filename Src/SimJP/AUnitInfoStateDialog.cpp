// AUnitInfoState: the dialog of the selected unit.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AUnitInfoState.h"
#include "AUnitDialog.h"
#include "AUnit.h"
#include "AUnitOrder.h"
#include "ACameraManager.h"
#include "ACamera.h"
#include "AGUISystem.h"
#include "PGUIDialog.h"
#include "TNewDelete.h"

AUnitInfoState::AUnitInfoState(Toshi::TManagedPtr<AUnitProxy> unit)
    : ASelectState(unit)
{
    AUnitDialog* dialog = static_cast<AUnitDialog*>(unit->GetUnit()->GetDialog());
    if (dialog)
    {
        m_pActiveDialog = dialog;
        dialog->AttachUnit(unit);
    }
    else
    {
        m_pActiveDialog = 0;
        m_unk88 = Toshi::TWString((*unit->GetUnit()->GetScreenName()).GetString(0));
    }
}

AUnitInfoState::AUnitInfoState(Toshi::TManagedPtr<AUnitProxy> unit, const Toshi::TClass* dialogClass)
    : ASelectState(unit)
{
    AUnitDialog* dialog = static_cast<AUnitDialog*>(AGUISystem::GetGUISystem()->GetCachedGameDialog(dialogClass));
    m_pActiveDialog = dialog;
    dialog->AttachUnit(unit);
}

bool AUnitInfoState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    AUnit* unit = m_pSelectedUnit ? m_pSelectedUnit->GetUnit() : 0;
    if (!unit || !m_pActiveDialog)
    {
        return true;
    }
    unit->GetOrders();
    if (m_pActiveDialog->ProcessCommand(command, widget))
    {
        return true;
    }
    switch (command)
    {
    case 4:
        RemoveSelf();
        return true;
    case 0x2E:
    {
        const AUnitOrder* order = GetContextButtonOrder(static_cast<AGUIGameHUD::ContextButton>(2));
        if (order && order->is_allowed(unit))
        {
            order->execute(unit);
            return true;
        }
        return false;
    }
    case 0x2F:
    {
        const AUnitOrder* order = GetContextButtonOrder(static_cast<AGUIGameHUD::ContextButton>(3));
        if (order && order->is_allowed(unit))
        {
            order->execute(unit);
            return true;
        }
        return false;
    }
    case 0x2D:
    {
        const AUnitOrder* order = GetContextButtonOrder(static_cast<AGUIGameHUD::ContextButton>(1));
        if (order && order->is_allowed(unit))
        {
            order->execute(unit);
            return true;
        }
        return false;
    }
    case 0x30:
        return true;
    }
    return ASelectState::ProcessCommand(command, widget);
}

void AUnitInfoState::OnInsertion()
{
    ASelectState::OnInsertion();
    m_bAllowExit = false;
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    if (!m_pActiveDialog)
    {
        m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(m_oHUDState.GetHUD() | 0x80));
        guiSystem->SetFeatureNAMessage(m_unk88);
    }
    else
    {
        m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0x4414B));
    }
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(6), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                   static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    if (m_pSelectedUnit && m_pActiveDialog)
    {
        AGUISystem::GetGUISystem()->ActivateDialog(m_pActiveDialog, m_pActiveDialog->GetLocation());
        m_pActiveDialog->GetGUIDialog()->RequestFocus();
    }
}

void AUnitInfoState::OnActivate()
{
    ASelectState::OnActivate();
    PlayTransitionSound(6);
    if (m_pSelectedUnit && m_pActiveDialog)
    {
        m_pActiveDialog->GetGUIDialog()->RequestFocus();
        if (m_pActiveDialog->GetLocation() == 3)
        {
            ACameraManager::GetCameraManager()->GetActiveCamera()->SetProjectionCentre(0.25f, 0.5f, true);
        }
    }
}

void AUnitInfoState::OnDeactivate()
{
    PlayTransitionSound(2);
    ACameraManager::GetCameraManager()->GetActiveCamera()->SetProjectionCentre(0.5f, 0.5f, true);
    ASelectState::OnDeactivate();
}

void AUnitInfoState::UpdateSelection()
{
    if (!m_pSelectedUnit || !m_pSelectedUnit->GetUnit())
    {
        return;
    }
    if (m_pActiveDialog)
    {
        m_pActiveDialog->AttachUnit(m_pSelectedUnit);
    }
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                   static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    ClearContextButtonOrders();
    AUnit* unit = m_pSelectedUnit->GetUnit();
    if (unit)
    {
        SetContextButtonOrder(static_cast<AGUIGameHUD::ContextButton>(2), unit, static_cast<AUnitOrder::Type>(0x40));
        SetContextButtonOrder(static_cast<AGUIGameHUD::ContextButton>(3), unit, static_cast<AUnitOrder::Type>(0x42));
        SetContextButtonOrder(static_cast<AGUIGameHUD::ContextButton>(1), unit, static_cast<AUnitOrder::Type>(0x43));
    }
}
