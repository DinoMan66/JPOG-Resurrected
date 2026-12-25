// AParams: construction. A new list holds no parameters.
#include "AParams.h"

AParams::AParams()
{
    m_iNumParams = 0;
}

AParams::~AParams()
{
    if (m_iNumParams > 0)
    {
        delete[] m_pParams;
    }
}

AParams::AParams(const AParams& other)
{
    int numParams = other.m_iNumParams;
    SetNumParams(numParams);
    for (int i = 0; i < numParams; i++)
    {
        SetParam(i, other.m_pParams[i]);
    }
}

AParams& AParams::operator=(const AParams& other)
{
    int numParams = other.m_iNumParams;
    SetNumParams(numParams);
    for (int i = 0; i < numParams; i++)
    {
        SetParam(i, other.m_pParams[i]);
    }
    return *this;
}
