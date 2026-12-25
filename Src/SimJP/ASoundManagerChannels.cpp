// ASoundManager: the playing channels.
#include "ASoundManager.h"
#include "AMusicManager.h"
#include "FMODSound.h"
#include "TNewDelete.h"

extern int g_842498;    // the voice that waits to be played, or -1
extern int g_852d10;    // the stream of the playing voice
void ASoundManager::OnDestroy()
{
    m_oOptionLoadListener.Disconnect();
    FSOUND_Close();
    if (s_aChannels)
    {
        delete[] s_aChannels;
    }
    s_aChannels = 0;
    for (int i = 0; i < NUM_SAMPLES; i++)
    {
        delete s_aSamples[i];
    }
    Toshi::TTask::OnDestroy();
}

float ASoundManager::GetPitch(int channel) const
{
    if (channel >= 0)
    {
        FSOUND_SAMPLE* sample = FSOUND_GetCurrentSample(channel);
        if (sample)
        {
            int frequency;
            FSOUND_Sample_GetDefaults(sample, &frequency, 0, 0, 0);
            return static_cast<float>(FSOUND_GetFrequency(channel)) / static_cast<float>(frequency);
        }
    }
    return 0.0f;
}

bool ASoundManager::SetPosition(int channel, const Toshi::TVector3& position)
{
    if (channel >= 0 && s_aChannels[channel & 0xFFF].m_iSample != -1)
    {
        float attributes[3];
        attributes[0] = position.x;
        attributes[1] = -position.y;
        attributes[2] = position.z;
        return FSOUND_3D_SetAttributes(channel, attributes, 0) != 0;
    }
    return false;
}

bool ASoundManager::SetVelocity(int channel, const Toshi::TVector3& velocity)
{
    if (channel >= 0 && s_aChannels[channel & 0xFFF].m_iSample != -1)
    {
        float attributes[3];
        attributes[0] = velocity.x;
        attributes[1] = -velocity.y;
        attributes[2] = velocity.z;
        return FSOUND_3D_SetAttributes(channel, 0, attributes) != 0;
    }
    return false;
}

bool ASoundManager::UnLoadInGameSections()
{
    unsigned int current;
    unsigned int maximum;
    FSOUND_GetMemoryStats(&current, &maximum);
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "steg");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "camara");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "cerato");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "dilopho");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "dryo");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "brach");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "raptor");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "spino");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "trex");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "tricera");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "acro");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "alberto");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "allo");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "anky");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "carcha");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "cory");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "edmont");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "galli");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "homalo");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "kentro");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "ourano");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "pachy");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "para");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "styrac");
    UnLoadSection(static_cast<ASample::SAMPLECLASS>(2), "toro");
    FSOUND_GetMemoryStats(&current, &maximum);
    return true;
}

bool ASoundManager::StopSound(int channel)
{
    int index = channel & 0xFFF;
    if (channel != -1)
    {
        if (s_aChannels[index].m_iSample >= 0)
        {
            s_aSamples[s_aChannels[index].m_iSample]->vf5();
        }
        FSOUND_StopSound(channel);
        s_aChannels[index].m_iSample = -1;
        s_aChannels[index].m_iHandle = -1;
    }
    return true;
}

void ASoundManager::StopAllSounds()
{
    for (int i = 0; i < NUM_SAMPLES; i++)
    {
        s_aSamples[i]->vf5();
    }
    int count = FSOUND_GetMaxChannels();
    for (int channel = 0; channel < count; channel++)
    {
        s_aChannels[channel].m_iSample = -1;
    }
    FSOUND_StopSound(FSOUND_ALL);
    FSOUND_Update();
}

void ASoundManager::StopSounds(ASample::SAMPLECLASS sampleClass)
{
    int count = FSOUND_GetMaxChannels();
    for (int i = 0; i < count; i++)
    {
        if (s_aChannels[i].m_iSample != -1)
        {
            ASample* sample = s_aSamples[s_aChannels[i].m_iSample];
            if (sampleClass == sample->m_eSampleClass)
            {
                sample->vf5();
                FSOUND_StopSound(s_aChannels[i].m_iHandle);
            }
        }
    }
    FSOUND_Update();
}

void __stdcall ASoundManager::SetSFXVolume(float volume)
{
    g_8422e4 = volume;
    g_8422f0 = volume;
    g_8422fc = volume;
    g_84232c = volume;
    g_842308 = volume;
    int count = FSOUND_GetMaxChannels();
    for (int i = 0; i < count; i++)
    {
        const AChannel& channel = s_aChannels[i];
        if (channel.m_iSample != -1)
        {
            ASample* sample = s_aSamples[channel.m_iSample];
            if (sample->m_eSampleClass == 0 || sample->m_eSampleClass == 1 || sample->m_eSampleClass == 2 || sample->m_eSampleClass == 6 ||
                sample->m_eSampleClass == 3)
            {
                sample->SetVolume(channel.m_iHandle, 1.0f);
            }
        }
    }
}

void __stdcall ASoundManager::Pause(bool music)
{
    if (s_pInstance)
    {
        if (s_iPauseCount == 0)
        {
            int count = FSOUND_GetMaxChannels();
            for (int i = 0; i < count; i++)
            {
                if (s_aChannels[i].m_iSample != -1)
                {
                    ASample* sample = s_aSamples[s_aChannels[i].m_iSample];
                    if (sample->m_eSampleClass == 5)
                    {
                        sample->vf5();
                        s_aChannels[i].m_iSample = -1;
                    }
                    else if (sample->m_eSampleClass != 3)
                    {
                        FSOUND_SetPaused(s_aChannels[i].m_iHandle, true);
                    }
                }
            }
            if (music == true)
            {
                AMusicManager::GetInstance()->PauseTrack();
            }
        }
        s_iPauseCount++;
    }
}

bool ASoundManager::IsReadyForMovie()
{
    bool ready = true;
    if (g_852d10 != 0 && g_842498 == -1)
    {
        ready = false;
    }
    if (!ready)
    {
        return false;
    }
    return static_cast<AMusicManager*>(m_pMusicTask)->IsReadyForMovie() ? true : false;
}

bool ASoundManager::GetPaused(int channel) const
{
    if (channel >= 0)
    {
        return FSOUND_GetPaused(channel) != 0;
    }
    return false;
}
