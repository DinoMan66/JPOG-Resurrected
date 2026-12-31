// ADialogCycleField: steps through the texts with a slider or with the keys.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "AGameDialog.h"
#include "PGUISliderBar.h"
#include "TGUIValueChangeEvent.h"
#include "TGUIWidgetInputEvent.h"
#include "AInputMap.h"
#include "AGUICommands.h"

ADialogCycleField::ADialogCycleField()
{
}

ADialogCycleField::ADialogCycleField(const char* name)
    : ADialogLabelField(name)
{
}

ADialogCycleField::ADialogCycleField(const char* name, ValueConverter converter)
    : ADialogLabelField(name, converter)
{
}

ADialogCycleField::ADialogCycleField(const char* name, int* textIds, int count)
    : ADialogLabelField(name, textIds, count)
{
}

ADialogCycleField::ADialogCycleField(const char* name, int formatId)
    : ADialogLabelField(name, formatId)
{
}

ADialogCycleField::ADialogCycleField(const char* name, const unsigned short* format)
    : ADialogLabelField(name, format)
{
}

ADialogCycleField::~ADialogCycleField()
{
}

void ADialogCycleField::Connect(AGameDialog* dialog)
{
    ADialogLabelField::Connect(dialog);
    if (m_pWidget->IsA(PGUISliderBar::m_sClass))
    {
        PGUISliderBar* slider = static_cast<PGUISliderBar*>(m_pWidget);
        m_oSliderListener.Connect(&slider->m_oValueChangeEmitter, this, OnValueChange, 0);
        slider->SetRange(-1.0f, 1.0f);
        slider->SetCurrentValue(0.0f);
    }
    else
    {
        m_oInputListener.Connect(&m_pWidget->m_oInputEmitter, this, OnInputEvent, 0);
    }
}

bool ADialogCycleField::OnInputEvent(ADialogCycleField* field, Toshi::TGUIWidget*, Toshi::TGUIWidgetInputEvent* event)
{
    AInputMap* inputMap = AInputMap::GetInputMap();
    if (event->m_pEvent->GetEventType() == 0)
    {
        if (inputMap->IsInput(event->m_pEvent->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(0x21)))
        {
            field->m_pDialog->OnDecrementField(*field);
            event->m_bHandled = true;
            return false;
        }
        if (inputMap->IsInput(event->m_pEvent->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(0x22)))
        {
            field->m_pDialog->OnIncrementField(*field);
            event->m_bHandled = true;
            return false;
        }
    }
    return true;
}

bool ADialogCycleField::OnValueChange(ADialogCycleField* field, PGUISliderBar* slider, Toshi::TGUIValueChangeEvent* event)
{
    bool canDecrement;
    bool canIncrement;
    field->GetDialog()->CanModifyField(*field, canDecrement, canIncrement);
    float value = event->m_oValue.GetFloat();
    if (value < 0.0f)
    {
        if (canDecrement)
        {
            field->GetDialog()->OnDecrementField(*field);
            slider->SetCurrentValue(0.0f);
        }
    }
    else if (value > 0.0f)
    {
        if (canIncrement)
        {
            field->GetDialog()->OnIncrementField(*field);
            slider->SetCurrentValue(0.0f);
        }
    }
    return true;
}

// A slider shows which way the value can still go: down to -1 while it can step back, up to 1 while it can step on
void ADialogCycleField::UpdateImpl(const PPropertyValue& value, bool visible, bool enabled)
{
    ADialogLabelField::UpdateImpl(value, visible, enabled);
    if (m_pWidget->IsA(PGUISliderBar::m_sClass))
    {
        PGUISliderBar* slider = static_cast<PGUISliderBar*>(m_pWidget);
        if (visible)
        {
            slider->SetMinimumValue(-1.0f);
        }
        else
        {
            slider->SetMinimumValue(0.0f);
        }
        if (enabled)
        {
            slider->SetMaximumValue(1.0f);
        }
        else
        {
            slider->SetMaximumValue(0.0f);
        }
    }
}
