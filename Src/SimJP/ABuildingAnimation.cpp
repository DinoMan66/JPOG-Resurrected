// ABuildingAnimation: an animation a building plays; this base version does nothing.
#include "ABuildingAnimation.h"
#include "AAnimationRef.h"
#include "TNewDelete.h"
#include "AActiveUnit.h"
#include "AAnimatableObject.h"
#include "AUnitBuilding.h"
#include "AUnitFactoryUnitType.h"
#include "TSystem.h"
#include "PProperties.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ABuildingAnimation)

ABuildingAnimation::ABuildingAnimation()
    : m_pOwnerProxy(0),
      m_iLocatorID(0)
{
}

bool ABuildingAnimation::Serialise(ASaveData& data)
{
    return true;
}

bool ABuildingAnimation::Deserialise(ASaveData& data)
{
    return true;
}

void ABuildingAnimation::Update(float deltaTime)
{
}

bool ABuildingAnimation::DoesMatchAnimationName(const Toshi::TCString& name)
{
    return false;
}

void ABuildingAnimation::Play()
{
}

void ABuildingAnimation::Stop()
{
}

int ABuildingAnimation::GetPathCodeForName(Toshi::TPCString& name)
{
    return 0;
}

bool ABuildingAnimation::CanPathUserEnter(AUnit& user, int path)
{
    return true;
}

bool ABuildingAnimation::CanPathUserExit(AUnit& user, int path)
{
    return true;
}

void ABuildingAnimation::PathUserEnter(AUnit& user, int path)
{
}

void ABuildingAnimation::PathUserExit(AUnit& user, int path)
{
}

void ABuildingAnimation::SetLightingNode(Toshi::TLightingNode* node)
{
}

void ABuildingAnimation::OnRenderChange(bool visible)
{
}

int ABuildingAnimation::GetLocatorID()
{
    return m_iLocatorID;
}

const AUnitBuilding& ABuildingAnimation::GetOwnerBuilding() const
{
    return *reinterpret_cast<AUnitBuilding*>(m_pOwnerProxy->m_pUnit);
}

AUnitBuilding& ABuildingAnimation::GetOwnerBuilding()
{
    return *reinterpret_cast<AUnitBuilding*>(m_pOwnerProxy->m_pUnit);
}

bool ABuildingAnimation::DoesSerialise()
{
    return false;
}

void ABuildingAnimation::StopAnimation(const Toshi::TPCString& name)
{
    static_cast<AVisibleUnit*>(m_pOwnerProxy->GetUnit())->GetAnimatableObject()->StopAnimExplicit(static_cast<OBJECT_ANIM_STATES>(0x1F), *name);
}

bool ABuildingAnimation::IsAnimationPlaying(const Toshi::TPCString& name) const
{
    return static_cast<AVisibleUnit*>(m_pOwnerProxy->GetUnit())->GetAnimatableObject()->IsAnimExplicitPlaying(static_cast<OBJECT_ANIM_STATES>(0x1F), *name, false);
}

void ABuildingAnimation::PlayAnimation(const Toshi::TPCString& name, bool reverse, bool lockLastPose)
{
    AAnimatableObject* object = static_cast<AVisibleUnit*>(m_pOwnerProxy->GetUnit())->GetAnimatableObject();
    float speed = reverse ? -1.0f : 1.0f;
    if (object->PlayAnimExplicit(static_cast<OBJECT_ANIM_STATES>(0x1F), *name, AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, speed,
                                 AAnimationRef::DEFAULT_NOTIFY_MODE, AAnimationRef::DEFAULT_ANIM_PRIORITY, 0.0f, 0.0f, AAnimationRef::DEFAULT_ANIM_START,
                                 AAnimationRef::DEFAULT_ANIM_END) &&
        lockLastPose)
    {
        object->SetLockLastPose(static_cast<OBJECT_ANIM_STATES>(0x1F), *name, true);
    }
}

void ABuildingAnimation::PlayAnimationInstant(const Toshi::TPCString& name)
{
    AAnimatableObject* object = static_cast<AVisibleUnit*>(m_pOwnerProxy->GetUnit())->GetAnimatableObject();
    unsigned int id;
    if (object->GetAnimationID(static_cast<OBJECT_ANIM_STATES>(0x1F), *name, id))
    {
        AAnimationRef* animation = const_cast<AAnimationRef*>(object->PlayAnimExplicitInstant(
            static_cast<OBJECT_ANIM_STATES>(0x1F), id, AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, AAnimationRef::DEFAULT_ANIM_LOOP,
            AAnimationRef::DEFAULT_NOTIFY_MODE, AAnimationRef::DEFAULT_ANIM_PRIORITY, AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION,
            AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION, AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END, false));
        if (animation)
        {
            object->SetLockLastPose(static_cast<OBJECT_ANIM_STATES>(0x1F), *name, true);
            object->SetAnimParamsDirect(animation, 1.0f, 1.0f, object->GetAnimLength(animation));
        }
    }
}

// Creates the animation of the class that the properties name
ABuildingAnimation* ABuildingAnimation::CreateBuildingAnimation(AUnitBuilding& building, int locatorID, const PProperties* properties)
{
    if (!properties)
    {
        return 0;
    }
    Toshi::TPCString className;
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString s_sType = pool->Get("Type");
    AUnitFactoryUnitType::GetUnitAttribute(className, s_sType, properties);
    const Toshi::TClass* animationClass = Toshi::TClass::Find(className->GetString(0), &m_sClass);
    if (!animationClass)
    {
        return 0;
    }
    ABuildingAnimation* animation = static_cast<ABuildingAnimation*>(animationClass->CreateObject());
    animation->m_pOwnerProxy = building.m_oProxy;
    animation->Create(building, locatorID, properties);
    return animation;
}
