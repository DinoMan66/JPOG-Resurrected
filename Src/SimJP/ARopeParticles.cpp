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
    return Toshi::TMath::Max(0, m_aPoints.Count() - 1);
}

unsigned int ARopeParticles::GetVertsPerNumParticles(unsigned int count)
{
    return count * (NumSections() * 8);
}

void ARopeParticles::ResetPoints()
{
    m_aPoints.Clear();
}

void ARopeParticles::SetRopeWidth(float width)
{
    m_fRopeWidth = width;
}

void ARopeParticles::Deinitialize()
{
    AParticles::Deinitialize();
}

void ARopeParticles::AddPoint(const Toshi::TVector3& point)
{
    m_aPoints.Add(point);
    m_oPosition = point;
}

ARopeParticles::ARopeParticles() : m_aPoints(10) {}

void ARopeParticles::Initialize()
{
    GetFirstAge(0) = 100.0f;
}
