// ASeparateAnimation: an object of its own next to the building.
#include "ASeparateAnimation.h"
#include "AAnimatableObject.h"
#include "AInstanceNode.h"
#include "AUnitBuilding.h"
#include "AParkManager.h"
#include "AWeatherManager.h"
#include "ASteer.h"
#include "AToshiAnimationSystem.h"
#include "TGFXFileInstanceObject.h"
#include "TTransformObject.h"
#include "ALocator.h"
#include "TLightingNode.h"
#include "TNewDelete.h"

ASeparateAnimation::ASeparateAnimation()
    : m_pAnimatableObject(0), m_uiFlags(0.0f)
{
}

ASeparateAnimation::~ASeparateAnimation()
{
    delete m_pAnimatableObject;
}

void ASeparateAnimation::SetLightingNode(Toshi::TLightingNode* node)
{
    if (m_pAnimatableObject)
    {
        Toshi::TGFXFileInstanceObject* instance = m_pAnimatableObject->GetModelInstance()->m_pInstanceNode->GetInstance();
        if (instance)
        {
            instance->GetTransformObject()->SetParent(node);
        }
    }
}

void ASeparateAnimation::AttachObject(const Toshi::TQuaternion& facing, bool attach)
{
    ALocator* locator = GetLocator();
    if (m_pAnimatableObject)
    {
        m_pAnimatableObject->SetVisible(true);
        if (locator)
        {
            if (attach)
            {
                m_pAnimatableObject->AttachToUnit(GetOwnerBuilding().GetAnimatableObject(), locator, 0);
            }
            else
            {
                m_pAnimatableObject->SetUpdateModel(false);
            }
            locator->GetTranslate(m_oPosition);
        }
        else
        {
            ASteer& steer = GetOwnerBuilding().GetSteer();
            Toshi::TVector3 position;
            Toshi::TVector3 direction;
            steer.GetPosition(position);
            steer.GetFacingDir(direction);
            Toshi::TQuaternion::RotateVector(direction, facing, direction);
            m_pAnimatableObject->SetTranslateDirect(position);
            m_pAnimatableObject->SetFacingDirect(direction);
            m_oPosition = position;
        }
    }
}

void ASeparateAnimation::UpdateWindFacing()
{
    m_pAnimatableObject->SetQuatDirect(AParkManager::GetWeatherManager()->GetWindObjectFacing());
    AAnimatableObject* object = m_pAnimatableObject;
    object->SetTranslateDirect(m_oPosition);
}

void ASeparateAnimation::OnRenderChange(bool visible)
{
    m_pAnimatableObject->GetModelInstance()->m_pInstanceNode->GetInstance()->SetVisible(visible);
}

void ASeparateAnimation::StopSeparateAnimation(int index)
{
    if (m_pAnimatableObject)
    {
        m_pAnimatableObject->StopAnim(m_aAnimations[index]);
    }
}

void ASeparateAnimation::PlaySeparateAnimation(int index, bool loop)
{
    if (m_pAnimatableObject)
    {
        m_pAnimatableObject->PlayAnim(m_aAnimations[index], loop, false);
    }
}
