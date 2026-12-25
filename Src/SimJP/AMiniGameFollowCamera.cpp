// AMiniGameFollowCamera: the follow camera used in the mini games.
#include "AMiniGameFollowCamera.h"
#include "TNewDelete.h"
#include "TMath.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AMiniGameFollowCamera)

AMiniGameFollowCamera::AMiniGameFollowCamera()
{
    m_fExtraDist = 0.0f;
    SetFlag(static_cast<FLAGS>(0x16), false);
}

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

// The field of view eases back to the default value
bool AMiniGameFollowCamera::OnUpdate(float deltaTime)
{
    bool result = AFollowCamera::OnUpdate(deltaTime);
    SetFieldOfView(Toshi::TMath::LERP(m_fFieldOfView, DEFAULT_FIELDOFVIEW, deltaTime * 2.0f));
    return result;
}

const ACamera& AMiniGameFollowCamera::operator=(const ACamera& other)
{
    AFollowCamera::operator=(other);
    SetFlag(static_cast<FLAGS>(0x16), false);
    SetDistance(GetDesiredDist(), true);
    return *this;
}
