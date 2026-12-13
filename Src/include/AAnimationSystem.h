// AAnimationSystem (SimJP.exe): the animation interface; this base version animates nothing.
#ifndef AANIMATIONSYSTEM_H
#define AANIMATIONSYSTEM_H
#include "TObject.h"
#include "TVector.h"
#include "AAnimatableObject.h"

namespace Toshi
{
class TCString;
class TTransformObject;
}
class ALocator;
struct AModel;

using Toshi::TClass;
using Toshi::TObject;

class AAnimationRef;
struct AModelInstanceData;

class AAnimationSystem : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AAnimationSystem)

public:
    virtual bool GetLastLockedPose(AModelInstanceData* instance, Toshi::TCString& pose);
    virtual bool SetAnimTime(AModelInstanceData* instance, AAnimationRef& animation, float time);
    virtual float GetAnimTime(AModelInstanceData* instance, AAnimationRef& animation);
    virtual float GetAnimMaxTime(AModelInstanceData* instance, AAnimationRef& animation);
    virtual float GetAnimMaxTime(AModelInstanceData* instance, unsigned int animation);
    virtual void GetTranslateDirect(AModelInstanceData* instance, Toshi::TVector3& direction);
    virtual void GetFacingDirect(AModelInstanceData* instance, Toshi::TVector3& direction);
    virtual void AttachUnit(AModelInstanceData* instance, AModelInstanceData* child, ALocator* parentLocator, ALocator* childLocator, const Toshi::TTransformObject* offset);
    virtual bool DetachChildUnit(AModelInstanceData* instance, AModelInstanceData* child);
    virtual void SetNoTransformAttachedUnit(AModelInstanceData* instance);
    virtual void UpdateAttachments();
    virtual void UpdateMaterial(AModelInstanceData* instance);
    virtual void SetUpdateModel(AModelInstanceData* instance, bool update);
    virtual void UpdateAllBones(AModelInstanceData* instance);
    virtual const Toshi::TVector3& GetRootNodeOffset(AModel* model);
    virtual const Toshi::TVector3& GetRootNodeRotOffset(AModel* model);
    virtual bool LoadKeyFrameLibrary(int library);
    virtual bool UnLoadKeyFrameLibrary(int library);
    virtual bool OnUpdate(float deltaTime);
    virtual void OnActivate();
    virtual void OnDeactivate();

private:
    /* 0x04 */ unsigned char m_unk04[0x20];

public:
    virtual bool LockLastPose(bool lock, AAnimationRef* animation, AModelInstanceData* instance);
};

#endif
