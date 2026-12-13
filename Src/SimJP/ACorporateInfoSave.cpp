// ACorporateInfo: saving and loading.
#include "AMission.h"
#include "ASaveData.h"

bool ACorporateInfo::Serialise(ASaveData& data)
{
    data.PutValue("CphilFinal", m_fCphilFinal);
    data.PutValue("Cphil", m_fCphil);
    data.PutValue("NextUpdateTime", m_fNextUpdateTime);
    return true;
}

bool ACorporateInfo::Deserialise(ASaveData& data)
{
    data.GetClassVersion(m_sClass);
    data.GetValue("CphilFinal", m_fCphilFinal);
    data.GetValue("Cphil", m_fCphil);
    data.GetValue("NextUpdateTime", m_fNextUpdateTime);
    if (data.GetClassVersionMinor(m_sClass) <= 0)
    {
        float nextMarketUpdateTime;
        data.GetValue("NextMarketUpdateTime", nextMarketUpdateTime);
    }
    return true;
}
