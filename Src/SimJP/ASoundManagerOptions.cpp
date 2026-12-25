// ASoundManager: saving and loading the sound settings in the player's options.
#include "ASoundManager.h"
#include "AOptions.h"

bool ASoundManager::SerialiseOptions(AOptions& options)
{
    float sfxVolume = GetSFXVolume();
    options.PutOption("SFXVolume", sfxVolume);
    float ambientVolume = GetAmbientVolume();
    options.PutOption("AmbientVolume", ambientVolume);
    float voiceVolume = GetVoiceVolume();
    options.PutOption("VoiceVolume", voiceVolume);
    float panSeparation = GetPanSeparation();
    options.PutOption("PanSeparation", panSeparation);
    options.PutOption("Hardware", s_bUseHardware);
    return true;
}

// Each setting keeps its current value when the options don't hold it.
bool ASoundManager::DeserialiseOptions(AOptions& options)
{
    float sfxVolume = GetSFXVolume();
    float ambientVolume = GetAmbientVolume();
    float voiceVolume = GetVoiceVolume();
    float panSeparation = GetPanSeparation();

    options.GetOption("SFXVolume", sfxVolume);
    options.GetOption("AmbientVolume", ambientVolume);
    options.GetOption("VoiceVolume", voiceVolume);
    options.GetOption("PanSeparation", panSeparation);
    options.GetOption("Hardware", s_bUseHardware);

    SetSFXVolume(sfxVolume);
    SetAmbientVolume(ambientVolume);
    SetVoiceVolume(voiceVolume);
    SetPanSeparation(panSeparation);
    return true;
}
