// ASeparateAnimation: an animation played on its own object.
#include "ASeparateAnimation.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ASeparateAnimation)

AAnimatableObject* ASeparateAnimation::GetAnimatableObject()
{
    return m_pAnimatableObject;
}

void ASeparateAnimation::Stop()
{
    StopSeparateAnimation(0);
}

void ASeparateAnimation::Play()
{
    PlaySeparateAnimation(0, true);
}

void ASeparateAnimation::Update(float deltaTime)
{
    if (m_pAnimatableObject)
    {
        if (m_uiFlags & 1)
        {
            float distance = 0.0f;
            m_pAnimatableObject->SetMovementAnim(deltaTime, 0.0f, distance, false, 0.001f);
        }
        m_pAnimatableObject->UpdateAnims(deltaTime, 0);
        if (m_uiFlags & 2)
        {
            UpdateWindFacing();
        }
    }
}
