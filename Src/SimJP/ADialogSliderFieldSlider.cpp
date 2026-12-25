// ADialogSliderField: shows a value as the position of a slider.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "AGameDialog.h"
#include "PGUIDialog.h"
#include "PGUISliderBar.h"
#include "TGUIValueChangeEvent.h"
#include "TSystem.h"
#include "PProperties.h"

ADialogSliderField::ADialogSliderField()
    : m_pSlider(0)
{
}

ADialogSliderField::ADialogSliderField(const char* name, float minimum, float maximum, float step, ValueConverter converter)
    : ADialogField(name, converter),
      m_pSlider(0),
      m_fMinimum(minimum),
      m_fMaximum(maximum),
      m_fStep(step)
{
}

ADialogSliderField::~ADialogSliderField()
{
}

bool ADialogSliderField::Deserialise(const char* name, const PProperties* properties)
{
    Toshi::TSystem::GetLocale();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString s_sMinimum = pool->Get("minval");
    static Toshi::TPCString s_sMaximum = pool->Get("maxval");
    static Toshi::TPCString s_sStep = pool->Get("step");
    const PPropertyValue* value = properties->GetRequiredProperty(s_sMinimum, PPropertyValue::TYPE_FLOAT);
    if (value)
    {
        m_fMinimum = value->GetFloat();
    }
    value = properties->GetRequiredProperty(s_sMaximum, PPropertyValue::TYPE_FLOAT);
    if (value)
    {
        m_fMaximum = value->GetFloat();
    }
    value = properties->GetRequiredProperty(s_sStep, PPropertyValue::TYPE_FLOAT);
    if (value)
    {
        m_fStep = value->GetFloat();
    }
    return ADialogField::Deserialise(name, properties);
}

void ADialogSliderField::Connect(AGameDialog* dialog)
{
    m_pDialog = dialog;
    m_pSlider = static_cast<PGUISliderBar*>(dialog->GetGUIDialog()->FindNamedChild(GetGUIName()->GetString(0)));
    m_pSlider->SetRange(m_fMinimum, m_fMaximum);
    m_pSlider->SetStepValue(m_fStep);
    m_oSliderListener.Connect(&m_pSlider->m_oValueChangeEmitter, this, OnSliderChange, 0);
}

bool ADialogSliderField::OnSliderChange(ADialogSliderField* field, PGUISliderBar*, Toshi::TGUIValueChangeEvent* event)
{
    field->m_pDialog->OnChangeField(*field, event->m_oValue);
    return false;
}

void ADialogSliderField::UpdateImpl(const PPropertyValue& value, bool, bool)
{
    m_pSlider->SetCurrentValue(value.GetFloat());
}
