// AWeatherForecastPopup: texts.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "TSystem.h"
#include "PGUIDialog.h"

bool AWeatherForecastPopup::OnDeactivate()
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TCString headingName("ForecastHeading1");
    Toshi::TCString textName("ForecastText1");
    Toshi::TGUIWidget* text = m_pDialog->FindNamedChild(pool->Get(textName));
    Toshi::TGUIWidget* heading = m_pDialog->FindNamedChild(pool->Get(headingName));
    if (text)
    {
        text->SetParameter(0, Toshi::TLString());
    }
    if (heading)
    {
        heading->SetParameter(0, Toshi::TLString());
    }
    return AGameDialog::OnDeactivate();
}
