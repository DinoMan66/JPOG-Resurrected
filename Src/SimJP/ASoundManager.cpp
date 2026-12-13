// ASoundManager: plays samples, voices and music.
#include "ASoundManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ASoundManager)

ASoundManager* ASoundManager::GetInstance()
{
    return g_852d04;
}

const Toshi::TFileSystem* ASoundManager::GetFileSystem()
{
    return g_852d00;
}

char* ASoundManager::GetStringBuffer()
{
    return g_8af3e0;
}

bool ASoundManager::IsPaused()
{
    return g_852d08 > 0;
}

bool ASoundManager::IsHardwareMode()
{
    return g_8424a4;
}

ASample* ASoundManager::GetSample(int sample)
{
    return g_8ae7c0[sample];
}

bool ASoundManager::IsLoopingSample(int sample)
{
    if (sample >= 0 && (g_8ae7c0[sample]->m_uiFlags & 1) != 0)
    {
        return true;
    }
    return false;
}

bool ASoundManager::SetHardwareMode(bool hardware)
{
    g_8424a4 = hardware;
    return true;
}

float ASoundManager::GetAmbientVolume()
{
    return g_842314;
}

float ASoundManager::GetVoiceVolume()
{
    return g_842320;
}

float ASoundManager::GetSFXVolume()
{
    return g_8422e4;
}

const Toshi::TPCString& ASoundManager::GetSampleName(ASound::SFXID sound) const
{
    return g_8ae7c0[sound]->m_strName;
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
    g_852d08 = 0;
    UnPause(true);
}

int ASoundManager::PlaySound3D(int sound, const Toshi::TVector3& position)
{
    return PlaySound3D(sound, position, 0, 1.0f);
}
