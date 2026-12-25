// AServoMotor: stopping the motor sound.
#include "AServoMotor.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ASoundManager.h"

void AServoMotor::DestroySound()
{
    if (m_iSoundChannel != -1)
    {
        g_oApplication.GetRootTask()->GetSoundSystem()->StopSound(m_iSoundChannel);
        m_iSoundChannel = -1;
    }
}
