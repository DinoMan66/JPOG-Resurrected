// AServoMotor: the motor sound of a powered unit.
#include "AServoMotor.h"
#include "TNewDelete.h"
#include "ASoundManager.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AServoMotor)

AServoMotor::AServoMotor()
{
    m_iSoundChannel = -1;
    m_fBasePitchLevel = 0.0f;
    m_fMinPitchLevel = 0.0f;
    m_fMaxPitchLevel = 1.0f;
    m_fPitchScale = 1.0f;
    m_fVolume = 0.3f;
    m_bUnk1C = true;
    m_fMinSpeedTolerance = 0.2f;
}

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

void AServoMotor::SetVolume(const float& volume)
{
    m_fVolume = volume;
    if (m_iSoundChannel != -1)
    {
        g_oTheApp.GetRootTask()->GetSoundSystem()->SetVolume(m_iSoundChannel, volume);
        g_oTheApp.GetRootTask()->GetSoundSystem()->SetPaused(m_iSoundChannel, false);
    }
}

void AServoMotor::CreateSound(const Toshi::TVector3& position)
{
    if (m_iSoundChannel == -1)
    {
        m_iSoundChannel = g_oApplication.GetRootTask()->GetSoundSystem()->PlaySound3D(0x2e7, position, 1, 0.0f);
    }
}
