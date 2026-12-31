// ACameraMove (SimJP.exe): the scripted camera moves and the transitions between them. Only the class registration functions are decompiled so
// far; members and each direct base class (declared as Toshi::TObject, the root of every registered class) are not recovered yet.
#ifndef ACAMERAMOVE_H
#define ACAMERAMOVE_H
#include "TVector.h"
#include "TObject.h"
#include "TNodeList.h"
#include "TArray.h"

namespace Toshi
{
class TSkeletonSequence;
class TVector3;
}

namespace Toshi
{
class TQuaternion;
}

class AAnimatableObject;
class ACamera;
class ALocator;
class ANamedAnimation;
class ASaveData;

namespace ACameraMove
{
using Toshi::TClass;
using Toshi::TObject;

struct DynamicCameraUpdateEvent
{
};

class Camera : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(Camera)

public:
    Camera();
    Camera(const Camera& other);
    Camera(const ACamera& camera);
    __declspec(dllexport) virtual ~Camera() {}
    Camera& operator=(const Camera& other);
    void operator=(const ACamera& camera);

private:
    /* 0x04 */ Toshi::TVector3 m_oPosition;
    /* 0x10 */ Toshi::TQuaternion m_oFacing;
    /* 0x20 */ float m_fFieldOfView;

public:
    __declspec(dllexport) float GetFieldOfView() const
    {
        return m_fFieldOfView;
    }
    void SetFrom(const Camera& camera);
    void SetFrom(const ACamera& camera);
    void SetFrom(const Toshi::TMatrix44& transform);
    void Interpolate(const Camera& from, const Camera& to, float fraction);
    bool Serialise(ASaveData& data);
    void SetFieldOfView(float fieldOfView);
    bool Deserialise(ASaveData& data);

public:
    __declspec(dllexport) void GetFacing(Toshi::TQuaternion& facing) const
    {
        facing = m_oFacing;
    }
    void GetFacing(Toshi::TVector3& direction) const;

public:
    __declspec(dllexport) void SetFacing(const Toshi::TQuaternion& facing)
    {
        m_oFacing = facing;
    }
    void SetFacing(const Toshi::TVector3& direction);

public:
    __declspec(dllexport) const Toshi::TVector3& GetPosition() const
    {
        return m_oPosition;
    }

public:
    __declspec(dllexport) void SetPosition(const Toshi::TVector3& position)
    {
        m_oPosition = position;
    }
};

class Transition : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(Transition)

public:
    __declspec(dllexport) Transition() {}
    __declspec(dllexport) Transition(const Transition& other) : Toshi::TObject(other) {}
    __declspec(dllexport) virtual ~Transition() {}
    virtual void GetStartFrame(Camera& camera);
    virtual void GetEndFrame(Camera& camera);
    virtual float GetLength();
    virtual void GetFrameData(float time, Camera& camera);
    virtual bool Serialise(ASaveData&);
    virtual bool Deserialise(ASaveData&);
};

class SequenceTransition : public Transition
{
    TOSHI_DECLARE_CLASS(SequenceTransition)

public:
    SequenceTransition();
    SequenceTransition(const SequenceTransition& other);
    virtual ~SequenceTransition();
    virtual float GetLength();
    virtual void GetFrameData(float time, Camera& camera);
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    void Add(Transition* transition);
    int GetNumTransitions() const;
    Transition* operator[](int index);

private:
    /* 0x04 */ Toshi::TArray<Transition*> m_apTransitions; // owned, played one after the other
};

class TimeScaleTransition : public Transition
{
    TOSHI_DECLARE_CLASS(TimeScaleTransition)

public:
    TimeScaleTransition();
    TimeScaleTransition(const TimeScaleTransition& other);
    virtual ~TimeScaleTransition();
    virtual float GetLength();
    virtual void GetFrameData(float time, Camera& camera);
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    void Set(Transition* transition, float timeScale);

private:
    /* 0x04 */ Transition* m_pChild;
    /* 0x08 */ float m_fTimeScale;
    /* 0x0C */ float m_fInverseTimeScale;         // name: guess (SetTimeScale stores 1 / time scale)

public:
    TimeScaleTransition(Transition* transition, float timeScale);

private:
    void SetTimeScale(float timeScale);
};

class ReverseTransition : public Transition
{
    TOSHI_DECLARE_CLASS(ReverseTransition)

public:
    __declspec(dllexport) ReverseTransition();
    ReverseTransition(const ReverseTransition& other);
    virtual ~ReverseTransition();
    virtual void GetFrameData(float time, Camera& camera);
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    void Set(Transition* transition);

private:
    /* 0x04 */ Transition* m_pChild;
    /* 0x08 */ float m_fLength;

public:
    virtual float GetLength();
    virtual void GetStartFrame(Camera& camera);
    virtual void GetEndFrame(Camera& camera);

public:
    ReverseTransition(Transition* transition);
};

class DirectTransition : public Transition
{
    TOSHI_DECLARE_CLASS(DirectTransition)

public:
    DirectTransition();
    DirectTransition(const DirectTransition& other);
    DirectTransition(const Camera& start, const Camera& end, float length);
    virtual ~DirectTransition();
    virtual void GetFrameData(float time, Camera& camera);
    void Set(const Camera& start, const Camera& end, float length);

private:
    /* 0x04 */ Camera m_oStartFrame;
    /* 0x28 */ Camera m_oEndFrame;
    /* 0x4C */ float m_fLength;

public:
    virtual float GetLength();

public:
    void SetTime(float time);
    void SetStartFrame(const Camera& camera);
    void SetEndFrame(const Camera& camera);
    virtual void GetStartFrame(Camera& camera);
    virtual void GetEndFrame(Camera& camera);

public:
    virtual bool Deserialise(ASaveData& data);
    virtual bool Serialise(ASaveData& data);
};

class StaticCameraTransition : public Transition
{
    TOSHI_DECLARE_CLASS(StaticCameraTransition)

public:
    __declspec(dllexport) StaticCameraTransition() {}
    StaticCameraTransition(const StaticCameraTransition& other);
    virtual ~StaticCameraTransition();

private:
    /* 0x04 */ Camera m_oCamera;

public:
    virtual void GetStartFrame(Camera& camera);
    virtual void GetEndFrame(Camera& camera);

public:
    __declspec(dllexport) ACameraMove::Camera& GetCamera()
    {
        return m_oCamera;
    }

public:
    __declspec(dllexport) ACameraMove::Camera const& GetCamera() const
    {
        return m_oCamera;
    }

public:
    virtual bool Serialise(ASaveData&);

public:
    virtual void GetFrameData(float, ACameraMove::Camera&);

public:
    virtual float GetLength();
    virtual bool Deserialise(ASaveData& data);
};

class DynamicCameraTransition : public Transition
{
    TOSHI_DECLARE_CLASS(DynamicCameraTransition)

public:
    __declspec(dllexport) DynamicCameraTransition() : m_oUpdateEmitter(this) {}
    Toshi::TEmitter<DynamicCameraTransition, DynamicCameraUpdateEvent>* GetUpdateEmitter()
    {
        return &m_oUpdateEmitter;
    }
    DynamicCameraTransition(const DynamicCameraTransition& other);
    virtual ~DynamicCameraTransition();
    virtual void GetStartFrame(Camera& camera);
    virtual void GetEndFrame(Camera& camera);
    virtual void GetFrameData(float time, Camera& camera);

protected:
    // tells the listeners to bring the camera up to date
    __declspec(dllexport) void Update()
    {
        DynamicCameraUpdateEvent event;
        m_oUpdateEmitter.Throw(event);
    }

private:
    /* 0x04 */ Toshi::TEmitter<DynamicCameraTransition, DynamicCameraUpdateEvent> m_oUpdateEmitter;
    /* 0x10 */ Camera m_oCamera;

public:
    virtual bool Serialise(ASaveData& data);

public:
    __declspec(dllexport) ACameraMove::Camera& GetCamera()
    {
        return m_oCamera;
    }

public:
    __declspec(dllexport) ACameraMove::Camera const& GetCamera() const
    {
        return m_oCamera;
    }

public:
    virtual float GetLength();
    virtual bool Deserialise(ASaveData& data);
};

class BlendInOutTransition : public Transition
{
    TOSHI_DECLARE_CLASS(BlendInOutTransition)

public:
    BlendInOutTransition();
    BlendInOutTransition(const BlendInOutTransition& other);
    BlendInOutTransition(Transition* first, Transition* second, Transition* third, float length);
    virtual ~BlendInOutTransition();
    virtual float GetLength();
    virtual void GetFrameData(float time, Camera& camera);
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

private:
    void Blend(Camera& camera, Transition* from, float fromTime, Transition* to, float toTime, float fraction);

    /* 0x04 */ Transition* m_pFirst;
    /* 0x08 */ Transition* m_pSecond;
    /* 0x0C */ Transition* m_pThird;
    /* 0x10 */ float m_fLength;                   // name: string "Length" (of each blend)
};

class BlendTransition : public Transition
{
    TOSHI_DECLARE_CLASS(BlendTransition)

public:
    BlendTransition();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) BlendTransition(const BlendTransition& other)
        : Transition(other), m_pFrom(other.m_pFrom), m_pTo(other.m_pTo), m_fStart(other.m_fStart), m_fLength(other.m_fLength)
    {
    }
    BlendTransition(Transition* from, Transition* to, float start, float length);
    virtual ~BlendTransition();
    virtual float GetLength();
    virtual void GetFrameData(float time, Camera& camera);
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    void Set(Transition* from, Transition* to, float start, float length);

private:
    /* 0x04 */ Transition* m_pFrom;
    /* 0x08 */ Transition* m_pTo;
    /* 0x0C */ float m_fStart;                    // name: string "Start"
    /* 0x10 */ float m_fLength;                   // name: string "Length"
};

class BlendOutTransition : public BlendTransition
{
    TOSHI_DECLARE_CLASS(BlendOutTransition)

public:
    // inline: CreateObject repeats the constructor
    __declspec(dllexport) BlendOutTransition() {}
    BlendOutTransition(const BlendOutTransition& other);
    BlendOutTransition(Transition* from, Transition* to, float length);
    virtual ~BlendOutTransition();
};

class AttachmentTransition : public Transition
{
    TOSHI_DECLARE_CLASS(AttachmentTransition)

public:
    AttachmentTransition();
    AttachmentTransition(const AttachmentTransition& other);
    AttachmentTransition(AAnimatableObject* object, const ANamedAnimation& animation, ALocator* locator);
    void Set(AAnimatableObject* object, const ANamedAnimation& animation, ALocator* locator);
    virtual float GetLength();
    virtual void GetFrameData(float time, Camera& camera);

protected:
    void GetBoneTransform(float time, Toshi::TMatrix44& transform) const;

private:
    /* 0x04 */ int m_iBone;                       // name: guess (first argument of TSkeleton::GetBoneTransform)
    /* 0x08 */ Toshi::TSkeletonSequence* m_pSequence;                     // the animation sequence
    /* 0x0C */ int m_iSequence;                   // name: guess (second argument of TSkeleton::GetBoneTransform)
    /* 0x10 */ AAnimatableObject* m_pObject;

public:
    virtual bool Deserialise(ASaveData&);

public:
    virtual bool Serialise(ASaveData&);

public:
    __declspec(dllexport) virtual ~AttachmentTransition() {}
};

// The list node is the first base: the original's implicit ctors build it before calling TObject's ctor
// (copy ctor: +0x4..+0xC copied before the vptr store), while TObject's vptr stays at +0x0.
class __declspec(dllexport) HermiteKey : public Toshi::TNodeList<HermiteKey>::TNode, public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(HermiteKey)

public:
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);

public:
    /* 0x10 */ Toshi::TVector3 m_vPos;
    /* 0x1C */ Toshi::TVector3 m_vPosTang;
    /* 0x28 */ Toshi::TQuaternion m_qOrientation;
    /* 0x38 */ float m_fTime;
    /* 0x3C */ Toshi::TQuaternion m_qInnerQuadPoint;
};

class HermiteTransition : public Transition
{
    TOSHI_DECLARE_CLASS(HermiteTransition)

public:
    HermiteTransition();
    virtual ~HermiteTransition();
    virtual float GetLength();
    virtual void GetFrameData(float time, Camera& camera);
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    void AddKey(const Camera& camera, float time);
    void AddKeyToFront(const Camera& camera, float length);
    void ClearKeys();
    HermiteKey* GetLastKey();
    HermiteKey* GetFirstKey();

private:
    void RefreshTangents();
    void GetHermite(Toshi::TVector3& result, const Toshi::TVector3& from, const Toshi::TVector3& fromTangent, const Toshi::TVector3& to, const Toshi::TVector3& toTangent, float fraction) const;
    void CalcCardinalSplineTangent(Toshi::TVector3& tangent, const Toshi::TVector3& previous, const Toshi::TVector3& next, float tension) const;
    Toshi::TQuaternion QuatLog(const Toshi::TQuaternion& quat);
    Toshi::TQuaternion QuatExp(const Toshi::TQuaternion& quat);
    Toshi::TQuaternion QuatSlerpNoInvert(const Toshi::TQuaternion& from, const Toshi::TQuaternion& to, float fraction);
    Toshi::TQuaternion QuatSquad(const Toshi::TQuaternion& from, const Toshi::TQuaternion& fromInner, const Toshi::TQuaternion& toInner, const Toshi::TQuaternion& to, float fraction);
    Toshi::TQuaternion QuatCalcInnerQuadPoint(const Toshi::TQuaternion& previous, const Toshi::TQuaternion& current, const Toshi::TQuaternion& next);

    /* 0x04 */ bool m_bRefresh;                   // name: string "Refresh"
    /* 0x08 */ Toshi::TNodeList<HermiteKey> m_oKeys;
};

class ReferenceTransition : public Transition
{
    TOSHI_DECLARE_CLASS(ReferenceTransition)

public:
    __declspec(dllexport) ReferenceTransition() : m_pChild(0) {}
    __declspec(dllexport) ReferenceTransition(Transition* child) : m_pChild(child) {}
    ReferenceTransition(const ReferenceTransition& other);
    virtual void GetStartFrame(Camera& camera);
    virtual void GetEndFrame(Camera& camera);
    virtual float GetLength();
    virtual void GetFrameData(float time, Camera& camera);

private:
    /* 0x04 */ Transition* m_pChild;

public:
    virtual bool Serialise(ASaveData&);
    virtual bool Deserialise(ASaveData&);
    virtual void SetChild(Transition* child);

public:
    __declspec(dllexport) virtual ~ReferenceTransition() {}
};

} // namespace ACameraMove

#endif
