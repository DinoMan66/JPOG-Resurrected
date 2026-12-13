// ARopeParticles: the particles that draw a rope.
#include "TNewDelete.h"
#include "ARopeParticles.h"
#include "TMath.h"

unsigned int ARopeParticles::GetMinNumParticles()
{
    return m_usNumParticles;
}

bool ARopeParticles::IsVisible()
{
    return true;
}

bool ARopeParticles::Update(float deltaTime)
{
    return true;
}

int ARopeParticles::NumSections()
{
    return Toshi::TMath::Max(0, m_iNumPoints - 1);
}

unsigned int ARopeParticles::GetVertsPerNumParticles(unsigned int count)
{
    return count * (NumSections() * 8);
}

void ARopeParticles::ResetPoints()
{
    if (m_pPoints)
        delete[] m_pPoints;
    m_pPoints = 0;
    m_unk64 = 0;
    m_iNumPoints = 0;
}

void ARopeParticles::SetRopeWidth(float width)
{
    m_fRopeWidth = width;
}
