// AVisibleUnit::AddAnimBreakPoint: a sound at a point of an animation.
#define AANIMBREAKPOINT_SETBPDATA_INLINED
#include "AActiveUnit.h"
#include "AAnimatableObject.h"
#include "AAnimBreakpoint.h"
#include "AParam.h"
#include "AParams.h"

static AAnimFnPtrWrapper s_oGenSoundCallback = { &AVisibleUnit::GenSoundCallback };

// The time is not used: the sound always starts one frame (a thirtieth of a second) into the animation
void AVisibleUnit::AddAnimBreakPoint(int sound, float time, char* animationName)
{
    AAnimBreakpoint breakpoint;
    AParams params;
    ANamedAnimation animation(animationName);
    params.SetNumParams(2);
    params.SetParam(1, AParam(1.0f));
    params.SetParam(0, AParam(sound));
    breakpoint.SetBPData(2, 1.0f / 30.0f, params, s_oGenSoundCallback);
    m_pAnimatableObject->AddAnimBreakpoint(static_cast<OBJECT_ANIM_STATES>(animation.m_iState), Toshi::TCString(animation.m_oName.GetString(0)), &breakpoint);
}
