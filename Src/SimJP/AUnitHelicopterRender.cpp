// AUnitHelicopter: the light of a helicopter in the rain.
#include "AApplication.h"
#include "AGameController.h"
#include "AParkManager.h"
#include "AParticles.h"
#include "AParticleSystem.h"
#include "ARootTask.h"
#include "ASteer.h"
#include "AUnitHelicopter.h"
#include "AWeatherManager.h"

extern AApplication g_oTheApp;

void AUnitHelicopter::SetRender(bool render)
{
    AVisibleUnit::SetRender(render);
    if (render == true)
    {
        if (m_pAnimatableObject != 0)
        {
            if (AParkManager::GetWeatherManager()->IsRaining())
            {
                if (m_pLightParticles == 0)
                {
                    m_pLightParticles = g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem()->CreateLensFlareLocatorParticles();
                    if (m_pLightParticles != 0)
                    {
                        m_pLightParticles->SetPosition(GetSteer().GetPosition());
                        m_pLightParticles->vf18(this);
                        m_pLightParticles->FadeIn(5.0f);
                    }
                }
            }
            else if (m_pLightParticles != 0)
            {
                m_pLightParticles->FadeOut(5.0f);
                m_pLightParticles = 0;
            }
        }
    }
    else if (m_pLightParticles != 0)
    {
        m_pLightParticles->FadeOut(2.0f);
        m_pLightParticles = 0;
    }
}
