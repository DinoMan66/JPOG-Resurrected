// AToshiAnimationSystem (SimJP.exe): the animation system built on the Toshi model code.
#ifndef ATOSHIANIMATIONSYSTEM_H
#define ATOSHIANIMATIONSYSTEM_H
#include "TVector.h"
#include "AAnimationSystem.h"
#include "AAnimatableObject.h"
#include "AAnimatableObjectType.h"
#include "TNodeList.h"
#include "TCString.h"

namespace Toshi
{
class TBoneObject;
class TAnimation;
class TMatrix44;
}
class AModelRepos;
struct AModel;

using Toshi::TClass;
using Toshi::TObject;

namespace Toshi
{
class TKeyframeLibrary;
}

// An object that is attached to another one, and the locators that hold them together
class AAttachment : public Toshi::TNodeList<AAttachment>::TNode
{
public:
    ~AAttachment()
    {
    }

    /* 0x0C */ AModelInstanceData* m_pParent;
    /* 0x10 */ AModelInstanceData* m_pChild;
    /* 0x14 */ ALocator* m_pParentLocator;
    /* 0x18 */ ALocator* m_pChildLocator;
    /* 0x1C */ int m_iLastFrame;                    // name: caller (UpdateAttachments)
};

// The animation table of the models with one name
class AAnimationMapping : public Toshi::TNodeList<AAnimationMapping>::TNode
{
public:
    /* 0x0C */ Toshi::TCString m_oName;
    /* 0x14 */ AAnimatableObjectType m_oObjectType;
};

class AToshiAnimationSystem : public AAnimationSystem
{
    TOSHI_DECLARE_CLASS(AToshiAnimationSystem)

public:
    AToshiAnimationSystem();
    virtual ~AToshiAnimationSystem();

    // AAnimationSystem's virtual functions (slots 5 to 54)
    virtual bool OnCreate();
    virtual bool OnUpdate(float deltaTime);
    virtual void OnDestroy();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual bool PreCacheModel(const Toshi::TCString& name);
    virtual void DestroyAllModels();
    virtual AModelInstanceData* InstantiateNewModel(AAnimatableObjectCreateData& data, Toshi::TResource* resource);
    virtual AAnimatableObjectType* GetAnimationMapping(const Toshi::TCString& name);
    virtual bool DeInitialiseModel(AModelInstanceData* instance);
    virtual void Render();
    virtual bool AddAnimationControlled(AAnimationRef& animation, AModelInstanceData* instance);
    virtual bool RemoveAnimation(AAnimationRef& animation, AModelInstanceData* instance);
    virtual bool StopAnimation(AAnimationRef& animation, AModelInstanceData* instance);
    virtual bool ModifyAnimationParams(AAnimationRef& animation, AModelInstanceData* instance);
    virtual bool SetAnimationParam(AAnimationRef& animation, ANIMATION_PARAM param, AModelInstanceData* instance);
    virtual bool IsAnimationPlaying(AAnimationRef& animation, AModelInstanceData* instance);
    virtual bool LockLastPose(bool lock, AAnimationRef* animation, AModelInstanceData* instance);
    virtual bool GetLastLockedPose(AModelInstanceData* instance, Toshi::TCString& name);
    virtual bool SetAnimTime(AModelInstanceData* instance, AAnimationRef& animation, float time);
    virtual float GetAnimTime(AModelInstanceData* instance, AAnimationRef& animation);
    virtual float GetAnimMaxTime(AModelInstanceData* instance, AAnimationRef& animation);
    virtual float GetAnimMaxTime(AModelInstanceData* instance, unsigned int animation);
    virtual void SetScaleDirect(AModelInstanceData* instance, const Toshi::TVector3& scale);
    virtual void SetQuatDirect(AModelInstanceData* instance, const Toshi::TQuaternion& rotation);
    virtual void SetEulerDirect(AModelInstanceData* instance, const Toshi::TVector3& rotation);
    virtual void SetTranslateDirect(AModelInstanceData* instance, const Toshi::TVector3& translation);
    virtual void SetFacingDirect(AModelInstanceData* instance, const Toshi::TVector3& facing);
    virtual void SetVisible(AModelInstanceData* instance, bool visible, bool children);
    virtual void SetVisible(Toshi::TGFXFileInstanceObject* object, bool visible);
    virtual void GetTranslateDirect(AModelInstanceData* instance, Toshi::TVector3& translation);
    virtual void GetFacingDirect(AModelInstanceData* instance, Toshi::TVector3& facing);
    virtual void AttachUnit(AModelInstanceData* parent, AModelInstanceData* child, ALocator* parentLocator, ALocator* childLocator,
                            const Toshi::TTransformObject* transform);
    virtual bool DetachChildUnit(AModelInstanceData* parent, AModelInstanceData* child);
    virtual void SetNoTransformAttachedUnit(AModelInstanceData* instance);
    virtual void UpdateAttachments();
    virtual void UpdateMaterial(AModelInstanceData* instance);
    virtual void SetUpdateModel(AModelInstanceData* instance, bool update);
    virtual void UpdateAllBones(AModelInstanceData* instance);
    virtual const Toshi::TVector3& GetRootNodeOffset(AModel* model);
    virtual const Toshi::TVector3& GetRootNodeRotOffset(AModel* model);
    virtual AModelRepos* GetModelRepos();
    virtual AModel* LoadModel(const Toshi::TCString& name);
    virtual AModel* GetModel(const Toshi::TCString& name);
    virtual bool UnloadModel(const AModel* model);
    virtual bool LoadKeyFrameLibrary(int library);
    virtual bool UnLoadKeyFrameLibrary(int library);

protected:
    // Its own virtual functions, slots 55 to 62 in the original order


private:
    /* 0x24 */ AModelRepos* m_pModelRepos;

private:
    enum KEYFRAMELIBS
    {
        KEYFRAMELIB_NONE,
        NUM_KEYFRAMELIBS = 13
    };

    static const KEYFRAMELIBS sm_aKeyFrameMatlibMap[];
    static const char* sm_aszKeyFrameLibraryNames[];

    /* 0x28 */ Toshi::TNodeList<AModelInstanceData> m_oSharedInstances;     // name: caller (flag 0x100000)
    /* 0x38 */ Toshi::TNodeList<AModelInstanceData> m_oIdleInstances;       // name: caller (SetUpdateModel)
    /* 0x48 */ Toshi::TNodeList<AModelInstanceData> m_oOwnInstances;        // name: caller (InstantiateNewModel)
    /* 0x58 */ Toshi::TNodeList<AAnimationMapping> m_oMappings;             // name: caller (GetAnimationMapping)
    /* 0x68 */ Toshi::TNodeList<AAttachment> m_oAttachments;                // name: caller (AttachUnit)
    /* 0x78 */ Toshi::TKeyframeLibrary* m_apKeyframeLibraries[NUM_KEYFRAMELIBS];

    // virtual functions in the original vtable order
protected:
    virtual bool LoadAnimations(AModelInstanceData* instance, const Toshi::TCString& name);
    virtual bool SetupLocators(AModelInstanceData* instance);
    virtual void UpdateInstance(AModelInstanceData* instance);
    virtual Toshi::TAnimation* GetAnimController(AModelInstanceData* instance, int animation);
private:
    virtual void DetachAll(AModelInstanceData* instance);
    virtual const Toshi::TMatrix44& GetUpdatedBoneTransform(AModelInstanceData* instance, int bone);
    virtual void UpdateParentBoneTransform(Toshi::TBoneObject* boneObject);
    virtual void SetupRootNodeOffset(AModelInstanceData* instance);
};

#endif
