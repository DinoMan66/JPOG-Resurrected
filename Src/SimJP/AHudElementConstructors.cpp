// Construction of the small elements of the HUD.
// The original calls the string destructors of this file out of line
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AMiniGameState.h"
#include "APopupHudClasses.h"
#include "TGUIWidget.h"
#include "TLString.h"
#include "TSystem.h"

AMiniGameMouseHudElement::AMiniGameMouseHudElement()
{
    m_apContexts[0] = 0;
    m_apContexts[1] = 0;
}

AWeatherHudElement::AWeatherHudElement() : m_pForecast(0)
{
}

AMiniGameMsgHudElement::AMiniGameMsgHudElement() : m_bMessageChanged(true), m_fHideDelay(-1.0f)
{
    for (int i = 0; i < 4; i++)
    {
        m_apMessageLabels[i] = 0;
    }
}

AMiniGameMsgHudElement::~AMiniGameMsgHudElement()
{
    for (int i = 0; i < 4; i++)
    {
        if (m_apMessageLabels[i])
        {
            m_apMessageLabels[i]->SetParameter(0, Toshi::TSystem::GetLocale()->GetVolatile(L""));
            m_apMessageLabels[i]->InvalidateComponentCache(true);
        }
    }
}

APopupHudElement::APopupHudElement(const char* widgetName, ASound::SFXID sound) : m_szWidgetName(widgetName), m_iSound(sound), m_fTimeLeft(0.0f)
{
}

APopupHudElement::APopupHudElement() : m_szWidgetName("DefaultPopupHUD"), m_iSound(-1), m_fTimeLeft(0.0f)
{
}
