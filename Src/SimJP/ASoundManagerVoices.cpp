// ASoundManager: the voices, and what waits for the music.
#include "ASoundManager.h"
#include "FMODSound.h"
#include "AMusicManager.h"

int ASoundManager::PlayVoice(VOICE voice, VOICETYPE type)
{
    return PlaySound(s_aVoices[voice][type], 0, 1.0f);
}

float ASoundManager::GetMinDistance(ASound::SFXID sound) const
{
    return s_aSamples[sound]->GetMinDistance();
}

void ASoundManager::UpdatePlayingVolumes(ASample::SAMPLECLASS sampleClass)
{
    int numChannels = FSOUND_GetMaxChannels();
    for (int i = 0; i < numChannels; i++)
    {
        int sample = s_aChannels[i].m_iSample;
        if (sample != -1 && s_aSamples[sample]->m_eSampleClass == sampleClass)
        {
            s_aSamples[sample]->SetVolume(s_aChannels[i].m_iHandle, 1.0f);
        }
    }
}
