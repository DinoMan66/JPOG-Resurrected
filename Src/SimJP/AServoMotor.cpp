// AServoMotor: the motor sound of a powered unit.
#include "AServoMotor.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AServoMotor)

void AServoMotor::SetMinSpeedTolerance(const float& value)
{
    m_fMinSpeedTolerance = value;
}

void AServoMotor::SetPitchScale(const float& value)
{
    m_fPitchScale = value;
}

void AServoMotor::SetBasePitchLevel(const float& value)
{
    m_fBasePitchLevel = value;
}

void AServoMotor::SetMaxPitchLevel(const float& value)
{
    m_fMaxPitchLevel = value;
}

void AServoMotor::SetMinPitchLevel(const float& value)
{
    m_fMinPitchLevel = value;
}

const int& AServoMotor::GetSoundChannel()
{
    return m_iSoundChannel;
}

bool AServoMotor::SoundPlaying()
{
    return m_iSoundChannel != -1;
}
