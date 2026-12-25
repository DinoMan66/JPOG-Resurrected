// AHelicopterSteer: the commands and the target they set.
#include "AHelicopterSteer.h"
#include "TMath.h"

extern "C" double __cdecl fabs(double value);

extern "C" double __cdecl atan2(double y, double x);

void AHelicopterSteer::Command_TranslateWorld(const Toshi::TVector2& amount)
{
    Toshi::TVector3 relative;
    relative = GetRelativeToVehicle(Toshi::TVector3(amount.x, 0.0f, amount.y));
    m_oTranslateControl.x = relative.x;
    m_oTranslateControl.y = relative.z;
}

void AHelicopterSteer::Command_Translate(const Toshi::TVector2& amount)
{
    if (static_cast<float>(fabs(amount.x)) > Toshi::TMath::FLOATEPSILON)
    {
        m_oTranslateControl.x = amount.x;
    }
    if (static_cast<float>(fabs(amount.y)) > Toshi::TMath::FLOATEPSILON)
    {
        m_oTranslateControl.y = amount.y;
    }
}

void AHelicopterSteer::Command_Rotate(float amount)
{
    if (static_cast<float>(fabs(amount)) > Toshi::TMath::FLOATEPSILON)
    {
        m_fRotateControl = amount;
    }
}

void AHelicopterSteer::Command_Elevate(float amount)
{
    if (static_cast<float>(fabs(amount)) > Toshi::TMath::FLOATEPSILON)
    {
        m_fElevateControl = amount;
    }
}

void AHelicopterSteer::Command_FlyToStrafe(AUnit& unit, float height, float angle, float minDistance, float maxDistance)
{
    InitTargetData(unit, height);
    m_fTargetMaxStrafeDist = maxDistance;
    m_fTargetMinStrafeDist = minDistance;
    m_bTargetAngleValid = true;
    m_fTargetAngle = angle;
    SetCommandMode(static_cast<CommandMode>(3));
}

float AHelicopterSteer::AngleBetween(const Toshi::TVector2& from, const Toshi::TVector2& to) const
{
    float dot = Toshi::TVector2::DotProduct(from, to);
    return static_cast<float>(atan2(-Toshi::TVector2::CrossProduct(to, from), dot));
}

bool AHelicopterSteer::AtFlightHeight() const
{
    float height = Toshi::TMath::Min(-(GetTerrainHeightAt(m_oPosition) + m_oPosition.y), m_cfMaxFlightHeight);
    return height >= m_fFlightHeight && height <= m_fFlightHeight + m_cfFlightBandHeight;
}

void AHelicopterSteer::UpdateAesthetics(float deltaTime)
{
    float roll = m_oActualTranslateControl.y;
    m_fRollAesthetic = Toshi::TMath::LERP(m_fRollAesthetic, roll, 0.5f);
    float pitch = m_oActualTranslateControl.x;
    Toshi::TMath::Clip(pitch, -1.0f, 1.0f);
    m_fPitchAesthetic = Toshi::TMath::LERP(m_fPitchAesthetic, pitch, 0.5f);
}

void AHelicopterSteer::StopMovement()
{
    AAirSteer::StopMovement();
    m_oOrientation = Toshi::TVector2::VEC_ZERO;
    m_fElevateControl = 0.0f;
    m_oTranslateControl = Toshi::TVector2::VEC_ZERO;
    m_fRotateControl = 0.0f;
}

void AHelicopterSteer::Command_Land(const Toshi::TVector3& point, const Toshi::TVector3& direction)
{
    InitTargetData(point, 0.0f);
    m_bTargetDirValid = true;
    m_oTargetDir = direction;
    SetCommandMode(static_cast<CommandMode>(4));
}
