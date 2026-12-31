// ACorporateInfo
#include "AMission.h"
#include "TNewDelete.h"

extern float g_8c4a08;
extern float g_8c49fc;
extern float g_8c49f8;
extern float g_d2d3cc;

void ACorporateInfo::ForceSetCphil(float value)
{
    m_fCphil = value;
}

void ACorporateInfo::Create()
{
}

void __stdcall ACorporateInfo::DeinitialiseStatic()
{
}

void __stdcall ACorporateInfo::InitialiseStatic()
{
}

Toshi::TClass& ACorporateInfo::GetClass() const
{
    return m_sClass;
}

float ACorporateInfo::GetCurrentTaxRate()
{
    return g_d2d3cc;
}

Toshi::TObject* __stdcall ACorporateInfo::CreateObjectInPlace(void* memory)
{
    return new (memory) ACorporateInfo;
}

Toshi::TObject* __stdcall ACorporateInfo::CreateObject()
{
    return new ACorporateInfo;
}

float ACorporateInfo::GetCurrentCPHIL()
{
    return m_fCphil;
}

ACorporateInfo::INGENCEO ACorporateInfo::GetCurrentCEO() const
{
    return m_fCphil < 0.6f ? (INGENCEO)1 : (INGENCEO)0;
}

ACorporateInfo::ACorporateInfo()
{
    m_fCphilFinal = g_8c49f8;
    m_fCphil = g_8c49fc;
    m_fNextUpdateTime = g_8c4a08;
}
