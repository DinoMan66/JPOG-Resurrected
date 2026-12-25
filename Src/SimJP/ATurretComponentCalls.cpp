// ATurretComponent: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "ATurretComponent.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

void ATurretComponent::CanSetControlTurretState(bool& canSet, bool& isSet)
{
    canSet = isSet = CanControlGun();
}

extern float g_8c5094; // the shortest burst
extern float g_8c5098; // the shortest silence

float ATurretComponent::GetRandomSilenceTime()
{
    return g_oTheApp.GetRootTask()->GetRandom().GetFloat() + g_8c5098;
}

float ATurretComponent::GetRandomBurstTime()
{
    return g_oTheApp.GetRootTask()->GetRandom().GetFloat() + g_8c5094;
}
