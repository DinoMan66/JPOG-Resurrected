// AMusicManager: chooses and plays the game's music.
#include "AMusicManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AMusicManager)

float AMusicManager::GetTimeLeft() const
{
    return m_fTimeLeft;
}

float AMusicManager::GetMasterVolume()
{
    return m_fMasterVolume;
}

void AMusicManager::ModeStopped(float deltaTime)
{
}

void AMusicManager::ModePaused(float deltaTime)
{
}

void AMusicManager::PauseTrack()
{
    m_uiFlags |= 2;
    if (m_iChannel != -1)
        SetMode(static_cast<MUSICMODE>(2), 1.0f);
}

bool AMusicManager::IsReadyForMovie()
{
    bool ready = true;
    if (m_pStream && m_iChannel == -1)
        ready = false;
    return ready;
}

