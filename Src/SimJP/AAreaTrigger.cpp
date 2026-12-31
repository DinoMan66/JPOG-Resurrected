// AAreaTrigger: a trigger that fires when something enters an area.
#include "AAreaTrigger.h"
#include "AParticles.h"
#include "AParticleSystem.h"
#include "AGameController.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AAreaTrigger)

ACollider2D& AAreaTrigger::GetAreaTrigger()
{
    return m_oAreaTrigger;
}

bool AAreaTrigger::IsConditionMet(float deltaTime)
{
    return false;
}

const Toshi::TVector2& AAreaTrigger::GetTargetPos() const
{
    return m_oTargetPos;
}

void AAreaTrigger::SetTargetPos(const Toshi::TVector2& position)
{
    m_oTargetPos = position;
}

void AAreaTrigger::SetTargetPosToCenterOfArea()
{
    m_oTargetPos = Toshi::TVector2::VEC_ZERO;
    for (int i = 0; i < 4; i++)
    {
        m_oTargetPos.Add(m_oAreaTrigger.GetPosition(i));
    }
    m_oTargetPos.Multiply(0.25f);
}

extern AApplication g_oTheApp;

void AAreaTrigger::DestroyParticles()
{
    for (Toshi::TArray<ALensFlareParticles*>::Iterator it = m_apParticles.Begin(); it != m_apParticles.End(); ++it)
    {
        ALensFlareParticles* particles = *it;
        if (particles)
        {
            g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem()->StopParticles(particles);
        }
    }
    m_apParticles.SetCount(0);
}

// The edges of the area are drawn as lens flares
void AAreaTrigger::SetVisible(bool visible)
{
    if (visible)
    {
        if (m_apParticles.Count() != 0)
        {
            return;
        }
        m_apParticles.SetCount(4);
        int i;
        for (i = 0; i < 4; i++)
        {
            m_apParticles[i] = g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem()->CreateLensFlareParticles();
        }
        Toshi::TVector2 corners[5];
        corners[0] = m_oAreaTrigger.GetPosition(0);
        corners[1] = m_oAreaTrigger.GetPosition(1);
        corners[2] = m_oAreaTrigger.GetPosition(2);
        corners[3] = m_oAreaTrigger.GetPosition(3);
        corners[4] = m_oAreaTrigger.GetPosition(0);
        for (i = 0; i < 4; i++)
        {
            if (m_apParticles[i] != 0)
            {
                AddEdge(m_apParticles[i], corners[i], corners[i + 1]);
            }
        }
    }
    else
    {
        DestroyParticles();
    }
}
