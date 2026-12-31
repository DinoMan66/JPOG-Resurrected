// Toshi::TGUIStyle: resizing the parameter list keeps the parameters that fit.
#include "TGUIStyle.h"
#include "TGUIStyleParameterInfo.h"
#include "TMath.h"
#include "TNewDelete.h"

namespace Toshi {

bool TGUIStyle::SetParameterCount(int count)
{
    int oldCount = m_ucParameterCount;
    if (count == oldCount)
    {
        return true;
    }
    if (count > 16 || count < 0)
    {
        return false;
    }
    TGUIStyleParameterInfo* oldInfos = m_pParameterInfos;
    if (count == 0)
    {
        m_pParameterInfos = 0;
    }
    else
    {
        m_pParameterInfos = new TGUIStyleParameterInfo[count];
        int i;
        for (i = 0; i < TMath::Min(count, oldCount); i++)
        {
            m_pParameterInfos[i] = oldInfos[i];
            m_pParameterInfos[i].m_iIndex = i;
        }
        for (; i < count; i++)
        {
            m_pParameterInfos[i].m_iIndex = i;
        }
    }
    delete[] oldInfos;
    m_ucParameterCount = static_cast<unsigned char>(count);
    return true;
}

} // namespace Toshi
