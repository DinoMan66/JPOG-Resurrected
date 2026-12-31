// ADialogLabelField: showing the value.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "ALocale.h"
#include "PPropertyValue.h"
#include "TGUIWidget.h"
#include "TLString.h"
#include "TSystem.h"

// A number goes into the format of the field (or stands for one of its texts), a text is shown as it is or put into the format.
void ADialogLabelField::UpdateImpl(const PPropertyValue& value, bool visible, bool enabled)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    PPropertyValue parameter;           // the original constructs it here and never uses it
    if (value.GetType() == PPropertyValue::TYPE_FLOAT)
    {
        if (m_oFormat.GetLocalisedString().IsEmpty())
        {
            m_pWidget->GetParameter(0).GetTLString().GetVolatileString().Format(L"%f", value.GetFloat());
        }
        else
        {
            m_pWidget->SetParameter(0, ALocale::FormatTags(m_oFormat, value));
        }
        m_pWidget->SetState(0x10, value.GetFloat() < 0.0f);
        m_pWidget->InvalidateComponentCache(false);
    }
    else if (value.GetType() == PPropertyValue::TYPE_INT)
    {
        if (m_pTexts)
        {
            m_pWidget->SetParameter(0, m_pTexts[value.GetInteger()]);
        }
        else if (m_oFormat.GetLocalisedString().IsEmpty())
        {
            m_pWidget->GetParameter(0).GetTLString().GetVolatileString().Format(L"%d", value.GetInteger());
        }
        else
        {
            m_pWidget->SetParameter(0, ALocale::FormatTags(m_oFormat, value));
        }
        m_pWidget->InvalidateComponentCache(false);
    }
    else if (value.GetType() == PPropertyValue::TYPE_TLSTRING)
    {
        if (m_oFormat.GetLocalisedString().IsEmpty())
        {
            m_pWidget->SetParameter(0, value.GetTLString());
        }
        else
        {
            m_pWidget->GetParameter(0).GetTLString().GetVolatileString().Format(m_oFormat->GetString(0), value.GetTLString()->GetString(0));
        }
        m_pWidget->SetStyle(m_pWidget->GetStyle());
    }
    else if (value.GetType() == PPropertyValue::TYPE_TPCSTRING)
    {
        m_pWidget->SetParameter(0, locale->GetTemporary(Toshi::TWString(value.GetTPCString()->GetString(0))));
    }
    else if (value.GetType() == PPropertyValue::TYPE_TPWSTRING)
    {
        m_pWidget->SetParameter(0, locale->GetTemporary(value.GetTPWString()->GetString(0)));
        m_pWidget->SetStyle(m_pWidget->GetStyle());
    }
}
