// AMusicManager: chooses and plays the game's music.
#include "AMusicManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AMusicManager)

AMusic::MUSICID AMusicManager::GetCurrentTrack()
{
    return m_eCurrentTrack;
}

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
    if (m_unk44 != -1)
        SetMode(static_cast<MUSICMODE>(2), 1.0f);
}

bool AMusicManager::IsReadyForMovie()
{
    bool ready = true;
    if (m_unk24 && m_unk44 == -1)
        ready = false;
    return ready;
}

AMusicManager* __stdcall AMusicManager::GetInstance()
{
    return ms_pInstance;
}
