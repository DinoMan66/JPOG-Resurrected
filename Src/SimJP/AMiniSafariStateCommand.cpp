// AMiniSafariState: the commands during a drive with the jeep.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AMiniSafariState.h"
#include "AMessagePopupState.h"
#include "AApplication.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "AStartMenuState.h"
#include "AUnitVehicle.h"
#include "TLString.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

bool AMiniSafariState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    bool handled = true;
    // While the question about the end of the drive is shown
    if (IsFlagged(0x100) == true)
    {
        return AMiniGameState::ProcessCommand(command, widget);
    }
    switch (command)
    {
    case 0x17:
        static_cast<AUnitVehicle*>(GetOwner())->BeepHorn();
        break;
    case 0x18:
        if (IsTakingPhoto())
        {
            TakePhoto();
        }
        else
        {
            AUnitVehicle* jeep = static_cast<AUnitVehicle*>(GetOwner());
            if (IsJeepStationary() && !jeep->IsJeepInactive())
            {
                SetState(STATE_TAKE_PHOTO);
            }
            else
            {
                g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0xB);
            }
        }
        break;
    case 0x46:
        if (m_eState != STATE_SHOOT)
        {
            SetState(STATE_SHOOT);
        }
        else
        {
            handled = false;
        }
        break;
    case 0x36:
        ProcessRescueCommand();
        break;
    case 4:
    case 5:
    case 6:
    {
        AUnitVehicle* jeep = static_cast<AUnitVehicle*>(GetOwner());
        if (m_eState == STATE_TAKE_PHOTO || m_eState == STATE_SHOOT)
        {
            SetState(STATE_USER_DRIVE_VEHICLE);
        }
        else if (IsFlagged(0x20) == true)
        {
            TransferControl(new AStartMenuState);
            handled = true;
        }
        else if (m_bScenario == true || jeep->IsJeepInactive() == true)
        {
            handled = false;
        }
        else
        {
            Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
            AMessagePopupState* popup = new AMessagePopupState(
                locale->Get(0x1081), locale->Get(0x1080), false,
                static_cast<AGUICommands::eSimJPCommandEnum>(0x12), static_cast<AGUICommands::eSimJPCommandEnum>(0x13),
                static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
            m_oAbandonListener.Disconnect();
            m_oAbandonListener.Connect(&popup->m_oResponseEmitter, this, OnAbandonMessage, 0);
            g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
            SetFlag(0x100, true);
        }
        break;
    }
    default:
        handled = false;
        break;
    }
    if (!handled)
    {
        return AMiniGameState::ProcessCommand(command, widget);
    }
    return handled;
}
