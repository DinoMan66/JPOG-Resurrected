// AVisitorInterface: saving and loading.
#include "AVisitorInterface.h"
#include "ASaveData.h"

bool AVisitorInterface::Serialise(ASaveData& data)
{
    SerialiseSteeringObject(data);
    data.PutValue("VisitorDrives", m_afDrive, 6);
    data.PutValue("VisitorEntryFee", m_uiEntryFee);
    data.PutValue("WanderRandomCount", m_ucWanderRandomCount);
    data.PutValue("Flags", m_usFlags);
    data.PutValue("EntryTime", m_fEntryTime);
    data.PutValue("Cash", m_uiCash);
    data.PutValue("ExpectedFee", m_uiExpectedPayment);
    data.PutValue("VisitorType", m_ucType);
    data.PutValue("ExperienceModifierIndex", m_ucExperienceModifierIndex);
    data.PutValue("MsgStyle", m_ucMsgStyle);
    data.PutValue("DinoCheckCount", m_fDinoCheckCount);
    data.PutValue("CurrentThought", static_cast<unsigned char>(m_cThought));
    data.PutValue("CurrentIcon", static_cast<unsigned char>(m_ucIcon));
    data.PutValue("CurrentState", static_cast<unsigned char>(m_cState));
    data.PutValue("TimeThought", m_fTimeThought);
    data.PutValue("TimeIcon", m_fTimeIcon);
    data.PutValue("TimeState", m_fTimeState);
    data.PutValue("StateCount", m_ucStateCount);
    data.PutValue("FirstNameIndex", m_oName.m_ucFirstNameIndex);
    data.PutValue("LastNameIndex", m_oName.m_ucLastNameIndex);
    data.PutValue("LocationIndex", m_oName.m_ucLocationIndex);
    data.PutValue("AttractionNum", m_cAttractionNum);
    data.PutValue("NumAestheticBoosts", m_ucNumAestheticBoosts);
    data.PutValue("SteerInteractionCheckTime", m_fUnkC8);
    m_oDinoExperience.Serialise(data);
    data.PutValue("IgnoreDinoTime", m_ucIgnoreDinoTime);
    data.PutValue("LastAttractionBuildingId", m_uiLastAttractionBuildingId);
    return true;
}
