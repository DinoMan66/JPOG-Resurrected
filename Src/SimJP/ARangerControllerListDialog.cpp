// ARangerControllerList: an order is not carried out in bad weather.
#include "AParkManager.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ASoundManager.h"

extern AApplication g_oTheApp;

void ARangerControllerList::AddServiceTargetWithDialog(AServiceTarget* target)
{
    AddServiceTarget(target);
    if (IsBadWeather())
    {
        ShowBadWeatherDialog(0);
    }
    else
    {
        g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0x259);
    }
}
