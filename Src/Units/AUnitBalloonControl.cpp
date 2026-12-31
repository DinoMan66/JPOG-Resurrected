// AUnitBalloon::Imp_UpdateControl: a crashed balloon breaks free of its basket, floats up and away, then goes.
#include "UnitsClasses.h"

// The constants are SimJP's (AConstants.h); only the accessor is needed here.
class SIMJP_API AConstants
{
public:
    static float GetFloatConstant(int constant)
    {
        return m_aFloatConstants[constant];
    }

private:
    static float m_aFloatConstants[];
};

void AUnitBalloon::Imp_UpdateControl(float deltaTime)
{
    switch (m_iState)
    {
    case 0:
        break;
    case 4:
        m_fWaitDestroy -= deltaTime;
        if (m_fWaitDestroy < 0.0f)
        {
            m_iState = 5;
        }
        break;
    case 5:
        m_iState = 6;
        m_pAnimatableObject->SetVisible(false);
        UnitExitPark();
        break;
    case 1:
    {
        // The balloon leaves the basket where its locator is and tumbles from there
        ALocator* locator = m_pAnimatableObject->GetLocatorSet()->GetLocator(m_scoBalloonLocatorName);
        locator->GetTranslate(m_oDetachedBalloonPos);
        locator->GetQuaternion(m_oDetachedBalloonFacing);
        m_pBalloon->DetachFromUnit(0);
        m_pBalloon->SetVisible(true);
        m_pBalloon->SetRender(true, false);
        m_oDynamics.Initialise();
        m_oDynamics.SetBounceFactor(AConstants::GetFloatConstant(483));
        m_oDynamics.SetFriction(AConstants::GetFloatConstant(484));
        m_oDynamics.SetCollisionRadius(AConstants::GetFloatConstant(485));
        m_oDynamics.SetRollSpeedToVelocityRatio(AConstants::GetFloatConstant(486));
        m_oDynamics.SetYawSpeedToVelocityRatio(AConstants::GetFloatConstant(487));
        m_oDynamics.SetEuler(0.0f, 0.0f);
        m_oDynamics.TumbleEffect_EmitDust(true);
        m_oDynamics.UseIntegration_Euler();
        m_oDynamics.StartTumbleEffect(Toshi::TVector3(3.0f, 0.0f, 1.0f));
        m_oDynamics.SetCurrentPosition(m_oLastPos);
        m_oDynamics.SetCurrentOrientation(m_oLastFacing);
        Toshi::TVector3 velocity = m_pSteer->GetVelocity();
        m_oDynamics.SetCurrentVelocity(velocity);
        SwitchSteeringClass(AStationarySteer::m_sClass);
        m_fDetachedBalloonVelocity = 0.0f;
        m_iState = 2;
        break;
    }
    case 3:
        break;
    case 2:
    {
        // The balloon rises faster and faster (up is -y) until it is out of sight
        m_oDynamics.OnUpdate(deltaTime);
        m_fDetachedBalloonVelocity += m_scfDetachedBalloonAccel * deltaTime;
        float height = -deltaTime * m_fDetachedBalloonVelocity + m_oDetachedBalloonPos.y;
        if (-height > m_scfDetachedBalloonMaxHeight)
        {
            height = -100.0f;
        }
        m_oDetachedBalloonPos.y = height;
        if (m_oDynamics.IsAtRest() && -height >= m_scfDetachedBalloonMaxHeight)
        {
            m_iState = 3;
        }
        break;
    }
    }
}
