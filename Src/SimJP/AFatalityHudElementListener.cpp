// AFatalityHudElement: construction and the deaths it is told about.
// The original calls the string destructors of this file out of line
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "APopupHudClasses.h"
#include "TGUIWidget.h"

extern float g_8c529c;      // how long the element is shown

AFatalityHudElement::AFatalityHudElement()
    : APopupHudElement("FatalityHUD", static_cast<ASound::SFXID>(4)), m_pMoneyLabel(0), m_pCountLabel(0), m_iMoneyCost(0), m_iDeaths(0)
{
}

AFatalityHudElement::~AFatalityHudElement()
{
    if (m_pMoneyLabel)
    {
        m_pMoneyLabel->SetParameter(0, Toshi::TLString());
    }
    if (m_pCountLabel)
    {
        m_pCountLabel->SetParameter(0, Toshi::TLString());
    }
}

bool __stdcall AFatalityHudElement::OnHumanFatality(AFatalityHudElement* element, AParkInfo* parkInfo, AParkInfo::HumanFatalityEvent* event)
{
    element->AddFatalityData(1, event->GetMoneyCost());
    float displayTime = g_8c529c;
    element->OnTrigger(displayTime);
    return true;
}

Toshi::TListener<AFatalityHudElement, AParkInfo, AParkInfo::HumanFatalityEvent>& AFatalityHudElement::GetFatalityListener()
{
    return m_oFatalityListener;
}
