// ASoundManager: construction, finding samples by name and the update of the listener.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ASoundManager.h"
#include "AApplication.h"
#include "AMusicManager.h"
#include "ARootTask.h"
#include "FMODSound.h"
#include "TCString.h"
#include "TFile.h"
#include "TMap.h"
#include "TNewDelete.h"
#include "TScheduler.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

extern const char* g_8422cc;    // the name of the file system with the sounds
extern const char* g_8422d0;

extern const char* g_852cfc;

extern int g_842498;            // the voice that waits to be played, or -1
extern int g_84249c;

extern float g_852d14;

extern bool g_852d18;

void __stdcall f68d760(float deltaTime);

ASoundManager::~ASoundManager()
{
    s_pInstance = 0;
}

bool ASoundManager::OnUpdate(float deltaTime)
{
    f68d760(deltaTime);
    Toshi::TVector3 forward(m_oListenerForward.x, -m_oListenerForward.y, m_oListenerForward.z);
    Toshi::TVector3 up(m_oListenerUp.x, -m_oListenerUp.y, m_oListenerUp.z);
    Toshi::TVector3 position(m_oListenerPosition.x, -m_oListenerPosition.y, m_oListenerPosition.z);
    Toshi::TVector3 velocity(m_oListenerVelocity.x, -m_oListenerVelocity.y, m_oListenerVelocity.z);
    FSOUND_3D_Listener_SetAttributes(&position.x, &velocity.x, forward.x, forward.y, forward.z, up.x, up.y, up.z);
    FSOUND_Update();
    return Toshi::TTask::OnUpdate(deltaTime);
}

bool ASoundManager::LoadInitialSections()
{
    Toshi::TRandom random = g_oTheApp.GetRootTask()->GetRandom();
    LoadSection(static_cast<ASample::SAMPLECLASS>(3), "");
    LoadSection(static_cast<ASample::SAMPLECLASS>(2), "Generic");
    LoadSection(static_cast<ASample::SAMPLECLASS>(4), "Generic");
    Toshi::TCString worldSection;
    worldSection.Format("World0%d", random.GetInt(1, 5));
    LoadSection(static_cast<ASample::SAMPLECLASS>(4), worldSection.GetString(0));
    int peopleIndex = random.GetInt(1, 3);
    Toshi::TCString peopleSection;
    peopleSection.Format("People0%d", peopleIndex);
    LoadSection(static_cast<ASample::SAMPLECLASS>(6), peopleSection.GetString(0));
    return true;
}

int ASoundManager::PlaySound(int sound, unsigned int flags, float volume)
{
    if (sound < 0)
    {
        return -1;
    }
    int sample = s_aSamples[sound]->f68c9f0(sound);
    int channel = s_aSamples[sample]->vf4(flags | 1);
    if (channel != -1)
    {
        int index = channel & 0xFFF;
        s_aChannels[index].m_iSample = sample;
        s_aChannels[index].m_iHandle = channel;
        s_aChannels[index].m_iFrequency = s_aSamples[sample]->vf8();
        SetVolume(channel, volume);
        if (!(flags & 1))
        {
            SetPaused(channel, false);
        }
    }
    return channel;
}

int __stdcall ASoundManager::FindSampleByFilename(const char* fileName)
{
    int sound = -1;
    SampleMap::Iterator it = s_oFileToEnum.FindKey(Toshi::TSystem::GetCStringPool()->Get(fileName));
    if (it.IsValid())
    {
        sound = it->m_oValue;
    }
    return sound;
}

int __stdcall ASoundManager::FindSampleByEnumName(const char* name)
{
    int sound = -1;
    SampleMap::Iterator it = s_oNameToEnum.FindKey(Toshi::TSystem::GetCStringPool()->Get(name));
    if (it.IsValid())
    {
        sound = it->m_oValue;
    }
    return sound;
}

int __stdcall ASoundManager::FindSampleByEnumName(const Toshi::TPCString& name)
{
    int sound = -1;
    SampleMap::Iterator it = s_oNameToEnum.FindKey(name);
    if (it.IsValid())
    {
        sound = it->m_oValue;
    }
    return sound;
}

void __stdcall ASoundManager::UnPause(bool music)
{
    if (s_pInstance)
    {
        if (s_iPauseCount > 0)
        {
            s_iPauseCount--;
        }
        if (s_iPauseCount == 0)
        {
            int count = FSOUND_GetMaxChannels();
            for (int i = 0; i < count; i++)
            {
                if (s_aChannels[i].m_iSample != -1 && !(s_aSamples[s_aChannels[i].m_iSample]->m_uiFlags & 0x800))
                {
                    FSOUND_SetPaused(s_aChannels[i].m_iHandle, false);
                }
            }
            if (music == true)
            {
                AMusicManager::GetInstance()->ResumeTrack();
            }
        }
    }
}

void ASoundManager::StopVoice()
{
    g_852d18 = false;
    g_842498 = -1;
    g_84249c = -1;
    g_852d14 = g_oTheApp.GetKernel()->GetSystemTimer()->GetCurrent();
    f68d760(1.0f / 30.0f);
}

void ASoundManager::SetLocale()
{
    Toshi::TSystem::GetCStringPool();
    Toshi::TSystem::GetLocale();
    g_852cfc = g_8422d0;
}
