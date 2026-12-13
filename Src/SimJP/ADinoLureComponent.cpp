// ADinoLureComponent: the part of a lure that draws dinosaurs.
#include "ADinoLureComponent.h"
#include "PPropertyValue.h"

extern int g_8c5720;
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ADinoLureComponent)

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
    if (state < 0)
    {
        m_iEmitState = 3;
    }
    else
    {
        m_iEmitState = state;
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
