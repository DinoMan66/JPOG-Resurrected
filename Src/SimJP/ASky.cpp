// ASky: the sky dome and its clouds.
#include "ASky.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ASky)

void ASky::ReadValsFromFile()
{
}

float ASky::GetSkyRadius() const
{
    return m_fSkyRadius;
}

ACloudParticles* ASky::GetClouds()
{
    return m_pClouds;
}

const Toshi::TVector3& ASky::GetBackTopColour()
{
    return m_oBackTopColour;
}

const Toshi::TVector3& ASky::GetBackBotColour()
{
    return m_oBackBotColour;
}

const Toshi::TVector3& ASky::GetFrontTopColour()
{
    return m_oFrontTopColour;
}

const Toshi::TVector3& ASky::GetFrontBotColour()
{
    return m_oFrontBotColour;
}
