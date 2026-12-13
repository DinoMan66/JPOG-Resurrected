// AMiniGameFollowCamera: the follow camera used in the mini games.
#include "AMiniGameFollowCamera.h"
#include "TNewDelete.h"
#include "TMath.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AMiniGameFollowCamera)

float AMiniGameFollowCamera::ConstMaxAltitude() const
{
    return -9.0f;
}

float AMiniGameFollowCamera::ConstMinAltitude() const
{
    return -9.0f;
}

float AMiniGameFollowCamera::ConstDefaultPitch() const
{
    return AFollowCamera::ConstDefaultPitch();
}

float AMiniGameFollowCamera::ConstMinDistance() const
{
    return 0.0f;
}

float AMiniGameFollowCamera::ConstMaxDistance() const
{
    return Toshi::TMath::MAXFLOAT;
}

float AMiniGameFollowCamera::ConstMaxPitch() const
{
    return -Toshi::TMath::PI;
}

float AMiniGameFollowCamera::ConstMinPitch() const
{
    return Toshi::TMath::PI;
}

AMiniGameFollowCamera::~AMiniGameFollowCamera()
{
}
