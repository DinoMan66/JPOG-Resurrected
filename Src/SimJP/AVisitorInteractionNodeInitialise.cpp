// AVisitorInteractionNode: creation.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AVisitorInteractionNode.h"
#include "AUnitFactoryUnitType.h"

bool AVisitorInteractionNode::Initialise(const PProperties* properties)
{
    Toshi::TPCString animation;
    AUnitFactoryUnitType::GetUnitAttribute(animation, "Animation", properties);
    m_oAnimation.Initialise(animation->GetString(0));
    AUnitFactoryUnitType::GetUnitAttribute(m_iMaxInstances, "MaxInstances", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fSpawnPeriod, "SpawnPeriod", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fSpawnChance, "SpawnChance", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fCheckPeriod, "CheckPeriod", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iLowPopulationCount, "LowPopulationCount", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iAllowedWeather, "AllowedWeather", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fDesiredSpeed, "DesiredSpeed", properties);
    return true;
}

AVisitorInteractionNode::AVisitorInteractionNode()
    : m_iMaxInstances(0), m_fSpawnPeriod(-1.0f), m_fSpawnChance(0.0f), m_iAllowedWeather(-1), m_fDesiredSpeed(0.0f),
      m_fCheckPeriod(0.0f), m_iLowPopulationCount(10), m_iNumInteractions(0), m_fLastInteractionTime(0.0f), m_unk40(0.0f)
{
}
