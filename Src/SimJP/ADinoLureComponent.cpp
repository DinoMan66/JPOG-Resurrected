// ADinoLureComponent: the part of a lure that draws dinosaurs.
#include "AAccessorTable.h"
#include "ABaseAccessor.h"
#include "ADinoLureComponent.h"
#include "PPropertyValue.h"

extern int g_8c5720;
#include "TNewDelete.h"
#include "AParkManager.h"
#include "APlayerInfo.h"
#include "AParkTime.h"
#include "ABuildingParticles.h"
#include "ASoundManager.h"
#include "AUnitBuilding.h"
#include "ACommonBuildingComponent.h"
#include "ASteer.h"
#include "AApplication.h"
#include "ARootTask.h"

extern const char* g_83ef00;        // "LureGas_Carnivore"
extern const char* g_83ef04;        // "LureGas_Herbivore"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FACTORY_CONCRETE(ADinoLureComponent)

void ADinoLureComponent::PostDeserialiseLink()
{
}

void ADinoLureComponent::CanChangeDispenseState(bool& visible, bool& enabled)
{
    visible = enabled = !m_bDispensing;
}

void ADinoLureComponent::CanChangeGasState(bool& visible, bool& enabled)
{
    visible = m_iGasState == 0;
    enabled = m_iGasState == 1;
}

void ADinoLureComponent::CanChangeEmitState(bool& visible, bool& enabled)
{
    visible = enabled = true;
}

void ADinoLureComponent::GetGasState(PPropertyValue& value)
{
    value = m_iGasState;
}

void ADinoLureComponent::GetEmitState(PPropertyValue& value)
{
    value = m_iEmitState;
}

void ADinoLureComponent::GetMonthlyCost(PPropertyValue& value)
{
    value = g_8c5720;
}

void ADinoLureComponent::ModifyEmitState(const PPropertyValue& value)
{
    int state;
    if (value.GetInteger() > 0)
    {
        state = m_iEmitState + 1;
    }
    else
    {
        state = m_iEmitState - 1;
    }
    if (state >= 4)
    {
        state = 0;
    }
    if (state >= 0)
    {
        m_iEmitState = state;
    }
    else
    {
        m_iEmitState = 3;
    }
}

void ADinoLureComponent::ModifyGasState(const PPropertyValue& value)
{
    if (value.GetInteger() > 0)
    {
        if (m_iGasState == 1)
        {
            m_iGasState = 0;
            if (m_bDispensing == true)
            {
                TurnOffLure();
            }
        }
    }
    else if (m_iGasState == 0)
    {
        m_iGasState = 1;
        if (m_bDispensing == true)
        {
            TurnOffLure();
        }
    }
}

AAccessorTable* __stdcall ADinoLureComponent::StaticGetAccessorTable()
{
    return &sm_oAccessorTable;
}

ADinoLureComponent::ADinoLureComponent()
    : AUnitComponent(true)
{
    m_iEmitState = 3;
    m_iGasState = 0;
    m_bDispensing = false;
    m_uiLastMonthEmitted = 0;
    m_unk28 = 0.0f;
    m_unk2C = 0.0f;
    m_unk30 = 0;
    m_unk34 = 0;
}

ADinoLureComponent::~ADinoLureComponent()
{
}

AAccessorTable* ADinoLureComponent::GetAccessorTable()
{
    return &sm_oAccessorTable;
}

// The named properties that the dialogs read and change.
void __stdcall ADinoLureComponent::InitialiseStatic()
{
    sm_oAccessorTable.Initialise(0);
    sm_oAccessorTable.AddAccessor("EmitGasSpinner",
        static_cast<AAccessor::GetFunction>(&ADinoLureComponent::GetEmitState),
        0,
        static_cast<AAccessor::CanModifyFunction>(&ADinoLureComponent::CanChangeEmitState),
        static_cast<AAccessor::SetFunction>(&ADinoLureComponent::ModifyEmitState));
    sm_oAccessorTable.AddAccessor("GasTypeSpinner",
        static_cast<AAccessor::GetFunction>(&ADinoLureComponent::GetGasState),
        0,
        static_cast<AAccessor::CanModifyFunction>(&ADinoLureComponent::CanChangeGasState),
        static_cast<AAccessor::SetFunction>(&ADinoLureComponent::ModifyGasState));
    sm_oAccessorTable.AddAccessor("DispenseNow",
        0,
        0,
        static_cast<AAccessor::CanModifyFunction>(&ADinoLureComponent::CanChangeDispenseState),
        static_cast<AAccessor::SetFunction>(&ADinoLureComponent::ModifyDispenseState));
    sm_oAccessorTable.AddAccessor("MonthlyCost",
        static_cast<AAccessor::GetFunction>(&ADinoLureComponent::GetMonthlyCost));
}

void ADinoLureComponent::ModifyDispenseState(const PPropertyValue& value)
{
    EmitGas();
}

void ADinoLureComponent::Command_EmitGasNow()
{
    EmitGas();
}

void ADinoLureComponent::EmitGas()
{
    if (AParkManager::GetPlayerInfo()->m_iMoney < g_8c5720)
    {
        return;
    }
    FindParticleSystem();
    Toshi::TVector3 position = m_pOwner->m_pUnit->GetSteer().GetPosition();
    if (m_iGasState == 0)
    {
        if (m_unk30)
        {
            m_unk30->f4e3380(true);
        }
        if (m_unk34)
        {
            m_unk34->f4e3380(false);
        }
        m_pOwner->m_pUnit->SetLureType(static_cast<AUnit::LureType>(1));
    }
    else if (m_iGasState == 1)
    {
        if (m_unk30)
        {
            m_unk30->f4e3380(false);
        }
        if (m_unk34)
        {
            m_unk34->f4e3380(true);
        }
        m_pOwner->m_pUnit->SetLureType(static_cast<AUnit::LureType>(0));
    }
    else
    {
        m_pOwner->m_pUnit->SetLureType(static_cast<AUnit::LureType>(2));
    }
    AParkTime* parkTime = AParkManager::GetParkTime();
    m_uiLastMonthEmitted = parkTime->m_uiMonth;
    m_uiEmitYear = parkTime->m_uiYear;
    m_fDayLastEmitted = parkTime->GetTotalGameDays();
    int channel = g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound3D(0x2CA, position);
    if (channel != -1)
    {
        g_oTheApp.GetRootTask()->GetSoundSystem()->SetPitch(channel, 0.5f);
    }
    if (!m_bDispensing)
    {
        static_cast<AUnitBuilding*>(m_pOwner->m_pUnit)->GetCommonBuildingComponent()->HaveExpense(g_8c5720, static_cast<APlayerInfo::MoneyType>(5));
    }
    m_bDispensing = true;
}

void ADinoLureComponent::FindParticleSystem()
{
    m_unk34 = 0;
    m_unk30 = 0;
    Toshi::TNodeList<ABuildingParticlesNode>& particles = static_cast<AUnitBuilding*>(GetOwner())->GetBuildingParticles();
    for (Toshi::TNodeList<ABuildingParticlesNode>::Iterator it = particles.Begin(); it != Toshi::TNodeList<ABuildingParticlesNode>::Iterator(particles.End()); ++it)
    {
        if (it->m_oParticles.f4e5150() == 3)
        {
            if (it->m_oParticles.f4e5180()->CompareNoCase(g_83ef04, -1) == 0)
            {
                m_unk30 = &it->m_oParticles;
            }
            else if (it->m_oParticles.f4e5180()->CompareNoCase(g_83ef00, -1) == 0)
            {
                m_unk34 = &it->m_oParticles;
            }
        }
    }
}
