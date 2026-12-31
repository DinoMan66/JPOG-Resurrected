// ADebugCamera: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "ADebugCamera.h"
#include "TNewDelete.h"
#include "TMath.h"

extern float g_8b65c8;
extern float g_d0f87c;
extern float g_d0f880;
extern float g_d0f884;

ADebugCamera::ADebugCamera()
{
    SetDefaultValues();
    SetCameraFlags();
}

// Only the flags of this camera are set again; nothing is taken over from the other one
const ACamera& ADebugCamera::operator=(const ACamera& other)
{
    SetCameraFlags();
    return *this;
}
