// AVisBalloonComponent: when the balloon next comes down.
#include "AVisBalloonComponent.h"
#include "AApplication.h"
#include "ARootTask.h"

void AVisBalloonComponent::CalcNextCrashTime()
{
    m_fTimeUntilCrash = g_oApplication.GetRootTask()->GetRandom().GetFloat2() * 300.0f + 600.0f;
}
