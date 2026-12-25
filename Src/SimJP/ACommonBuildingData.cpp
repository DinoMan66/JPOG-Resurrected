// ACommonBuildingData: the settings every building type shares.
#include "ACommonBuildingData.h"

bool ACommonBuildingData::IsDelayedThroughput() const
{
    return m_bDelayedThroughput;
}

float ACommonBuildingData::GetCrowdingEffect() const
{
    return m_fCrowdingEffect;
}

int ACommonBuildingData::GetMaxHealth() const
{
    return m_iMaxHealth;
}

int ACommonBuildingData::GetCapacity() const
{
    return m_iCapacity;
}

void __stdcall ACommonBuildingData::InitialiseStatic()
{
}

void __stdcall ACommonBuildingData::DeinitialiseStatic()
{
}

ACommonBuildingData::ACommonBuildingData()
{
    m_iCapacity = 0;
    m_iMaxHealth = 100;
    m_fCrowdingEffect = 0.0f;
    m_iCowerCapacity = 0;
    m_iStaffAnimNum = -1;
    m_iStaffAnimPlayNormal = -1;
    m_iStaffAnimPlayCower = -1;
    m_bDelayedThroughput = false;
}

ACommonBuildingData::~ACommonBuildingData()
{
}
