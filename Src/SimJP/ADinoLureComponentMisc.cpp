// ADinoLureComponent: the date the lure was built.
#include "ADinoLureComponent.h"
#include "AParkManager.h"
#include "AParkTime.h"
#include "AUnit.h"
#include "ABuildingParticles.h"

void ADinoLureComponent::OnPostCreate()
{
    m_uiLastMonthEmitted = AParkManager::GetParkTime()->m_uiMonth;
    m_uiEmitYear = AParkManager::GetParkTime()->m_uiYear;
    FindParticleSystem();
}

void ADinoLureComponent::Initialise(AUnit& unit, const PProperties* properties)
{
    AUnitComponent::Initialise(unit, properties);
    m_pOwner->m_pUnit->SetLureType(static_cast<AUnit::LureType>(2));
}

void ADinoLureComponent::TurnOffLure()
{
    FindParticleSystem();
    m_pOwner->m_pUnit->SetLureType(static_cast<AUnit::LureType>(2));
    if (m_unk30)
    {
        m_unk30->f4e3380(false);
    }
    if (m_unk34)
    {
        m_unk34->f4e3380(false);
    }
    m_bDispensing = false;
}

// The gas can be released once a month
void ADinoLureComponent::Command_EmitGas()
{
    unsigned int month = AParkManager::GetParkTime()->m_uiMonth;
    if (CheckMonth(m_uiLastMonthEmitted, month, 1, month) == true)
    {
        EmitGas();
    }
}
