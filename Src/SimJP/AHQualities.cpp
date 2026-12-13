// AHQualities
#include "AEnclosureAnalyser.h"

int AHQualities::GetSpecialisedQuality() const
{
    return m_iSpecialisedQuality;
}

void AHQualities::SetVisibleDinosaurs(unsigned int flags)
{
    m_uiDinoSeenMask = flags;
}

AHQualities::AHQualities()
{
    m_iSpecialisedQuality = -1;
    m_unk14[0] = 0.0f;
    m_unk14[1] = 0.0f;
    m_unk14[2] = 0.0f;
}

AHQualities::~AHQualities()
{
}
