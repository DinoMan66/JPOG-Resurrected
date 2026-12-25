// AMusicManager: the order of the ambient tracks and the sound stream.
#include "AMusicManager.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "FMODSound.h"
#include "TNewDelete.h"

void AMusicManager::Initialise()
{
    m_pStream = 0;
    m_uiFlags = 1;
    m_eCurrentTrack = static_cast<AMusic::MUSICID>(-1);
    m_eNextTrack = static_cast<AMusic::MUSICID>(-1);
    m_iAmbientIndex = -1;
    m_eInterruptedTrack = static_cast<AMusic::MUSICID>(-1);
    m_iChannel = -1;
    m_fTimeLeft = 0.0f;
    m_unk54 = 0.0f;
    m_unk58 = 0.0f;
    m_unk5C = 0;
}

int AMusicManager::SelectNextAmbient()
{
    int index = m_iAmbientIndex + 1;
    while (index < m_iNumAmbient && (s_aMusicAttribs[m_piAmbient[index]].m_uiFlags & 1))
    {
        index++;
    }
    if (index == m_iNumAmbient)
    {
        CreateAmbientLoop();
        m_iAmbientIndex = 0;
    }
    else
    {
        m_iAmbientIndex = index;
    }
    return m_piAmbient[m_iAmbientIndex];
}

void AMusicManager::CloseStream(FSOUND_STREAM* stream)
{
    m_eCurrentTrack = static_cast<AMusic::MUSICID>(-1);
    if (m_pStream)
    {
        SetSurroundLevels(0);
        if (FSOUND_Stream_Close(m_pStream))
        {
            m_pStream = 0;
            m_iChannel = -1;
            m_unk5C--;
        }
    }
}
