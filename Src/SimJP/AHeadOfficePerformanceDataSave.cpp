// AHeadOfficePerformanceData: saving and loading.
#include "AHeadOfficePerformanceData.h"
#include "ASaveData.h"

bool AHeadOfficePerformanceData::Serialise(ASaveData& data)
{
    data.PutValue("CurrentMessage", m_iMessageId);
    data.PutValue("HadAllDNA", m_bHadAllDNA);
    data.PutValue("HadSecondDino", m_bHadSecondDino);
    data.PutValue("HadLowScore", m_bHadLowScore);
    data.PutValue("HadOneDino", m_bHadOneDino);
    data.PutValue("HadDigTeam", m_bHadDigTeam);
    data.PutValue("HadLowResearch", m_bHadLowResearch);
    data.PutValue("HadLowDNA", m_bHadLowDNA);
    data.PutValue("HadZeroStar", m_bHadZeroStar);
    data.PutValue("HadFewBuildings", m_bHadFewBuildings);
    data.PutValue("HadNoNewDinosaurs", m_bHadNoNewDinosaurs);
    int faceType = m_eFaceType;
    data.PutValue("FaceType", faceType);
    data.PutValue("TornadoOccurred", m_bHadTornado);
    data.PutValue("TornadoFatalities", m_iTornadoDeaths);
    data.PutValue("HerbSlaughterOccurred", m_bHadHerbSlaughter);
    return true;
}

bool AHeadOfficePerformanceData::Deserialise(ASaveData& data)
{
    unsigned short version = data.GetClassVersionMajor(m_sClass);
    data.GetValue("CurrentMessage", m_iMessageId);
    data.GetValue("HadAllDNA", m_bHadAllDNA);
    data.GetValue("HadSecondDino", m_bHadSecondDino);
    data.GetValue("HadLowScore", m_bHadLowScore);
    data.GetValue("HadOneDino", m_bHadOneDino);
    data.GetValue("HadDigTeam", m_bHadDigTeam);
    data.GetValue("HadLowResearch", m_bHadLowResearch);
    data.GetValue("HadLowDNA", m_bHadLowDNA);
    data.GetValue("HadZeroStar", m_bHadZeroStar);
    data.GetValue("HadFewBuildings", m_bHadFewBuildings);
    data.GetValue("HadNoNewDinosaurs", m_bHadNoNewDinosaurs);
    if (version >= 2)
    {
        int faceType = 0;
        data.GetValue("FaceType", faceType);
        m_eFaceType = static_cast<FaceType>(faceType);
        if (version >= 3)
        {
            data.GetValue("TornadoOccurred", m_bHadTornado);
            data.GetValue("TornadoFatalities", m_iTornadoDeaths);
            data.GetValue("HerbSlaughterOccurred", m_bHadHerbSlaughter);
        }
    }
    return true;
}
