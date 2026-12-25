// AAnimationSystem (SimJP.exe): the animation interface; this base version animates nothing.
#ifndef AANIMATIONSYSTEM_H
#define AANIMATIONSYSTEM_H
#include "TTask.h"
#include "TVector.h"
#include "AAnimatableObject.h"

namespace Toshi
{
class TCString;
class TGFXFileInstanceObject;
class TQuaternion;
class TResource;
class TTransformObject;
}
class AAnimatableObjectCreateData;
class AAnimatableObjectType;
class ALocator;
class AModelRepos;
struct AModel;

using Toshi::TClass;
using Toshi::TObject;

class AAnimationRef;
enum ANIMATION_PARAM { };
struct AModelInstanceData;

class AAnimationSystem : public Toshi::TTask
{
    TOSHI_DECLARE_CLASS(AAnimationSystem)

public:
    virtual ~AAnimationSystem();

public:
    AAnimationSystem();

    // the virtual functions in the order of the exported vtable (slots 5 to 54)
    virtual bool OnCreate() = 0;
    virtual bool OnUpdate(float) = 0;
    virtual void OnDestroy() = 0;
    virtual void OnActivate() = 0;
    virtual void OnDeactivate() = 0;
    virtual bool PreCacheModel(const Toshi::TCString&) = 0;
    virtual void DestroyAllModels() = 0;
    virtual AModelInstanceData* InstantiateNewModel(AAnimatableObjectCreateData&, Toshi::TResource*) = 0;
    virtual AAnimatableObjectType* GetAnimationMapping(const Toshi::TCString&) = 0;
    virtual bool DeInitialiseModel(AModelInstanceData*) = 0;
    virtual void Render() = 0;
    virtual bool AddAnimationControlled(AAnimationRef&, AModelInstanceData*) = 0;
    virtual bool RemoveAnimation(AAnimationRef&, AModelInstanceData*) = 0;
    virtual bool StopAnimation(AAnimationRef&, AModelInstanceData*) = 0;
    virtual bool ModifyAnimationParams(AAnimationRef&, AModelInstanceData*) = 0;
    virtual bool SetAnimationParam(AAnimationRef&, ANIMATION_PARAM, AModelInstanceData*) = 0;
    virtual bool IsAnimationPlaying(AAnimationRef&, AModelInstanceData*) = 0;
    virtual bool LockLastPose(bool, AAnimationRef*, AModelInstanceData*);
    virtual bool GetLastLockedPose(AModelInstanceData*, Toshi::TCString&);
    virtual bool SetAnimTime(AModelInstanceData*, AAnimationRef&, float);
    virtual float GetAnimTime(AModelInstanceData*, AAnimationRef&);
    virtual float GetAnimMaxTime(AModelInstanceData*, AAnimationRef&);
    virtual float GetAnimMaxTime(AModelInstanceData*, unsigned int);
    virtual void SetScaleDirect(AModelInstanceData*, const Toshi::TVector3&) = 0;
    virtual void SetQuatDirect(AModelInstanceData*, const Toshi::TQuaternion&) = 0;
    virtual void SetEulerDirect(AModelInstanceData*, const Toshi::TVector3&) = 0;
    virtual void SetTranslateDirect(AModelInstanceData*, const Toshi::TVector3&) = 0;
    virtual void SetFacingDirect(AModelInstanceData*, const Toshi::TVector3&) = 0;
    virtual void SetVisible(AModelInstanceData*, bool, bool) = 0;
    virtual void SetVisible(Toshi::TGFXFileInstanceObject*, bool) = 0;
    virtual void GetTranslateDirect(AModelInstanceData*, Toshi::TVector3&);
    virtual void GetFacingDirect(AModelInstanceData*, Toshi::TVector3&);
    virtual void AttachUnit(AModelInstanceData*, AModelInstanceData*, ALocator*, ALocator*, const Toshi::TTransformObject*);
    virtual bool DetachChildUnit(AModelInstanceData*, AModelInstanceData*);
    virtual void SetNoTransformAttachedUnit(AModelInstanceData*);
    virtual void UpdateAttachments();
    virtual void UpdateMaterial(AModelInstanceData*);
    virtual void SetUpdateModel(AModelInstanceData*, bool);
    virtual void UpdateAllBones(AModelInstanceData*) = 0;
    virtual const Toshi::TVector3& GetRootNodeOffset(AModel*);
    virtual const Toshi::TVector3& GetRootNodeRotOffset(AModel*);
    virtual AModelRepos* GetModelRepos() = 0;
    virtual AModel* LoadModel(const Toshi::TCString&) = 0;
    virtual AModel* GetModel(const Toshi::TCString&) = 0;
    virtual bool UnloadModel(const AModel*) = 0;
    virtual bool LoadKeyFrameLibrary(int);
    virtual bool UnLoadKeyFrameLibrary(int);
};

#endif
