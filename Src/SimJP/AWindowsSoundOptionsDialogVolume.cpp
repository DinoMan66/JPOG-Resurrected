// AWindowsSoundOptionsDialog: a new music volume is heard and stored at once.
#include "ADialogClasses.h"
#include "AMusicManager.h"
#include "AOptions.h"
#include "TGUIValueChangeEvent.h"
#include "ASoundManager.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

bool AWindowsSoundOptionsDialog::OnMusicVolumeValueChange(AWindowsSoundOptionsDialog*, PGUISliderBar*, Toshi::TGUIValueChangeEvent* event)
{
    AMusicManager* music = AMusicManager::GetInstance();
    float volume = event->m_oValue.GetFloat();
    AMusicManager::GetInstance()->SetMasterVolume(volume);
    music->SerialiseOptions(*AOptions::GetOptions());
    return true;
}

bool __stdcall AWindowsSoundOptionsDialog::OnSFXVolumeValueChange(AWindowsSoundOptionsDialog* dialog, PGUISliderBar* slider, Toshi::TGUIValueChangeEvent* event)
{
    ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
    soundManager->SetSFXVolume(event->m_oValue.GetFloat());
    soundManager->SerialiseOptions(*AOptions::GetOptions());
    return true;
}

bool __stdcall AWindowsSoundOptionsDialog::OnVoiceVolumeValueChange(AWindowsSoundOptionsDialog* dialog, PGUISliderBar* slider, Toshi::TGUIValueChangeEvent* event)
{
    ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
    soundManager->SetVoiceVolume(event->m_oValue.GetFloat());
    soundManager->SerialiseOptions(*AOptions::GetOptions());
    dialog->m_iVoiceSample = soundManager->PlaySound(0x1E4);
    return true;
}

bool AWindowsSoundOptionsDialog::OnDeactivate()
{
    if (g_oTheApp.GetRootTask()->GetGameController() && !ASoundManager::IsPaused())
    {
        ASoundManager::Pause(true);
    }
    m_oMusicListener.Disconnect();
    m_oSFXListener.Disconnect();
    m_oVoiceListener.Disconnect();
    m_oAmbientListener.Disconnect();
    m_oHardwareListener.Disconnect();
    ASoundManager* sounds = ASoundManager::GetInstance();
    sounds->StopSound(m_iAmbientSample);
    sounds->StopSound(m_iVoiceSample);
    m_oFocusListener.Disconnect();
    return AGameDialog::OnDeactivate();
}

bool AWindowsSoundOptionsDialog::OnFocusChange(AWindowsSoundOptionsDialog* dialog, Toshi::TGUIScreen* screen, Toshi::TGUIFocusChangeEvent* event)
{
    ASoundManager* soundManager = ASoundManager::GetInstance();
    if (event->m_pWidget == dialog->m_apSliderLabels[2])
    {
        dialog->m_apSliders[1]->RequestFocus();
    }
    else if (event->m_pWidget == dialog->m_apSliderLabels[3])
    {
        dialog->m_apSliders[0]->RequestFocus();
    }
    else if (event->m_pWidget == dialog->m_apSliderLabels[1])
    {
        dialog->m_apSliders[2]->RequestFocus();
    }
    else if (event->m_pWidget == dialog->m_apSliderLabels[0])
    {
        dialog->m_apSliders[3]->RequestFocus();
    }
    if (event->m_pWidget == dialog->m_pVoiceWidget)
    {
        dialog->m_iAmbientSample = soundManager->PlaySound(0x2DA);
        soundManager->StopSound(dialog->m_iVoiceSample);
    }
    else
    {
        soundManager->StopSound(dialog->m_iAmbientSample);
        soundManager->StopSound(dialog->m_iVoiceSample);
    }
    return true;
}

bool __stdcall AWindowsSoundOptionsDialog::OnAmbientVolumeValueChange(AWindowsSoundOptionsDialog* dialog, PGUISliderBar* slider, Toshi::TGUIValueChangeEvent* event)
{
    ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
    g_oTheApp.GetRootTask()->GetSoundSystem()->SetAmbientVolume(event->m_oValue.GetFloat());
    soundManager->SetVolume(dialog->m_iAmbientSample, 1.0f);
    soundManager->SerialiseOptions(*AOptions::GetOptions());
    return true;
}
