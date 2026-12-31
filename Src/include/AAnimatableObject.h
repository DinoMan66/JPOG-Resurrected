// AAnimatableObject (SimJP.exe): animated model instance of a unit or building.
#ifndef AANIMATABLEOBJECT_H
#define AANIMATABLEOBJECT_H
#include "TObject.h"
#include "TVector.h"
#include "TNodeList.h"
#include "AAnimationRef.h"
#include "AnimNotifyNode.h"
#include "TTransformObject.h"

namespace Toshi
{
class TSkeletonBone;
class TTransformObject;
class TCString;
}

using Toshi::TClass;
using Toshi::TObject;

class AAnimBreakpoint;
class AAnimatableObjectType;
class ALocatorSet;
class AAnimatableObjectCreateData;
class AVisibleUnit;
class ALocator;
class AMoveAnimationSet;
class ARandomAnimations;

enum OBJECT_ANIM_STATES
{
    NUM_OBJECT_ANIM_STATES = 50         // name: caller (FindAnimation: no state has the name)
};

class AAttachedTransform
{
public:
    AAttachedTransform();
    AAttachedTransform(const AAttachedTransform& other);
    virtual ~AAttachedTransform();
#ifdef ATTACHEDTRANSFORM_TRANSFORM_NOT_INLINED
    // For the file of the conversion operator, the only place where the original calls it out of line.
    Toshi::TTransformObject& Transform();
#else
    __declspec(dllexport) Toshi::TTransformObject& Transform()
    {
        if (!TransformExists())
        {
            m_pTransform = new Toshi::TTransformObject();
        }
        return *m_pTransform;
    }
#endif
    operator Toshi::TTransformObject&();

    /* 0x04 */ Toshi::TTransformObject* m_pTransform;

public:
    __declspec(dllexport) bool TransformExists() const
    {
        return m_pTransform != 0;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void RemoveTransform()
    {
        if (m_pTransform)
        {
            delete m_pTransform;
            m_pTransform = 0;
        }
    }

public:
    void Assign(const Toshi::TTransformObject* transform);
    __declspec(dllexport) void SetTransformObject(const Toshi::TTransformObject& transform)
    {
        if (m_pTransform == 0)
        {
            m_pTransform = new Toshi::TTransformObject();
        }
        *m_pTransform = transform;
    }
    AAttachedTransform& operator=(const AAttachedTransform& other);
};

#include "AFadeDist.h"
#include "AInstanceNode.h"
#include "TCString.h"
namespace Toshi { class TGFXFileInstanceObject; }

struct __declspec(dllexport) AModelInstanceData : public Toshi::TNodeList<AModelInstanceData>::TNode
{
    void GetAsMatrix(Toshi::TMatrix44& matrix);

public:
    // Bits of m_uiFlags that the animation system sets
    enum
    {
        FLAG_VISIBLE = 0x200,               // name: guess (UpdateAttachments hides what is attached to an instance without it)
        FLAG_BONES_UPDATED = 0x800,         // name: caller (UpdateAttachments)
        FLAG_LOCAL_ATTACHMENT = 0x1000,     // name: caller (AttachUnit clears it, SetNoTransformAttachedUnit sets it)
        FLAG_NO_UPDATE = 0x10000,           // name: caller (SetUpdateModel)
        FLAG_RENDER = 0x40000,              // name: caller (SetVisible)
        FLAG_INSTANTIATED = 0x80000,        // name: caller (UpdateInstance)
        FLAG_SHARED = 0x100000              // name: caller (InstantiateNewModel clears it for an instance of its own)
    };

    // In-class inline: AFadeDist reads the instance directly.
    Toshi::TGFXFileInstanceObject* GetSequence()
    {
        return m_pInstanceNode->GetInstance();
    }

    /* 0x0C */ AInstanceNode* m_pInstanceNode;      // name: guess (GetSequence)
    /* 0x10 */ ALocatorSet* m_pLocatorSet;
    /* 0x14 */ Toshi::TVector3 m_oPosition;
    /* 0x20 */ Toshi::TVector3 m_oDirection;
    /* 0x2C */ float m_fSize;
    /* 0x30 */ float m_unk30;
    /* 0x34 */ float m_fWalkAnimSpeed;
    /* 0x38 */ float m_fRunAnimSpeed;
    /* 0x3C */ float m_unk3C;
    bool IsMoveModeRun() const
    {
        if ((m_uiFlags & 0x40) != 0)
        {
            return false;
        }
        return true;
    }
    bool IsMoveInjured() const
    {
        if ((m_uiFlags & 0x80) != 0)
        {
            return true;
        }
        return false;
    }
    bool IsStationaryLockActive() const
    {
        return (m_uiFlags & 0x10) != 0;
    }

    /* 0x40 */ unsigned int m_uiFlags;
    /* 0x44 */ OBJECT_ANIM_STATES m_eSeekState;
    /* 0x48 */ float m_fSeekFrame;
    /* 0x4C */ float m_fSeekTime;
    /* 0x50 */ float m_unk50;
    /* 0x54 */ float m_unk54;
    /* 0x58 */ float m_fSeekSpeed;
    /* 0x5C */ int m_iLockedPose;                   // name: caller (LockLastPose)
    /* 0x60 */ AAttachedTransform m_oAttachedTransform;
    /* 0x68 */ AFadeDist::Type m_eFadeType;
    /* 0x6C */ unsigned char m_ucSingleMaterial;
};

class ANamedAnimation
{
public:
    /* 0x00 */ Toshi::TCString m_oName;
    /* 0x08 */ int m_iState;
public:
    bool IsStateValid() const;

public:
    void CopyFrom(const ANamedAnimation& other);
    ANamedAnimation& operator=(const ANamedAnimation& other);
public:
    ANamedAnimation(const ANamedAnimation& other);
    ANamedAnimation(const char* name);
    ANamedAnimation();
    __declspec(dllexport) ~ANamedAnimation() {}
    bool Initialise(const char* name);
    bool IsStartAnimation() const;
    Toshi::TCString GetLoopNameFromStartName() const;
    ANamedAnimation GetLoopAnimFromStartName() const;
};

// A list of animation notifications (GetFirstNotification / GetNotification walk it)
class AAnimNotifyList : public Toshi::TNodeList<AnimNotifyNode>
{
public:

    void f655000(AAnimNotifyList& other);
};

class AAnimationRef;

// A playing animation that moves the object. name: guess (SetMoveAnimPtr, RemoveMoveAnims)
struct AMoveAnimNode : public Toshi::TNodeList<AMoveAnimNode>::TNode
{
    /* 0x0C */ AAnimationRef* m_pAnimation;
};

class AAnimatableObject : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AAnimatableObject)

public:
    bool DetachFromUnit(AAnimatableObject* parent);
    AAnimatableObject();
    virtual ~AAnimatableObject();
public:
    AAttachedTransform& AttachedTransform();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool IsRender()
    {
        if (m_pModelInstance != 0)
        {
            return (m_pModelInstance->m_uiFlags & 0x40000) != 0;
        }
        return false;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool IsVisible()
    {
        if (m_pModelInstance != 0)
        {
            return (m_pModelInstance->m_uiFlags & 0x200) != 0;
        }
        return false;
    }
    void SetModelInstancePos(const Toshi::TVector3& position);
    const Toshi::TVector3& GetModelInstancePos();
    const Toshi::TVector3& GetModelInstanceDir();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) AModelInstanceData* GetModelInstance()
    {
        return m_pModelInstance;
    }
    __declspec(dllexport) AAnimatableObjectType* GetObjectType() const
    {
        return m_pObjectType;
    }
    ARandomAnimations& GetRandAnimController();
    float GetRunAnimSpeed();
    float GetWalkAnimSpeed();
    void StopAnimState(const ANamedAnimation& animation);
    bool StopAnimState(OBJECT_ANIM_STATES state);
    void StopAnim(const ANamedAnimation& animation);
    void StopAnim(const ANamedAnimation& startAnim, const ANamedAnimation& loopAnim);
    void PlayAnim(const ANamedAnimation& animation, bool loop, bool restart);
    void PlayAnim(OBJECT_ANIM_STATES state, const Toshi::TCString& name, bool loop, bool restart);
    bool IsAnimStatePlaying(const ANamedAnimation& animation);
    bool IsAnimStatePlaying(OBJECT_ANIM_STATES state, bool exact);
    bool IsAnimPlaying(const ANamedAnimation& animation);
    bool StopAllUserAnimations(bool immediate);
    bool StopAllUserAnimationsInstant(bool immediate);
    void SetVisible(bool visible);
    void SetRender(bool render, bool unk);
    void SetTranslateDirect(const Toshi::TVector3& translation);
    void PrintDebugAnimationData();
    bool IsAttached() const;
    const Toshi::TVector3& GetFacing();
    float GetModelSize();
    const Toshi::TVector3& GetRootNodeRotOffset();
    const Toshi::TVector3& GetRootNodeOffset();
    ALocatorSet* GetLocatorSet();
    bool SetAutoMovementBlending(bool value);
    void UpdateAllBones();
    void SetScaleDirect(const Toshi::TVector3& scale);
    void SetScaleDirect(float scale);
    void SetModelSize(float size);
    void SetAutoBlend(bool blend);
    void RemoveAllAnimBreakpoints();
    bool GetNotificationAuto(unsigned int id);
    AnimNotifyNode* GetFirstNotification();
    AnimNotifyNode* GetNotification(unsigned int id);
    float GetSeekSpeed();
    bool SetSeekSpeed(float speed);
    bool SeekEnd();
    bool SeekSetAnim(OBJECT_ANIM_STATES state);
    bool IsMoveModeRun();
    bool IsMoveInjured();
    bool IsStationaryLockActive();
    bool IsFacingLocked();
    bool SetTranslateLock(bool lock);
    bool SetFacingLock(bool lock);
    bool SetMoveWalkBack(bool walkBack);
    bool IsAnimExplicitPlaying(OBJECT_ANIM_STATES state, const Toshi::TCString& name, bool looping);
    bool StopAnimLinked(OBJECT_ANIM_STATES state, const Toshi::TCString& name, const Toshi::TCString& linkedName, bool linked);
    bool SetMoveInjured(bool injured);
    bool SetMoveMode(bool walk);
    void SetRunAnimSpeed(float speed);
    void SetWalkAnimSpeed(float speed);
    bool RemoveAllNotifications();
    bool IsAutoMovementBlendOn();
    bool StopAnimExplicit(AAnimationRef* animation);
    bool IsAnimLoaded(OBJECT_ANIM_STATES state, const Toshi::TCString& name);
    bool StopAnimExplicit(OBJECT_ANIM_STATES state, const Toshi::TCString& name);
    bool StopAnimExplicitInstant(OBJECT_ANIM_STATES state, const Toshi::TCString& name);
    bool StopAnimExplicit(OBJECT_ANIM_STATES state, unsigned int animationID);
    void SetQuatDirect(const Toshi::TQuaternion& rotation);
    void SetEulerDirect(const Toshi::TVector3& rotation);
    void GetTranslateDirect(Toshi::TVector3& translation);
    void GetFacingDirect(Toshi::TVector3& facing);
    void SetNoTransformAttachedUnit();
    bool SetSingleMaterial(int material);
    float GetAnimLength(AAnimationRef* animation);
    bool GetLastLockedPose(Toshi::TCString& pose);
    bool SeekStartHorzDirectTarget(float target, float speed);
    bool SeekStartVertDirectTarget(float target, float speed);
    bool AddAnimBreakpoint(OBJECT_ANIM_STATES state, const Toshi::TCString& name, AAnimBreakpoint* breakpoint);
    bool RemoveNotification(unsigned int id);
    bool SetAutoLinkOff(OBJECT_ANIM_STATES state, const Toshi::TCString& name, bool enable);
    bool SetLockLastPose(OBJECT_ANIM_STATES state, const Toshi::TCString& name, bool enable);
    bool GetRandomAnimationID(OBJECT_ANIM_STATES state, const Toshi::TCString& name, unsigned int& id);
    bool GetAnimName(OBJECT_ANIM_STATES state, unsigned int animationID, Toshi::TCString& name);
    bool GetAnimationID(OBJECT_ANIM_STATES state, const Toshi::TCString& name, unsigned int& id);
    void SetFacingDirect(const Toshi::TVector3& facing);
    void AttachToUnit(AAnimatableObject* parent, ALocator* parentLocator, ALocator* locator);
    void SetUpdateModel(bool update);

    /* 0x04 */ Toshi::TNodeList<AAnimationRef> m_oAnimations;
    /* 0x14 */ Toshi::TNodeList<AAnimationRef> m_oFreeAnimations;
    /* 0x24 */ const AAnimationRef* m_pMoveAnimation;
    /* 0x28 */ Toshi::TNodeList<AMoveAnimNode> m_oMoveNodes;
    /* 0x38 */ Toshi::TNodeList<AMoveAnimNode> m_oFreeMoveNodes;
    /* 0x48 */ AMoveAnimNode* m_pMoveNode;
    /* 0x4C */ AAnimatableObjectType* m_pObjectType;
    /* 0x50 */ int m_unk50;
    /* 0x54 */ int m_unk54;
    /* 0x58 */ int m_unk58;
    /* 0x5C */ AAnimNotifyList m_oActiveNotifyList;
    /* 0x6C */ AAnimNotifyList m_oNotifyList;
    /* 0x7C */ ARandomAnimations* m_pRandomAnimations;
    /* 0x80 */ AModelInstanceData* m_pModelInstance;
    /* 0x84 */ const AMoveAnimationSet* m_pMoveSet;

    static AMoveAnimationSet sm_oDefaultMoveSet;

private:
    class AAnimationSystem* GetAnimationSystem();

public:
    void PrintAnimationsList(Toshi::TNodeList<AAnimationRef>& list, int& count, int depth, const char* name);

private:
    AAnimationRef* GetAnimFromList(Toshi::TNodeList<AAnimationRef>& list, unsigned int animationID);
    AAnimationRef* GetAnimFromList(Toshi::TNodeList<AAnimationRef>& list, OBJECT_ANIM_STATES state);
    AAnimationRef* GetNextAnimFromList(Toshi::TNodeList<AAnimationRef>& list, OBJECT_ANIM_STATES state, AAnimationRef* previous);
    void SetAdjustedMoveSpeed(float speed, float walkSpeed, float runSpeed, bool force, float blend);

public:
    const AAnimationRef* PlayAnimState(OBJECT_ANIM_STATES state, float weight, float speed, float loop, bool looping, float priority, float blendIn,
                                       float blendOut, float start, float end);
    const AAnimationRef* PlayAnimExplicit(OBJECT_ANIM_STATES state, const Toshi::TCString& name, float weight, float speed, float loop, bool looping,
                                          float priority, float blendIn, float blendOut, float start, float end);
    const AAnimationRef* PlayAnimExplicit(OBJECT_ANIM_STATES state, unsigned int id, float weight, float speed, float loop, bool looping,
                                          float priority, float blendIn, float blendOut, float start, float end);
    const AAnimationRef* PlayAnimExplicitInstant(OBJECT_ANIM_STATES state, unsigned int id, float weight, float speed, float loop, bool looping,
                                                 float priority, float blendIn, float blendOut, float start, float end, bool restart);
    const AAnimationRef* PlayAnimLinked(OBJECT_ANIM_STATES state, const Toshi::TCString& name, const Toshi::TCString& linkedName, float weight,
                                        float speed, float loop, bool looping, float priority, float blendIn, float blendOut, float start, float end);

public:
    void SetModelSizeDeltaIncr(float, float);
    void SetModelSizeDeltaDecr(float, float);

public:
    void StopAnimUsingStartAnim(ANamedAnimation const &, ANamedAnimation const &);

private:
    bool PushAnim(Toshi::TNodeList<AAnimationRef> &, AAnimationRef **, AAnimationState *, unsigned int, float, float, float, bool, float, float, unsigned int);
    int PlayAnims(AVisibleUnit *, Toshi::TNodeList<AAnimationRef> &, int);

public:
    bool Create(AAnimatableObjectCreateData &, Toshi::TResource *);
    bool FindAnimation(Toshi::TCString const &, OBJECT_ANIM_STATES &, unsigned int &);
    bool StopAnimStateLinked(OBJECT_ANIM_STATES, Toshi::TCString const &, bool);
    bool SetAnimParamsDirect(AAnimationRef *, float, float, float);
    float GetAnimTime(OBJECT_ANIM_STATES, Toshi::TCString const &);
    float GetAnimWeight(OBJECT_ANIM_STATES, Toshi::TCString const &);
    bool SetMaterialBlend(signed char, signed char, signed char, signed char);
    bool SetMaterialBlendAlpha(unsigned char, unsigned char, unsigned char, unsigned char);
    void ChangeMoveAnimationSet(AMoveAnimationSet const *);

private:
    void RemoveMoveAnims();
    void SetMoveAnimPtr(AAnimationRef *);
    bool UpdateBreakpoints(AVisibleUnit& unit, AAnimationRef& animation);
    bool AddNotification(unsigned int);

public:
    static AAnimatableObject * __stdcall LoadAnimatableObject(Toshi::TCString const &, AFadeDist::Type, bool);
    static AAnimatableObject * __stdcall LoadAnimatableObject(Toshi::TCString const &, AFadeDist::Type, Toshi::TResource *, bool);
    void UpdateAnims(float, AVisibleUnit *);

private:
    void SetStationaryAnim(float, float &);
    void SetWalkInjuredAnim(float, float &);

public:
    void SetMovementAnim(float deltaTime, float speed, float& distance, bool restart, float blendTime);

public:
    Toshi::TSkeletonBone* GetBoneByName(const Toshi::TCString&);

public:
    void ClearAll();
};

#endif
