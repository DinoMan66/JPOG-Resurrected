// PGUIButton: a press of the button and its release.
#define PGUICORE_EXPORTS
#include "PGUIButton.h"
#include "PPropertyName.h"
#include "TGUIAudioContext.h"
#include "TGUIInterface.h"
#include "TGUIScreen.h"
#include "TGUISoundFactory.h"
#include "TGUIStyle.h"
#include "TGUIWidgetInfo.h"
#include "TNewDelete.h"
#include "TSystem.h"

// A click keeps the pointer until the button is released; the pad's button acts at once
bool PGUIButton::OnButtonPress(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    if (TGUIWidget::OnButtonPress(event, doodad) == true) {
        return true;
    }
    if (doodad & 0x4001) {
        if ((doodad & 1) || IsRollover()) {
            Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
            GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                PPropertyName(pool->Get(Toshi::TCString(L"PGUIButton")), pool->Get(Toshi::TCString(L"down")))));
            SetState(STATE_PRESSED, static_cast<unsigned int>(STATE_PRESSED));
            GetScreen()->GrabPointer(this);
            GetScreen()->GrabFocus(this);
        } else {
            DoButtonAction();
        }
        return true;
    }
    return false;
}

bool PGUIButton::OnButtonRelease(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    if (TGUIWidget::OnButtonRelease(event, doodad) == true) {
        return true;
    }
    if (doodad & 0x4001) {
        if (IsState(STATE_PRESSED)) {
            Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
            GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                PPropertyName(pool->Get(Toshi::TCString(L"PGUIButton")), pool->Get(Toshi::TCString(L"up")))));
            SetState(STATE_PRESSED, false);
            GetScreen()->ReleaseFocus(this);
            GetScreen()->ReleasePointer(this);
            if ((doodad & 1) || IsRollover()) {
                DoButtonAction();
            }
        }
        return true;
    }
    return false;
}
