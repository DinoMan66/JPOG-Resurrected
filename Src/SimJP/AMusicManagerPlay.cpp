// AMusicManager: starting, stopping and choosing tracks.
#include "AMusicManager.h"
#include "AOptions.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "FMODSound.h"
#include "TNewDelete.h"

AMusicManager::AMusicManager()
    : m_iNumAmbient(0), m_piAmbient(0), m_fMasterVolume(0.75f)
{
    Initialise();
    s_pInstance = this;
}

AMusicManager::~AMusicManager()
{
}

void AMusicManager::StartAmbientLoop()
{
    m_uiFlags |= 0x40;
    m_uiFlags &= ~1;
    if (m_iNumAmbient > 0)
    {
        if (m_eCurrentTrack == -1)
        {
            m_eNextTrack = static_cast<AMusic::MUSICID>(SelectNextAmbient());
            SetMode(static_cast<MUSICMODE>(4), 0.25f);
        }
        else
        {
            m_eNextTrack = static_cast<AMusic::MUSICID>(SelectNextAmbient());
            SetMode(static_cast<MUSICMODE>(0x10), 1.0f);
        }
    }
}

void AMusicManager::ResumeTrack()
{
    m_uiFlags &= ~2;
    if (m_iChannel != -1)
    {
        FSOUND_SetPaused(m_iChannel, 0);
        SetMode(static_cast<MUSICMODE>(0x20), 1.5f);
    }
}

void AMusicManager::StopAllMusic(float fadeLength)
{
    m_uiFlags = 1;
    CloseStream(m_pStream);
    m_eNextTrack = static_cast<AMusic::MUSICID>(-1);
    m_iAmbientIndex = -1;
    m_eInterruptedTrack = static_cast<AMusic::MUSICID>(-1);
    f72fb9c();
}

void AMusicManager::OnDestroy()
{
    m_oOptionLoadListener.Disconnect();
    delete[] m_piAmbient;
    CloseStream(m_pStream);
    Toshi::TTask::OnDestroy();
}
