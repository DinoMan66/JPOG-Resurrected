// AAnimatableObject (SimJP.exe): animated model instance of a unit or building.
#ifndef AANIMATABLEOBJECT_H
#define AANIMATABLEOBJECT_H
#include "TObject.h"
#include "TVector.h"
#include "TNodeList.h"
#include "AAnimationRef.h"

namespace Toshi
{
class TTransformObject;
class TCString;
}

using Toshi::TClass;
using Toshi::TObject;

class AAnimatableObjectType;
class ALocatorSet;
class ARandomAnimations;

enum OBJECT_ANIM_STATES { };

class AAttachedTransform
{
public:
    unsigned char m_unk00[4];
    /* 0x04 */ Toshi::TTransformObject* m_pTransform;
public:
    bool TransformExists() const;
    void RemoveTransform();

public:
    void Assign(const Toshi::TTransformObject* transform);
    AAttachedTransform& operator=(const AAttachedTransform& other);
};

struct AModelInstanceData
{
public:
    /* 0x00 */ unsigned char m_unk00[0x10];
    /* 0x10 */ ALocatorSet* m_pLocatorSet;
    /* 0x14 */ Toshi::TVector3 m_oPosition;
    /* 0x20 */ Toshi::TVector3 m_oDirection;
    /* 0x2C */ float m_fSize;
    /* 0x30 */ unsigned char m_unk30[4];
    /* 0x34 */ float m_fWalkAnimSpeed;
    /* 0x38 */ float m_fRunAnimSpeed;
    /* 0x3C */ unsigned char m_unk3C[4];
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
        if ((m_uiFlags & 0x10) != 0)
        {
            return true;
        }
        return false;
    }

    /* 0x40 */ unsigned int m_uiFlags;
    /* 0x44 */ OBJECT_ANIM_STATES m_eSeekState;
    /* 0x48 */ float m_fSeekFrame;
    /* 0x4C */ float m_fSeekTime;
    /* 0x50 */ unsigned char m_unk50[8];
    /* 0x58 */ float m_fSeekSpeed;
    /* 0x5C */ unsigned char m_unk5C[4];
    /* 0x60 */ AAttachedTransform m_oAttachedTransform;
};

class ANamedAnimation
{
public:
    /* 0x00 */ unsigned char m_unk00[8];
    /* 0x08 */ int m_iState;
public:
    bool IsStateValid() const;

public:
    void CopyFrom(const ANamedAnimation& other);
    ANamedAnimation& operator=(const ANamedAnimation& other);
};

class AAnimNotifyList
{
public:
    unsigned char m_unk00[0x10];

    void f655000(AAnimNotifyList& other);
};

class AAnimatableObject : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AAnimatableObject)

public:
    AAnimatableObject();
    void f6549c0(float size);
    void f6526c0(float delta, float time);
    void f652730(float delta, float time);
public:
    AAttachedTransform& AttachedTransform();
    bool IsRender();
    bool IsVisible();
    void SetModelInstancePos(const Toshi::TVector3& position);
    const Toshi::TVector3& GetModelInstancePos();
    const Toshi::TVector3& GetModelInstanceDir();
    AModelInstanceData* GetModelInstance();
    AAnimatableObjectType* GetObjectType() const;
    ARandomAnimations& GetRandAnimController();
    float GetRunAnimSpeed();
    float GetWalkAnimSpeed();
    void StopAnimState(const ANamedAnimation& animation);
    void StopAnim(const ANamedAnimation& animation);
    bool IsAnimStatePlaying(const ANamedAnimation& animation);
    bool IsAnimStatePlaying(OBJECT_ANIM_STATES state, bool exact);
    bool IsAnimPlaying(const ANamedAnimation& animation);
    bool StopAllUserAnimations(bool immediate);
    void SetVisible(bool visible);
    void SetRender(bool render, bool unk);
    void SetTranslateDirect(const Toshi::TVector3& translation);
    void PrintDebugAnimationData();
    bool IsAttached() const;
    const Toshi::TVector3& GetFacing();
    float GetModelSize();
    ALocatorSet* GetLocatorSet();
    bool f654d00();
    bool f651cc0(bool value);
    bool SetAutoMovementBlending(bool value);
    void UpdateAllBones();
    void SetScaleDirect(const Toshi::TVector3& scale);
    void SetScaleDirect(float scale);
    void SetModelSize(float size);
    void SetAutoBlend(bool blend);
    void RemoveAllAnimBreakpoints();
    bool f652120(unsigned int id, bool value);
    bool f651c60(unsigned int id);
    bool f654a90(unsigned int id);
    bool f654a40(float speed);
    bool GetNotificationAuto(unsigned int id);
    bool f654af0();
    void f654a60();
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
    bool SetAutoLinkOff(OBJECT_ANIM_STATES state, const Toshi::TCString& name, bool enable);
    bool SetLockLastPose(OBJECT_ANIM_STATES state, const Toshi::TCString& name, bool enable);
    bool GetRandomAnimationID(OBJECT_ANIM_STATES state, const Toshi::TCString& name, unsigned int& id);

    /* 0x04 */ unsigned char m_unk04[0x48];
    /* 0x4C */ AAnimatableObjectType* m_pObjectType;
    /* 0x50 */ unsigned char m_unk50[0xC];
    /* 0x5C */ AAnimNotifyList m_oActiveNotifyList;
    /* 0x6C */ AAnimNotifyList m_oNotifyList;
    /* 0x7C */ ARandomAnimations* m_pRandomAnimations;
    /* 0x80 */ AModelInstanceData* m_pModelInstance;
    /* 0x84 */ unsigned char m_unk84[4];

private:
    class AAnimationSystem* GetAnimationSystem();
    void f651b50(int state, const ANamedAnimation* animation);
    void f651c60(int state);
    void f651ce0(bool immediate);
    bool f652120(int state, int unk);
    bool f652170(int state, const ANamedAnimation* animation, int unk);

public:
    void PrintAnimationsList(Toshi::TNodeList<AAnimationRef>& list, int& count, int depth, const char* name);

private:
    void SetAdjustedMoveSpeed(float speed, float walkSpeed, float runSpeed, bool force, float blend);
};

#endif
