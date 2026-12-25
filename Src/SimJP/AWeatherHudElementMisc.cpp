// AWeatherHudElement: small functions.
#include "APopupHudClasses.h"
#include "AParkManager.h"
#include "AParkTime.h"
#include "TGUIWidget.h"
#include "TSystem.h"

// The number of months is worked out and not used.
bool __stdcall AWeatherHudElement::OnPaint(AWeatherHudElement* element, Toshi::TGUIWidget* widget, Toshi::TGUIWidgetPaintEvent* event)
{
    AParkManager::GetParkTime()->GetTotalGameMonths();
    return true;
}

void AWeatherHudElement::SetHudVisibility(AGUIGameHUD::HUDComponents components)
{
    f5ae7f0()->SetState(4, ((components & 0x200) != 0) == true ? 4u : 0u);
}

bool AWeatherHudElement::Init()
{
    AHudElement::Init();
    f5ae610(Toshi::TCString("WeatherHUD"));
    Toshi::TSystem::GetCStringPool();
    Toshi::TSystem::GetLocale();
    m_pForecast = f5ae7f0()->FindNamedChild("Forecast");
    m_pForecast->SetState(4u, 0u);
    m_oPaintListener.Connect(&f5ae7f0()->m_oPaintEmitter, this, OnPaint, 0);
    return true;
}
