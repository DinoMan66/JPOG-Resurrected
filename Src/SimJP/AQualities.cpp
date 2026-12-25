// AQualities
#include "AActionValues.h"
#include "AParkManager.h"
#include "ADNAManager.h"
#include "ADinoList.h"

float __stdcall AQualities::GetOONumTypes()
{
    return 1.0f / NUM_QUALITIES;
}

float AQualities::GetValue(AQualities::QualityTypes type) const
{
    return m_afValues[type];
}

unsigned int AQualities::GetDinoSeenMask() const
{
    return m_uiDinoSeenMask;
}

AQualities::AQualities()
{
    m_uiDinoSeenMask = 0;
    m_afValues[0] = 0.0f;
    m_afValues[1] = 0.0f;
    m_afValues[2] = 0.0f;
}

AQualities::~AQualities()
{
}

int AQualities::GetBestDinoSeenWorth() const
{
    // the best worth of all the species seen (one bit per species type)
    int best = 0;
    for (int type = 0; type < 32; type++)
    {
        if ((m_uiDinoSeenMask & (1 << type)) != 0)
        {
            int worth = AParkManager::GetDNAManager()->GetDinoList()->GetDinoInfo(type)->GetWorth();
            best = Toshi::TMath::Max(worth, best);
        }
    }
    return best;
}
