// AUnitHelicopter: destruction.
#include "AUnitHelicopter.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "ASoundManager.h"
#include "AParticleSystem.h"
#include "TNewDelete.h"
#include "AParticles.h"

extern AApplication g_oTheApp;

void AUnitHelicopter::OnDestroy()
{
    ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
    if (m_iInsideSoundChannel >= 0)
    {
        soundManager->StopSound(m_iInsideSoundChannel);
    }
    if (m_iOutsideSoundChannel >= 0)
    {
        soundManager->StopSound(m_iOutsideSoundChannel);
    }
    if (m_pLightParticles)
    {
        g_oTheApp.GetRootTask()->GetParticleSystem()->StopParticles(m_pLightParticles);
        m_pLightParticles = 0;
    }
    AVisibleUnit::OnDestroy();
}
