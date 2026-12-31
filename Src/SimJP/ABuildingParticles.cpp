// ABuildingParticles: one particle effect of a building, placed on a locator of its model.
#include "ABuildingParticles.h"
#include "AApplication.h"
#include "AGameController.h"
#include "ALocator.h"
#include "AParticleSystem.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;
extern int g_84d120;        // how many objects of this class there are

ABuildingParticles::ABuildingParticles(ALocator* locator)
    : m_iUpperLimit(0), m_iLowerLimit(0), m_iValue(1000), m_iTarget(1000), m_iType(-1), m_iFlags(1), m_pParticles(0)
{
    locator->GetTranslate(m_oPosition);
    locator->GetForward(m_oDirection);
    g_84d120++;
}

ABuildingParticles::~ABuildingParticles()
{
    f4e4660();
    g_84d120--;
}

void ABuildingParticles::f4e4660()
{
    if (m_pParticles)
    {
        g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem()->StopParticles(m_pParticles);
        m_pParticles = 0;
    }
}
