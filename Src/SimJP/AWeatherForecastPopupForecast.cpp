// AWeatherForecastPopup::Forecast (SimJP.exe): the destructor.
#include "ADialogClasses.h"
#include "TGUIWidget.h"
#include "TLString.h"

// Empties the texts and the picture. Not exported: the function at 0x586830
AWeatherForecastPopup::Forecast::~Forecast()
{
    if (m_apWidgets[0] != 0) {
        m_apWidgets[0]->SetParameter(0, Toshi::TLString());
    }
    if (m_apWidgets[1] != 0) {
        m_apWidgets[1]->SetParameter(0, Toshi::TLString());
    }
    if (m_apWidgets[2] != 0) {
        m_apWidgets[2]->SetParameter(0, static_cast<Toshi::TGUITextureSection*>(0));
    }
}

AWeatherForecastPopup::Forecast::Forecast()
{
    m_apWidgets[0] = 0;
    m_apWidgets[1] = 0;
    m_apWidgets[2] = 0;
}
