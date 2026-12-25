// AHeadOfficePerformanceData: how head office rates the park.
#include "AHeadOfficePerformanceData.h"
#include "TNewDelete.h"
#include "TSystem.h"
#include "TLString.h"
#include "TCString.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AHeadOfficePerformanceData)

bool AHeadOfficePerformanceData::IsCurrentlyMoneyGameOver()
{
    return m_bMoneyGameOver;
}

bool AHeadOfficePerformanceData::IsCurrentlyMoneyWarning()
{
    return m_bMoneyWarning;
}

AHeadOfficePerformanceData::FaceType AHeadOfficePerformanceData::GetCurrentFaceType()
{
    return m_eFaceType;
}

int AHeadOfficePerformanceData::GetCurrentMessageId()
{
    return m_iMessageId;
}

void AHeadOfficePerformanceData::HaveHadHerbSlaughter()
{
    m_bHadHerbSlaughter = true;
}

void AHeadOfficePerformanceData::HaveHadTornado(int deaths)
{
    m_bHadTornado = true;
    m_iTornadoDeaths += deaths;
}

void AHeadOfficePerformanceData::Clear()
{
    m_iMessageId = 0x2063;
    m_eFaceType = static_cast<FaceType>(0);
    m_bMoneyWarning = false;
    m_bMoneyGameOver = false;
    m_bHadAllDNA = false;
    m_bHadSecondDino = false;
    m_bHadLowScore = false;
    m_bHadOneDino = false;
    m_bHadDigTeam = false;
    m_bHadLowResearch = false;
    m_bHadLowDNA = false;
    m_bHadZeroStar = false;
    m_bHadFewBuildings = false;
    m_bHadNoNewDinosaurs = false;
    m_unk18 = false;
    m_bHadTornado = false;
    m_iTornadoDeaths = 0;
    m_bHadHerbSlaughter = false;
}

Toshi::TLString AHeadOfficePerformanceData::GetCurrentMessage()
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TLString message;
    message = locale->Get(m_iMessageId);
    return message;
}
