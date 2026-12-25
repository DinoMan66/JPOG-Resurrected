// AAnimationSystem: the animation interface; this base version animates nothing.
#include "AAnimationSystem.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AAnimationSystem)

AAnimationSystem::AAnimationSystem()
{
}

bool AAnimationSystem::GetLastLockedPose(AModelInstanceData* instance, Toshi::TCString& pose)
{
    return false;
}

bool AAnimationSystem::SetAnimTime(AModelInstanceData* instance, AAnimationRef& animation, float time)
{
    return false;
}

float AAnimationSystem::GetAnimTime(AModelInstanceData* instance, AAnimationRef& animation)
{
    return -1.0f;
}

float AAnimationSystem::GetAnimMaxTime(AModelInstanceData* instance, AAnimationRef& animation)
{
    return -1.0f;
}

float AAnimationSystem::GetAnimMaxTime(AModelInstanceData* instance, unsigned int animation)
{
    return -1.0f;
}

void AAnimationSystem::GetTranslateDirect(AModelInstanceData* instance, Toshi::TVector3& direction)
{
}

void AAnimationSystem::GetFacingDirect(AModelInstanceData* instance, Toshi::TVector3& direction)
{
}

void AAnimationSystem::AttachUnit(AModelInstanceData* instance, AModelInstanceData* child, ALocator* parentLocator, ALocator* childLocator, const Toshi::TTransformObject* offset)
{
}

bool AAnimationSystem::DetachChildUnit(AModelInstanceData* instance, AModelInstanceData* child)
{
    return true;
}

void AAnimationSystem::SetNoTransformAttachedUnit(AModelInstanceData* instance)
{
}

void AAnimationSystem::UpdateAttachments()
{
}

void AAnimationSystem::UpdateMaterial(AModelInstanceData* instance)
{
}

void AAnimationSystem::SetUpdateModel(AModelInstanceData* instance, bool update)
{
}

const Toshi::TVector3& AAnimationSystem::GetRootNodeOffset(AModel* model)
{
    return Toshi::TVector3::VEC_ZERO;
}

const Toshi::TVector3& AAnimationSystem::GetRootNodeRotOffset(AModel* model)
{
    return Toshi::TVector3::VEC_ZERO;
}

bool AAnimationSystem::LoadKeyFrameLibrary(int library)
{
    return false;
}

bool AAnimationSystem::UnLoadKeyFrameLibrary(int library)
{
    return false;
}

bool AAnimationSystem::OnUpdate(float deltaTime)
{
    return true;
}

void AAnimationSystem::OnActivate()
{
}

void AAnimationSystem::OnDeactivate()
{
}

bool AAnimationSystem::LockLastPose(bool lock, AAnimationRef* animation, AModelInstanceData* instance)
{
    return false;
}

bool AAnimationSystem::OnCreate()
{
    return TTask::Create();
}
