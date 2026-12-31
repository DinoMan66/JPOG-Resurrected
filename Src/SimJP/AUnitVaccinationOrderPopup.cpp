// AUnitVaccinationOrderPopup: the popup to order a vaccination.
// The original calls the string destructors of this file out of line
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADiseaseManager.h"
#include "AUnitVaccinationOrderPopup.h"
#include "PGUIDialog.h"
#include "TSystem.h"
#include "TLString.h"
#include "TNewDelete.h"
#include "AParkManager.h"
#include "ASoundManager.h"
#include "ARootStateController.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AUnitManager.h"
#include "AUnitDinosaur.h"
#include "AStateClasses.h"

extern AApplication g_oTheApp;
extern const int g_d0e564[7];     // the texts of the disease names

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitVaccinationOrderPopup)

bool AUnitVaccinationOrderPopup::OnScreenFocusChange(Toshi::TGUIScreen* screen, Toshi::TGUIFocusChangeEvent* event)
{
    return true;
}

AUnitVaccinationOrderPopup::_AVaccineInfo& AUnitVaccinationOrderPopup::GetVaccineInfoAt(int index)
{
    return m_aVaccineInfos[index];
}

bool __stdcall AUnitVaccinationOrderPopup::OnVaccinateButtonEvent(AUnitVaccinationOrderPopup* self, PGUIButton* sender, Toshi::TGUIActionEvent* event)
{
    return self->OnVaccinateButtonEvent(sender, event);
}

bool __stdcall AUnitVaccinationOrderPopup::OnActionEvent(AUnitVaccinationOrderPopup* self, PGUIButton* sender, Toshi::TGUIActionEvent* event)
{
    return self->OnActionEvent(sender, event);
}

void AUnitVaccinationOrderPopup::VaccinateUnit(AUnit* unit)
{
    AddVaccinateTarget(unit, false);
    if (!AParkManager::GetParkManager()->GetRangerControllerList()->IsBadWeather())
    {
        g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0x259);
    }
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().RemoveSelf();
}

void AUnitVaccinationOrderPopup::VaccinateSpecies(AUnitFactoryUnitType* species)
{
    Toshi::TNodeList<AUnitProxyNode>& dinosaurs = AUnitManager::GetUnitManager()->m_aTypeLookupLists[0];
    for (Toshi::TNodeList<AUnitProxyNode>::Iterator it = dinosaurs.Begin(); it != Toshi::TNodeList<AUnitProxyNode>::Iterator(dinosaurs.End()); ++it)
    {
        AUnitDinosaur* dinosaur = static_cast<AUnitDinosaur*>(AUnit::GetUnitFromProxy(it->m_oProxy));
        if (dinosaur && !dinosaur->IsUnitDead() && dinosaur->m_pTypeInfo == species && !dinosaur->IsVaccinated(m_eSelectedDisease))
        {
            AddVaccinateTarget(dinosaur, true);
        }
    }
    if (!AParkManager::GetParkManager()->GetRangerControllerList()->IsBadWeather())
    {
        g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0x259);
    }
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().RemoveSelf();
}

bool AUnitVaccinationOrderPopup::OnActivate()
{
    AUnitDialog::OnActivate();
    UpdateAvailableVaccines();
    for (int i = 0; i < 6; i++)
    {
        m_apVaccineButtons[i]->SetState(0x40, static_cast<unsigned int>(0));
    }
    SelectRow(-1);
    if (m_iNumVaccines > 0)
    {
        SelectRow(0);
        GetGUIDialog()->SetDefaultFocus(m_apVaccineButtons[m_iSelectedRow]);
    }
    UpdateVaccineList();
    return true;
}

bool AUnitVaccinationOrderPopup::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    if (command != 0x1B && command != 0x1C)
    {
        if (command == 0x60)
        {
            if (EnableSpeciesButton())
            {
                HandleVaccinateSpeciesCommand();
            }
            else
            {
                g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0xB);
            }
        }
        else if (command == 0x5F)
        {
            if (EnableUnitButton())
            {
                HandleVaccinateUnitCommand();
            }
            else
            {
                g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0xB);
            }
        }
        else
        {
            return AUnitDialog::ProcessCommand(command, widget);
        }
    }
    return true;
}

bool AUnitVaccinationOrderPopup::OnActionEvent(PGUIButton* button, Toshi::TGUIActionEvent* event)
{
    if (button == m_pVaccinateUnitButton)
    {
        HandleVaccinateUnitCommand();
    }
    else if (button == m_pVaccinateSpeciesButton)
    {
        HandleVaccinateSpeciesCommand();
    }
    else if (button == m_pCloseButton)
    {
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().RemoveSelf();
    }
    return true;
}

bool AUnitVaccinationOrderPopup::OnVaccinateButtonEvent(PGUIButton* button, Toshi::TGUIActionEvent* event)
{
    for (int i = 0; i < 6; i++)
    {
        if (button == m_apVaccineButtons[i])
        {
            SelectRow(i);
            UpdateVaccineList();
            break;
        }
    }
    return true;
}

void AUnitVaccinationOrderPopup::SetHasDisease(int row, bool hasDisease, bool force)
{
    if (row < 6)
    {
        m_apVaccineButtons[row]->SetParameter(m_iIconParameter, hasDisease ? m_pDiseaseIcon : m_pNoDiseaseIcon);
    }
}

void AUnitVaccinationOrderPopup::SetVaccineButtonName(int row, DISEASE_TYPES disease, bool visible)
{
    if (row < 6)
    {
        if (!visible || disease == 0)
        {
            m_apVaccineButtons[row]->SetVisible(false);
            return;
        }
        m_apVaccineButtons[row]->SetParameter(1, Toshi::TSystem::GetLocale()->Get(g_d0e564[disease]));
        m_apVaccineButtons[row]->SetVisible(true);
    }
}

void AUnitVaccinationOrderPopup::GetSpeciesNum(int& numUnvaccinated, int& numUnits, DISEASE_TYPES disease)
{
    AUnit* attachedUnit = GetAttachedUnit();
    numUnvaccinated = 0;
    numUnits = 0;
    if (attachedUnit)
    {
        AUnitFactoryUnitType* species = attachedUnit->GetTypeInfo();
        Toshi::TNodeList<AUnitProxyNode>& dinosaurs = AUnitManager::GetUnitManager()->m_aTypeLookupLists[0];
        for (Toshi::TNodeList<AUnitProxyNode>::Iterator it = dinosaurs.Begin(); it != Toshi::TNodeList<AUnitProxyNode>::Iterator(dinosaurs.End()); ++it)
        {
            AUnit* unit = AUnit::GetUnitFromProxy(it->m_oProxy);
            if (unit && !unit->IsUnitDead() && unit->GetTypeInfo() == species && disease != 0)
            {
                numUnits++;
                if (!static_cast<AUnitDinosaur*>(unit)->IsVaccinated(disease))
                {
                    numUnvaccinated++;
                }
            }
        }
    }
}

void AUnitVaccinationOrderPopup::SelectRow(int row)
{
    if (row != -1)
    {
        if (m_iSelectedRow != -1)
        {
            m_apVaccineButtons[m_iSelectedRow]->SetState(0x40u, 0u);
        }
        m_iSelectedRow = row;
        m_eSelectedDisease = m_aVaccineInfos[row].m_eDisease;
        m_apVaccineButtons[row]->RequestFocus();
        m_apVaccineButtons[m_iSelectedRow]->SetState(0x40u, 0x40u);
        m_fVaccineCost = g_d0e3d4[m_eSelectedDisease].m_fCost;
        GetSpeciesNum(m_iNumUnvaccinated, m_iNumUnits, m_eSelectedDisease);
        m_pVaccinateUnitButton->SetEnabled(EnableUnitButton());
        m_pVaccinateSpeciesButton->SetEnabled(EnableSpeciesButton());
    }
    else
    {
        if (m_iSelectedRow != -1)
        {
            m_apVaccineButtons[m_iSelectedRow]->SetState(0x40u, 0u);
        }
        m_pCloseButton->RequestFocus();
        m_pVaccinateUnitButton->SetState(1u, 0u);
        m_pVaccinateSpeciesButton->SetState(1u, 0u);
        m_iSelectedRow = -1;
        m_eSelectedDisease = static_cast<DISEASE_TYPES>(0);
        m_fVaccineCost = 0.0f;
        m_iNumUnits = 0;
        m_iNumUnvaccinated = 0;
    }
}
