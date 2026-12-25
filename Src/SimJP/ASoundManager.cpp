// ASoundManager: plays samples, voices and music.
#include "ASoundManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ASoundManager)





ASample* ASoundManager::GetSample(int sample)
{
    return s_aSamples[sample];
}

bool ASoundManager::IsLoopingSample(int sample)
{
    if (sample >= 0 && (s_aSamples[sample]->m_uiFlags & 1) != 0)
    {
        return true;
    }
    return false;
}

bool ASoundManager::SetHardwareMode(bool hardware)
{
    s_bUseHardware = hardware;
    return true;
}

float __stdcall ASoundManager::GetAmbientVolume()
{
    return g_842314;
}

float __stdcall ASoundManager::GetVoiceVolume()
{
    return g_842320;
}

float __stdcall ASoundManager::GetSFXVolume()
{
    return g_8422e4;
}

bool __stdcall ASoundManager::OnOptionLoad(ASoundManager* manager, AOptions* options, AOptionLoadEvent* event)
{
    manager->DeserialiseOptions(*options);
    manager->SerialiseOptions(*options);
    return true;
}

const Toshi::TPCString& ASoundManager::GetSampleName(ASound::SFXID sound) const
{
    return s_aSamples[sound]->m_strName;
}

float ASoundManager::GetPanSeparation() const
{
    return m_fPanSeparation;
}

void ASoundManager::SetListenerPosition(const Toshi::TVector3& position)
{
    m_oListenerPosition = position;
}

void ASoundManager::SetListenerVelocity(const Toshi::TVector3& velocity)
{
    m_oListenerVelocity = velocity;
}

void ASoundManager::SetListenerOrientation(const Toshi::TVector3& forward, const Toshi::TVector3& up)
{
    m_oListenerForward = forward;
    m_oListenerUp = up;
}

void ASoundManager::OnChildDied(const Toshi::TClass& type, const Toshi::TTask* task)
{
    if (task == m_pMusicTask)
    {
        m_pMusicTask = 0;
    }
}

void __stdcall ASoundManager::SetAmbientVolume(float volume)
{
    g_842314 = volume;
    UpdatePlayingVolumes(static_cast<ASample::SAMPLECLASS>(4));
}

void __stdcall ASoundManager::SetVoiceVolume(float volume)
{
    g_842320 = volume;
    UpdatePlayingVolumes(static_cast<ASample::SAMPLECLASS>(5));
}

int ASoundManager::PlaySound(int sound)
{
    return PlaySound(sound, 0, 1.0f);
}

void ASoundManager::ResetPause()
{
    s_iPauseCount = 0;
    UnPause(true);
}

int ASoundManager::PlaySound3D(int sound, const Toshi::TVector3& position)
{
    return PlaySound3D(sound, position, 0, 1.0f);
}

void ASoundManager::OnDeactivate()
{
    TTask::OnDeactivate();
}

void ASoundManager::OnActivate()
{
    if (m_pMusicTask)
        m_pMusicTask->Activate(true);
    TTask::OnActivate();
}

const Toshi::TPCString& ASoundManager::GetSampleNameFromChannel(int channel) const
{
    int sample = 0;
    if (channel >= 0 && s_aChannels[channel].m_iSample != -1)
    {
        sample = s_aChannels[channel].m_iSample;
    }
    return s_aSamples[sample]->m_strName;
}

int ASoundManager::GetSound(int channel) const
{
    if (channel != -1)
    {
        // The low 12 bits of a channel handle index the channel table.
        return s_aChannels[channel & 0xFFF].m_iSample;
    }
    return -1;
}

bool ASoundManager::SetVolume(int channel, float volume)
{
    if (channel >= 0 && s_aChannels[channel & 0xFFF].m_iSample >= 0)
    {
        s_aSamples[s_aChannels[channel & 0xFFF].m_iSample]->SetVolume(channel, volume);
    }
    return true;
}

bool ASoundManager::SetPaused(int channel, bool paused)
{
    if (channel >= 0 && s_aChannels[channel & 0xFFF].m_iSample >= 0)
    {
        s_aSamples[s_aChannels[channel & 0xFFF].m_iSample]->SetPaused(channel, paused);
    }
    return true;
}
