// AVisBalloonComponent: buying a balloon.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AVisBalloonComponent.h"
#include "ALocale.h"
#include "AMessagePopupState.h"
#include "AApplication.h"
#include "AParkManager.h"
#include "APlayerInfo.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "PPropertyValue.h"
#include "TLString.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;
extern int g_8c5674;                        // the price of a balloon

// Asks whether the balloon shall be bought, or tells why it cannot be bought now
void AVisBalloonComponent::PurchaseBalloon(const PPropertyValue& value)
{
    if (m_iBalloonState == 0)
    {
        if (g_8c5674 <= AParkManager::GetPlayerInfo()->GetPlayerMoney())
        {
            Toshi::TLString cost = ALocale::FormatMoney(g_8c5674);
            Toshi::TLString message = ALocale::FormatTags(0x244B, PPropertyValue(cost));
            ConfirmUnitPurchase(message);
        }
        else
        {
            g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0xB);
            AMessagePopupState* popup = new AMessagePopupState(
                Toshi::TSystem::GetLocale()->Get(0x1082), Toshi::TSystem::GetLocale()->Get(0x1084), true,
                static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
            g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
        }
    }
    else
    {
        g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0xB);
        AMessagePopupState* popup = new AMessagePopupState(
            Toshi::TSystem::GetLocale()->Get(0x1009), Toshi::TSystem::GetLocale()->Get(0x1086), true,
            static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0),
            static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
    }
}
